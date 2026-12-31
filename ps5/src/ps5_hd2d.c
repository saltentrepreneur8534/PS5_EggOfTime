/* PS5_EggOfTime v0.5.3 - Layer-Aware HD-2D Lite Vulkan Post-Processor (RADV).
 *
 * Executes 6 lightweight fragment passes directly inside SDL3's active Vulkan command buffer:
 *   1. Emissive Extract     (W/4 x H/4, RGBA16F) - layer-masked HDR bright-pass
 *   2. Kawase Downsample 1  (W/8 x H/8, RGBA16F) - 5-tap dual Kawase
 *   3. Kawase Downsample 2  (W/16 x H/16, RGBA16F) - 5-tap dual Kawase
 *   4. Kawase Upsample 1    (W/8 x H/8, RGBA16F) - 8-tap tent additive into mip 1
 *   5. Kawase Upsample 2    (W/4 x H/4, RGBA16F) - 8-tap tent additive into mip 0
 *   6. Final Composite      (W x H, swapchain/target format) - BG Sobel + Tilt-Shift + Bloom + Era Grade
 */
#include "ps5_hd2d.h"
#include "ps5_vk_interop.h"
#include "ps5_hd2d_spv.h"
#include "platform.h"

#include <SDL3/SDL.h>
#include <string.h>

extern PFN_vkVoidFunction vk_icdGetInstanceProcAddr(VkInstance instance, const char *name);

#define HD2D_MAX_FRAMES 4
#define HD2D_BLOOM_FMT VK_FORMAT_R16G16B16A16_SFLOAT

typedef struct Hd2dPush {
    float p0[4];
    float p1[4];
    float p2[4];
    float p3[4];
    float p4[4];
    float p5[4];
    float p6[4];
    float p7[4];
} Hd2dPush;

typedef struct Hd2dTarget {
    VkImage img;
    VkDeviceMemory mem;
    VkImageView view;
    VkFramebuffer fb;
    VkImageLayout layout;
    int w;
    int h;
} Hd2dTarget;

typedef struct Hd2dVk {
    PFN_vkGetPhysicalDeviceMemoryProperties GetPhysicalDeviceMemoryProperties;
    PFN_vkGetDeviceProcAddr GetDeviceProcAddr;
    PFN_vkDeviceWaitIdle DeviceWaitIdle;
    PFN_vkCreateShaderModule CreateShaderModule;
    PFN_vkDestroyShaderModule DestroyShaderModule;
    PFN_vkCreateDescriptorSetLayout CreateDescriptorSetLayout;
    PFN_vkDestroyDescriptorSetLayout DestroyDescriptorSetLayout;
    PFN_vkCreatePipelineLayout CreatePipelineLayout;
    PFN_vkDestroyPipelineLayout DestroyPipelineLayout;
    PFN_vkCreateRenderPass CreateRenderPass;
    PFN_vkDestroyRenderPass DestroyRenderPass;
    PFN_vkCreateGraphicsPipelines CreateGraphicsPipelines;
    PFN_vkDestroyPipeline DestroyPipeline;
    PFN_vkCreateSampler CreateSampler;
    PFN_vkDestroySampler DestroySampler;
    PFN_vkCreateDescriptorPool CreateDescriptorPool;
    PFN_vkDestroyDescriptorPool DestroyDescriptorPool;
    PFN_vkAllocateDescriptorSets AllocateDescriptorSets;
    PFN_vkUpdateDescriptorSets UpdateDescriptorSets;
    PFN_vkCreateImage CreateImage;
    PFN_vkDestroyImage DestroyImage;
    PFN_vkGetImageMemoryRequirements GetImageMemoryRequirements;
    PFN_vkAllocateMemory AllocateMemory;
    PFN_vkFreeMemory FreeMemory;
    PFN_vkBindImageMemory BindImageMemory;
    PFN_vkCreateImageView CreateImageView;
    PFN_vkDestroyImageView DestroyImageView;
    PFN_vkCreateFramebuffer CreateFramebuffer;
    PFN_vkDestroyFramebuffer DestroyFramebuffer;
    PFN_vkCmdPipelineBarrier CmdPipelineBarrier;
    PFN_vkCmdBeginRenderPass CmdBeginRenderPass;
    PFN_vkCmdEndRenderPass CmdEndRenderPass;
    PFN_vkCmdBindPipeline CmdBindPipeline;
    PFN_vkCmdBindDescriptorSets CmdBindDescriptorSets;
    PFN_vkCmdPushConstants CmdPushConstants;
    PFN_vkCmdSetViewport CmdSetViewport;
    PFN_vkCmdSetScissor CmdSetScissor;
    PFN_vkCmdDraw CmdDraw;
} Hd2dVk;

