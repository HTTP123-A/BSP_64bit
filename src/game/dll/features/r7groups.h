// r7groups.h (B2 render passes, 09/12, CHUA THU in game): engine-level ops for the terrain / weather / GUI / post groups.
// Standalone module (NOT merged into MOD\native): r4shadow.cpp gives it a Sink (record emitter of the r4 ring) and calls
// Install() after r7rec::Install(). Every hook is a naked thunk that saves EFLAGS, all GPRs and XMM0..7, calls the C++
// recorder, restores everything and JUMPS to the previous target, so the original runs with exactly the caller's
// registers (x87 untouched: the recorder has no floating point code; selftest checks PC24 and PC53 control words).
// Per-draw binding state is thread_local (memory bsp-x87-worker-threads: shared hook snapshots across threads broke shadows).
#pragma once
#include <cstdint>

namespace ultra::r7groups {

// Emits one record (op, payload) on the r4 ring; returns false when the ring is off. Must take the recorder lock itself.
using EmitFn = bool (*)(uint16_t op, uint16_t flags, const void* payload, uint32_t bytes);
using FrameFn = uint32_t (*)();
using LogFn = void (*)(const char* fmt, ...);
struct Sink { EmitFn emit = nullptr; FrameFn frame = nullptr; LogFn log = nullptr; };

// Game addresses (defaults = BattlestationsPacific.exe, checked 09/12 against the installed exe: slot values and E8 targets).
// The selftest points them at fakes inside its own process.
struct Sites {
    uintptr_t applyCall = 0xB44AF2, applyTarget = 0xB43410;        // only call of MaterialPass_ApplyStateAndDraw (ECX = pass, [esp+4] = entry)
    uintptr_t slotTex = 0xD5F1D8, slotTexOrig = 0xB24710;            // renderer vt+130h BindTexture(slot, wrapper)            RET 8
    uintptr_t slotStream = 0xD5F1DC, slotStreamOrig = 0xB24840;      // vt+134h BindVertexStream(index, logicalStream)          RET 8
    uintptr_t slotIndex = 0xD5F1E0, slotIndexOrig = 0xB24B00;        // vt+138h BindIndexStream(logicalIndexStream, baseVertex) RET 8
    uintptr_t slotDrawIdx = 0xD5F1E4, slotDrawIdxOrig = 0xB24010;    // vt+13Ch DrawIndexedPrimitive(prim, min, num, start, count) RET 14h
    uintptr_t slotDraw = 0xD5F1E8, slotDrawOrig = 0xB21B40;          // vt+140h DrawPrimitive(prim, startVertex, count)        RET 0Ch
    uintptr_t sysVsCall = 0xB47611, sysVsTarget = 0xB21820;          // 0xB46A70: system constants c0..c76 VS (first, float4*, count) RET 0Ch
    uintptr_t sysPsCall = 0xB47629, sysPsTarget = 0xB218C0;          //                                     PS
    uintptr_t effLoadCall = 0xB2ED5A, effLoadTarget = 0xB46950;      // effect loader: LoadShaderVariants(ECX = effect, NativeString* name) RET 4
    uintptr_t vsBlock = 0x108EBF4, psBlock = 0x108DBEC;              // material constant blocks (float4[256]) written by 0xB42350
    uintptr_t firstReg = 0xE13078;                                   // dword 77 (first material register)
    uintptr_t workerFlag = 0x108D6DC;                                // byte: renderer worker on (loading): skipped like R7.2
    uintptr_t renderService = 0xF8D39C;                              // [..]+684h = scene phase label
};

struct Config { uint8_t mode[5] = {0, 0, 0, 0, 0}; bool skipWorker = true; bool phaseProf = false; bool stateOp = false; uint8_t stateGroups = 8; };
// stateOp / stateGroups ([r7] state_op=1, state_op_groups = bit per r7g::G_*, default 8 = GUI; L 09/12 white GUI panel): the op of
// those groups waits for the D3D9 draw and carries the pass state the device really had there (r7g_ipc.h GD_STATE tail).
void OnD3DDraw(void* device);   // r4shadow Hk_Dev_Draw*: IDirect3DDevice9* of the draw (before its own record); no-op without a waiting op   // index = r7g::G_* ; r7g::GM_*
// phaseProf ([r7] phase_prof=1, DX11 09/12): render-thread time per scene phase label ([[0xF8D39C]+684h], e.g. DRSH / SCNE /
// POST), measured between consecutive MaterialPass_ApplyStateAndDraw calls with QueryPerformanceCounter; logged every ~10 s
// as microseconds and draws per frame. Integer math only (no x87 / SSE floating point in the hook path).
uint8_t ParseMode(const char* s);   // "off" / "shadow" / "replace" / "0" / "1" / "2"

bool Install(const Sink& sink, const Config& cfg, const Sites& sites = Sites());   // true = all hooks in place (or nothing enabled)
void Uninstall();                                                                // selftest only (restores bytes)

struct Stats { uint32_t draws[5], sys, effects, effectsNamed, skippedWorker, unreadable, notEmitted; };
Stats GetStats();
bool IsWorldMesh(uint32_t effect);        // map_textured: in group GUI by its name, but a world mesh (islands, harbours)
uint8_t GroupOfEffect(uint32_t effect);   // from the loader hook table (0 = unknown)

// short_path_build_1312 (DX11 13/12, CHUA THU in game). The short draw path (modules/render_core/short_path.*) issues a draw
// as ONE program of device calls (r4shadow SpSubmit), WITHOUT the renderer calls these hooks see (C01 apply, vt+130h texture,
// vt+134h stream, vt+138h index, vt+13Ch / +140h draw). Two rules keep every r7groups record exactly as the old way makes it:
//  - Busy(): an op of THIS thread waits for its D3D9 draw (state_op). That draw goes the old way (r4shadow groupBusy).
//  - FastPrepare(): false = this draw goes the old way: r7groups would emit an op for it (group in emit mode), could not read
//    its engine data (the old way counts it "unreadable"), or the sticky per-thread state it leaves for LATER draws (t_.tex)
//    is only known through game code (effect params pass+6Ch: vt+2Ch getter; light shadow map pass+78h: light vt+8).
//    true = note holds what the hooks would have stored. Guarded memory reads only, no game code, no lock.
//  - FastDone(): after the program, stores it as the hooks would have (t_.pass / entry, t_.tex of each bound stage < 20,
//    t_.stream + mask cleared by the draw slot, t_.ib / baseVertex, notEmitted counter, phase tick). Nothing is emitted.
struct FastNote {
    uint32_t pass, entry, ib; int32_t baseVertex;
    uint32_t nStream, stream[4];
    uint32_t nTex; uint8_t texStage[24]; uint32_t texVal[24];
};
bool Busy();
bool FastPrepare(uint32_t pass, uint32_t entry, FastNote& note);
void FastDone(const FastNote& note, uint32_t primCount);

}  // namespace ultra::r7groups
