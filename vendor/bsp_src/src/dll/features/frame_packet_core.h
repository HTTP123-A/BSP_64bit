// frame_packet_core.h (parallel_frame_1312, 13/12/2026, CHUA THU in game) - the frame packet, piece 1 = shadow atlas (SHBU), DLL side.
// Contract: work\FP_DESIGN.md "DLL side" 1-11 and src\shared\frame_packet.h (namespace fp).
// This is the PURE part (no windows.h, no d3d9.h): key table, learning from old-way draws, template rule, extract into the slot SoA
// arrays, pending range + flush, slot reuse, generations, counters. Guest memory = g_base + guest address (0 in the game, a buffer in
// the offline test work\dll\test); the ring, the thread id and the world matrix come in through function pointers.
// The game glue (shared memory, ini, log, hooks) is frame_packet.cpp / frame_packet.h.
// render64_e2_1312 (14/12, CHUA THU in game): the per-mesh vertex element constants, visibility and point lights travel in the packet
// (A83G flight: without them 0 % of the shadow draws qualified); the same Bind path also serves DRSH, SCNE and the reflection, each with
// its own switch; every key is compared by the host before its first packet draw; E2 = one walk of the scene for the 4 shadow cascades
// (modules\fast_scene\src\cascade_walk.cpp) puts an object into the packet ONCE with a mask of the cascades that see it; A/B timing.
// No floating point anywhere: floats are copied as 32-bit words (x87 / SSE rules of the DLL).
#pragma once
#include <cstdint>
#include "../../shared/frame_packet.h"

