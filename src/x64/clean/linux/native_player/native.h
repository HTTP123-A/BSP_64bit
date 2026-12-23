// native.h - the native Linux player, first part (linux_native, 21.12.2026; plan: MOD\agents\sub\linux_native\PLAN.md).
// No Wine, no Proton, no Windows headers. Three layers, each behind a small interface so the real ones can replace the stubs one by one:
//   Platform : window, input, (later) audio. SDL2 loaded at run time (dlopen libSDL2-2.0.so.0: big has the library but not the headers),
//              or "headless" (no window) when SDL2 or a display is missing.
//   Backend  : the renderer. "null" (CPU only: hashes the picture) or "vulkan" (libvulkan.so.1 loaded at run time; swapchain on the SDL window,
//              or an offscreen image when headless). Today it shows a CPU-drawn picture of the served frame (the r4 record consumer comes next).
//   Game     : the Linux host (bsp_linux_sim.cpp serve: snapshot + whole fixed steps 0x875BB0 with the player's C++ rows). It calls
//              bsp_native_frame() once per frame with the places of the actors; nothing else of the host changes.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace native {
struct Dot { float x, z; int kind; };                                     // kind: 0 shot, 1 ship, 2 plane (the host's waves)
struct Picture {                                                          // 32-bit pixels, bytes B G R A (VK_FORMAT_B8G8R8A8_*)
    int w = 0, h = 0; std::vector<uint32_t> px;
    void size(int width, int height) { w = width; h = height; px.assign(static_cast<size_t>(w) * h, 0); }
};
uint64_t hashOf(const uint32_t* p, size_t n);

struct Platform {
    virtual ~Platform() = default;
    virtual const char* name() const = 0;                                 // "sdl2 x11 (2.30.0)" or "headless"
    virtual bool window() const = 0;
    virtual void size(int& w, int& h) const = 0;
    virtual std::vector<const char*> vulkanExtensions() = 0;              // instance extensions the surface needs (none when headless)
    virtual bool vulkanSurface(void* instance, uint64_t& surface) = 0;
    virtual bool pump() = 0;                                              // events; false = the user closed the window
    virtual int keys() const = 0;                                         // key presses seen so far
};
Platform* makeSdl(int w, int h, std::string& why);                         // nullptr + why when SDL2 or the display is not there
Platform* makeHeadless(int w, int h);

struct Backend {
    virtual ~Backend() = default;
    virtual const char* name() const = 0;
    virtual std::string device() const = 0;
    virtual bool start(Platform& p, std::string& why) = 0;
    virtual int width() const = 0;
    virtual int height() const = 0;
    // shows the picture; readBack: the bytes as the card holds them after the frame (the round trip proves upload and copy)
    virtual bool frame(const Picture& pic, std::vector<uint32_t>* readBack, std::string& why) = 0;
};
Backend* makeNull();
Backend* makeVulkan();
}  // namespace native
