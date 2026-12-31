foreach(required PS5_PORT_DIR PS5_VULKAN_DIR SDL_DIR PS5_PAYLOAD_SDK FFMPEG_DIR XBRZ_DIR)
    if(NOT ${required})
        message(FATAL_ERROR "ps5-game.cmake: ${required} is not set")
    endif()
endforeach()

set(PS5 ON CACHE BOOL "" FORCE)
set(ps5 ${PS5_PORT_DIR}/ps5)

add_compile_options(-g1 -ffunction-sections -fdata-sections -fno-omit-frame-pointer -march=znver2)
# The Builder Kits ship these objects: name the sources by neutral paths, not by where they lie on this PC (#57)
add_compile_options(-ffile-prefix-map=${CMAKE_SOURCE_DIR}=/build/egg-of-time
                    -ffile-prefix-map=${PS5_VULKAN_DIR}=/build/PS5_Vulkan
                    -ffile-prefix-map=${PS5_PORT_DIR}=/build/PS5_EggOfTime)
set(CMAKE_C_COMPILER_LAUNCHER sh ${ps5}/tools/cc-init-array.sh)
set(CMAKE_CXX_COMPILER_LAUNCHER sh ${ps5}/tools/cc-init-array.sh)

add_library(ps5_platform STATIC ${ps5}/src/platform.c ${ps5}/src/shims.c ${ps5}/src/startup.c ${ps5}/src/crashlog.c ${ps5}/src/ps5_hd2d.c ${ps5}/src/ps5_lightmap.c)
set_target_properties(ps5_platform PROPERTIES C_EXTENSIONS ON ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
target_include_directories(ps5_platform PUBLIC ${ps5}/src)
target_include_directories(ps5_platform PRIVATE ${SDL_DIR}/include)
file(READ ${ps5}/sce_sys/param.json param_json)
string(JSON PS5_TITLE_NAME GET "${param_json}" localizedParameters en-US titleName)
target_compile_definitions(ps5_platform PRIVATE "PS5_TITLE_NAME=\"${PS5_TITLE_NAME}\"")
set(ps5_platform_archive ${CMAKE_BINARY_DIR}/libps5_platform.a)

set(CMAKE_DISABLE_FIND_PACKAGE_SDL3 ON CACHE BOOL "" FORCE)
set(FETCHCONTENT_SOURCE_DIR_SDL3 ${SDL_DIR} CACHE PATH "" FORCE)
set(SDL_PS5_PORT_DIR ${ps5}/sdl CACHE INTERNAL "")
set(SDL_PS5_PLATFORM_DIR ${ps5}/src CACHE INTERNAL "")
set(SDL_UNIX_CONSOLE_BUILD ON CACHE BOOL "" FORCE)
foreach(off SDL_TEST_LIBRARY SDL_TESTS SDL_EXAMPLES SDL_INSTALL
        SDL_X11 SDL_WAYLAND SDL_KMSDRM SDL_RPI SDL_ROCKCHIP SDL_VIVANTE SDL_OFFSCREEN SDL_DUMMYVIDEO
        SDL_OPENGL SDL_OPENGLES SDL_VULKAN SDL_RENDER_VULKAN SDL_GPU SDL_RENDER_GPU SDL_CAMERA SDL_OPENVR
        SDL_OSS SDL_ALSA SDL_JACK SDL_PIPEWIRE SDL_PULSEAUDIO SDL_SNDIO SDL_DISKAUDIO SDL_DUMMYAUDIO
        SDL_DBUS SDL_IBUS SDL_LIBURING SDL_LIBUDEV SDL_HIDAPI SDL_HIDAPI_LIBUSB SDL_VIRTUAL_JOYSTICK
        SDL_DLOPEN_NOTES SDL_DEPS_SHARED SDL_ASSEMBLY_UNUSED)
    set(${off} OFF CACHE BOOL "" FORCE)
endforeach()

set(Vulkan_INCLUDE_DIR ${PS5_VULKAN_DIR}/.deps/native/radv-release/include CACHE PATH "" FORCE)
include_directories(SYSTEM ${Vulkan_INCLUDE_DIR})
include_directories(${XBRZ_DIR}/include)
include_directories(${ps5}/src)
add_compile_definitions(EGG_PS5=1 _setjmp=setjmp _longjmp=longjmp)

set(EGG_MEDIA ON CACHE BOOL "" FORCE)
set(FFMPEG_INCLUDE_DIR "${FFMPEG_DIR}/include" CACHE PATH "" FORCE)
foreach(_fflib avformat avcodec avutil swscale swresample)
    set(FFMPEG_${_fflib}_LIBRARY "${FFMPEG_DIR}/lib/lib${_fflib}.a" CACHE FILEPATH "" FORCE)
endforeach()
set(EGG_RETROACHIEVEMENTS OFF CACHE BOOL "" FORCE)
set(EGG_SINGLE_SCREEN ON CACHE BOOL "" FORCE)
set(EGG_RUNTIME_ONLY OFF CACHE BOOL "" FORCE)

set(CMAKE_C_LINK_EXECUTABLE
    "bash ${ps5}/tools/link-title.sh ${CMAKE_BINARY_DIR} ${PS5_VULKAN_DIR} ${PS5_PAYLOAD_SDK} --whole-archive ${ps5_platform_archive} --no-whole-archive <OBJECTS> <LINK_LIBRARIES>")
set(CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_C_LINK_EXECUTABLE}")

function(ps5_late_fixes)
    add_dependencies(eggoftime ps5_platform)
    set_property(TARGET eggoftime APPEND PROPERTY LINK_DEPENDS ${ps5_platform_archive})
    target_link_libraries(eggoftime PRIVATE "${XBRZ_DIR}/lib/libxbrz.a")
    set_target_properties(eggoftime PROPERTIES C_EXTENSIONS ON OUTPUT_NAME "eggoftime" ENABLE_EXPORTS OFF)
endfunction()
cmake_language(DEFER DIRECTORY ${CMAKE_SOURCE_DIR} CALL ps5_late_fixes)