typedef struct Hd2dState {
    int ready;
    int failed;
    VkInstance instance;
    VkPhysicalDevice phys;
    VkDevice device;
    VkPhysicalDeviceMemoryProperties mem_props;
    Hd2dVk vk;

    VkSampler samp_linear;
    VkSampler samp_nearest;

    VkDescriptorSetLayout dsl_1; /* 1 sampler (kawase) */
    VkDescriptorSetLayout dsl_2; /* 2 samplers (extract) */
    VkDescriptorSetLayout dsl_3; /* 3 samplers (composite) */

    VkPipelineLayout pl_1;
    VkPipelineLayout pl_2;
    VkPipelineLayout pl_3;

    VkRenderPass rp_bloom_write;
    VkRenderPass rp_bloom_add;
    VkRenderPass rp_comp;
    VkFormat comp_fmt;

    VkShaderModule sm_vert;
    VkShaderModule sm_extract;
    VkShaderModule sm_kawase;
    VkShaderModule sm_comp;

    VkPipeline pipe_extract;
    VkPipeline pipe_kawase_down;
    VkPipeline pipe_kawase_up;
    VkPipeline pipe_comp;

    VkDescriptorPool dpool;
    /* Per-frame-in-flight descriptor sets (zero CPU/GPU sync hazard) */
    VkDescriptorSet ds_extract[HD2D_MAX_FRAMES];
    VkDescriptorSet ds_down1[HD2D_MAX_FRAMES];
    VkDescriptorSet ds_down2[HD2D_MAX_FRAMES];
    VkDescriptorSet ds_up1[HD2D_MAX_FRAMES];
    VkDescriptorSet ds_up2[HD2D_MAX_FRAMES];
    VkDescriptorSet ds_comp[HD2D_MAX_FRAMES];

    Hd2dTarget bloom[3]; /* 0: W/4, 1: W/8, 2: W/16 */
    int target_w;
    int target_h;

    /* Cached output framebuffer matching SDL's out_tex */
    VkImage cached_out_img;
    VkImageView cached_out_view;
    int cached_out_w;
    int cached_out_h;
    VkFramebuffer cached_out_fb;
} Hd2dState;

static Hd2dState G;

