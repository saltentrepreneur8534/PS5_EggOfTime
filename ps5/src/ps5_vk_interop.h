/* PS5_EggOfTime - Zero-stall Vulkan custom pass interop with SDL3's Vulkan renderer. */
#pragma once

#include <stdint.h>
#include <vulkan/vulkan.h>

struct SDL_Renderer;
struct SDL_Texture;

typedef struct Ps5VkPassCtx {
    VkInstance instance;
    VkPhysicalDevice physical_device;
    VkDevice device;
    VkQueue graphics_queue;
    VkCommandBuffer cmd;
    uint32_t frame_index;
    uint32_t frame_count;
    VkImage in_images[2];
    VkImageView in_views[2];
    VkFormat in_formats[2];
    int in_w[2];
    int in_h[2];
    VkImage out_image;
    VkImageView out_view;
    VkFormat out_format;
    int out_w;
    int out_h;
} Ps5VkPassCtx;

/* Ends any open SDL render pass, transitions inputs to SHADER_READ_ONLY_OPTIMAL and
 * out_tex to COLOR_ATTACHMENT_OPTIMAL, and returns handles bound to SDL's active command buffer. */
int SDL_PS5_VulkanBeginCustomPass(struct SDL_Renderer *renderer,
                                  struct SDL_Texture *in0,
                                  struct SDL_Texture *in1,
                                  struct SDL_Texture *out_tex,
                                  Ps5VkPassCtx *ctx);

/* Transitions out_tex to SHADER_READ_ONLY_OPTIMAL and invalidates SDL's cached pipeline/viewport
 * state so subsequent SDL_RenderTexture draws seamlessly continue in the same command buffer. */
void SDL_PS5_VulkanEndCustomPass(struct SDL_Renderer *renderer,
                                 struct SDL_Texture *out_tex);
