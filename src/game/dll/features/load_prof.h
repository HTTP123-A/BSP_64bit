// load_prof.h - claude2 loadtime_1412 (14/12/2026). CHUA THU trong game.
// [loadprof] enabled=1 (default 0): while a mission loads (autostart 'start mission' -> game state 13) a sampler thread suspends
// the game thread every ~1 ms, takes EIP + the return addresses found on its stack, and at the end writes one table per load:
//   LOADPROF ... phases (wall ms), CPU of every thread (GetThreadTimes), machine CPU, top self / inclusive functions (whole load and
//   per phase). Exe names from bsp_names.tsv (MOD\migrate, [loadprof] names=, default <game>\bsp_names.tsv), other modules by dbghelp
//   / exports (export-only modules: export+0xOFF by 4 KB page). Measures only: no exe code is changed.
// DRAFT_2: [loadprof] d3dx=1 (default 1 when enabled=1) wraps the 14 d3dx9_40 import slots of the exe with timed wrappers
//   (count only while a load is sampled): LOADPROF d3dx per import, the 40 slowest calls with arguments, textures by need.
#pragma once
namespace ultra { namespace loadprof {
void Install();                     // reads [loadprof]; does nothing when enabled=0
void Begin(const char* what);       // game thread (autostart StartMission): start sampling this thread
void Mark(const char* phase);       // any thread: a new phase starts now (e.g. "readahead_stop", "state12")
void State(int st);                 // game thread (autostart Tick) on a game state change: 12 -> mark, 13 / menu -> end + report
int WrapD3dxSlots(void** slots);    // tests only: wrap 14 slots laid out like the exe's d3dx9_40 imports (Install does the exe's)
// simcost_1412 [simprof] enabled=1 (default 0): game thread sampled during PLAY; tables of slow frames (main >= slow_ms) and of
// windows (window_s every period_s). r4shadow::FrameEnd calls SimFrame (q0 = QPC before the pacing wait, q1 = after it).
void SimFrame(long long q0, long long q1);
// DRAFT_5 [texload] npot=1 (default 1): D3DXCreateTextureFromFileInMemoryEx asked for Width/Height D3DX_DEFAULT (rounded up to a power
// of two) of a DDS/TGA whose size is no power of two gets D3DX_DEFAULT_NONPOW2 (keeps the file size: no CPU decode/resize/re-encode).
// Pure decision, for tests: returns 0 = use (*nw, *nh set) or a reason code (TexNpotReason); *fw, *fh = file size.
int TexNpotDecide(const void* data, unsigned size, unsigned w, unsigned h, unsigned long fmt, unsigned* nw, unsigned* nh, unsigned* fw, unsigned* fh);
const char* TexNpotReason(int r);
}}
