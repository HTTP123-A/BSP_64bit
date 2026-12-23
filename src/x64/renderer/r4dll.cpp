// r4dll.cpp - bsp_r4lib (the renderer of bsp_r4host.exe without ring and second process) behind six C functions. All calls from one thread, the one that called r4_init.
#include "host_dx11/lib/bsp_r4lib.h"
#include <filesystem>
#include <mutex>
#include <vector>
#include "shared/ui_layer.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace bsp_r4 { void SetOutDir(const wchar_t* dir); volatile unsigned* HostCaps(); bool Close(); unsigned Lost(); void Latency(unsigned); void Sync(unsigned); int ShaderDump(const wchar_t*, const wchar_t*); }   // r4core.cpp
#ifdef R4_STATIC
#define API extern "C"                                   // G6.3: linked into boot.exe (renderer/build.py r4api_static.obj)
#else
#define API extern "C" __declspec(dllexport)
#endif
namespace bsp_r4 { int SessionStart(); int SessionReset(); }   // r4session.cpp
// the ui layer's hand-over (profile screen): HERE, not in r4core.cpp, because this file is outside the renderer session (r4session.h): a reset after a
// lost device re-runs the renderer's initialisers, which must neither pull a mutex away from a caller on another thread nor drop the list on screen.
// ui_layer.inl takes the newest list at each present; its counter is renderer state, so after a reset the list is taken (and drawn) again.
namespace bsp_r4 {
static std::mutex g_uiMx; static std::vector<uint8_t> g_uiList; static unsigned g_uiSerial;
void UiSet(const void* p, size_t n) {
    const auto* f = (const uilayer::Frame*)p; std::lock_guard<std::mutex> l(g_uiMx);
    if (!p || n < sizeof(uilayer::Frame) || f->magic != uilayer::kMagic || f->quads > uilayer::kMaxQuads || n < sizeof(uilayer::Frame) + (size_t)f->quads * sizeof(uilayer::Quad)) g_uiList.clear();
    else g_uiList.assign((const uint8_t*)p, (const uint8_t*)p + sizeof(uilayer::Frame) + (size_t)f->quads * sizeof(uilayer::Quad));
    ++g_uiSerial; if (!g_uiSerial) g_uiSerial = 1;                       // 0 = "nothing taken yet" on the renderer side
}
bool UiTake(std::vector<uint8_t>& out, unsigned& seen) { std::lock_guard<std::mutex> l(g_uiMx); if (seen == g_uiSerial) return false; out = g_uiList; seen = g_uiSerial; return true; }
}
API int r4_init(void* window, const wchar_t* analysis, const wchar_t* log, const char* options, int vsync, unsigned msaa) {
    if (bsp_r4::SessionStart() == 0) { OutputDebugStringA("bsp_r4: no initialiser of the renderer ran (r4session markers): not started\n"); return 0; }   // the renderer's globals and initialisers (r4session.h): before any other renderer code
    if (!log || !std::filesystem::path(log).is_absolute()) return 0;   // the game's current folder is the owner's game folder: nothing may be written relative to it
    bsp_r4::SetOutDir(std::filesystem::path(log).parent_path().c_str()); bsp_r4::InitDesc d; d.window = window; d.analysisDir = analysis; d.logPath = log; d.vOptions = options; d.vsync = vsync != 0; d.msaa = msaa; const bool ok = bsp_r4::Init(d); if (ok) bsp_r4::Latency(1); return ok;
}
API size_t r4_submit(const void* records, size_t bytes) { return bsp_r4::Submit(records, bytes); }
API volatile unsigned* r4_hostcaps() { return bsp_r4::HostCaps(); }
API unsigned r4_lost() { return bsp_r4::Lost(); }                             // reason the device is gone, 0 = it works
API void r4_sync(unsigned interval) { bsp_r4::Sync(interval); }              // as the game asks at a Reset: 0 = do not wait for the screen
API void r4_pump() { bsp_r4::Pump(); }
API unsigned r4_frames() { return bsp_r4::FramesDone(); }
API void r4_stats(unsigned long long* out) { const auto s = bsp_r4::GetStats(); out[0] = s.records; out[1] = s.badBatches; out[2] = s.frames; out[3] = s.draws; out[4] = s.skipped; }
API int r4_savepng(const char* path) { return bsp_r4::SavePNG(path); }   // back buffer as it is now, before the frame end
API void r4_ui(const void* frame, size_t bytes) { bsp_r4::UiSet(frame, bytes); }   // shared/ui_layer.h: the 2D layer over every present until an empty list; any thread
API int r4_close() { return bsp_r4::Close(); }                              // the last call, same thread as r4_submit
API int r4_shader_dump(const wchar_t* analysis, const wchar_t* log) { if (bsp_r4::SessionStart() == 0) return -2; return bsp_r4::ShaderDump(analysis, log); }   // linux_native R2 (r4core.cpp)
API int r4_reset() { return bsp_r4::SessionReset(); }                     // after r4_close: back to a freshly loaded renderer (lost device), 0 = done
