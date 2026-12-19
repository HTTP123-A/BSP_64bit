// r4dll.cpp - bsp_r4lib (the renderer of bsp_r4host.exe without ring and second process) behind six C functions. All calls from one thread, the one that called r4_init.
#include "host_dx11/lib/bsp_r4lib.h"
#include <filesystem>
namespace bsp_r4 { void UiFrame(const void* frame, size_t bytes); void SetOutDir(const wchar_t* dir); volatile unsigned* HostCaps(); bool Close(); unsigned Lost(); void Latency(unsigned); void Sync(unsigned); }   // r4core.cpp
#define API extern "C" __declspec(dllexport)
API int r4_init(void* window, const wchar_t* analysis, const wchar_t* log, const char* options, int vsync, unsigned msaa) {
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
API void r4_ui(const void* frame, size_t bytes) { bsp_r4::UiFrame(frame, bytes); }   // shared/ui_layer.h: the 2D layer over every present until an empty list; any thread
API int r4_close() { return bsp_r4::Close(); }                              // the last call, same thread as r4_submit
