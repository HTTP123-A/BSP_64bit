// r4api_linux.cpp (linux_p L4, 22.12.2026) - the renderer's C functions on Linux (r4dll.cpp's twin): what d3d9/ring.cpp calls in renderer=2 mode
// when the renderer is linked into the program. bsp_r4lib (bsp_r4host.cpp built with BSP_R4_LIB) through DXVK-native in this process.
//   window = SDL_Window* (DXVK-native's HWND): swap chain on it, Present shows the picture. null: off screen, no window, no swap chain (SavePNG works).
//   BSP_GPU_INDEX=k picks the GPU (gpu_pick.h). DXVK-native's WSI needs SDL's video started: done here when the caller has not (no display ->
//   SDL's "offscreen" driver). No r4session on Linux: the renderer's globals start as the loader made them, so a second session (r4_reset) is refused.
// R4_PREFIX (a test that wraps these, d3d9_replay): the names get another prefix.
#include "../src/host_dx11/lib/bsp_r4lib.h"
#include "../src/shared/ui_layer.h"
#include "../../clean/linux/native_player/gpu_pick.h"
#include <dlfcn.h>
#include <filesystem>
#include <mutex>
#include <string>
#include <vector>
#ifndef R4_PREFIX
#define R4_PREFIX r4_
#endif
#define R4_CAT2(a, b) a##b
#define R4_CAT(a, b) R4_CAT2(a, b)
#define R4N(n) R4_CAT(R4_PREFIX, n)
namespace bsp_r4 { void SetOutDir(const wchar_t* dir); volatile unsigned* HostCaps(); bool Close(); unsigned Lost(); void Latency(unsigned); void Sync(unsigned); int ShaderDump(const wchar_t*, const wchar_t*); }   // r4core.cpp
namespace bsp_r4 {                                                 // the 2D layer's hand-over (r4dll.cpp's, same rules)
static std::mutex g_uiMx; static std::vector<uint8_t> g_uiList; static unsigned g_uiSerial;
void UiSet(const void* p, size_t n) {
    const auto* f = (const uilayer::Frame*)p; std::lock_guard<std::mutex> l(g_uiMx);
    if (!p || n < sizeof(uilayer::Frame) || f->magic != uilayer::kMagic || f->quads > uilayer::kMaxQuads || n < sizeof(uilayer::Frame) + (size_t)f->quads * sizeof(uilayer::Quad)) g_uiList.clear();
    else g_uiList.assign((const uint8_t*)p, (const uint8_t*)p + sizeof(uilayer::Frame) + (size_t)f->quads * sizeof(uilayer::Quad));
    ++g_uiSerial; if (!g_uiSerial) g_uiSerial = 1;
}
bool UiTake(std::vector<uint8_t>& out, unsigned& seen) { std::lock_guard<std::mutex> l(g_uiMx); if (seen == g_uiSerial) return false; out = g_uiList; seen = g_uiSerial; return true; }
}
static bool sdl_video() {                                          // DXVK-native's SDL2 WSI wants SDL's video subsystem up before the first device
    setenv("DXVK_WSI_DRIVER", "SDL2", 0); void* sdl = dlopen("libSDL2-2.0.so.0", RTLD_NOW | RTLD_GLOBAL); if (!sdl) { fprintf(stderr, "r4: no libSDL2-2.0.so.0 (%s)\n", dlerror()); return false; }
    auto was = (uint32_t (*)(uint32_t))dlsym(sdl, "SDL_WasInit"); auto init = (int (*)(uint32_t))dlsym(sdl, "SDL_InitSubSystem"); if (!was || !init) return false; if (was(0x20)) return true;
    if (init(0x20) == 0) return true; setenv("SDL_VIDEODRIVER", "offscreen", 1); return init(0x20) == 0;
}
extern "C" {
int R4N(init)(void* window, const wchar_t* analysis, const wchar_t* log, const char* options, int vsync, unsigned msaa) {
    if (!log || !std::filesystem::path(log).is_absolute()) return 0; if (!sdl_video() || !bsp_gpu_pick()) return 0;
    const std::wstring dir = std::filesystem::path(log).parent_path().wstring(); bsp_r4::SetOutDir(dir.c_str());
    bsp_r4::InitDesc d; d.window = window; d.offscreen = window == nullptr; d.analysisDir = analysis; d.logPath = log; d.vOptions = options; d.vsync = vsync != 0; d.msaa = msaa;
    const bool ok = bsp_r4::Init(d); if (ok && window) bsp_r4::Latency(1); return ok;
}
size_t R4N(submit)(const void* records, size_t bytes) { return bsp_r4::Submit(records, bytes); }
volatile unsigned* R4N(hostcaps)() { return bsp_r4::HostCaps(); }
unsigned R4N(lost)() { return bsp_r4::Lost(); }
void R4N(sync)(unsigned interval) { bsp_r4::Sync(interval); }
void R4N(pump)() { bsp_r4::Pump(); }
int R4N(savepng)(const char* path) { return bsp_r4::SavePNG(path); }
void R4N(ui)(const void* frame, size_t bytes) { bsp_r4::UiSet(frame, bytes); }
int R4N(close)() { return bsp_r4::Close(); }
int R4N(shader_dump)(const wchar_t* analysis, const wchar_t* log) { return bsp_r4::ShaderDump(analysis, log); }   // lxcache: every shader against the cache, no device, no window (shader_sweep.inl)
int R4N(reset)() { return 1; }                                     // no second session in one process on Linux (no r4session sections)
}
