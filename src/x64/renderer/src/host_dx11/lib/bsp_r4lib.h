// bsp_r4lib.h - the r4host DX11 renderer as an in-process static library (native64 N3, DX11 session, 09/12/2026).
//
// Same code as bsp_r4host.exe (bsp_r4host.cpp built with /DBSP_R4_LIB): the D3D9 -> D3D11 translation (shaders from
// MOD\analysis\shaders_sm5, render / sampler state, formats, constants), the scene records (r7 / r7s), the engine group
// passes (r7g: terrain, weather, GUI, post), the V5 ocean (OP_OCEAN_*), the native post chain, upscalers and the
// white-rect guard. There is NO ring, NO shared memory, NO second process: the caller hands records to Submit() and they
// are executed at once on the calling thread.
//
// Input = r4 records (MOD\native\src\shared\r4_ipc.h: struct Rec { u16 op, u16 flags, u32 size } + payload, size a
// multiple of 8), the format of the game ring and of .bsptrace files. bsp_r4enc.h builds them from D3D9-style calls.
//
// Link: bsp_r4lib.lib + bspocean_s.lib (MOD\migrate\ocean\build\x64) + d3d11 dxgi d3dcompiler windowscodecs ole32 user32
// cabinet. x64, /MT, C++17. One instance per process (the renderer state is static); Init after Shutdown is refused.
// Threading: call everything from one thread, the one that owns `window` (its message loop serves the child window;
// or call Pump()).
#pragma once
#include <cstddef>
#include <cstdint>

namespace bsp_r4 {
constexpr uint32_t kApiVersion = 1;

struct InitDesc {
    const wchar_t* analysisDir = nullptr;   // MOD\analysis (shaders_sm5, shaders_bin, pass map). nullptr = BSP_DEV_ANALYSIS
    const wchar_t* logPath = nullptr;       // log file (appended). nullptr = bsp_r4lib.log in the current folder
    void* window = nullptr;                 // HWND to present into (a child window with its own swap chain fills its client area)
                                            // nullptr = the renderer's own window (on screen, or off screen with `offscreen`)
    bool offscreen = false;                 // own window off screen (tests / replay)
    bool replay = false;                    // a trace is played back: the ocean read-back waits for the GPU, so every run is the same. Never for a game that is flown: a
                                            // hidden flight then measures a stall of 13 .. 140 ms every 30th frame that no player has (25.12, rt_linux3080 fault 1)
    bool vsync = false;
    uint32_t msaa = 1;                      // MSAA cap (the ResetRec's request is limited to this)
    const char* vOptions = nullptr;         // host [v] options, same keys as bsp_ultra.ini [v] / --v, e.g. "post_native=1,white_guard=10"
    void* device = nullptr;                 // optional ID3D11Device* to share. Its immediate context then carries this renderer's
                                            // state after every Submit: set your own state again before you draw.
};

struct Stats { uint64_t records = 0, badBatches = 0; uint32_t frames = 0, draws = 0, skipped = 0; };

bool     Init(const InitDesc& d);
size_t   Submit(const void* records, size_t bytes);   // -> bytes consumed (stops at the first malformed record, logged)
void     Note(const char* text);                      // OP_NOTE: "capture <png>" (next frame end), "dump", "snaprt <png>", ...
void     Pump();                                      // dispatch pending messages of the renderer's window
uint32_t FramesDone();                                // frames presented (OP_FRAME_END executed)
Stats    GetStats();
void     Shutdown();                                  // summaries to the log, window closed
// The renderer's device, immediate context and the back buffer (kIdBackBuffer) render target view, for a caller that
// draws on top of the frame before OP_FRAME_END (native64 UI). rtv is the back buffer as the game sees it (UNORM,
// possibly MSAA; resolved at present). The caller restores nothing; the next records set their state again.
bool     GetTargets(void** device, void** context, void** rtv, uint32_t* width, uint32_t* height);
bool     SavePNG(const char* path);                   // the back buffer now (before FRAME_END), PNG; works off screen
}  // namespace bsp_r4