static int load_vk_funcs(VkInstance inst, VkDevice dev, Hd2dVk *f)
{
    memset(f, 0, sizeof *f);
    f->GetPhysicalDeviceMemoryProperties = (PFN_vkGetPhysicalDeviceMemoryProperties)
        vk_icdGetInstanceProcAddr(inst, "vkGetPhysicalDeviceMemoryProperties");
    f->GetDeviceProcAddr = (PFN_vkGetDeviceProcAddr)
        vk_icdGetInstanceProcAddr(inst, "vkGetDeviceProcAddr");
    if (!f->GetPhysicalDeviceMemoryProperties || !f->GetDeviceProcAddr) {
        return 0;
    }
#define LOAD_DEV(name) do { \
    f->name = (PFN_vk##name)f->GetDeviceProcAddr(dev, "vk" #name); \
    if (!f->name) { say("hd2d: missing Vulkan proc vk" #name); return 0; } \
} while (0)
    LOAD_DEV(DeviceWaitIdle);
    LOAD_DEV(CreateShaderModule);
    LOAD_DEV(DestroyShaderModule);
    LOAD_DEV(CreateDescriptorSetLayout);
    LOAD_DEV(DestroyDescriptorSetLayout);
    LOAD_DEV(CreatePipelineLayout);
    LOAD_DEV(DestroyPipelineLayout);
    LOAD_DEV(CreateRenderPass);
    LOAD_DEV(DestroyRenderPass);
    LOAD_DEV(CreateGraphicsPipelines);
    LOAD_DEV(DestroyPipeline);
    LOAD_DEV(CreateSampler);
    LOAD_DEV(DestroySampler);
    LOAD_DEV(CreateDescriptorPool);
    LOAD_DEV(DestroyDescriptorPool);
    LOAD_DEV(AllocateDescriptorSets);
    LOAD_DEV(UpdateDescriptorSets);
    LOAD_DEV(CreateImage);
    LOAD_DEV(DestroyImage);
    LOAD_DEV(GetImageMemoryRequirements);
    LOAD_DEV(AllocateMemory);
    LOAD_DEV(FreeMemory);
    LOAD_DEV(BindImageMemory);
    LOAD_DEV(CreateImageView);
    LOAD_DEV(DestroyImageView);
    LOAD_DEV(CreateFramebuffer);
    LOAD_DEV(DestroyFramebuffer);
    LOAD_DEV(CmdPipelineBarrier);
    LOAD_DEV(CmdBeginRenderPass);
    LOAD_DEV(CmdEndRenderPass);
    LOAD_DEV(CmdBindPipeline);
    LOAD_DEV(CmdBindDescriptorSets);
    LOAD_DEV(CmdPushConstants);
    LOAD_DEV(CmdSetViewport);
    LOAD_DEV(CmdSetScissor);
    LOAD_DEV(CmdDraw);
#undef LOAD_DEV
    return 1;
}

static uint32_t find_mem_type(uint32_t type_bits, VkMemoryPropertyFlags props)
{
    for (uint32_t i = 0; i < G.mem_props.memoryTypeCount; i++) {
        if ((type_bits & (1u << i)) &&
            (G.mem_props.memoryTypes[i].propertyFlags & props) == props) {
            return i;
        }
    }
    return UINT32_MAX;
}

static void barrier_img(VkCommandBuffer cmd, VkImage img,
                        VkImageLayout old_l, VkImageLayout new_l,
                        VkAccessFlags src_a, VkAccessFlags dst_a,
                        VkPipelineStageFlags src_s, VkPipelineStageFlags dst_s)
{
    VkImageMemoryBarrier b = {0};
    b.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    b.srcAccessMask = src_a;
    b.dstAccessMask = dst_a;
    b.oldLayout = old_l;
    b.newLayout = new_l;
    b.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = img;
    b.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    b.subresourceRange.levelCount = 1;
    b.subresourceRange.layerCount = 1;
    G.vk.CmdPipelineBarrier(cmd, src_s, dst_s, 0, 0, NULL, 0, NULL, 1, &b);
}

static void destroy_target(Hd2dTarget *t)
{
    if (t->fb) G.vk.DestroyFramebuffer(G.device, t->fb, NULL);
    if (t->view) G.vk.DestroyImageView(G.device, t->view, NULL);
    if (t->img) G.vk.DestroyImage(G.device, t->img, NULL);
    if (t->mem) G.vk.FreeMemory(G.device, t->mem, NULL);
    memset(t, 0, sizeof *t);
}

static int create_target(Hd2dTarget *t, int w, int h, VkRenderPass rp)
{
    destroy_target(t);
    w = w < 1 ? 1 : w;
    h = h < 1 ? 1 : h;

    VkImageCreateInfo ici = {0};
    ici.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    ici.imageType = VK_IMAGE_TYPE_2D;
    ici.format = HD2D_BLOOM_FMT;
    ici.extent.width = (uint32_t)w;
    ici.extent.height = (uint32_t)h;
    ici.extent.depth = 1;
    ici.mipLevels = 1;
    ici.arrayLayers = 1;
    ici.samples = VK_SAMPLE_COUNT_1_BIT;
    ici.tiling = VK_IMAGE_TILING_OPTIMAL;
    ici.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    ici.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ici.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    if (G.vk.CreateImage(G.device, &ici, NULL, &t->img) != VK_SUCCESS) return 0;

    VkMemoryRequirements req;
    G.vk.GetImageMemoryRequirements(G.device, t->img, &req);
    uint32_t mt = find_mem_type(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (mt == UINT32_MAX) mt = find_mem_type(req.memoryTypeBits, 0);
    if (mt == UINT32_MAX) return 0;

    VkMemoryAllocateInfo mai = {0};
    mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    mai.allocationSize = req.size;
    mai.memoryTypeIndex = mt;
    if (G.vk.AllocateMemory(G.device, &mai, NULL, &t->mem) != VK_SUCCESS) return 0;
    if (G.vk.BindImageMemory(G.device, t->img, t->mem, 0) != VK_SUCCESS) return 0;

    VkImageViewCreateInfo vci = {0};
    vci.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    vci.image = t->img;
    vci.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vci.format = HD2D_BLOOM_FMT;
    vci.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    vci.subresourceRange.levelCount = 1;
    vci.subresourceRange.layerCount = 1;
    if (G.vk.CreateImageView(G.device, &vci, NULL, &t->view) != VK_SUCCESS) return 0;

    VkFramebufferCreateInfo fci = {0};
    fci.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    fci.renderPass = rp;
    fci.attachmentCount = 1;
    fci.pAttachments = &t->view;
    fci.width = (uint32_t)w;
    fci.height = (uint32_t)h;
    fci.layers = 1;
    if (G.vk.CreateFramebuffer(G.device, &fci, NULL, &t->fb) != VK_SUCCESS) return 0;

    t->w = w;
    t->h = h;
    t->layout = VK_IMAGE_LAYOUT_UNDEFINED;
    return 1;
}

static VkShaderModule make_shader(const uint32_t *words, size_t bytes)
{
    VkShaderModuleCreateInfo ci = {0};
    ci.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    ci.codeSize = bytes;
    ci.pCode = words;
    VkShaderModule sm = VK_NULL_HANDLE;
    if (G.vk.CreateShaderModule(G.device, &ci, NULL, &sm) != VK_SUCCESS) return VK_NULL_HANDLE;
    return sm;
}

static VkDescriptorSetLayout make_dsl(uint32_t n)
{
    VkDescriptorSetLayoutBinding b[3];
    memset(b, 0, sizeof b);
    for (uint32_t i = 0; i < n; i++) {
        b[i].binding = i;
        b[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        b[i].descriptorCount = 1;
        b[i].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    }
    VkDescriptorSetLayoutCreateInfo ci = {0};
    ci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    ci.bindingCount = n;
    ci.pBindings = b;
    VkDescriptorSetLayout dsl = VK_NULL_HANDLE;
    if (G.vk.CreateDescriptorSetLayout(G.device, &ci, NULL, &dsl) != VK_SUCCESS) return VK_NULL_HANDLE;
    return dsl;
}

static VkPipelineLayout make_pl(VkDescriptorSetLayout dsl)
{
    VkPushConstantRange pcr = {0};
    pcr.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    pcr.offset = 0;
    pcr.size = sizeof(Hd2dPush);

    VkPipelineLayoutCreateInfo ci = {0};
    ci.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    ci.setLayoutCount = 1;
    ci.pSetLayouts = &dsl;
    ci.pushConstantRangeCount = 1;
    ci.pPushConstantRanges = &pcr;
    VkPipelineLayout pl = VK_NULL_HANDLE;
    if (G.vk.CreatePipelineLayout(G.device, &ci, NULL, &pl) != VK_SUCCESS) return VK_NULL_HANDLE;
    return pl;
}

static VkRenderPass make_rp(VkFormat fmt, VkAttachmentLoadOp load_op, VkImageLayout init_layout)
{
    VkAttachmentDescription att = {0};
    att.format = fmt;
    att.samples = VK_SAMPLE_COUNT_1_BIT;
    att.loadOp = load_op;
    att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    att.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    att.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    att.initialLayout = init_layout;
    att.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkAttachmentReference ref = {0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkSubpassDescription sub = {0};
    sub.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    sub.colorAttachmentCount = 1;
    sub.pColorAttachments = &ref;

    VkRenderPassCreateInfo ci = {0};
    ci.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    ci.attachmentCount = 1;
    ci.pAttachments = &att;
    ci.subpassCount = 1;
    ci.pSubpasses = &sub;
    VkRenderPass rp = VK_NULL_HANDLE;
    if (G.vk.CreateRenderPass(G.device, &ci, NULL, &rp) != VK_SUCCESS) return VK_NULL_HANDLE;
    return rp;
}

static VkPipeline make_pipe(VkShaderModule frag, VkPipelineLayout pl, VkRenderPass rp, int additive)
{
    VkPipelineShaderStageCreateInfo stg[2];
    memset(stg, 0, sizeof stg);
    stg[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stg[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stg[0].module = G.sm_vert;
    stg[0].pName = "main";
    stg[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stg[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stg[1].module = frag;
    stg[1].pName = "main";

    VkPipelineVertexInputStateCreateInfo vi = {0};
    vi.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

    VkPipelineInputAssemblyStateCreateInfo ia = {0};
    ia.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

    VkPipelineViewportStateCreateInfo vp = {0};
    vp.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    vp.viewportCount = 1;
    vp.scissorCount = 1;

    VkPipelineRasterizationStateCreateInfo rs = {0};
    rs.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = VK_CULL_MODE_NONE;
    rs.frontFace = VK_FRONT_FACE_CLOCKWISE;
    rs.lineWidth = 1.0f;

    VkPipelineMultisampleStateCreateInfo ms = {0};
    ms.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineColorBlendAttachmentState cba = {0};
    cba.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                         VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    if (additive) {
        cba.blendEnable = VK_TRUE;
        cba.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        cba.dstColorBlendFactor = VK_BLEND_FACTOR_ONE;
        cba.colorBlendOp = VK_BLEND_OP_ADD;
        cba.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        cba.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        cba.alphaBlendOp = VK_BLEND_OP_ADD;
    }

    VkPipelineColorBlendStateCreateInfo cb = {0};
    cb.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    cb.attachmentCount = 1;
    cb.pAttachments = &cba;

    VkDynamicState dyn[2] = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };
    VkPipelineDynamicStateCreateInfo ds = {0};
    ds.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    ds.dynamicStateCount = 2;
    ds.pDynamicStates = dyn;

    VkGraphicsPipelineCreateInfo pci = {0};
    pci.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pci.stageCount = 2;
    pci.pStages = stg;
    pci.pVertexInputState = &vi;
    pci.pInputAssemblyState = &ia;
    pci.pViewportState = &vp;
    pci.pRasterizationState = &rs;
    pci.pMultisampleState = &ms;
    pci.pColorBlendState = &cb;
    pci.pDynamicState = &ds;
    pci.layout = pl;
    pci.renderPass = rp;
    pci.subpass = 0;

    VkPipeline pipe = VK_NULL_HANDLE;
    if (G.vk.CreateGraphicsPipelines(G.device, VK_NULL_HANDLE, 1, &pci, NULL, &pipe) != VK_SUCCESS) {
        return VK_NULL_HANDLE;
    }
    return pipe;
}

static int alloc_ds_array(VkDescriptorSetLayout dsl, VkDescriptorSet out[HD2D_MAX_FRAMES])
{
    VkDescriptorSetLayout layouts[HD2D_MAX_FRAMES];
    for (int i = 0; i < HD2D_MAX_FRAMES; i++) layouts[i] = dsl;
    VkDescriptorSetAllocateInfo ai = {0};
    ai.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    ai.descriptorPool = G.dpool;
    ai.descriptorSetCount = HD2D_MAX_FRAMES;
    ai.pSetLayouts = layouts;
    return G.vk.AllocateDescriptorSets(G.device, &ai, out) == VK_SUCCESS;
}

static int ensure_comp_pipeline(VkFormat out_fmt)
{
    if (G.pipe_comp && G.comp_fmt == out_fmt) return 1;
    G.vk.DeviceWaitIdle(G.device);
    if (G.cached_out_fb) {
        G.vk.DestroyFramebuffer(G.device, G.cached_out_fb, NULL);
        G.cached_out_fb = VK_NULL_HANDLE;
        G.cached_out_img = VK_NULL_HANDLE;
    }
    if (G.pipe_comp) G.vk.DestroyPipeline(G.device, G.pipe_comp, NULL);
    if (G.rp_comp) G.vk.DestroyRenderPass(G.device, G.rp_comp, NULL);
    G.pipe_comp = VK_NULL_HANDLE;
    G.rp_comp = VK_NULL_HANDLE;

    G.rp_comp = make_rp(out_fmt, VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    if (!G.rp_comp) return 0;
    G.pipe_comp = make_pipe(G.sm_comp, G.pl_3, G.rp_comp, 0);
    if (!G.pipe_comp) return 0;
    G.comp_fmt = out_fmt;
    return 1;
}

static int hd2d_init(const Ps5VkPassCtx *ctx)
{
    memset(&G, 0, sizeof G);
    G.instance = ctx->instance;
    G.phys = ctx->physical_device;
    G.device = ctx->device;

    if (!load_vk_funcs(G.instance, G.device, &G.vk)) {
        G.failed = 1;
        return 0;
    }
    G.vk.GetPhysicalDeviceMemoryProperties(G.phys, &G.mem_props);

    VkSamplerCreateInfo sci = {0};
    sci.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    sci.magFilter = VK_FILTER_LINEAR;
    sci.minFilter = VK_FILTER_LINEAR;
    sci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    sci.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    sci.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    sci.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (G.vk.CreateSampler(G.device, &sci, NULL, &G.samp_linear) != VK_SUCCESS) goto fail;
    sci.magFilter = VK_FILTER_NEAREST;
    sci.minFilter = VK_FILTER_NEAREST;
    if (G.vk.CreateSampler(G.device, &sci, NULL, &G.samp_nearest) != VK_SUCCESS) goto fail;

    G.dsl_1 = make_dsl(1);
    G.dsl_2 = make_dsl(2);
    G.dsl_3 = make_dsl(3);
    if (!G.dsl_1 || !G.dsl_2 || !G.dsl_3) goto fail;

    G.pl_1 = make_pl(G.dsl_1);
    G.pl_2 = make_pl(G.dsl_2);
    G.pl_3 = make_pl(G.dsl_3);
    if (!G.pl_1 || !G.pl_2 || !G.pl_3) goto fail;

    G.rp_bloom_write = make_rp(HD2D_BLOOM_FMT, VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    G.rp_bloom_add   = make_rp(HD2D_BLOOM_FMT, VK_ATTACHMENT_LOAD_OP_LOAD,      VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    if (!G.rp_bloom_write || !G.rp_bloom_add) goto fail;

    G.sm_vert    = make_shader(hd2d_vert_spv, sizeof hd2d_vert_spv);
    G.sm_extract = make_shader(hd2d_extract_spv, sizeof hd2d_extract_spv);
    G.sm_kawase  = make_shader(hd2d_kawase_spv, sizeof hd2d_kawase_spv);
    G.sm_comp    = make_shader(hd2d_composite_spv, sizeof hd2d_composite_spv);
    if (!G.sm_vert || !G.sm_extract || !G.sm_kawase || !G.sm_comp) goto fail;

    G.pipe_extract     = make_pipe(G.sm_extract, G.pl_2, G.rp_bloom_write, 0);
    G.pipe_kawase_down = make_pipe(G.sm_kawase,  G.pl_1, G.rp_bloom_write, 0);
    G.pipe_kawase_up   = make_pipe(G.sm_kawase,  G.pl_1, G.rp_bloom_add,   1);
    if (!G.pipe_extract || !G.pipe_kawase_down || !G.pipe_kawase_up) goto fail;

    VkDescriptorPoolSize ps = { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, HD2D_MAX_FRAMES * 16 };
    VkDescriptorPoolCreateInfo dpci = {0};
    dpci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    dpci.maxSets = HD2D_MAX_FRAMES * 6;
    dpci.poolSizeCount = 1;
    dpci.pPoolSizes = &ps;
    if (G.vk.CreateDescriptorPool(G.device, &dpci, NULL, &G.dpool) != VK_SUCCESS) goto fail;

    if (!alloc_ds_array(G.dsl_2, G.ds_extract) ||
        !alloc_ds_array(G.dsl_1, G.ds_down1) ||
        !alloc_ds_array(G.dsl_1, G.ds_down2) ||
        !alloc_ds_array(G.dsl_1, G.ds_up1) ||
        !alloc_ds_array(G.dsl_1, G.ds_up2) ||
        !alloc_ds_array(G.dsl_3, G.ds_comp)) {
        goto fail;
    }

    if (!ensure_comp_pipeline(ctx->out_format)) goto fail;

    G.ready = 1;
    say("hd2d: RADV 6-pass HD-2D Lite pipeline initialized (out_fmt=%d)", (int)ctx->out_format);
    return 1;

fail:
    say("hd2d: Vulkan pipeline init failed; disabling HD-2D Lite");
    ps5_hd2d_shutdown();
    G.failed = 1;
    return 0;
}

static int ensure_bloom_targets(int out_w, int out_h)
{
    int w0 = SDL_max(out_w / 4, 32);
    int h0 = SDL_max(out_h / 4, 32);
    if (G.target_w == w0 && G.target_h == h0 && G.bloom[0].fb) return 1;

    G.vk.DeviceWaitIdle(G.device);
    int w1 = SDL_max(w0 / 2, 16), h1 = SDL_max(h0 / 2, 16);
    int w2 = SDL_max(w1 / 2, 8),  h2 = SDL_max(h1 / 2, 8);
    if (!create_target(&G.bloom[0], w0, h0, G.rp_bloom_write) ||
        !create_target(&G.bloom[1], w1, h1, G.rp_bloom_write) ||
        !create_target(&G.bloom[2], w2, h2, G.rp_bloom_write)) {
        return 0;
    }
    G.target_w = w0;
    G.target_h = h0;
    return 1;
}

static int ensure_out_fb(const Ps5VkPassCtx *ctx)
{
    if (G.cached_out_fb &&
        G.cached_out_img == ctx->out_image &&
        G.cached_out_view == ctx->out_view &&
        G.cached_out_w == ctx->out_w &&
        G.cached_out_h == ctx->out_h) {
        return 1;
    }
    if (G.cached_out_fb) {
        G.vk.DeviceWaitIdle(G.device);
        G.vk.DestroyFramebuffer(G.device, G.cached_out_fb, NULL);
        G.cached_out_fb = VK_NULL_HANDLE;
    }
    VkFramebufferCreateInfo fci = {0};
    fci.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    fci.renderPass = G.rp_comp;
    fci.attachmentCount = 1;
    fci.pAttachments = &ctx->out_view;
    fci.width = (uint32_t)ctx->out_w;
    fci.height = (uint32_t)ctx->out_h;
    fci.layers = 1;
    if (G.vk.CreateFramebuffer(G.device, &fci, NULL, &G.cached_out_fb) != VK_SUCCESS) {
        return 0;
    }
    G.cached_out_img = ctx->out_image;
    G.cached_out_view = ctx->out_view;
    G.cached_out_w = ctx->out_w;
    G.cached_out_h = ctx->out_h;
    return 1;
}

static void update_ds(VkDescriptorSet ds, int n, const VkImageView *views, const VkSampler *samps)
{
    VkDescriptorImageInfo ii[3];
    VkWriteDescriptorSet wr[3];
    memset(ii, 0, sizeof ii);
    memset(wr, 0, sizeof wr);
    for (int i = 0; i < n; i++) {
        ii[i].sampler = samps[i];
        ii[i].imageView = views[i];
        ii[i].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        wr[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        wr[i].dstSet = ds;
        wr[i].dstBinding = (uint32_t)i;
        wr[i].descriptorCount = 1;
        wr[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        wr[i].pImageInfo = &ii[i];
    }
    G.vk.UpdateDescriptorSets(G.device, (uint32_t)n, wr, 0, NULL);
}

static void run_pass(VkCommandBuffer cmd, VkRenderPass rp, VkFramebuffer fb,
                     int w, int h, VkPipeline pipe, VkPipelineLayout pl,
                     VkDescriptorSet ds, const Hd2dPush *pc)
{
    VkRenderPassBeginInfo bi = {0};
    bi.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    bi.renderPass = rp;
    bi.framebuffer = fb;
    bi.renderArea.extent.width = (uint32_t)w;
    bi.renderArea.extent.height = (uint32_t)h;
    G.vk.CmdBeginRenderPass(cmd, &bi, VK_SUBPASS_CONTENTS_INLINE);

    VkViewport vp = { 0.0f, 0.0f, (float)w, (float)h, 0.0f, 1.0f };
    VkRect2D sc = { {0, 0}, { (uint32_t)w, (uint32_t)h } };
    G.vk.CmdSetViewport(cmd, 0, 1, &vp);
    G.vk.CmdSetScissor(cmd, 0, 1, &sc);
    G.vk.CmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
    G.vk.CmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pl, 0, 1, &ds, 0, NULL);
    G.vk.CmdPushConstants(cmd, pl, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof *pc, pc);
    G.vk.CmdDraw(cmd, 3, 1, 0, 0);
    G.vk.CmdEndRenderPass(cmd);
}

static void transition_bloom(VkCommandBuffer cmd, Hd2dTarget *t, VkImageLayout dst)
{
    if (t->layout == dst) return;
    VkAccessFlags src_a = 0, dst_a = 0;
    VkPipelineStageFlags src_s = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
    VkPipelineStageFlags dst_s = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
    if (t->layout == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL) {
        src_a = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        src_s = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    } else if (t->layout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
        src_a = VK_ACCESS_SHADER_READ_BIT;
        src_s = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
    }
    if (dst == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL) {
        dst_a = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        dst_s = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    } else if (dst == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
        dst_a = VK_ACCESS_SHADER_READ_BIT;
        dst_s = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
    }
    barrier_img(cmd, t->img, t->layout, dst, src_a, dst_a, src_s, dst_s);
    t->layout = dst;
}

int ps5_hd2d_run(SDL_Renderer *ren,
                 SDL_Texture *world_tex,
                 SDL_Texture *mask_tex,
                 SDL_Texture *out_tex,
                 const Ps5Hd2dParams *params)
{
    if (G.failed || !ren || !world_tex || !mask_tex || !out_tex || !params) {
        return 0;
    }

    SDL_FlushRenderer(ren);

    Ps5VkPassCtx ctx;
    if (!SDL_PS5_VulkanBeginCustomPass(ren, world_tex, mask_tex, out_tex, &ctx)) {
        return 0;
    }

    if (!G.ready || G.device != ctx.device) {
        if (G.ready) ps5_hd2d_shutdown();
        if (!hd2d_init(&ctx)) {
            SDL_PS5_VulkanEndCustomPass(ren, out_tex);
            return 0;
        }
    }

    if (!ensure_comp_pipeline(ctx.out_format) ||
        !ensure_bloom_targets(ctx.out_w, ctx.out_h) ||
        !ensure_out_fb(&ctx)) {
        SDL_PS5_VulkanEndCustomPass(ren, out_tex);
        return 0;
    }

    uint32_t fi = ctx.frame_index % HD2D_MAX_FRAMES;
    VkCommandBuffer cmd = ctx.cmd;
    VkSampler world_samp = params->nearest_world ? G.samp_nearest : G.samp_linear;

    /* Update per-frame descriptor sets */
    {
        VkImageView v[2] = { ctx.in_views[0], ctx.in_views[1] };
        VkSampler s[2]   = { G.samp_linear, G.samp_nearest };
        update_ds(G.ds_extract[fi], 2, v, s);
    }
    {
        VkImageView v[1] = { G.bloom[0].view };
        VkSampler s[1]   = { G.samp_linear };
        update_ds(G.ds_down1[fi], 1, v, s);
    }
    {
        VkImageView v[1] = { G.bloom[1].view };
        VkSampler s[1]   = { G.samp_linear };
        update_ds(G.ds_down2[fi], 1, v, s);
    }
    {
        VkImageView v[1] = { G.bloom[2].view };
        VkSampler s[1]   = { G.samp_linear };
        update_ds(G.ds_up1[fi], 1, v, s);
    }
    {
        VkImageView v[1] = { G.bloom[1].view };
        VkSampler s[1]   = { G.samp_linear };
        update_ds(G.ds_up2[fi], 1, v, s);
    }
    {
        VkImageView v[3] = { ctx.in_views[0], ctx.in_views[1], G.bloom[0].view };
        VkSampler s[3]   = { world_samp, G.samp_linear, G.samp_linear };
        update_ds(G.ds_comp[fi], 3, v, s);
    }

    Hd2dPush pc;
    memset(&pc, 0, sizeof pc);
    pc.p1[0] = params->bloom_thresh;
    pc.p1[1] = params->bloom_knee;
    pc.p1[2] = params->bloom_intensity;
    pc.p1[3] = 1.0f;
    pc.p2[0] = params->sobel_strength;
    pc.p2[1] = params->sobel_step_x;
    pc.p2[2] = params->sobel_step_y;
    pc.p2[3] = params->tilt_strength;
    pc.p3[0] = params->mask_u0;
    pc.p3[1] = params->mask_v0;
    pc.p3[2] = params->mask_du;
    pc.p3[3] = params->mask_dv;
    pc.p4[0] = params->era_shadow[0];
    pc.p4[1] = params->era_shadow[1];
    pc.p4[2] = params->era_shadow[2];
    pc.p4[3] = params->era_strength;
    pc.p5[0] = params->era_mid[0];
    pc.p5[1] = params->era_mid[1];
    pc.p5[2] = params->era_mid[2];
    pc.p6[0] = params->era_high[0];
    pc.p6[1] = params->era_high[1];
    pc.p6[2] = params->era_high[2];
    pc.p5[3] = params->ambient;
    pc.p6[3] = params->light_strength;
    pc.p7[3] = params->show_lights ? 1.0f : 0.0f;
    pc.p7[0] = params->light_dir_x;
    pc.p7[1] = params->light_dir_y;

    /* Pass 1: Emissive extract -> bloom[0] (W/4 x H/4) */
    transition_bloom(cmd, &G.bloom[0], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    pc.p0[0] = 1.0f / (float)ctx.in_w[0];
    pc.p0[1] = 1.0f / (float)ctx.in_h[0];
    pc.p0[2] = 1.0f / (float)G.bloom[0].w;
    pc.p0[3] = 1.0f / (float)G.bloom[0].h;
    run_pass(cmd, G.rp_bloom_write, G.bloom[0].fb, G.bloom[0].w, G.bloom[0].h,
             G.pipe_extract, G.pl_2, G.ds_extract[fi], &pc);
    transition_bloom(cmd, &G.bloom[0], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

    if (params->bloom_intensity > 0.001f) {
        /* Pass 2: Kawase Down 1 -> bloom[1] (W/8 x H/8) */
        transition_bloom(cmd, &G.bloom[1], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        pc.p0[0] = 1.0f / (float)G.bloom[0].w;
        pc.p0[1] = 1.0f / (float)G.bloom[0].h;
        pc.p1[3] = 1.35f;
        pc.p7[2] = 0.0f; /* down */
        run_pass(cmd, G.rp_bloom_write, G.bloom[1].fb, G.bloom[1].w, G.bloom[1].h,
                 G.pipe_kawase_down, G.pl_1, G.ds_down1[fi], &pc);
        transition_bloom(cmd, &G.bloom[1], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

        /* Pass 3: Kawase Down 2 -> bloom[2] (W/16 x H/16) */
        transition_bloom(cmd, &G.bloom[2], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        pc.p0[0] = 1.0f / (float)G.bloom[1].w;
        pc.p0[1] = 1.0f / (float)G.bloom[1].h;
        pc.p1[3] = 1.85f;
        pc.p7[2] = 0.0f; /* down */
        run_pass(cmd, G.rp_bloom_write, G.bloom[2].fb, G.bloom[2].w, G.bloom[2].h,
                 G.pipe_kawase_down, G.pl_1, G.ds_down2[fi], &pc);
        transition_bloom(cmd, &G.bloom[2], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

        /* Pass 4: Kawase Up 1 (bloom[2] -> additive onto bloom[1]) */
        transition_bloom(cmd, &G.bloom[1], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        pc.p0[0] = 1.0f / (float)G.bloom[2].w;
        pc.p0[1] = 1.0f / (float)G.bloom[2].h;
        pc.p1[2] = 0.85f;
        pc.p1[3] = 1.65f;
        pc.p7[2] = 1.0f; /* up */
        run_pass(cmd, G.rp_bloom_add, G.bloom[1].fb, G.bloom[1].w, G.bloom[1].h,
                 G.pipe_kawase_up, G.pl_1, G.ds_up1[fi], &pc);
        transition_bloom(cmd, &G.bloom[1], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

        /* Pass 5: Kawase Up 2 (bloom[1] -> additive onto bloom[0]) */
        transition_bloom(cmd, &G.bloom[0], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        pc.p0[0] = 1.0f / (float)G.bloom[1].w;
        pc.p0[1] = 1.0f / (float)G.bloom[1].h;
        pc.p1[2] = 0.72f;
        pc.p1[3] = 1.35f;
        pc.p7[2] = 1.0f; /* up */
        run_pass(cmd, G.rp_bloom_add, G.bloom[0].fb, G.bloom[0].w, G.bloom[0].h,
                 G.pipe_kawase_up, G.pl_1, G.ds_up2[fi], &pc);
        transition_bloom(cmd, &G.bloom[0], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    }

    /* Pass 6: Final HD-2D Composite -> out_tex (W x H) */
    pc.p0[0] = 1.0f / (float)ctx.in_w[0];
    pc.p0[1] = 1.0f / (float)ctx.in_h[0];
    pc.p0[2] = 1.0f / (float)ctx.out_w;
    pc.p0[3] = 1.0f / (float)ctx.out_h;
    pc.p1[2] = params->bloom_intensity;
    pc.p7[2] = 0.0f;
    /* What this pass has no other use for: the ripples' time, strength and place in the world */
    pc.p1[0] = params->ripple_t;
    pc.p1[1] = params->ripple;
    pc.p0[2] = params->ripple_x;
    pc.p0[3] = params->ripple_y;
    run_pass(cmd, G.rp_comp, G.cached_out_fb, ctx.out_w, ctx.out_h,
             G.pipe_comp, G.pl_3, G.ds_comp[fi], &pc);

    SDL_PS5_VulkanEndCustomPass(ren, out_tex);
    return 1;
}

void ps5_hd2d_shutdown(void)
{
    if (!G.device) return;
    if (G.vk.DeviceWaitIdle) G.vk.DeviceWaitIdle(G.device);
    for (int i = 0; i < 3; i++) destroy_target(&G.bloom[i]);
    if (G.cached_out_fb) G.vk.DestroyFramebuffer(G.device, G.cached_out_fb, NULL);
    if (G.dpool) G.vk.DestroyDescriptorPool(G.device, G.dpool, NULL);
    if (G.pipe_extract) G.vk.DestroyPipeline(G.device, G.pipe_extract, NULL);
    if (G.pipe_kawase_down) G.vk.DestroyPipeline(G.device, G.pipe_kawase_down, NULL);
    if (G.pipe_kawase_up) G.vk.DestroyPipeline(G.device, G.pipe_kawase_up, NULL);
    if (G.pipe_comp) G.vk.DestroyPipeline(G.device, G.pipe_comp, NULL);
    if (G.sm_vert) G.vk.DestroyShaderModule(G.device, G.sm_vert, NULL);
    if (G.sm_extract) G.vk.DestroyShaderModule(G.device, G.sm_extract, NULL);
    if (G.sm_kawase) G.vk.DestroyShaderModule(G.device, G.sm_kawase, NULL);
    if (G.sm_comp) G.vk.DestroyShaderModule(G.device, G.sm_comp, NULL);
    if (G.rp_bloom_write) G.vk.DestroyRenderPass(G.device, G.rp_bloom_write, NULL);
    if (G.rp_bloom_add) G.vk.DestroyRenderPass(G.device, G.rp_bloom_add, NULL);
    if (G.rp_comp) G.vk.DestroyRenderPass(G.device, G.rp_comp, NULL);
    if (G.pl_1) G.vk.DestroyPipelineLayout(G.device, G.pl_1, NULL);
    if (G.pl_2) G.vk.DestroyPipelineLayout(G.device, G.pl_2, NULL);
    if (G.pl_3) G.vk.DestroyPipelineLayout(G.device, G.pl_3, NULL);
    if (G.dsl_1) G.vk.DestroyDescriptorSetLayout(G.device, G.dsl_1, NULL);
    if (G.dsl_2) G.vk.DestroyDescriptorSetLayout(G.device, G.dsl_2, NULL);
    if (G.dsl_3) G.vk.DestroyDescriptorSetLayout(G.device, G.dsl_3, NULL);
    if (G.samp_linear) G.vk.DestroySampler(G.device, G.samp_linear, NULL);
    if (G.samp_nearest) G.vk.DestroySampler(G.device, G.samp_nearest, NULL);
    memset(&G, 0, sizeof G);
}