namespace ultra::fpk {
using W = std::uint32_t;

// Why a shadow entry went the old way (A/B line names each one). R_PACKET counts objects that went into the packet.
enum Reason : int {
    R_PACKET = 0,
    R_THREAD,        // not the presenting (main) thread
    R_NOHOST,        // host has no kHostCapFramePacket bit or Header::hostOpen != 1
    R_NOREC,         // r4 not recording / frame dropped (g_drop) / ring record failed
    R_GENWAIT,       // a generation change waits until the host finished the frames of the old tables
    R_GROUPBUSY,     // r7groups state_op waits for the next draw
    R_WORKER,        // [108D6DCh] loading worker uses the renderer
    R_STATS,         // draw statistics on ([manager+681h])
    R_NODRAW,        // renderer no-draw flags (Reset in progress)
    R_KEYFULL,       // key table full (generation requested)
    R_PASSFULL,      // pass table full
    R_UNKNOWN,       // key met for the first time (old way + observation 1)
    R_ONCE,          // key seen once (old way + observation 2, or waiting for a later frame)
    R_OBSBAD,        // the old-way draw could not be learned (not exactly 1 draw, unknown id, FVF, ...)
    R_STALE,         // snapshot changed (section / pass / material reused or rebuilt): learning again
    R_SKIN,          // bones (desc +30h / +32h)
    R_INSTANCED,     // section+1Ch instances or stream frequency != 1
    R_CLIP,          // material clip plane (effect +13Ch, distance > 0)
    R_CALLBACK,      // material callback (+8)
    R_PARAMS,        // effect params pass+6Ch
    R_DYNAMIC,       // dynamic stream (flags 40000001h or a D3DUSAGE_DYNAMIC buffer)
    R_SPECIAL,       // special pass [effect+138h] == pass ([frame_packet] special=0)
    R_CONSTS,        // per-draw constants the packet has no field for (LOD fade, inverse world, material colour, material variables)
    R_WORLDLAYOUT,   // cWorldMat not 3 or 4 VS registers, a PS world register, or a matrix that is not affine
    R_STREAMS,       // 0 or more than 2 vertex streams, unknown stream class, stream not ready
    R_TEXSTAGE,      // texture at stage >= 8 or a vertex texture
    R_MISSINGTEX,    // owner texture missing (the old way AddRefs the default texture every draw)
    R_MATBAD,        // material in Header::materialBad (host compare)
    R_RS,            // material word104 (RS 39h) differs from its (camera, passGroup) template
    R_SLOTBUSY,      // the frame's slot is still used by the host (whole frame old way)
    R_SLOTFULL,      // kMaxObjects objects in the slot
    R_CAMFULL,       // kMaxCameras cameras in the slot
    R_TABLEFULL,     // mesh / material table full (generation requested)
    R_BIG,           // more snapshot words / texture entries than the fixed tables hold
    R_UNCERTAIN,     // camera render mode without its job label "SHBU" / "DRSH" / "SCNE" / "REFL": old way
    R_ELEMS,         // vertex element constants that do not fit the table (more than fp::kElemPairs, odd registers)
    R_LIGHTTEX,      // the light's shadow texture is not the one the key was learned with, or its light list is unusual
    R_INVERSE,       // inverse world matrix per object (desc +9): the packet has no field for it
    R_R7GROUP,       // the effect belongs to an r7groups group whose draws are engine ops (GUI, post)
    R_AB,            // [frame_packet] ab: this block of frames runs the old way on purpose
    R_EMPTY,         // the exe draws nothing for this entry (no stream, stream not ready, 0 primitives): direct=1, mode 1 skips it
    R_COUNT
};
const char* ReasonName(int r);

// generation causes (bits of the request word, counted separately)
enum GenCause : W { GEN_RESET = 1, GEN_MISSION = 2, GEN_NATIVE = 4, GEN_FULL = 8, GEN_TEST = 16 };

// Passes: index = fp::PASS_* (1 shadow atlas, 2 DRSH depth pre-pass, 3 SCNE main scene, 4 reflection).
constexpr int kPassKinds = 6;   // 5 = GUI effects of the scene pass ([frame_packet] gui, needs scne)
struct Config {
    int mode;          // [frame_packet] shadow: 0 off, 1 new way, 2 compare
    int checkFrames;   // mode 1: first N frames after each table generation run as compare
    int logEvery;      // frames between A/B lines
    int genOnNative;   // 1 = every native retire (r4shadow SpGenBump site) is a generation (design text); 0 = only ids a learned key uses
    int allowSpecial;  // 1 = special pass [effect+138h] may go into the packet
    int drsh, scne, refl;   // the same switch for the other passes (0 off, 1 new way, 2 compare)
    int keyCheck;      // mode 1: every key is compared by the host in its first N frames and goes the new way once the host has answered
    int walk;          // E2, needs shadow != 0: 0 = 4 walks (one per cascade), 1 = one walk, 2 = one walk beside the 4 (compare only)
    int abFrames;      // 0 = off; N: blocks of N frames old way / new way in turn, ms per frame of both in the log
    int ahead = 1;     // 1 = prefetch the section / node / material of an entry
    int gui = 0;       // interface effects (guidefault, guifont, ...) of the scene pass: 0 = r7groups ops as today, 1 new way, 2 compare (needs scne)
    int cost = 0;      // 1 = time the steps of one object in 61 (log line "frame_packet cost")
    int Mode(int kind) const {
        return kind == fp::PASS_SHADOW ? mode : kind == fp::PASS_DRSH ? drsh : kind == fp::PASS_SCNE ? scne : kind == fp::PASS_REFLECT ? refl : kind == fp::PASS_GUI ? gui : 0;
    }
    bool Any() const { return mode || drsh || scne || refl; }
};

// The r4 recorder side (r4shadow.cpp). All callbacks run on the main thread.
struct Recorder {
    bool (*ready)();                                          // recording and the frame is not dropped
    W (*frame)();                                             // r4 frame counter of the frame being recorded (OP_FRAME_END value)
    bool (*emit)(std::uint16_t op, const void* payload, W bytes);   // Lock + Begin(op) (flushes a pending range first) + copy
    void (*flush)();                                          // Lock + flush the pending range now (no-op when none)
    bool (*groupBusy)();                                      // r7groups::Busy()
    const volatile W* hostCaps;                               // &R4Header::reserved[r7s::kHostCapsIndex]
    bool (*engineOp)(W effect) = nullptr;                     // draws of this effect go as r7groups ops (GUI, post): never a packet
    bool (*guiOp)(W effect) = nullptr;                        // an interface effect ([frame_packet] gui != 0: engineOp is false for it)
};

// Device state the r4shadow setter hooks keep while g_track != 0 (r4 ids, as the records carry them).
constexpr W kDeclFvf = 0xFFFFFFFFu;   // SetFVF: no declaration id (not learnable)
struct DevState {
    W vb[2], vbOff[2], vbStride[2], freq[2];
    W ib, decl, vs, ps;
    W tex[8];
    W rt0, ds, vp[4];
};

extern volatile int g_on;         // Bind entry tests only this (0 = today)
extern volatile int g_track;      // r4shadow hooks keep g_dev / call NoteDynamic / OnRetire only when != 0
extern DevState g_dev;
extern volatile W g_pending;      // != 0: a record must go into the ring before the next one (main thread only); r4shadow Begin tests it
extern volatile W g_mainTid;      // presenting thread (set at frame end); only it flushes and extracts

using OldWayFn = void (*)(W pass, W entry, W arg);
using WorldFn = void (*)(W node, W out[16]);   // render_core NodeWorldLinear (= Constants::run WORLD op, node caches as the old way)
using TidFn = W (*)();
using StateFn = void (*)(W pass, W entry, W stages);   // stages: bit s = texture stage s, 28 = the shaders, 29 / 30 = light / shadow map texture; render_core ApplyPassStateLinear: the state calls of the old way, for real
using MeshFn = W (*)(W entry);                         // render_core BindMeshLinear: streams, frequencies, layout, index buffer, for real; != 0: the exe would not draw
using BlockFn = W (*)(W pass, W entry, W pairs);                // render_core EntryBlocksLinear: variables, bones, inverse world, colour into the mirrors
using FadeFn = W (*)(W entry);                         // render_core EntryFadeLinear (float bits)

// ---- setup
bool Configure(const Config&, void (*log)(const char*, ...));   // allocates the tables; false = out of memory (stays off)
void SetHooks(WorldFn world, TidFn tid, std::uintptr_t guestBase);
void SetStateHooks(StateFn state, FadeFn fade, BlockFn block = nullptr, MeshFn mesh = nullptr);   // all needed (fade: only for LOD-fade shaders)
void Attach(unsigned char* mapping, W gamePid, const Recorder&);   // shared memory ready (fp::kMappingBytes, zeroed): g_on = mode != 0
const Config& Cfg();

// ---- Bind entry (render_core_game32.cpp), inside its PcScope
void Bind(W pass, W entry, W arg, OldWayFn oldWay);

// ---- r4shadow side
struct FlushRec { std::uint16_t op; W bytes; W payload[4]; };
bool TakePending(FlushRec& out);       // under the ring lock, main thread: the next waiting record (OP_FP_RANGE, then OP_FP_CASCADE); false = none
void OnDevReset();                     // after a device Reset: D3D9 bindings are null again
void NoteDynamic(W id);                // a D3DUSAGE_DYNAMIC vertex / index buffer was created
void OnRetire(W id);                   // the r4 id of a native is gone (destroy / address reuse), any thread, under lock
void NewGeneration(W cause);           // device Reset, mission start / end (main thread); done at the next shadow entry
void OnFrameEnd();                     // r4 FrameEnd under lock, main thread, after the last range, before OP_FRAME_END
void OnFrameStart();                   // after the pacing wait at the end of a frame: the main thread's work on the next frame starts
void LogStats(bool atExit);            // A/B line (+ BSPCHECK fp_shadow_bad at exit)
void SetTickRate(std::uint64_t (*ticksPerMs)());   // rdtsc ticks per ms, for the A/B lines

// ---- E2: one walk for the shadow cascades (modules\fast_scene\src\cascade_walk.cpp), main thread, before the cascades are drawn
enum WalkMode : int { WALK_OFF = 0, WALK_NEW = 1, WALK_COMPARE = 2 };
int WalkBegin(const W* cams, int n);   // cams[i] = camera of cascade i. WALK_OFF: this frame walks the old way
// One surface seen by the cascades of `mask`: returns the cascades that have it now (in the packet); the others need the old entry.
// world = the node's world matrix (node+F0h, up to date). WALK_COMPARE: only noted, returns 0.
W WalkObject(W pass, W section, W index, W node, const W* world, W mask);
void WalkEnd();
W FrameSerial();                       // number of the frame being recorded (+1 per OnFrameEnd)
std::uint64_t LearnedTotal();          // hitch_1412 (CHUA THU): keys learned so far (read only, for the hitch recorder's first-use count)
void WalkTicks(std::uint64_t ticks);   // time of one shadow walk, for the A/B lines (old way: 4 calls per frame)

// ---- offline test interface (work\dll\test). Production code never calls these.
namespace test {
struct Counts {
    std::uint64_t draws, objects, skipped, templates, ranges, frames, framesOpened, framesSlotBusy, gens, learned, otherThread;
    std::uint64_t reason[R_COUNT];
    std::uint64_t e2Objects, e2Cascades, e2Ranges, e2Seen, e2Bad, e2Missing, e2NotInWalk, e2Late;
};
Counts Get();
void Reset();                          // forget everything (tables, counters, frame state) as after Configure
W TableGeneration();
#ifdef FPK_MUTATIONS
extern int g_mutation;                 // one rule broken on purpose (see kMutName in frame_packet_core.cpp)
int MutationCount();
const char* MutationName(int m);
#endif
}  // namespace test
}  // namespace ultra::fpk
