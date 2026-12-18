// hitch_probe.h - claude2 / opt_hitches (09/12/2026), hitch_1412 DRAFT_1 (14/12/2026: recorder). CHUA THU trong game.
// [hitch] enabled=1 (old rule) or rec=1 (recorder, DRAFT_1): measures every frame of the game thread (device thread).
//   rec=0/enabled=1: one "HITCH frame ..." line for every frame >= hitch_ms (wall time, as 09/12).
//   rec=1: one "HITCH frame ..." line for every frame whose MAIN time (wall time - pacing wait) > rec_ms (25) AND > rec_ratio_pct (150) %
//          of the median of the last rec_window (120) main times. Line = self ms per stage + first-use counters of that frame.
// Times are SELF times per kind on the game thread: nested scopes (vfs inside mmod, draw inside systems) are charged to the innermost one.
// Other threads: "bg" (does not slow the frame directly).
// Cost: 2 x __rdtsc + a few integer adds per scope; off (default) => one global read. No x87 on the scope path (integers only).
// FrameEnd uses double (SSE2, /arch:SSE2 default for x86 VS2022): control word untouched.
#pragma once
#include <cstdint>

namespace ultra { namespace hitch {

enum Kind : uint8_t {
    K_VFS = 0,      // file read through vfshook / vfs64 (n > 4096 bytes), wait for the vfs64 worker (no site wired in this tree)
    K_MMOD,         // mmodload replace: parse / wait for mmod64 (no site wired in this tree)
    K_READBACK,     // R6: r4shadow::ReadBackBuffer (synchronous read-back from the host)
    K_PACING,       // R5: wait for the host in r4shadow::FrameEnd (up to 100 ms) - NOT part of the main time
    K_UPLOAD,       // r4shadow SendRows / SendBuf: texture / buffer bytes copied into the ring (DRAFT_1; 09/12 this was WaitSpace)
    K_LUAGC,        // luaC_step 0xA6CEE0 / luaC_fullgc 0xA6CF60 (Lua 5.1 in the exe)
    K_LUA,          // luasys / LUASYS64 session (no site wired in this tree)
    K_SPAWN,        // lg::Client launch (CreateProcess + handshake of a 64-bit worker)
    K_MISSION,      // missionload replace (no site wired in this tree)
    // ---- DRAFT_1 (14/12)
    K_SIM,          // render_core RunFrame -> game update 0x4E4A40 (the whole game tick; children below take their own time).
                    // Printed "tick" / "game_tick" since simcost_1412 DRAFT_2 (not only the fixed step 875BB0; "steps N" in the line)
    K_AI,           // aiplanner planner_dispatch (every [ai_planner] hook)
    K_ANIM,         // game_world World_UpdateMatrixInterpolators 0x904600
    K_FX,           // frame_cost EffectJob_ExecuteCurrentEvent 0x8663B0, UpdateNativeParticleRecords 0xAFD7A0
    K_SYS,          // render_core RunFrame manager loop: every frame system (scene walk, render submit, ...) not covered by a finer kind
    K_DRAW,         // frame_cost RenderBatch_ExecuteEntries 0xB55550 + RenderBatch_PrepareSort 0xB51DF0 (draw list build / issue)
    K_LOADQ,        // render_core RunFrame -> LoadingQueue_Update 0x509190 (streaming / first-use loads)
    K_RINGWAIT,     // r4shadow::WaitSpace (ring full: host behind)
    K_LOCK,         // r4shadow Lock: contended wait only (uncontended = not timed)
    K_JOBWAIT,      // app_core FrameJobPool_DrainAndWait 0xBE2FA0 (game thread waits for the job workers)
    K_COUNT
};
static_assert(K_COUNT == 19, "kind tables in hitch_probe.cpp have K_COUNT + 1 entries");
const char* KindName(int k);

// first-use counters of a frame (Count). Game thread -> this frame; other threads -> bg bucket (Interlocked).
enum Counter : uint8_t {
    C_TEX_NEW = 0,      // r4shadow CreateTexture / CreateCubeTexture / CreateVolumeTexture
    C_BUF_NEW,          // r4shadow CreateVertexBuffer / CreateIndexBuffer
    C_SHADER_NEW,       // r4shadow CreateVertexShader / CreatePixelShader
    C_DECL_NEW,         // r4shadow CreateVertexDeclaration
    C_TEMPLATE_NEW,     // frame_packet keys learned (first use of a mesh key; only with [frame_packet] on)
    C_UPLOAD_BYTES,     // r4shadow SendRows / SendBuf payload bytes
    C_FILE_OPEN,        // not wired in this tree (vfs* files are off limits for DRAFT_1)
    C_COUNT_
};
static_assert(C_COUNT_ == 7, "counter tables in hitch_probe.cpp have C_COUNT_ entries");

extern volatile int g_on;           // 0 = off (default). Read without a lock.

void Install();                     // reads [hitch], hooks Lua GC when luagc=1. Called from main.cpp after the other features.
void Enter(int kind);               // through Scope
void Leave(int kind);
void CountSlow(int c, uint32_t n);
inline void Count(int c, uint32_t n) { if (g_on) CountSlow(c, n); }
// Called from r4shadow::FrameEnd AFTER the pacing wait (so the wait belongs to this frame). frame = r4 g_frame.
void FrameEnd(uint32_t frame);
// Offline test only: last HITCH line written ("" if none).
const char* LastLine();
// Offline test only: replaces the log sink (default ultra::Log).
void SetSinkForTest(void (*sink)(const char* line));
// Fast count (no timing) of small VFS reads (<= 4096 bytes).
void CountSmallRead(uint32_t bytes);
// Lua GC hook at the given addresses (Install uses 0xA6CEE0 / 0xA6CF60; the offline test uses fake functions with the same 7 bytes).
bool InstallLuaGcAt(uintptr_t step, uintptr_t full);
// Offline test only: config without the ini (rec rule).
void ConfigureForTest(int rec, int recMs, int ratioPct, int window, int maxLines);

struct Scope {
    int k;
    explicit Scope(int kind) : k(g_on ? kind : -1) { if (k >= 0) Enter(k); }
    ~Scope() { if (k >= 0) Leave(k); }
    Scope(const Scope&) = delete; Scope& operator=(const Scope&) = delete;
};

}}  // namespace ultra::hitch

#define BSP_HITCH_CAT2(a, b) a##b
#define BSP_HITCH_CAT(a, b) BSP_HITCH_CAT2(a, b)
#define HITCH_SCOPE(kind) ::ultra::hitch::Scope BSP_HITCH_CAT(hitch_scope_, __LINE__)(::ultra::hitch::kind)
// hitch_1412: stage scope for files that are also built outside bsp_ultra (module harnesses, frame_cost offline tests): no-op there.
#if defined(BSP_HITCH) || defined(HITCH_PROBE_STANDALONE)
#define HITCH_STAGE(kind) HITCH_SCOPE(kind)
#else
#define HITCH_STAGE(kind) ((void)0)
#endif
