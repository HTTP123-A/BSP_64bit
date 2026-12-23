// frame_packet_core.cpp (parallel_frame_1312, 13/12/2026, CHUA THU in game) - frame packet piece 1 (shadow atlas), DLL side, pure logic.
// See frame_packet_core.h and work\FP_DESIGN.md "DLL side". Game addresses / offsets: short_path_layout.h (sp::lay), the same fields
// render_core's bind_geometry.cpp (B44750) and apply_state.cpp (B43410, Constants::run) read.
//
// Per shadow entry (Bind of an entry whose camera has render mode 2 while the job label is "SHBU"):
//   key = (section [entry+4], index object [[entry+8]+60h], pass)  ->  described at its first draw by the exe's own bind calls (Direct)
//   ready key -> one object in the slot of this frame (mesh index, material index, flags, order, world rows, sphere)
//   mode 2 (compare) or the first object of a (camera, passGroup) (template): OP_FP_RANGE now, then the old way
//   mode 1 otherwise: the object waits in the pending range (r4shadow flushes it before the next record of this thread) and the
//   old way is NOT called; the 3 world rows go into the VS constant mirror exactly as Constants::run would have put them.
#include "frame_packet_core.h"
#include "short_path_layout.h"
#include <atomic>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <new>
#include <algorithm>
#include <intrin.h>

namespace ultra::fpk {
volatile int g_on = 0;
volatile int g_track = 0;
DevState g_dev{};
volatile W g_pending = 0;
volatile W g_mainTid = 0;

namespace {
using namespace sp::lay;

// ------------------------------------------------------------------ guest memory (base 0 in the game DLL)
std::uintptr_t g_base = 0;
inline unsigned char* M(W a) { return reinterpret_cast<unsigned char*>(g_base + a); }
inline W G(W a) { W v; std::memcpy(&v, M(a), 4); return v; }
inline W B8(W a) { return *M(a); }
inline std::int32_t S16(W a) { std::int16_t v; std::memcpy(&v, M(a), 2); return v; }

// ------------------------------------------------------------------ mutation check (offline test only)
#ifdef FPK_MUTATIONS
enum Mut : int {
    MUT_NONE, MUT_LATEFLUSH, MUT_MODE2SKIP, MUT_TEMPLATE, MUT_GEN, MUT_SLOTBUSY, MUT_MATBAD, MUT_SNAP,
    MUT_CAMERA, MUT_WORLD, MUT_MIRROR, MUT_NOHOST, MUT_RETIRE, MUT_TABLEWAIT, MUT_THREAD, MUT_ORDER, MUT_PASSSNAP,
    MUT_ELEMS, MUT_VIS, MUT_LIGHTS, MUT_KEYCHECK, MUT_E2MASK, MUT_E2TEMPL, MUT_E2EARLY, MUT_E2WORD, MUT_EVICT, MUT_AFFINE,
    MUT_COUNT_
};
const char* const kMutName[MUT_COUNT_] = {"none", "late_flush", "mode2_skips_old_way", "template_rule", 
    "generation_keeps_keys", "slot_busy_ignored", "material_bad_ignored", "key_snapshot_skipped", "camera_not_in_flags",
    "world_not_transposed", "mirror_not_written", "host_caps_ignored", "retire_ignored", "table_restart_no_wait", 
    "thread_check_off", "order_only_packet", "pass_snapshot_skipped", "elems_not_sent", "visibility_not_sent", "lights_not_sent",
    "key_not_compared_first", "e2_mask_all", "e2_no_template", "e2_range_before_templates", "e2_word104_ignored", "evict_used_key", "affine_not_checked"};
#define MUT(m) (::ultra::fpk::test::g_mutation == (m))
#else
inline bool NoMutation() { return false; }   // (a function, not a constant: no C4127 in the production build)
#define MUT(m) NoMutation()
#endif

// ------------------------------------------------------------------ tables (sizes fixed, checked)
constexpr int kKeys = 16384, kProbe = 32, kKeySnap = 96;
constexpr W kSnapPool = static_cast<W>(kKeys) * kKeySnap;   // snapshot entries: every key slot owns a fixed block of kKeySnap.
// (Until A92 a 512K bump pool: a reused slot that needed more entries lost its old block, the pool ran dry every 4-13 s in busy
//  scenes and each time ALL keys were dropped and learned again = 30 generations in 7 minutes, frames of 40-80 ms.)
constexpr W kPasses = 1024, kPassHash = 2048, kPassSnap = 128, kPassTex = 20, kMaxVars = 12;
constexpr W kGroups = 4096, kGroupHash = 8192;        // template groups: [0, kPasses) = the pass, above = (pass, material)
constexpr W kTexStages = 8, kLightHash = 2048, kE2Hash = 2 * fp::kMaxObjects, kElemHash = 2 * fp::kMaxElems;
constexpr W kNone = 255;                              // "no register" in the constant descriptors
constexpr W kIdBits = 1u << 21;                       // r4 ids that can be learned (bitmaps of used / dynamic ids)
constexpr W kMeshHash = 2 * fp::kMaxMeshes, kMatHash = 2 * fp::kMaxMaterials;
constexpr W kTemplates = fp::kMaxCameras * kGroups;
static_assert((kKeys & (kKeys - 1)) == 0 && (kPassHash & (kPassHash - 1)) == 0, "fpk: power-of-two hash tables");
static_assert((kMeshHash & (kMeshHash - 1)) == 0 && (kMatHash & (kMatHash - 1)) == 0, "fpk: power-of-two hash tables");
static_assert(kPassHash >= 2 * kPasses && kMeshHash >= 2 * fp::kMaxMeshes, "fpk: hash load <= 1/2");
static_assert(fp::kMaxCameras <= 16, "fpk: camera index in OF_CASCADE_MASK (4 bits)");

const char* const kReasonName[R_COUNT] = {"packet", "other_thread", "no_host", "not_recording", "generation_wait", "r7group",
    "loading_worker", "stats_on", "no_draw", "key_table_full", "pass_table_full", "unknown_key", "seen_once", "obs_bad", "stale",
    "skin", "instancing", "clip_plane", "callback", "effect_params", "dynamic_stream", "special_pass", "entry_consts", "world_layout",
    "streams", "texture_stage", "missing_texture", "material_bad", "material_rs", "slot_busy", "slot_full", "camera_full",
    "table_full", "too_long", "group_uncertain", "elem_constants", "light_texture", "inverse_world", "r7_engine_op", "ab_old_block", "draws_nothing"};
static_assert(sizeof(kReasonName) / sizeof(kReasonName[0]) == R_COUNT, "fpk: one name per reason");
const char* const kKindName[kPassKinds] = {"?", "shadow", "drsh", "scne", "refl", "gui"};
// camera render mode and job label of each pass (short_path.cpp Classify)
constexpr W kKindMode[kPassKinds] = {~0u, 2, 6, 0, 1, 0};
constexpr W kKindLabel[kPassKinds] = {0, 0x55424853u /*SHBU*/, 0x48535244u /*DRSH*/, 0x454E4353u /*SCNE*/, 0x4C464552u /*REFL*/, 0};
int KindOfMode(W m) { return m == 2 ? fp::PASS_SHADOW : m == 6 ? fp::PASS_DRSH : m == 0 ? fp::PASS_SCNE : m == 1 ? fp::PASS_REFLECT : 0; }

constexpr W kOldAge = 3;              // frames until a key's mesh goes into the shared table
struct Snap { W addr, value; };
enum KeyState : std::uint8_t { KS_NEW = 0, KS_LEARN0, KS_READY };
struct Span {                         // constant registers [lo, hi), empty when hi <= lo
    std::uint16_t lo, hi;
    bool any() const { return hi > lo; }
    void Add(W a, W b) { if (b <= a) return; if (!any()) { lo = static_cast<std::uint16_t>(a); hi = static_cast<std::uint16_t>(b); return; }
                         if (a < lo) lo = static_cast<std::uint16_t>(a); if (b > hi) hi = static_cast<std::uint16_t>(b); }
    void Clip(const Span& u) { if (lo < u.lo) lo = u.lo; if (hi > u.hi) hi = u.hi; }
};
struct Key {
    W sec, idx;                       // sec == 0: free slot
    W pg, passGen, spare;             // pass group, its snapshot generation
    W tableGen, meshIdx, matIdx;      // table indices valid while tableGen == g_tableGen
    W used, checked;                  // frame serial of the last use; stamp of the last snapshot check (shadow: once per frame)
    W cmpFrame, uses;                 // mode 1: frame of the last compared draw, number of frames compared
    W lightTex;                       // texture object of the light shadow stage the key was learned with
    W dyn;                            // dynamic buffers: bound for real, the mesh description goes with every object (stays until the key is replaced)
    W full;                           // its material was marked bad: from now on the whole upload range goes with the object (left-over registers a shader reads)
    W calc;                           // the mirrors need the old way's own code (g_block) before every object
    Span block[2];                    // PassInfo::block + the material's variables + element registers past the mesh's count
    W grp;                            // template group: pg, or a group of (pg, material) when the material has constants of its own
    W ageFrame;                       // frame serial the age was counted in
    std::uint8_t age, own, moved, spare8;   // frames the key was drawn in (up to 3); 1 = young: its mesh description goes with every object, not into the table; mesh words changed (2 = dyn)
    W deadAt;                         // g_deadEpoch at the last look whether an id of the description is gone (Dead)
    W snapOff;                        // block in g_keySnap (stays with the slot when the key is replaced)
    std::uint16_t snapN, snapPad;
    std::uint8_t state, reason;       // reason != 0: static old-way reason (until the snapshot changes)
    fp::MeshDesc mesh;                // learned (the stored observation until KS_READY)
    fp::MaterialDesc mat;
};
struct PassInfo {
    W pg;                             // its own index
    W pass, kind, gen, checked;       // gen +1 whenever the snapshot is rebuilt; checked = frame serial of the last compare
    W reason, texMask, worldReg, worldRows, snapN, nMatTex;
    W scaleReg, offsetReg, elemCap, budgetAt;            // vertex element constants (kNone = the shader has none), address of the pass's budget
    W direct;                         // g_state bits that bind the pass's shaders and all its textures (Direct)
    W hiStages;                       // sampler slots 8..19 the pass binds (bound for real by the state hook)
    W color, fadeReg, noWorld, clip;  // material colour register used; LOD fade register (kNone); no cWorldMat; material clip plane
    W gui;                            // [frame_packet] gui: an interface effect of the scene pass (counted as fp::PASS_GUI)
    W leftLights;                     // light data registers nobody writes for this pass (block)
    W perObj;                         // bones / inverse world matrix: computed per object
    W nOwnTex, moving;                // effect textures watched at every object; 1 = one of them changed inside a frame (displace_damp swaps two): read from the device for every object
    Span block[2], upload[2];         // [0] VS, [1] PS: registers sent as they are in the mirror (block); registers the old way uploads
    W visPS, visVS, lightCount, lightData, lightStage;   // cVisibility, point lights, stage of the light's shadow texture (kNone = none)
    W matTex[kPassTex];               // material texture indices (entries with index >= 0) the key snapshot adds
    Snap ownTex[kPassTex];
    Snap snap[kPassSnap];
};

Config g_cfg{};
void (*g_log)(const char*, ...) = nullptr;
Recorder g_rec{};
WorldFn g_world = nullptr;
StateFn g_state = nullptr;            // != nullptr: range objects are drawn with the live state
FadeFn g_fade = nullptr;
BlockFn g_block = nullptr;
MeshFn g_mesh = nullptr;
constexpr W kBindShaders = 1u << 28;   // StateFn: the pass's vertex and pixel shader too
constexpr W dUploadEnd = 0x74;         // constant descriptor: the old way uploads the mirror registers [kRegStart, this)
TidFn g_tid = nullptr;

unsigned char* g_map = nullptr;       // shared memory (fp::kMappingBytes)
fp::Header* g_hdr = nullptr;
fp::MeshDesc* g_meshTab = nullptr;
fp::MaterialDesc* g_matTab = nullptr;

Key* g_keys = nullptr;
W* g_keyTag = nullptr;                // kKeys: hash of the key in the slot (0 = empty)
Snap* g_keySnap = nullptr;            // kSnapPool
PassInfo* g_pass = nullptr;           // kPasses
W* g_passHash = nullptr;              // kPassHash: pass group + 1 (0 = empty)
W g_passUsed = 0;
struct GroupSlot { W pg, mat, id; };
GroupSlot* g_groupHash = nullptr;     // kGroupHash: (pass group, material) -> template group (id 0 = empty)
W g_groupUsed = kPasses;
W* g_meshHash = nullptr;              // kMeshHash: mesh index + 1
W* g_matHash = nullptr;               // kMatHash: material index + 1
fp::ElemDesc* g_elemTab = nullptr;    // shared memory
W* g_elemHash = nullptr;              // kElemHash: element block + 1
struct LightSlot { W light, stamp, index; };
LightSlot* g_lightHash = nullptr;     // kLightHash: point lights already in this frame's slot
W* g_templStamp = nullptr;            // kTemplates
W* g_usedIds = nullptr;               // kIdBits / 32: ids a description named
// direct: an id that is gone makes only the descriptions that name it new (the recorder never gives an id twice). Before DRAFT_8 every such id
// dropped all keys and tables: with the interface in the packet every 5 frames (A109: 30 % of the draws waited, mode 1 always compared).
W* g_deadIds = nullptr;               // kIdBits / 32, set on any thread
// the 4-byte word of the Interlocked calls here (usn06fix: a long And cleared the next 32 marks on Linux). This file is PURE (no windows.h, so no
// LONG on Windows: B20.9 first MSVC build failed in d3d9/packet.cpp): long for MSVC, whose intrinsics take long; int32_t elsewhere.
#if defined(_MSC_VER)
using PacketWord = long;   // lp64-ok: MSVC intrinsics, 4 bytes
#else
using PacketWord = int32_t;
#endif
static_assert(sizeof(PacketWord) == 4, "4-byte Interlocked word");
volatile PacketWord g_deadEpoch = 1;        // +1 after a used id went into g_deadIds
W* g_dynIds = nullptr;                // kIdBits / 32: D3DUSAGE_DYNAMIC buffers

std::atomic<W> g_genReq{0};           // GenCause bits requested (any thread)
W g_tableGen = 1;                     // bumped by RestartTables (keys keep their learned descs, indices are re-assigned)
int g_tableWait = 0;                  // a table restart waits until the host finished the frames of the old tables
W g_framesSinceGen = 0;
W g_frameSerial = 1;                  // +1 per OnFrameEnd (pass snapshot check once per frame)
int g_inFrameEnd = 0;

struct FrameState {
    int decided;                      // 0 = the first shadow entry of this frame has not been seen
    int reason;                       // R_PACKET = usable, else the old-way reason of every shadow entry of this frame
    W number;                         // r4 frame number
    W mode;                           // effective fp::MODE_*
    int open;                         // 0 slot not opened, 1 opened (OP_FP_FRAME sent), -1 not usable this frame (openReason)
    int openReason;
    W slot, objects, cameras;
    W camPtr[fp::kMaxCameras];
    W order;                          // shadow entries met this frame (old way and packet)
    W stamp;                          // template stamp of this frame (never 0)
    W pendFirst, pendCount, pendMode, pendKind;   // the waiting OP_FP_RANGE
    W statePass, stateWord;           // pass and stencil word of the last state call (valid while a range is waiting)
    W runLabel; int runSlot;          // job label of the run (not the shadow atlas), its row in g_label
    W runCam; int runKind;            // camera + pass of the draws being bound: a new pair starts a new run (templates are per run)
    W draws;                          // entries of the packet passes in this frame
    // E2
    int e2;                           // WalkMode of this frame
    int e2N, e2Run, e2Wait;           // cameras; cascade being drawn (-1 none); cascade whose range goes out before the next record (-1 none)
    W e2First, e2Count;
    W e2Objs[4], e2Out[4], e2Sent[4], e2Bound[4];   // per cascade: objects, templates still to come, range sent, entries bound
};
FrameState g_fr{};
W g_stampAll = 1;                     // template stamps, unique per run over all frames
struct E2Group { W stamp, cams, word104; };   // per pass group: cascades whose template the walk left to the old way
E2Group* g_e2Group = nullptr;         // kGroups
struct E2Obj { const Key* key; W node; std::uint8_t mask, seen; };
E2Obj* g_e2Obj = nullptr;             // fp::kMaxObjects (compare only)
struct E2Slot { W stamp, obj; };
E2Slot* g_e2Hash = nullptr;           // kE2Hash (compare only)

struct Obs {
    W tid, draws, bad, nStreams, texMask;
    int indexed;
    W prim, bv, mi, nv, si, n;
    DevState dev;
};

struct Stats {
    std::uint64_t draws[kPassKinds], objects, skipped, templates, ranges, frames, framesOpened, framesSlotBusy, gens, learned, evicted, again, mended, deadKeys, matReused, peakObjects, peakConsts, peakLights;
    std::uint64_t reason[kPassKinds][R_COUNT];
    std::uint64_t e2Objects, e2Cascades, e2Ranges, e2Seen, e2Bad, e2Missing, e2NotInWalk, e2Late, e2Frames;
    std::uint64_t genCause[5];
    std::atomic<std::uint64_t> otherThread;
};
Stats g_st{};
struct LabelRow { W text, kind; std::uint64_t draws, packet; };   // what the jobs draw with cameras of the packet passes
LabelRow g_label[24]{};

#define FPLOG(...) do { if (g_log) g_log(__VA_ARGS__); } while (0)

// ------------------------------------------------------------------ A/B timing (integers: rdtsc ticks)
// Blocks of abFrames frames run the old way and the new way in turn. A frame counts when it draws enough (kAbDraws) and is not one of the
// first kAbSettle of its block. A block's value = mean of the middle 80 % of its frames; the gain = mean of (old block - the new block
// after it) with its standard error, so drift of the scene and noise of the machine are visible in the number itself.
constexpr int kAbSettle = 20, kAbMax = 1200;
constexpr W kAbDraws = 200;
struct Ab {
    std::uint64_t frameStart, frameTicks[kAbMax];
    std::uint64_t walk[2], bind[2][kPassKinds], frames[2], runFrom, runTo;
    int n;                            // frames kept in this block
    std::int64_t prevOld;             // value of the old block before this one (0 = none)
    std::int64_t pairs, sum, sumSq;   // old - new in us
    std::int64_t sumOld, sumNew;
};
Ab g_ab{};
std::uint64_t (*g_ticksPerMs)() = nullptr;
// block of the frame being recorded: even = old way, odd = new way
bool AbOld() { return g_cfg.abFrames > 0 && (g_st.frames / static_cast<std::uint64_t>(g_cfg.abFrames)) % 2 == 0; }
W ISqrt(std::uint64_t v) {
    std::uint64_t x = 0;
    for (std::uint64_t b = 1ull << 31; b; b >>= 1) if ((x + b) * (x + b) <= v) x += b;
    return static_cast<W>(x);
}
void AbEndBlock(bool old) {
    const std::uint64_t rate = g_ticksPerMs ? g_ticksPerMs() : 0;
    const int n = g_ab.n;
    g_ab.n = 0;
    if (!rate || n < 40) { g_ab.prevOld = 0; return; }       // loading, menu, an empty sea: this pair does not count
    std::sort(g_ab.frameTicks, g_ab.frameTicks + n);
    std::uint64_t sum = 0;
    const int from = n / 10, to = n - n / 10;
    for (int i = from; i < to; ++i) sum += g_ab.frameTicks[i];
    const std::int64_t us = static_cast<std::int64_t>(sum / static_cast<std::uint64_t>(to - from) * 1000 / rate);
    if (old) { g_ab.prevOld = us; return; }
    if (!g_ab.prevOld) return;
    const std::int64_t d = g_ab.prevOld - us;
    ++g_ab.pairs; g_ab.sum += d; g_ab.sumSq += d * d; g_ab.sumOld += g_ab.prevOld; g_ab.sumNew += us;
    const std::int64_t k = g_ab.pairs, spread = k > 1 ? (g_ab.sumSq * k - g_ab.sum * g_ab.sum) / (k * (k - 1)) : 0;   // variance, us^2
    const auto per = [&](std::uint64_t t, int side) { return g_ab.frames[side] ? static_cast<unsigned>(t * 1000 / rate / g_ab.frames[side]) : 0u; };
    FPLOG("frame_packet A/B ms: pair %lld: old %lld us, new %lld us per frame (main thread, without the pacing wait) | mean of all pairs: old %lld, "
          "new %lld, GAIN %lld us, standard error %u us | shadow walk %u -> %u us, bind shadow %u -> %u, drsh %u -> %u, scne %u -> %u, refl %u -> %u us",
          static_cast<long long>(k), static_cast<long long>(g_ab.prevOld), static_cast<long long>(us),
          static_cast<long long>(g_ab.sumOld / k), static_cast<long long>(g_ab.sumNew / k), static_cast<long long>(g_ab.sum / k),
          ISqrt(static_cast<std::uint64_t>(spread / k)), per(g_ab.walk[0], 0), per(g_ab.walk[1], 1),
          per(g_ab.bind[0][1], 0), per(g_ab.bind[1][1], 1), per(g_ab.bind[0][2], 0), per(g_ab.bind[1][2], 1),
          per(g_ab.bind[0][3], 0), per(g_ab.bind[1][3], 1), per(g_ab.bind[0][4], 0), per(g_ab.bind[1][4], 1));
    g_ab.prevOld = 0;
}
// time from the first to the last entry of one run of draws (one camera, one pass)
void AbRunEnd() {
    if (g_ab.runTo) g_ab.bind[AbOld() ? 0 : 1][g_fr.runKind] += g_ab.runTo - g_ab.runFrom;
    g_ab.runTo = 0;
}

inline bool Bit(const W* b, W id) { return id < kIdBits && ((b[id >> 5] >> (id & 31)) & 1u); }
inline void SetBit(W* b, W id) { if (id && id < kIdBits) b[id >> 5] |= 1u << (id & 31); }
W HashWords(const W* p, int n) {      // FNV-1a over 32-bit words
    W h = 2166136261u;
    for (int i = 0; i < n; ++i) { h ^= p[i]; h *= 16777619u; }
    return h ? h : 1u;
}

// ------------------------------------------------------------------ shared memory views
fp::SlotHeader* Slot(W s) { return reinterpret_cast<fp::SlotHeader*>(g_map + fp::SlotOffset(s)); }
W* SoA(W s, W off) { return reinterpret_cast<W*>(g_map + fp::SlotOffset(s) + off); }

bool HostOk() {
    if (MUT(MUT_NOHOST)) return true;
    return g_rec.hostCaps && (*g_rec.hostCaps & fp::kHostCapFramePacket) && g_hdr->hostOpen == 1;
}
// the host has finished frame f (hostFramesDone = f, or later; 0 alone is "nothing yet" unless the slot says so)
bool HostDone(W f) { const W done = g_hdr->hostFramesDone; return done >= f && (f != 0 || done != 0); }
bool SlotFree(W s, W frame) {
    if (MUT(MUT_SLOTBUSY)) return true;
    const fp::SlotHeader* sh = Slot(s);
    if (sh->state == 0) return true;            // never used, or the host set 0 after the frame's OP_FRAME_END
    if (sh->frame == frame) return false;
    return HostDone(sh->frame);                 // design rule: frame - 3 (the slot's last user) is done
}
bool HostCaughtUp() {                           // every slot written under the old tables is finished by the host
    if (MUT(MUT_TABLEWAIT)) return true;
    for (W s = 0; s < fp::kSlots; ++s) {
        const fp::SlotHeader* sh = Slot(s);
        if (sh->state != 0 && !HostDone(sh->frame)) return false;
    }
    return true;
}

// ------------------------------------------------------------------ generations
void RequestGen(W cause) { g_genReq.fetch_or(cause); }
W g_fullBy[3];                                  // GEN_FULL asked by: 0 = template groups, 1 = passes, 2 = mesh / material / element tables
void RequestFull(int by) { ++g_fullBy[by]; RequestGen(GEN_FULL); }
std::uint8_t* g_matSeen = nullptr;              // kMaxMaterials: frames a material was compared in (counted up to key_check)
W* g_matFrame = nullptr;                        // the last of them
// A material the host found different: 1 = its objects bring the whole upload range from now on and are compared until the host has seen the
// last object without it (frame g_matFullAt), then the DLL takes the mark off; 2 = done. Marked again in state 2: the old way until the host forgives.
std::uint8_t* g_matFull = nullptr;              // kMaxMaterials
W* g_matFullAt = nullptr;
// Material entries that name a dead id: no key uses them again; taken for a new material once the host is through with their last frame.
std::uint8_t* g_matDead = nullptr;              // kMaxMaterials
struct FreeMat { W idx, frame; };
FreeMat* g_matFree = nullptr;                   // kMaxMaterials, ring
W g_matFreeAt = 0, g_matFreeN = 0, g_matHashUsed = 0;
void ForgetFreeMats() { std::memset(g_matDead, 0, fp::kMaxMaterials); g_matFreeAt = g_matFreeN = g_matHashUsed = 0; }
void RestartTables() {
    ForgetFreeMats();
    std::memset(g_matSeen, 0, fp::kMaxMaterials);
    std::memset(g_matFull, 0, fp::kMaxMaterials);
    ++g_tableGen;
    g_hdr->meshCount = 0;
    g_hdr->materialCount = 0;
    for (W i = 0; i < fp::kMaxMaterials / 32; ++i) g_hdr->materialBad[i] = 0;
    g_hdr->generation = g_hdr->generation + 1;
    std::memset(g_meshHash, 0, kMeshHash * sizeof(W));
    std::memset(g_matHash, 0, kMatHash * sizeof(W));
    std::memset(g_elemHash, 0, kElemHash * sizeof(W));
    g_hdr->elemCount = 0;
    g_tableWait = 0;
    g_framesSinceGen = 0;
}
void ProcessGen() {                             // main thread, at a shadow entry
    const W c = g_genReq.exchange(0);
    if (!c) return;
    ++g_st.gens;
    for (int i = 0; i < 5; ++i) if (c & (1u << i)) ++g_st.genCause[i];
    if (!MUT(MUT_GEN)) {
        std::memset(g_keys, 0, sizeof(Key) * kKeys);
        std::memset(g_keyTag, 0, sizeof(W) * kKeys);
        std::memset(g_pass, 0, sizeof(PassInfo) * kPasses);
        std::memset(g_passHash, 0, kPassHash * sizeof(W));
        g_passUsed = 0;
        std::memset(g_groupHash, 0, kGroupHash * sizeof(GroupSlot));
        g_groupUsed = kPasses;
        std::memset(g_usedIds, 0, kIdBits / 8);
    }
    g_tableWait = 1;
    if (g_fr.decided && g_fr.reason == R_PACKET) g_fr.reason = R_GENWAIT;   // rest of this frame: old way
}

// ------------------------------------------------------------------ snapshots
struct SnapList {
    Snap* s; W n, max; int over;
    void add(W addr) { if (n >= max) { over = 1; return; } s[n].addr = addr; s[n].value = G(addr); ++n; }
};
bool SnapOk(const Snap* s, W n) {
    for (W i = 0; i < n; ++i) if (G(s[i].addr) != s[i].value) return false;
    return true;
}

// Every reason of a refused pass / section, the first 40 of each kind of object.
void LogRefused(const char* what, W at, W kind, std::uint64_t all) {
    static int left[2] = {40, 40};
    if (!all || left[what[0] == 'p'] <= 0) return;
    --left[what[0] == 'p'];
    char b[256]; int n = 0;
    for (int r = 0; r < R_COUNT && n < 220; ++r) if (all >> r & 1) n += std::snprintf(b + n, sizeof b - n, " %s", kReasonName[r]);
    FPLOG("frame_packet: %s %08X (kind %u) stays the old way:%s", what, at, kind, b);
}

// GUI / POST effects are drawn by the host's own code. Only the scene pass has any: what the other passes draw with such an effect
// name is a world mesh (map_textured = islands, harbours; A95 session: 2.6 M shadow draws went the old way for it).
bool EngineOp(W effect, W kind) { return g_rec.engineOp && kind == fp::PASS_SCNE && g_rec.engineOp(effect); }

// The pass part (once per pass per frame): pass fields, constant descriptors, shader natives, owner clip + textures.
void AnalyzePass(PassInfo& pi) {
    const W pass = pi.pass;
    SnapList sl{pi.snap, 0, kPassSnap, 0};
    W reason = 0; std::uint64_t all = 0;
    auto old = [&](W r) { if (!reason) reason = r; all |= 1ull << r; };
    for (W off : {pOwner, pRS, pSS, pTexEntries, pTexCount, pVS, pPS, pParams, pDescVS, pDescPS, pLightStage, pShadowStage}) sl.add(pass + off);
    if (G(pass + pParams)) old(R_PARAMS);                                   // apply_state.cpp:268 effect params (exe calls)
    const W mode = kKindMode[pi.kind];
    pi.scaleReg = pi.offsetReg = pi.visPS = pi.visVS = pi.lightCount = pi.lightData = pi.lightStage = kNone;
    pi.elemCap = pi.budgetAt = 0;
    pi.hiStages = pi.color = pi.noWorld = pi.clip = 0;
    pi.direct = kBindShaders;
    pi.fadeReg = kNone;
    pi.perObj = pi.leftLights = pi.gui = pi.nOwnTex = 0;
    pi.block[0] = pi.block[1] = pi.upload[0] = pi.upload[1] = Span{};
    const W dVS = G(pass + pDescVS), dPS = G(pass + pDescPS);
    pi.worldReg = 255;
    pi.worldRows = 3;
    pi.texMask = 0;
    pi.nMatTex = 0;
    if (!dVS || !dPS) old(R_CONSTS);
    else {
        for (W off : {8u, 0x20u, 0x30u, 0x34u, 0x3Cu, dUploadEnd}) sl.add(dVS + off);
        for (W off : {8u, 0x30u, 0x34u, dMask, dUploadEnd}) sl.add(dPS + off);
        pi.upload[0].Add(G(kRegStart), B8(dVS + dUploadEnd));
        pi.upload[1].Add(G(kRegStart), B8(dPS + dUploadEnd));
        if (const W ba = B8(dVS + dBonesA), bb = B8(dVS + dBonesB); ba != 255 || bb != 255) {
            // everything from the array to the end of the upload (registers past the object's bones included: the old way uploads them too)
            { pi.perObj = 1; pi.block[0].Add(ba < bb ? ba : bb, pi.upload[0].hi); }
        }
        if (const W inv = B8(dVS + dInverse); inv != 255) {
            const W rows = B8(dVS + dInvRows);
            if (rows < 2 || rows > 4 || inv + rows > 256) old(R_INVERSE);
            else { pi.perObj = 1; pi.block[0].Add(inv, inv + rows); }
        }
        if (const W f = B8(dPS + dFade); f != 255) { if (g_fade && f) pi.fadeReg = f; else old(R_CONSTS); }
        if (B8(dVS + dColor) != 255 || B8(dPS + dColor) != 255) pi.color = 1;   // material+38h: a template per material
        if (const W a = B8(dVS + dColor); a != 255) pi.block[0].Add(a, a + 1);
        if (const W a = B8(dPS + dColor); a != 255) pi.block[1].Add(a, a + 1);
        pi.visPS = B8(dPS + dScalar);                                       // cVisibility = entry+18h (apply_state.cpp run)
        pi.visVS = B8(dVS + dScalar);
        pi.lightCount = B8(dVS + dLightCount);
        pi.lightData = pi.lightCount != 255 ? B8(dVS + dLights) : 255u;     // without the count register the exe writes no lights
        // Light data without a light count (building / textured with instances, c77[8]): the exe never writes it for such a pass, but their
        // shaders read the last light: what earlier draws left in the mirror, as the old way uploads it.
        if (const W l = B8(dVS + dLights); pi.lightCount == 255 && l != 255) { pi.block[0].Add(l, l + 2 * 4); pi.leftLights = 1; }
        const W a = B8(dVS + dPairA), b = B8(dVS + dPairB);
        if (a != 255) {                                                     // cVtxElemScale / cVtxElemOffset: per mesh (Elems)
            if (b == 255 || b <= a) old(R_ELEMS);
            else { pi.scaleReg = a; pi.offsetReg = b; pi.elemCap = b - a; }
        }
        const W reg = B8(dVS + dWorld);
        // 3 or 4 registers: the game's effects declare cWorldMat[4]. Register 4 is (0, 0, 0, 1) for every affine world matrix: the
        // template has it, each object is checked (Affine), so the packet carries 3 rows.
        const W rows = B8(dVS + dWorldRows);
        if (reg == 255 && B8(dPS + dWorld) == 255) pi.noWorld = 1;          // nothing of the node's matrix is read (particles, sea, sky)
        else if (reg == 255 || rows < 3 || rows > 4 || reg + rows > 256 || B8(dPS + dWorld) != 255) old(R_WORLDLAYOUT);
        if (reason == R_WORLDLAYOUT || (all >> R_WORLDLAYOUT & 1)) { static int left = 24; if (left > 0) { --left; FPLOG("frame_packet: pass %08X (kind %u) world registers: vs %u rows %u, ps %u", pass, pi.kind, reg, rows, B8(dPS + dWorld)); } }
        pi.worldReg = reg;
        pi.worldRows = rows;
    }
    for (W off : {pVS, pPS}) if (const W sh = G(pass + off)) sl.add(sh + 8);   // shader natives (B21D10 / B21C20 read +8)
    const W owner = G(pass + pOwner);
    if (owner) {                                                            // bind_geometry.cpp:136-149: clip plane per effect
        sl.add(owner + oClipFlag);
        sl.add(owner + oClipDist + 4 * mode);
        if (B8(owner + oClipFlag) && static_cast<std::int32_t>(G(owner + oClipDist + 4 * mode)) > 0) pi.clip = 1;   // float > 0 (bits)
        if (EngineOp(owner, pi.kind)) old(R_R7GROUP);
        pi.gui = pi.kind == fp::PASS_SCNE && g_cfg.gui && g_rec.guiOp && g_rec.guiOp(owner) ? 1u : 0u;
        if (pi.elemCap) {                                                   // apply_state.cpp pairs(): number of elements the pass wants
            sl.add(owner + oBudget);
            if (const W bg = G(owner + oBudget)) { pi.budgetAt = bg + (mode == 2 ? bgB : bgA); sl.add(pi.budgetAt); }
        }
    }
    if (pi.elemCap && !pi.budgetAt) old(R_ELEMS);
    // textures (apply_state.cpp textures()): stages the pass binds
    const W count = G(pass + pTexCount), entries = G(pass + pTexEntries), mask = dPS ? G(dPS + dMask) : 0;
    if (count > kPassTex) old(R_BIG);
    W vertex = 16, pixel = 0;
    for (W i = 0; i < count && i < kPassTex; ++i) {
        const W e = entries + 8 * i;
        sl.add(e);
        sl.add(e + 4);
        if (!(mask & (1u << (i % 32))) && !B8(e + 4)) { ++pixel; continue; }
        const bool vtx = B8(e + 4) != 0;
        const W stage = vtx ? vertex++ : pixel++;
        if (vtx || stage >= kTexStages) {
            if (stage >= 20) old(R_TEXSTAGE);
            else pi.hiStages |= 1u << stage;                                // bound for real before every object: its pointer is not watched
            continue;
        }
        pi.texMask |= 1u << stage;
        pi.direct |= 1u << stage;
        W index = G(e);
        if (static_cast<std::int32_t>(index) < 0) {                        // owner texture
            index = ~index;
            W tex = 0;
            if (!owner) { old(R_MISSINGTEX); continue; }
            sl.add(owner + (oTexCount & ~3u));
            if (static_cast<std::int32_t>(index) < S16(owner + oTexCount)) {
                const W at = owner + oTex + 4 * index;
                tex = G(at);
                if (!pi.moving || !tex) sl.add(at);
                if (!pi.moving) pi.ownTex[pi.nOwnTex++] = Snap{at, tex};
            }
            if (!tex) old(R_MISSINGTEX);
        } else pi.matTex[pi.nMatTex++] = index;                             // material texture: key snapshot
    }
    const W shadowStage = G(pass + pShadowStage);
    if (shadowStage != 0xFFFFFFFFu) {
        pi.direct |= 1u << 30;
        if (shadowStage < kTexStages) pi.texMask |= 1u << shadowStage; else if (shadowStage < 20) pi.hiStages |= 1u << 30; else old(R_TEXSTAGE);
        const W mgr = G(kManager), holder = mgr ? G(mgr + mgShadowHolder) : 0;
        if (holder) sl.add(holder + holderTex); else old(R_MISSINGTEX);
    }
    const W lightStage = G(pass + pLightStage);                             // shadow texture of the node's light (LightTexture)
    if (lightStage != 0xFFFFFFFFu) {
        pi.direct |= 1u << 29;
        if (lightStage < kTexStages) { pi.texMask |= 1u << lightStage; pi.lightStage = lightStage; } else if (lightStage < 20) pi.hiStages |= 1u << 29; else old(R_TEXSTAGE);
    }
    if (sl.over) old(R_BIG);
    pi.snapN = sl.n;
    pi.reason = reason;
    LogRefused("pass", pass, pi.kind, all);
}

// Template group of a material with constants of its own (material variables, material colour): the old way writes the same values for
// every object of (pass, material), so one template per material has them. 0 = full.
W GroupOf(W pg, W mat) {
    for (W h = (mat * 0x9E3779B1u ^ pg * 0x85EBCA77u) >> 9, i = 0; i < kGroupHash; ++i) {
        GroupSlot& s = g_groupHash[(h + i) & (kGroupHash - 1)];
        if (s.id && (s.pg != pg || s.mat != mat)) continue;
        if (!s.id) {
            if (g_groupUsed >= kGroups) return 0;
            s = GroupSlot{pg, mat, g_groupUsed++};
        }
        return s.id;
    }
    return 0;
}

// The key part: section, streams, layout, index object, material (callback, special pass, variables, textures).
void AnalyzeKey(Key& k, const PassInfo& pi) {
    Snap local[kKeySnap];
    SnapList sl{local, 0, kKeySnap, 0};
    W reason = 0; std::uint64_t all = 0;
    auto old = [&](W r) { if (!reason) reason = r; all |= 1ull << r; };
    const W sec = k.sec;
    W perMat = pi.color;
    k.block[0] = pi.block[0]; k.block[1] = pi.block[1];
    for (W i = 0; i < 2 && i < G(sec + sStreamCount); ++i) if (const W s = G(sec + sStreams + 4 * i); s && G(s + stFlags) == kStreamDynFlags) k.dyn = 1;
    if (pi.gui) k.dyn = 1;                                                  // one section is drawn several times with other contents
    if (G(sec + sInstances)) { k.dyn = 1; }   // instanced: stream frequencies and all come from the real bind calls
    for (W off : {sStreamCount, sMaterial, sLayout, sIndexed & ~3u, sType}) sl.add(sec + off);
    if (!k.dyn) for (W off : {sInstances, sFirst, sVertices, sStart, sCount}) sl.add(sec + off);
    const std::int32_t n = static_cast<std::int32_t>(G(sec + sStreamCount));
    if (!n) old(R_EMPTY);                                     // bind_geometry.cpp: returns at once
    if (n <= 0 || n > 2) old(R_STREAMS);
    const W streams = n <= 0 ? 0u : n > 2 ? 2u : static_cast<W>(n);
    for (W i = 0; i < streams && !k.dyn; ++i) {                             // (dynamic: looked at for every object, DynMesh)
        sl.add(sec + sStreams + 4 * i);
        const W s = G(sec + sStreams + 4 * i);
        if (!s) { old(R_STREAMS); continue; }
        sl.add(s);                                                          // class (vtable)
        if (G(s) != kVtStream) old(R_STREAMS);
        for (W off : {0x5Cu, stFlags, stBaseVertex, stPairs, stLayout}) sl.add(s + off);       // offset (status, -1 = not ready), flags, base vertex
        if (G(s + 0x5C) == 0xFFFFFFFFu) old(!i && G(s) == kVtStream ? R_EMPTY : R_STREAMS);   // bind_geometry.cpp:118: no draw at all
        if (G(s + stFlags) == kStreamDynFlags) old(R_DYNAMIC);
    }
    if (const W layout = G(sec + sLayout)) { sl.add(layout); sl.add(layout + layStride); }
    if (k.idx && !k.dyn) sl.add(k.idx + iCount);
    const W mat = G(sec + sMaterial);
    if (!mat) old(R_CALLBACK);
    else {
        sl.add(mat + maCallback);
        if (G(mat + maCallback)) old(R_CALLBACK);
        sl.add(mat + maEffect);
        if (const W eff = G(mat + maEffect)) {
            sl.add(eff + oSpecialPass);
            if (G(eff + oSpecialPass) == pi.pass && !g_cfg.allowSpecial) old(R_SPECIAL);
            if (EngineOp(eff, pi.kind)) old(R_R7GROUP);
        }
        sl.add(mat + maVarCount);                                           // apply_state.cpp variables(): kind 2 registers
        const W vars = G(mat + maVarCount);
        if (vars > kMaxVars) old(R_BIG);
        for (W i = 0; i < vars && i < kMaxVars; ++i) {
            sl.add(mat + maVarList + 4 * i);
            const W var = G(mat + maVarList + 4 * i);
            if (!var) { old(R_CONSTS); continue; }
            const W at = 4 * kKindMode[pi.kind];
            sl.add(var + vaRegVS + at);
            sl.add(var + vaRegPS + at);
            if (static_cast<std::int32_t>(G(var + vaRegVS + at)) >= 0 || static_cast<std::int32_t>(G(var + vaRegPS + at)) >= 0) perMat = 1;
            sl.add(var + vaCount); sl.add(var + (vaMatrix & ~3u));
            const W regs = B8(var + vaMatrix) ? 4u : (G(var + vaCount) + 3) / 4;
            for (int f = 0; f < 2; ++f) {
                const W reg = G(var + (f ? vaRegPS : vaRegVS) + at);
                if (static_cast<std::int32_t>(reg) < 0) continue;
                if (reg >= 256 || regs > 256) old(R_CONSTS); else k.block[f].Add(reg, reg + regs < 256 ? reg + regs : 256);
            }
        }
        for (W j = 0; j < pi.nMatTex; ++j) {                                // apply_state.cpp:89-92
            const W index = pi.matTex[j];
            sl.add(mat + (maTexCount & ~3u));
            if (static_cast<std::int32_t>(index) < S16(mat + maTexCount)) sl.add(mat + maTex + 4 * index);
        }
    }
    k.grp = pi.pg;
    k.calc = (perMat || pi.perObj);
    if ((k.dyn || k.own) && pi.elemCap) { k.calc = 1; k.block[0].Add(pi.scaleReg, pi.offsetReg + pi.elemCap); }
    for (int f = 0; f < 2; ++f) k.block[f].Clip(pi.upload[f]);
    // the interface: a material sets only some of cClip / cAspectRatio / ..., its shaders read all of them: what earlier draws left
    if (k.full || pi.gui) for (int f = 0; f < 2; ++f) k.block[f] = pi.upload[f];
    if (perMat && pi.kind == fp::PASS_SHADOW && !(k.grp = GroupOf(pi.pg, mat))) { RequestFull(0); old(R_PASSFULL); }
    if (sl.over) old(R_BIG);
    k.snapOff = static_cast<W>(&k - g_keys) * kKeySnap;                     // the slot's own block
    if (sl.n) std::memcpy(g_keySnap + k.snapOff, local, sl.n * sizeof(Snap));
    k.snapN = static_cast<std::uint16_t>(sl.n);
    k.reason = static_cast<std::uint8_t>(reason);
    LogRefused("section", sec, pi.kind, all);
}

// cVtxElemScale / cVtxElemOffset of a section: what apply_state.cpp pairs() writes. false = it does not fit one ElemDesc.
bool Elems(W sec, const PassInfo& pi, fp::ElemDesc& e) {
    std::memset(&e, 0, sizeof e);
    if (!pi.elemCap) return true;
    W budget = G(pi.budgetAt), left = pi.elemCap, at = 0;
    const W streams = G(sec + sStreamCount);
    for (W i = 0; i < streams && i < 2 && left && budget; ++i) {
        const W s = G(sec + sStreams + 4 * i), data = G(s + stPairs), layout = G(s + stLayout);
        if (!layout) return false;
        const std::int32_t have = static_cast<std::int32_t>(G(layout + layCount));
        const W n = have <= 0 ? 0u : static_cast<W>(have) < pi.elemCap ? static_cast<W>(have) : pi.elemCap;
        if (at + n > pi.elemCap || at + n > fp::kElemPairs) return false;   // the exe would write into the next registers
        for (W j = 0; j < n; ++j, ++at) {
            if (data) { std::memcpy(e.scale[at], M(data + 32 * j), 16); std::memcpy(e.offset[at], M(data + 32 * j + 16), 16); }
            else { const W one[4] = {0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u}; std::memcpy(e.scale[at], one, 16); }   // scale 1, offset 0
        }
        budget -= n;                                                        // (the exe does not stop inside a stream: may wrap, as here)
        left -= n;
    }
    e.count = at;
    return true;
}
// Texture object at pass+78h: the shadow texture of the node's first light (apply_state.cpp run); false = a case not followed here.
// The light owner's getter A8FCF0 (class D5B5D8h) is replicated as in short_path.cpp LightTex.
bool LightTexture(W pass, W node, W& out) {
    const W root = node ? G(node + nLightRoot) : 0;
    if (!root) return false;
    const W head = G(root + lrHead);
    if (!head || G(head) == head) return false;
    const W light = G(G(head) + itLight);
    if (!light) return false;
    const W owner = G(light + lShadowOwner);
    if (!owner) { out = G(pass + pLightDefault); return true; }
    if (G(G(owner) + vtLightTex) != kFnLightTex) return false;
    const W g = G(kLightGlobal);
    if (!g) return false;
    out = B8(g + lgOn1) && B8(g + lgOn2) ? G(g + lgTex) : G(owner + loTex);
    return true;
}

// ------------------------------------------------------------------ pass groups and keys
PassInfo* PassOf(W pass, int kind, W& pg) {
    W h = ((pass + static_cast<W>(kind)) * 0x9E3779B1u) >> 8;
    for (W i = 0; i < kPassHash; ++i) {
        W& slot = g_passHash[(h + i) & (kPassHash - 1)];
        if (!slot) {
            if (g_passUsed >= kPasses) return nullptr;
            pg = g_passUsed++;
            slot = pg + 1;
            PassInfo& pi = g_pass[pg];
            std::memset(&pi, 0, sizeof pi);
            pi.pg = pg;
            pi.pass = pass;
            pi.kind = static_cast<W>(kind);
            pi.gen = 1;
            pi.checked = g_frameSerial;
            AnalyzePass(pi);
            return &pi;
        }
        if (g_pass[slot - 1].pass == pass && g_pass[slot - 1].kind == static_cast<W>(kind)) {
            pg = slot - 1;
            PassInfo& pi = g_pass[pg];
            if (pi.checked != g_frameSerial) {                              // once per frame (passes change only at effect load)
                pi.checked = g_frameSerial;
                if (!MUT(MUT_PASSSNAP) && !SnapOk(pi.snap, pi.snapN)) { AnalyzePass(pi); ++pi.gen; }
            } else if (pi.nOwnTex && !SnapOk(pi.ownTex, pi.nOwnTex)) { pi.moving = 1; AnalyzePass(pi); ++pi.gen; }
            return &pi;
        }
    }
    return nullptr;
}
// Fixed window of kProbe slots. A full window gives up the key that was not used for the longest time (bushes build new sections all
// the time, their keys never become ready); a key used in this frame stays.
Key* FindKey(W sec, W idx, W pg) {
    W h = (sec * 0x9E3779B1u) ^ (idx * 0x85EBCA77u) ^ (pg * 0xC2B2AE3Du);
    h ^= h >> 15;
    // The tags lie side by side (32 probes = 2-3 cache lines); the keys are 250 bytes each and the table runs full in busy scenes.
    const W tag = h | 1u;
    Key* spare = nullptr;
    for (int i = 0; i < kProbe; ++i) {
        const W at = (h + static_cast<W>(i)) & (kKeys - 1), t = g_keyTag[at];
        if (!t) { spare = &g_keys[at]; break; }
        Key& k = g_keys[at];
        if (t == tag && k.sec == sec && k.idx == idx && k.pg == pg) { k.used = g_frameSerial; return &k; }
    }
    if (!spare) for (int i = 0; i < kProbe; ++i) {                          // full: the one not used for the longest time
        Key& k = g_keys[(h + static_cast<W>(i)) & (kKeys - 1)];
        if ((k.used != g_frameSerial || MUT(MUT_EVICT)) && (!spare || k.used < spare->used)) spare = &k;
    }
    if (!spare) return nullptr;
    Key& k = *spare;
    if (k.sec) ++g_st.evicted;
    g_keyTag[spare - g_keys] = tag;
    std::memset(&k, 0, sizeof k);
    k.sec = sec; k.idx = idx; k.pg = pg; k.used = g_frameSerial;
    return &k;
}

// ------------------------------------------------------------------ mesh / material tables (append-only, deduplicated by content)
void ClearBad(W m);
template <class D, W kHash>
bool AddDesc(D d, D* tab, W* hash, volatile W& count, W cap, W& out, W reuse = ~0u) {
    constexpr int kWords = static_cast<int>(sizeof(D) / 4);
    W words[kWords];
    d.key = 0;
    std::memcpy(words, &d, sizeof d);
    const W key = HashWords(words, kWords);
    d.key = key;
    for (W i = 0; i < kHash; ++i) {
        W& slot = hash[(key + i) & (kHash - 1)];
        if (!slot) {
            const W n = reuse != ~0u ? reuse : count;
            if (n >= cap) return false;
            tab[n] = d;
            if (reuse == ~0u) count = n + 1;                                                  // after the entry: the host reads [0, count)
            slot = n + 1;
            out = n;
            return true;
        }
        if (!std::memcmp(&tab[slot - 1], &d, sizeof d)) { out = slot - 1; return true; }
    }
    return false;
}
bool AddMaterial(const fp::MaterialDesc& d, W& out) {
    if (g_matHashUsed > kMatHash / 4 * 3) {                                 // reused entries leave their old hash slot behind
        std::memset(g_matHash, 0, kMatHash * sizeof(W));
        g_matHashUsed = 0;
        for (W i = 0; i < g_hdr->materialCount; ++i) {
            if (g_matDead[i]) continue;
            W h = g_matTab[i].key;
            while (g_matHash[h & (kMatHash - 1)]) ++h;
            g_matHash[h & (kMatHash - 1)] = i + 1;
            ++g_matHashUsed;
        }
    }
    const FreeMat f = g_matFree[g_matFreeAt];
    const bool reuse = g_matFreeN && f.frame != g_fr.number && HostDone(f.frame);
    const W before = g_hdr->materialCount;
    if (!AddDesc<fp::MaterialDesc, kMatHash>(d, g_matTab, g_matHash, g_hdr->materialCount, fp::kMaxMaterials, out, reuse ? f.idx : ~0u)) return false;
    if (g_hdr->materialCount != before) ++g_matHashUsed;
    else if (reuse && out == f.idx) {                                       // (found entries are never dead ones)
        ++g_matHashUsed; ++g_st.matReused;
        g_matFreeAt = (g_matFreeAt + 1) % fp::kMaxMaterials; --g_matFreeN;
        g_matDead[out] = g_matSeen[out] = g_matFull[out] = 0;
        ClearBad(out);
    }
    return true;
}
bool AssignTables(Key& k) {
    W mi = 0, ma = 0;
    fp::ElemDesc e;
    k.mesh.elems = 0;
    if (k.dyn || k.own) {                                                   // the description travels with the object: one empty entry for all
        if (!AddDesc<fp::MeshDesc, kMeshHash>(fp::MeshDesc{}, g_meshTab, g_meshHash, g_hdr->meshCount, fp::kMaxMeshes, mi)) return false;
        if (!AddMaterial(k.mat, ma)) return false;
        k.meshIdx = mi; k.matIdx = ma; k.tableGen = g_tableGen;
        return true;
    }
    if (!Elems(k.sec, g_pass[k.pg], e)) return false;
    if (const PassInfo& pi = g_pass[k.pg]; pi.elemCap && e.count < pi.elemCap) {   // a VS that reads more elements than the mesh has: left-over registers
        k.block[0].Add(pi.scaleReg + e.count, pi.offsetReg + pi.elemCap);
        k.block[0].Clip(pi.upload[0]);
    }
    if (e.count && !MUT(MUT_ELEMS)) {
        W ei = 0;
        if (!AddDesc<fp::ElemDesc, kElemHash>(e, g_elemTab, g_elemHash, g_hdr->elemCount, fp::kMaxElems, ei)) return false;
        k.mesh.elems = ei + 1;
    }
    if (!AddDesc<fp::MeshDesc, kMeshHash>(k.mesh, g_meshTab, g_meshHash, g_hdr->meshCount, fp::kMaxMeshes, mi)) return false;
    if (!AddMaterial(k.mat, ma)) return false;
    k.meshIdx = mi; k.matIdx = ma; k.tableGen = g_tableGen;
    return true;
}
bool MaterialBad(W m) {
    if (MUT(MUT_MATBAD)) return false;
    return (g_hdr->materialBad[m >> 5] >> (m & 31)) & 1u;
}

void ClearBad(W m) { _InterlockedAnd(reinterpret_cast<volatile PacketWord*>(&g_hdr->materialBad[m >> 5]), static_cast<PacketWord>(~(1u << (m & 31)))); }   // LONG: 4 bytes (a long cleared the next 32 marks on Linux)

// ------------------------------------------------------------------ frame / slot
void DecideFrame() {
    g_fr.decided = 1;
    g_fr.number = g_rec.frame();
    g_fr.mode = g_framesSinceGen < static_cast<W>(g_cfg.checkFrames) ? fp::MODE_COMPARE : fp::MODE_NEW;   // of the passes with switch 1
    g_fr.reason = R_PACKET;
    if (!HostOk()) g_fr.reason = R_NOHOST;
    else if (!g_rec.ready()) g_fr.reason = R_NOREC;
    else if (g_tableWait) {
        if (HostCaughtUp()) RestartTables();
        else g_fr.reason = R_GENWAIT;
    }
    if (g_fr.reason == R_PACKET && AbOld()) g_fr.reason = R_AB;
}
// why no entry of the renderer may be taken over right now (0 = fine)
int Blocked() {
    if (g_rec.groupBusy && g_rec.groupBusy()) return R_GROUPBUSY;
    if (B8(kWorker)) return R_WORKER;
    const W mgr = G(kManager);
    if (mgr && B8(mgr + mgStats)) return R_STATS;                          // apply_state.cpp:333 statistics rows
    const W r = G(kRenderer);
    if (r && (G(r + rNoDraw) || B8(r + rNoDrawByte))) return R_NODRAW;
    return 0;
}
void OpenSlot() {
    const W s = g_fr.number % fp::kSlots;
    if (!SlotFree(s, g_fr.number)) { g_fr.open = -1; g_fr.openReason = R_SLOTBUSY; ++g_st.framesSlotBusy; return; }
    fp::SlotHeader* sh = Slot(s);
    sh->frame = g_fr.number;
    sh->objects = 0;
    sh->cameras = 0;
    sh->meshesTotal = g_hdr->meshCount;
    sh->materialsTotal = g_hdr->materialCount;
    sh->lights = 0;
    sh->consts = 0;
    sh->mode = g_fr.mode;
    sh->state = 1;
    const fp::FrameRec rec{s, g_fr.number};
    if (!g_rec.emit(fp::OP_FP_FRAME, &rec, sizeof rec)) { sh->state = 0; g_fr.open = -1; g_fr.openReason = R_NOREC; return; }
    g_fr.open = 1;
    g_fr.slot = s;
    g_fr.objects = 0;
    g_fr.cameras = 0;
    ++g_st.framesOpened;
}
W CameraIndex(W cam, int kind) {
    for (W i = 0; i < g_fr.cameras; ++i) if (g_fr.camPtr[i] == cam) return i;
    if (g_fr.cameras >= fp::kMaxCameras) return ~0u;
    const W i = g_fr.cameras++;
    g_fr.camPtr[i] = cam;
    fp::CameraDesc& c = Slot(g_fr.slot)->camera[i];
    c.pass = static_cast<W>(kind);
    c.cascade = i;                                     // order of first use in the frame
    c.rt = g_dev.rt0;
    c.ds = g_dev.ds;
    for (int j = 0; j < 4; ++j) c.vp[j] = g_dev.vp[j];
    Slot(g_fr.slot)->cameras = i + 1;
    return i;
}

// ------------------------------------------------------------------ learning (old way + device hooks)
int BuildDescs(const Obs& o, W dyn, W grp, const PassInfo& pi, fp::MeshDesc& md, fp::MaterialDesc& mm) {
    std::memset(&md, 0, sizeof md);
    std::memset(&mm, 0, sizeof mm);
    const DevState& d = o.dev;
    if ((d.freq[0] != 1 || d.freq[1] != 1) && !dyn) return R_INSTANCED;
    for (W i = 0; i < 2 && !dyn; ++i) {
        if (i >= o.nStreams) continue;
        if (!d.vb[i] || d.vb[i] >= kIdBits) return R_OBSBAD;
        if (Bit(g_dynIds, d.vb[i])) return R_DYNAMIC;
        md.vb[i] = d.vb[i]; md.vbOffset[i] = d.vbOff[i]; md.vbStride[i] = d.vbStride[i];
    }
    if (!d.decl || d.decl == kDeclFvf || d.decl >= kIdBits) return R_OBSBAD;
    if (!dyn) {
    md.decl = d.decl;
    md.prim = o.prim;
    if (o.indexed) {
        if (!d.ib || d.ib >= kIdBits) return R_OBSBAD;
        if (Bit(g_dynIds, d.ib)) return R_DYNAMIC;
        md.ib = d.ib;
        md.baseVertex = static_cast<std::int32_t>(o.bv);
        md.minIndex = o.mi;
        md.numVertices = o.nv;
    }
    md.startIndex = o.si;
    md.primCount = o.n;
    }
    if (d.vs >= kIdBits || d.ps >= kIdBits) return R_OBSBAD;
    mm.vs = d.vs;
    mm.ps = d.ps;
    for (W s = 0; s < kTexStages; ++s) {
        if (!((o.texMask >> s) & 1u)) continue;
        if (d.tex[s] >= kIdBits) return R_OBSBAD;
        mm.tex[s] = d.tex[s];
    }
    mm.passGroup = grp;
    mm.flags = static_cast<std::uint8_t>((pi.noWorld ? fp::MF_NO_WORLD : 0u) | fp::MF_SELF | (pi.worldRows == 4 && !pi.noWorld ? fp::MF_WORLD4 : 0u));
    mm.constStart = G(kRegStart);
    mm.fadeRegPS = pi.fadeReg != kNone ? pi.fadeReg : 0u;
    mm.worldReg = static_cast<std::uint8_t>(pi.worldReg);
    mm.scaleReg = static_cast<std::uint8_t>(pi.scaleReg);
    mm.offsetReg = static_cast<std::uint8_t>(pi.offsetReg);
    mm.lightCountReg = static_cast<std::uint8_t>(pi.lightCount);
    mm.lightDataReg = static_cast<std::uint8_t>(pi.lightData);
    mm.visRegPS = static_cast<std::uint8_t>(pi.visPS);
    mm.visRegVS = static_cast<std::uint8_t>(pi.visVS);
    return R_PACKET;
}
// ids a description names: a retire of one of them later makes the description new
void MarkUsed(const Obs& o, bool noMesh) {
    const DevState& d = o.dev;
    if (!noMesh) {
        for (W i = 0; i < 2 && i < o.nStreams; ++i) if (!Bit(g_dynIds, d.vb[i])) SetBit(g_usedIds, d.vb[i]);   // (a dynamic one is never in a description)
        if (o.indexed && !Bit(g_dynIds, d.ib)) SetBit(g_usedIds, d.ib);
        if (d.decl != kDeclFvf) SetBit(g_usedIds, d.decl);
    }
    SetBit(g_usedIds, d.vs);
    SetBit(g_usedIds, d.ps);
    for (W s = 0; s < kTexStages; ++s) if ((o.texMask >> s) & 1u) SetBit(g_usedIds, d.tex[s]);
}
// The key's description without an old-way draw: the exe's own calls bind the mesh, the shaders and the
// textures of this entry for real, g_dev has the ids. R_PACKET = k is ready.
int DynMesh(W entry, const Key& k, fp::MeshDesc& md);
int Direct(Key& k, const PassInfo& pi, W pass, W entry) {
    for (int turn = 0; turn < 2; ++turn) {
        W lightTex = 0;
        if (pi.lightStage != kNone && !LightTexture(pass, G(entry + eNode), lightTex)) return R_LIGHTTEX;
        fp::MeshDesc md, seen; fp::MaterialDesc mm;
        if (const int why = DynMesh(entry, k, md)) return why;
        g_state(pass, entry, pi.direct);
        Obs o{};
        o.dev = g_dev;
        o.nStreams = G(k.sec + sStreamCount);
        o.texMask = pi.texMask;
        o.indexed = md.ib != 0;
        o.prim = md.prim; o.bv = static_cast<W>(md.baseVertex); o.mi = md.minIndex; o.nv = md.numVertices; o.si = md.startIndex; o.n = md.primCount;
        const int r = BuildDescs(o, k.dyn, k.grp, pi, seen, mm);
        if (r == R_DYNAMIC && !k.dyn) {                 // a D3DUSAGE_DYNAMIC buffer: read for every object
            k.dyn = 1; k.own = 0;
            AnalyzeKey(k, pi);
            if (k.reason) return k.reason;
            continue;
        }
        if (r != R_PACKET) return r;
        if (fp::ElemDesc e; !k.dyn && !Elems(k.sec, pi, e)) { k.reason = R_ELEMS; return R_ELEMS; }
        MarkUsed(o, k.dyn);                             // (a young key sends its description again in the next frames)
        k.mesh = seen; k.mat = mm; k.lightTex = lightTex;
        k.state = KS_READY;
        k.tableGen = 0;
        k.uses = 0;
        ++g_st.learned;
        return R_PACKET;
    }
    return R_DYNAMIC;
}

// ------------------------------------------------------------------ extract
// Everything one object puts into the packet besides its mesh and material index.
struct Gathered { W rows[12]; fp::ObjExtra extra; W flags; W light[4], lights, block, indexed; };

void RowsOf(const W m[16], W rows[12]) {                // apply_state.cpp writeMatrix: register row i = column i of the matrix
    for (W i = 0; i < 3; ++i)
        for (W j = 0; j < 4; ++j) rows[4 * i + j] = MUT(MUT_WORLD) ? m[4 * i + j] : m[4 * j + i];
}
// cWorldMat row 4 = column 4 of the matrix = (0, 0, 0, 1), or the pass has no 4th row
bool Affine(const W m[16], const PassInfo& pi) {
    return pi.worldRows == 3 || MUT(MUT_AFFINE) || (!(m[3] << 1) && !(m[7] << 1) && !(m[11] << 1) && m[15] == 0x3F800000u);
}
// The node's point lights (apply_state.cpp run: n = min(count, 4), light+1ECh and light+184h). Each light once per frame in the slot.
int GatherLights(W node, Gathered& o) {
    const std::int32_t n = static_cast<std::int32_t>(G(node + nLights + 4));
    if (n < 0) return R_LIGHTTEX;
    o.lights = n < 4 ? static_cast<W>(n) : 4u;
    const W list = G(node + nLights);
    fp::SlotHeader* sh = Slot(g_fr.slot);
    auto* table = reinterpret_cast<fp::LightDesc*>(SoA(g_fr.slot, fp::SlotLayout::kLights));
    for (W i = 0; i < o.lights; ++i) {
        const W light = G(list + 4 * i);
        o.light[i] = light;
        fp::LightDesc d;
        std::memcpy(d.a, M(light + lA), 16);
        std::memcpy(d.b, M(light + lB), 16);
        W h = (light * 0x9E3779B1u) >> 12;
        for (;; ++h) {                                  // at most kMaxLights entries of this frame in kLightHash slots: always ends
            LightSlot& s = g_lightHash[h & (kLightHash - 1)];
            if (s.stamp == g_frameSerial && (s.light != light || std::memcmp(&table[s.index], &d, sizeof d))) continue;
            if (s.stamp != g_frameSerial) {
                if (sh->lights >= fp::kMaxLights) return R_SLOTFULL;
                s.light = light; s.stamp = g_frameSerial; s.index = sh->lights;
                table[s.index] = d;
                sh->lights = s.index + 1;
            }
            o.extra.light[i] = static_cast<std::uint16_t>(s.index + 1);
            break;
        }
    }
    if (!MUT(MUT_LIGHTS)) o.flags |= fp::OF_LIGHTS;
    return 0;
}
// The object's constant blocks: computed into the mirror by the old way's own code, copied from there. 0 = fine.
// Dynamic buffers: the old way's own bind calls, then what the device has now. The draw arguments as B43410 / B44750 compute them.
int DynMesh(W entry, const Key& k, fp::MeshDesc& md) {
    const W sec = k.sec, n = G(sec + sStreamCount);
    for (W i = 0; i < n; ++i) {
        const W s = G(sec + sStreams + 4 * i);
        if (!s || G(s) != kVtStream) return R_STREAMS;
        if (G(s + 0x5C) == 0xFFFFFFFFu) return !i ? R_EMPTY : R_STREAMS;
    }
    const bool indexed = k.idx && B8(sec + sIndexed);
    if ((!G(sec + sCount) || (indexed && !G(sec + sVertices)))) return R_EMPTY;   // B24010 / B21B40: no device call
    if (g_mesh(entry)) return R_EMPTY;    // fewer vertices in the stream than the section wants
    const DevState& d = g_dev;
    std::memset(&md, 0, sizeof md);
    for (W i = 0; i < n; ++i) {
        if (!d.vb[i]) return R_OBSBAD;
        md.vb[i] = d.vb[i]; md.vbOffset[i] = d.vbOff[i]; md.vbStride[i] = d.vbStride[i];
    }
    if (!d.decl || d.decl == kDeclFvf) return R_OBSBAD;
    md.decl = d.decl;
    md.prim = G(sec + sType);
    md.primCount = G(sec + sCount);
    const W base = G(G(sec + sStreams) + stBaseVertex);
    if (indexed) {
        if (!d.ib) return R_OBSBAD;
        md.ib = d.ib;
        md.baseVertex = static_cast<std::int32_t>(base);
        md.minIndex = G(sec + sFirst);
        md.numVertices = G(sec + sVertices);
        md.startIndex = G(sec + sStart) + G(k.idx + iCount);
    } else md.startIndex = G(sec + sFirst) + base;
    return md.primCount ? 0 : R_STREAMS;
}
int GatherBlocks(W pass, W entry, const Key& k, const Span (&block)[2], Gathered& o) {
    fp::MeshDesc md{};
    const bool carried = k.dyn || k.own;
    if (k.dyn) { if (const int why = DynMesh(entry, k, md)) return why; } else if (k.own) md = k.mesh;
    if (carried) o.indexed = md.ib != 0;
    if (k.calc) g_block(pass, entry, carried);
    fp::SlotHeader* sh = Slot(g_fr.slot);
    W need = 0;
    for (const Span& b : block) if (b.any()) need += 1u + b.hi - b.lo;
    if (carried) need += 6;
    if (!need) return 0;
    if (sh->consts + need > fp::kMaxConsts) return R_SLOTFULL;
    unsigned char* pool = reinterpret_cast<unsigned char*>(SoA(g_fr.slot, fp::SlotLayout::kPool));
    o.block = sh->consts + 1;
    if (carried) {
        const fp::ConstBlock b{0, 5, need > 6, 2};
        const W freq[4] = {k.dyn ? g_dev.freq[0] : 1u, k.dyn ? g_dev.freq[1] : 1u, 0, 0};
        std::memcpy(pool + 16 * sh->consts, &b, 16);
        std::memcpy(pool + 16 * (sh->consts + 1), &md, 64);
        std::memcpy(pool + 16 * (sh->consts + 5), freq, 16);
        sh->consts += 6;
    }
    for (W i = 0; i < 2; ++i) {
        if (!block[i].any()) continue;
        const fp::ConstBlock b{block[i].lo, static_cast<W>(block[i].hi - block[i].lo), !i && block[1].any(), i};
        std::memcpy(pool + 16 * sh->consts, &b, 16);
        std::memcpy(pool + 16 * (sh->consts + 1), M((i ? kPsMirror : kVsMirror) + 16 * b.reg), 16 * b.count);
        sh->consts += 1 + b.count;
    }
    return 0;
}
// returns its index in the slot
W Append(const Key& k, W flags, W order, const Gathered& o) {
    const W s = g_fr.slot, i = g_fr.objects++;
    SoA(s, fp::SlotLayout::kMesh)[i] = k.meshIdx;
    SoA(s, fp::SlotLayout::kMaterial)[i] = k.matIdx;
    SoA(s, fp::SlotLayout::kFlags)[i] = flags | o.flags | (k.mesh.ib || o.indexed ? fp::OF_INDEXED : 0u);
    SoA(s, fp::SlotLayout::kOrder)[i] = order;
    SoA(s, fp::SlotLayout::kBlock)[i] = o.block;
    std::memcpy(SoA(s, fp::SlotLayout::kRow0) + 4 * i, o.rows, 16);
    std::memcpy(SoA(s, fp::SlotLayout::kRow1) + 4 * i, o.rows + 4, 16);
    std::memcpy(SoA(s, fp::SlotLayout::kRow2) + 4 * i, o.rows + 8, 16);
    std::memcpy(SoA(s, fp::SlotLayout::kExtra) + 4 * i, &o.extra, 16);
    ++g_st.objects;
    return i;
}
// The entry was not bound: the constant mirrors get what Constants::run would have left there (later draws may read stale registers).
void Mirrors(const PassInfo& pi, const Key& k, const Gathered& o) {
    if (MUT(MUT_MIRROR)) return;
    const auto scalar = [](W at, W bits) { const W v[4] = {bits, 0, 0, 0}; std::memcpy(M(at), v, 16); };
    if (k.mesh.elems) {
        const fp::ElemDesc& e = g_elemTab[k.mesh.elems - 1];
        std::memcpy(M(kVsMirror + 16 * pi.scaleReg), e.scale, 16 * e.count);
        std::memcpy(M(kVsMirror + 16 * pi.offsetReg), e.offset, 16 * e.count);
    }
    if (!pi.noWorld) std::memcpy(M(kVsMirror + 16 * pi.worldReg), o.rows, 48);
    if (pi.worldRows == 4 && !pi.noWorld) { const W last[4] = {0, 0, 0, 0x3F800000u}; std::memcpy(M(kVsMirror + 16 * (pi.worldReg + 3)), last, 16); }
    W vis;
    std::memcpy(&vis, &o.extra.visibility, 4);
    if (pi.visVS != kNone) scalar(kVsMirror + 16 * pi.visVS, vis);
    if (pi.visPS != kNone) scalar(kPsMirror + 16 * pi.visPS, vis);
    if (pi.fadeReg != kNone) { W fade; std::memcpy(&fade, &o.extra.fade, 4); scalar(kPsMirror + 16 * pi.fadeReg, fade); }
    if (pi.lightCount == kNone) return;
    constexpr W kFloat[5] = {0, 0x3F800000u, 0x40000000u, 0x40400000u, 0x40800000u};   // 0..4 as float
    scalar(kVsMirror + 16 * pi.lightCount, kFloat[o.lights]);
    if (pi.lightData == kNone) return;
    for (W i = 0; i < o.lights; ++i) {
        std::memcpy(M(kVsMirror + 16 * (pi.lightData + 2 * i)), M(o.light[i] + lA), 16);
        std::memcpy(M(kVsMirror + 16 * (pi.lightData + 2 * i + 1)), M(o.light[i] + lB), 16);
    }
}

// What changed under a learned key: the first watched word that differs, counted by object and offset (log line "frame_packet changed").
constexpr int kStaleKinds = 7;
constexpr W kStaleWords = 80;
W g_staleAt[kStaleKinds][kStaleWords];
const char* const kStaleName[kStaleKinds] = {"pass", "section", "stream", "layout", "index", "material", "other"};
void NoteStale(Key& k, bool passChanged) {
    int kind = 0; W off = 0;
    if (passChanged) { if (k.tableGen == g_tableGen) g_matSeen[k.matIdx] = 0; }   // another shader description: compared again
    else {
        W at = 0;
        for (W i = 0; i < k.snapN && !at; ++i) if (const Snap& s = g_keySnap[k.snapOff + i]; G(s.addr) != s.value) at = s.addr;
        const auto in = [&](W base, W size) { off = at - base; return base && at >= base && off < size; };
        const W sec = k.sec, mat = G(sec + sMaterial), s0 = G(sec + sStreams), s1 = G(sec + sStreams + 4), lay = G(sec + sLayout);
        if (in(sec, 0x60)) kind = 1;
        else if (in(s0, 0x80) || (G(sec + sStreamCount) > 1 && in(s1, 0x80))) kind = 2;
        else if (in(lay, 0x100)) kind = 3;
        else if (in(k.idx, 0x40)) kind = 4;
        else if (in(mat, 0x110)) kind = 5;
        else { kind = 6; off = 0; }
        if ((kind >= 2 && kind <= 4) || (kind == 1 && off != sMaterial)) {   // the mesh: after the second time it is read from the device for every object
            k.age = 1;
            if (++k.moved >= 2) k.dyn = 1;
        }
    }
    ++g_staleAt[kind][off / 4 < kStaleWords ? off / 4 : kStaleWords - 1];
}
// Is the learned description still about the same data? Resets the key to "learn" when a watched word changed.
// Returns true when a key that had been observed was thrown away.
bool DeadMat(const Key& k) {
    if (Bit(g_deadIds, k.mat.vs) || Bit(g_deadIds, k.mat.ps)) return true;
    for (W t : k.mat.tex) if (t && Bit(g_deadIds, t)) return true;
    return false;
}
bool DeadMesh(const Key& k) {
    return !k.dyn && (Bit(g_deadIds, k.mesh.vb[0]) || Bit(g_deadIds, k.mesh.vb[1]) || Bit(g_deadIds, k.mesh.ib) || Bit(g_deadIds, k.mesh.decl));
}
// Some id of some description is gone since the last look at this key: one of its own?
bool Dead(Key& k) {
    const W now = static_cast<W>(g_deadEpoch);                              // before the bits: a retire sets its bit first
    if (k.deadAt == now) return false;
    k.deadAt = now;
    if (k.state != KS_READY) return false;
    const bool mat = DeadMat(k), mesh = DeadMesh(k);
    if (!mat && !mesh) return false;
    if (mesh) k.age = 1;
    if (mat && k.tableGen == g_tableGen && !g_matDead[k.matIdx] && g_matFreeN < fp::kMaxMaterials) {
        g_matDead[k.matIdx] = 1;
        g_matFree[(g_matFreeAt + g_matFreeN++) % fp::kMaxMaterials] = FreeMat{k.matIdx, g_fr.number};
    }
    ++g_st.deadKeys;
    return true;
}
bool Refresh(Key& k, const PassInfo& pi) {
    const bool dead = Dead(k);
    if (dead) k.state = KS_NEW;
    const W stamp = pi.kind == fp::PASS_SHADOW ? g_frameSerial : g_fr.stamp | 0x80000000u;   // shadow: 4 cascades, once per frame
    if (k.state != KS_NEW && k.passGen == pi.gen && k.checked == stamp && !pi.gui) return false;
    k.checked = stamp;
    bool stale = dead;
    if (k.state != KS_NEW && (k.passGen != pi.gen || (!MUT(MUT_SNAP) && !SnapOk(g_keySnap + k.snapOff, k.snapN)))) {
        stale = k.state == KS_READY;
        NoteStale(k, k.passGen != pi.gen);
        k.state = KS_NEW;
    }
    if (k.state == KS_NEW) {
        k.passGen = pi.gen;
        k.own = !k.dyn && k.age < kOldAge;
        AnalyzeKey(k, pi);
        k.state = KS_LEARN0;
    }
    return stale;
}
// [frame_packet] key_check: the host has compared this key in that many frames and has had the time to mark its material bad
std::uint8_t MatChecks() { return static_cast<std::uint8_t>(g_cfg.keyCheck < 200 ? g_cfg.keyCheck : 200); }
bool Verified(const Key& k) {
    if (MUT(MUT_KEYCHECK) || g_cfg.keyCheck <= 0 || (k.uses >= static_cast<W>(g_cfg.keyCheck) && HostDone(k.cmpFrame))) return true;
    // the same code describes every mesh, so a material the host has compared often enough (with any mesh) is enough
    return k.tableGen == g_tableGen && g_matSeen[k.matIdx] >= MatChecks() && HostDone(g_matFrame[k.matIdx]);
}
W Word104(W sec) { return G(G(sec + sMaterial) + maWord104); }

// ------------------------------------------------------------------ E2, compare: what the walk saw against what the cascades bind
W E2Hash(const Key* k, W node) { return (static_cast<W>(k - g_keys) * 0x9E3779B1u ^ node * 0x85EBCA77u) >> 7; }
void E2Note(const Key& k, W node, W mask, W obj) {
    const W i = obj - g_fr.e2First;
    g_e2Obj[i] = E2Obj{&k, node, static_cast<std::uint8_t>(mask), 0};
    for (W h = E2Hash(&k, node);; ++h) {
        E2Slot& s = g_e2Hash[h & (kE2Hash - 1)];
        if (s.stamp == g_frameSerial) continue;
        s.stamp = g_frameSerial; s.obj = i;
        return;
    }
}
void E2See(const Key& k, W node, int ci) {
    for (W h = E2Hash(&k, node);; ++h) {
        const E2Slot& s = g_e2Hash[h & (kE2Hash - 1)];
        if (s.stamp != g_frameSerial) { ++g_st.e2NotInWalk; return; }       // under a node the walk leaves to the old way, or just learned
        E2Obj& o = g_e2Obj[s.obj];
        if (o.key != &k || o.node != node || !((o.mask >> ci) & 1) || ((o.seen >> ci) & 1)) continue;
        o.seen = static_cast<std::uint8_t>(o.seen | 1 << ci);
        ++g_st.e2Seen;
        W m[16], rows[12];
        g_world(node, m);
        RowsOf(m, rows);
        const W at = g_fr.e2First + s.obj;
        if (std::memcmp(SoA(g_fr.slot, fp::SlotLayout::kRow0) + 4 * at, rows, 16) || std::memcmp(SoA(g_fr.slot, fp::SlotLayout::kRow1) + 4 * at, rows + 4, 16) ||
            std::memcmp(SoA(g_fr.slot, fp::SlotLayout::kRow2) + 4 * at, rows + 8, 16)) {
            if (++g_st.e2Bad <= 10) FPLOG("frame_packet E2: node %08X moved between the walk and the draw (cascade %d)", node, ci);
        }
        return;
    }
}
void E2Miss() {                                         // frame end: objects of the walk that no cascade bound
    for (W i = 0; i < g_fr.e2Count; ++i) {
        E2Obj& o = g_e2Obj[i];
        for (int c = 0; c < g_fr.e2N; ++c)
            if (((o.mask & ~o.seen) >> c) & 1 && g_fr.e2Bound[c] && ++g_st.e2Missing <= 10)
                FPLOG("frame_packet E2: node %08X section %08X is in the walk for cascade %d but was not drawn there", o.node, o.key->sec, c);
    }
}

// [frame_packet] cost
constexpr W kCostEvery = 61;
constexpr int kCostSteps = 8;
struct Cost {
    W turn; std::uint64_t sum[kCostSteps], n[kCostSteps];
    void Add(const std::uint64_t (&s)[kCostSteps]) { for (int i = 0; i < kCostSteps; ++i) if (s[i] && s[i] < 2000000u) { sum[i] += s[i]; ++n[i]; } }   // (a thread switch is no cost)
};
Cost g_cost{};
// row of (label, pass) in the statistics; the last row takes what does not fit
int LabelSlot(W text, W kind) {
    for (int i = 0; i < 23; ++i) {
        if (g_label[i].kind == kind && g_label[i].text == text) return i;
        if (!g_label[i].kind) { g_label[i].text = text; g_label[i].kind = kind; return i; }
    }
    return 23;
}
// ------------------------------------------------------------------ one entry of a packet pass
// ci: cascade of a frame with an E2 walk, else -1
// memory this entry needs soon, asked for together instead of one miss after the other (a hint: never faults, changes nothing)
inline void Ahead(W at) { _mm_prefetch(static_cast<const char*>(static_cast<const void*>(M(at))), _MM_HINT_T0); }
void BindEntry(int kind, W cam, int ci, W pass, W entry, W arg, OldWayFn oldWay) {
    auto old = [&](int r) { ++g_st.reason[kind][r]; oldWay(pass, entry, arg); };
    // [frame_packet] cost=1: ticks of the steps of one object in kCostEvery
    if (const W s = g_cfg.ahead ? G(entry + eSection) : 0) { Ahead(s); Ahead(s + 0x40); }
    if (const W n = g_cfg.ahead ? G(entry + eNode) : 0) { Ahead(n + nFlags); Ahead(n + nWorld); Ahead(n + nWorld + 0x3C); }
    const bool timed = g_cfg.cost > 0 && ++g_cost.turn % kCostEvery == 0;
    std::uint64_t last = timed ? __rdtsc() : 0, step[kCostSteps] = {};
    auto mark = [&](int i) { if (timed) { const std::uint64_t t = __rdtsc(); step[i] = t - last; last = t; } };
    const W mgr = G(kManager);
    // the job label: the shadow atlas only under its own (E2 counts on it). The others under any label ('POST' and one-character labels
    // draw with the scene camera too): the state is live, the template belongs to the run (camera, pass, label).
    const bool label = mgr && G(mgr + mgLabelLen) == 4 && G(mgr + mgLabelText) && G(G(mgr + mgLabelText)) == kKindLabel[kind];
    if (!label && kind == fp::PASS_SHADOW) return old(R_UNCERTAIN);
    const W order = MUT(MUT_ORDER) ? g_fr.order : g_fr.order++;   // mutation: only packet objects advance it
    if (g_genReq.load(std::memory_order_relaxed) && !g_fr.e2) ProcessGen();   // with a walk: its objects still refer to the tables, next frame
    if (!g_fr.decided) DecideFrame();
    if (g_fr.reason != R_PACKET && g_fr.reason != R_GENWAIT) return old(g_fr.reason);
    if (const int why = Blocked()) return old(why);
    // key
    const W sec = G(entry + eSection), mesh = G(entry + eMesh), idx = mesh ? G(mesh + mIndex) : 0, node = G(entry + eNode);
    W pg = 0;
    PassInfo* pi = PassOf(pass, kind, pg);
    if (!pi) { RequestFull(1); return old(R_PASSFULL); }
    if (pi->gui) { --g_st.draws[kind]; kind = fp::PASS_GUI; ++g_st.draws[kind]; }
    if (pi->reason) return old(static_cast<int>(pi->reason));
    Key* kp = sec ? FindKey(sec, idx, pg) : nullptr;
    if (!kp) return old(R_KEYFULL);
    Key& k = *kp;
    mark(0);
    if (const W mat = g_cfg.ahead ? G(sec + sMaterial) : 0) { Ahead(mat); Ahead(mat + maVarCount); Ahead(mat + maWord104); }
    if (k.ageFrame != g_frameSerial) {
        k.ageFrame = g_frameSerial;
        if (k.age < kOldAge && ++k.age == kOldAge && k.own) k.state = KS_NEW;   // not young any more: described again, for the mesh table
    }
    const bool stale = Refresh(k, *pi);
    // a material that differed once: its shaders and textures are read from the device for every object too
    const W uses = k.uses;
    const bool again = (k.full || pi->moving) && k.state == KS_READY;
    if (again) k.state = KS_LEARN0;
    mark(1);
    if (g_fr.e2 == WALK_COMPARE && ci >= 0 && !k.reason && k.state == KS_READY) E2See(k, node, ci);
    // the exe makes no draw call for this entry: nothing to put into the packet (compare: the old way runs and shows that)
    auto nothing = [&]() { if (g_cfg.Mode(kind) == fp::MODE_NEW) ++g_st.reason[kind][R_EMPTY]; else old(R_EMPTY); };
    if (k.reason == R_EMPTY) return nothing();
    if (k.reason) return old(k.reason);
    if (k.state != KS_READY) {
        if (g_fr.reason != R_PACKET) return old(g_fr.reason);
        const int why = Direct(k, *pi, pass, entry);
        if (why == R_EMPTY) return nothing();
        if (why) return old(why);
        if (stale) ++g_st.again;
        if (again) k.uses = uses;
    }
    // ready: into the packet (unless the frame or this object can't)
    if (g_fr.reason != R_PACKET) return old(g_fr.reason);
    if (k.tableGen != g_tableGen && !AssignTables(k)) { RequestFull(2); return old(R_TABLEFULL); }
    if (!g_fr.open) OpenSlot();
    if (g_fr.open < 0) return old(g_fr.openReason);
    if (g_fr.objects >= fp::kMaxObjects) return old(R_SLOTFULL);
    if (!node && (!pi->noWorld || pi->lightCount != kNone || pi->perObj || pi->hiStages >> 29)) return old(R_WORLDLAYOUT);
    const W c = CameraIndex(cam, kind);
    if (c == ~0u) return old(R_CAMFULL);
    const W word104 = Word104(sec), ti = c * kGroups + k.grp;
    // a template = an old-way draw: only for the cascades of the E2 walk, and for every run when the host has no live state (live_state=0)
    const bool fresh = g_templStamp[ti] != g_fr.stamp && !MUT(MUT_TEMPLATE);
    const E2Group& want = g_e2Group[k.grp];                // the walk promised the host a template of this group in this cascade
    const bool promised = fresh && ci >= 0 && g_fr.e2 == WALK_NEW && want.stamp == g_frameSerial && (want.cams >> ci & 1), templ = promised;
    if (promised && want.word104 != word104 && !MUT(MUT_E2WORD)) return old(R_RS);
    bool mend = false;                                      // a marked material whose objects now bring every register: compared, still a packet object
    if (MaterialBad(k.matIdx) && !promised) {
        k.uses = 0;
        g_matSeen[k.matIdx] = 0;
        std::uint8_t& full = g_matFull[k.matIdx];
        if (full == 2) return old(R_MATBAD);    // the host forgives after a while: compared again first
        if (!full) { full = 1; g_matFullAt[k.matIdx] = g_fr.number; ++g_st.mended; }
        else if (g_matFullAt[k.matIdx] != g_fr.number && HostDone(g_matFullAt[k.matIdx])) { ClearBad(k.matIdx); full = 2; }
        mend = true;
    }
    if (g_matFull[k.matIdx] && !k.full) { k.full = 1; k.block[0] = pi->upload[0]; k.block[1] = pi->upload[1]; }
    if (pi->lightStage != kNone) {
        W tex = 0;
        if (!LightTexture(pass, node, tex) || tex != k.lightTex) return old(R_LIGHTTEX);
    }
    mark(2);
    Gathered o{};
    const W vis = G(entry + eScalar), none = 0xBF800000u;   // -1
    if (!MUT(MUT_VIS)) std::memcpy(&o.extra.visibility, &vis, 4);
    std::memcpy(&o.extra.fade, &none, 4);
    if (pi->fadeReg != kNone) { const W f = g_fade(entry); std::memcpy(&o.extra.fade, &f, 4); }
    if (pi->lightCount != kNone) if (const int why = GatherLights(node, o)) return old(why);
    if (!pi->noWorld) {
        W m[16];
        g_world(node, m);                               // Constants::run WORLD op (node cache +F0h / flag 2 as the old way)
        if (!Affine(m, *pi)) return old(R_WORLDLAYOUT);
        RowsOf(m, o.rows);
    }
    const bool bad = promised && MaterialBad(k.matIdx);     // the old way draws it and the host takes the state from there
    const bool self = promised && !bad;                     // the host takes the state from the packet object: it carries every register of the upload
    if (k.calc || k.dyn || k.own || self || k.block[0].any() || k.block[1].any()) if (const int why = GatherBlocks(pass, entry, k, self ? pi->upload : k.block, o)) return why == R_EMPTY ? nothing() : old(why);
    mark(3);
    // the old way's state calls for this pass, now and for real: a change is a record, so the objects waiting in the pending range go out
    // before it, and this object's range finds its state on the host
    // A waiting range means: no record since the last packet object, so no device state (nor the renderer's copy of it) has changed.
    if ((!g_fr.pendCount || g_fr.statePass != pass || g_fr.stateWord != word104 || pi->hiStages)) {
        g_state(pass, entry, pi->hiStages);
        g_fr.statePass = pass; g_fr.stateWord = word104;
    }
    mark(4);
    if (MUT(MUT_ORDER)) ++g_fr.order;
    // mode of this object: switch 1 compares the first frames after a generation and the first uses of every key
    W mode = static_cast<W>(g_cfg.Mode(kind));
    if (mode == fp::MODE_NEW && (g_fr.mode == fp::MODE_COMPARE || (ci >= 0 && g_fr.e2 == WALK_COMPARE))) mode = fp::MODE_COMPARE;   // walk=2 compares with old draws
    if (mode == fp::MODE_NEW && (mend || !Verified(k))) mode = fp::MODE_COMPARE;
    if (mode == fp::MODE_COMPARE && k.uses < static_cast<W>(g_cfg.keyCheck > 0 ? g_cfg.keyCheck : 0) && (!k.uses || k.cmpFrame != g_fr.number)) {
        ++k.uses;
        k.cmpFrame = g_fr.number;
    }
    if (mode == fp::MODE_COMPARE && g_matSeen[k.matIdx] < MatChecks() && (!g_matSeen[k.matIdx] || g_matFrame[k.matIdx] != g_fr.number)) {
        ++g_matSeen[k.matIdx];
        g_matFrame[k.matIdx] = g_fr.number;
    }
    if (g_fr.pendCount && (g_fr.pendMode != mode || g_fr.pendKind != static_cast<W>(kind))) g_rec.flush();
    if (templ) { g_templStamp[ti] = g_fr.stamp; ++g_st.templates; if (promised) --g_fr.e2Out[ci]; }
    const bool byOld = mode == fp::MODE_COMPARE || bad;
    W flags = templ ? fp::OF_TEMPLATE | (byOld ? 0u : fp::OF_SELF) : 0u;
    if (!MUT(MUT_CAMERA)) flags |= (c << fp::OF_CASCADE_SHIFT) & fp::OF_CASCADE_MASK;
    const W i = Append(k, flags, order, o);
    if (!g_fr.pendCount) { g_fr.pendFirst = i; g_fr.pendMode = mode; g_fr.pendKind = static_cast<W>(kind); }
    ++g_fr.pendCount;
    g_pending = 1;
    ++g_st.reason[kind][R_PACKET];
    ++g_label[g_fr.runSlot].packet;
    mark(5);
    if (byOld && !MUT(MUT_MODE2SKIP)) {
        // the object's range goes into the ring now, right before this entry's old-way records (compare: one object per range)
        g_rec.flush();
        if (timed) last = __rdtsc();
        oldWay(pass, entry, arg);
        mark(7);
        if (timed) g_cost.Add(step);
        return;
    }
    Mirrors(*pi, k, o);                                 // MODE_NEW: the old way is skipped
    ++g_st.skipped;
    mark(6);
    if (timed) g_cost.Add(step);
}
}  // namespace

// ------------------------------------------------------------------ public
const char* ReasonName(int r) { return r >= 0 && r < R_COUNT ? kReasonName[r] : "?"; }
const Config& Cfg() { return g_cfg; }

bool Configure(const Config& c, void (*log)(const char*, ...)) {
    g_cfg = c;
    g_log = log;
    g_on = 0;
    if (!c.Any()) return true;
    if (!g_keys) {
        g_keys = new (std::nothrow) Key[kKeys];
        g_keyTag = new (std::nothrow) W[kKeys];
        g_keySnap = new (std::nothrow) Snap[kSnapPool];
        g_pass = new (std::nothrow) PassInfo[kPasses];
        g_passHash = new (std::nothrow) W[kPassHash];
        g_matSeen = new (std::nothrow) std::uint8_t[fp::kMaxMaterials];
        g_matFrame = new (std::nothrow) W[fp::kMaxMaterials];
        g_matFull = new (std::nothrow) std::uint8_t[fp::kMaxMaterials];
        g_matFullAt = new (std::nothrow) W[fp::kMaxMaterials];
        g_meshHash = new (std::nothrow) W[kMeshHash];
        g_matHash = new (std::nothrow) W[kMatHash];
        g_groupHash = new (std::nothrow) GroupSlot[kGroupHash];
        g_templStamp = new (std::nothrow) W[kTemplates];
        g_elemHash = new (std::nothrow) W[kElemHash];
        g_lightHash = new (std::nothrow) LightSlot[kLightHash];
        g_e2Group = new (std::nothrow) E2Group[kGroups];
        g_e2Obj = new (std::nothrow) E2Obj[fp::kMaxObjects];
        g_e2Hash = new (std::nothrow) E2Slot[kE2Hash];
        g_usedIds = new (std::nothrow) W[kIdBits / 32];
        g_dynIds = new (std::nothrow) W[kIdBits / 32];
        g_deadIds = new (std::nothrow) W[kIdBits / 32];
        g_matDead = new (std::nothrow) std::uint8_t[fp::kMaxMaterials];
        g_matFree = new (std::nothrow) FreeMat[fp::kMaxMaterials];
        if (!g_deadIds || !g_matDead || !g_matFree || !g_matSeen || !g_matFrame || !g_matFull || !g_matFullAt || !g_keys || !g_keyTag || !g_keySnap || !g_pass || !g_passHash || !g_meshHash || !g_matHash || !g_templStamp || !g_usedIds || !g_dynIds ||
            !g_groupHash || !g_elemHash || !g_lightHash || !g_e2Group || !g_e2Obj || !g_e2Hash)
            return false;
    }
    test::Reset();
    return true;
}
void SetHooks(WorldFn world, TidFn tid, std::uintptr_t guestBase) { g_world = world; g_tid = tid; g_base = guestBase; }

void SetStateHooks(StateFn state, FadeFn fade, BlockFn block, MeshFn mesh) { g_state = state; g_fade = fade; g_block = state ? block : nullptr; g_mesh = g_block ? mesh : nullptr; }
void SetTickRate(std::uint64_t (*ticksPerMs)()) { g_ticksPerMs = ticksPerMs; }

void Attach(unsigned char* mapping, W gamePid, const Recorder& rec) {
    if (!g_keys || !g_cfg.Any() || !g_mesh) return;   // (no hooks: every draw stays the old way)
    g_map = mapping;
    g_hdr = reinterpret_cast<fp::Header*>(mapping);
    g_meshTab = reinterpret_cast<fp::MeshDesc*>(mapping + fp::kMeshTableOffset);
    g_matTab = reinterpret_cast<fp::MaterialDesc*>(mapping + fp::kMaterialTableOffset);
    g_elemTab = reinterpret_cast<fp::ElemDesc*>(mapping + fp::kElemTableOffset);
    g_rec = rec;
    fp::Header& h = *g_hdr;
    h.magic = fp::kMagic; h.version = fp::kVersion; h.headerBytes = fp::kHeaderBytes; h.slotBytes = fp::SlotLayout::kBytes;
    h.maxObjects = fp::kMaxObjects; h.maxMeshes = fp::kMaxMeshes; h.maxMaterials = fp::kMaxMaterials; h.maxCameras = fp::kMaxCameras;
    h.gamePid = gamePid;
    h.mode = static_cast<W>(g_cfg.mode);
    h.checkFrames = static_cast<W>(g_cfg.checkFrames > 0 ? g_cfg.checkFrames : 0);
    h.meshCount = 0; h.materialCount = 0; h.elemCount = 0; h.staticCount = 0;
    h.generation = 1;
    g_track = 1;
    g_on = 1;
}

bool TakePending(FlushRec& out) {
    if (MUT(MUT_LATEFLUSH) && !g_inFrameEnd) return false;
    g_pending = 0;                                       // before the record: writing it calls Begin again
    if (!g_map) return false;
    if (const W n = g_fr.pendCount) {
        fp::RangeRec r;
        r.slot = g_fr.slot;
        r.first = g_fr.pendFirst;
        r.count = n;
        r.pass = static_cast<std::uint16_t>(g_fr.pendKind);
        r.mode = static_cast<std::uint16_t>(g_fr.pendMode);
        fp::SlotHeader* sh = Slot(g_fr.slot);            // before the record (x86 stores stay in order; Publish has a barrier)
        if (sh->objects < r.first + n) sh->objects = r.first + n;
        g_fr.pendCount = 0;
        ++g_st.ranges;
        out.op = fp::OP_FP_RANGE; out.bytes = sizeof r;
        std::memcpy(out.payload, &r, sizeof r);
        return true;
    }
    const int c = g_fr.e2Wait;
    g_fr.e2Wait = -1;
    if (c < 0 || !g_fr.e2 || g_fr.e2Sent[c]) return false;
    g_fr.e2Sent[c] = 1;
    if (g_fr.e2Out[c]) ++g_st.e2Late;                    // a promised template never came: the host counts the objects it can't draw
    ++g_st.e2Ranges;
    fp::CascadeRec r;
    r.slot = g_fr.slot; r.first = g_fr.e2First; r.count = g_fr.e2Count;
    r.camera = static_cast<std::uint16_t>(c);
    r.mode = static_cast<std::uint16_t>(g_fr.e2 == WALK_NEW ? fp::MODE_NEW : fp::MODE_COMPARE);
    out.op = fp::OP_FP_CASCADE; out.bytes = sizeof r;
    std::memcpy(out.payload, &r, sizeof r);
    return true;
}

void OnDevReset() {
    std::memset(&g_dev, 0, sizeof g_dev);
    g_dev.freq[0] = g_dev.freq[1] = 1;
}
void NoteDynamic(W id) { if (g_dynIds) SetBit(g_dynIds, id); }
void OnRetire(W id) {
    if (!g_usedIds || MUT(MUT_RETIRE)) return;
    if (g_cfg.genOnNative) { RequestGen(GEN_NATIVE); return; }
    if (id >= kIdBits) return;
    _InterlockedOr(reinterpret_cast<volatile PacketWord*>(&g_deadIds[id >> 5]), static_cast<PacketWord>(1u << (id & 31)));
    if (Bit(g_usedIds, id)) _InterlockedIncrement(&g_deadEpoch);
}
void NewGeneration(W cause) { if (g_keys) RequestGen(cause); }

void OnFrameStart() { if (g_cfg.abFrames > 0) g_ab.frameStart = __rdtsc(); }

void OnFrameEnd() {
    if (!g_map) return;
    const std::uint64_t now = g_cfg.abFrames > 0 ? __rdtsc() : 0;
    if (g_tid) g_mainTid = g_tid();
    if (g_cfg.abFrames > 0) AbRunEnd();
    if (g_fr.e2) {
        const int c = g_fr.e2Run;
        if (c >= 0 && g_fr.e2Objs[c] && !g_fr.e2Sent[c]) { g_fr.e2Wait = c; g_pending = 1; }
    }
    if (g_pending && g_rec.flush) { g_inFrameEnd = 1; g_rec.flush(); g_inFrameEnd = 0; }
    if (g_fr.e2 == WALK_COMPARE) E2Miss();
    if (g_fr.open == 1) {
        fp::SlotHeader* sh = Slot(g_fr.slot);
        sh->objects = g_fr.objects;
        if (g_fr.objects > g_st.peakObjects) g_st.peakObjects = g_fr.objects;
        if (sh->consts > g_st.peakConsts) g_st.peakConsts = sh->consts;
        if (sh->lights > g_st.peakLights) g_st.peakLights = sh->lights;
        sh->meshesTotal = g_hdr->meshCount;
        sh->materialsTotal = g_hdr->materialCount;
        sh->state = 2;                                   // complete (after its last range)
    }
    if (g_cfg.abFrames > 0) {
        const bool old = AbOld();
        const int at = static_cast<int>(g_st.frames % static_cast<std::uint64_t>(g_cfg.abFrames));
        ++g_ab.frames[old ? 0 : 1];
        if (g_ab.frameStart && at >= kAbSettle && g_fr.draws >= kAbDraws && g_ab.n < kAbMax) g_ab.frameTicks[g_ab.n++] = now - g_ab.frameStart;
        g_ab.frameStart = 0;
        if (at == g_cfg.abFrames - 1) AbEndBlock(old);
    }
    ++g_st.frames;
    ++g_framesSinceGen;
    ++g_frameSerial;
    std::memset(&g_fr, 0, sizeof g_fr);
    g_fr.e2Run = g_fr.e2Wait = -1;
    g_fr.stamp = ++g_stampAll & 0x7FFFFFFFu;
    if (g_cfg.logEvery > 0 && g_st.frames % static_cast<std::uint64_t>(g_cfg.logEvery) == 0) LogStats(false);
}

void Bind(W pass, W entry, W arg, OldWayFn oldWay) {
    // the pass: render mode of the camera [[entry+10h]+198h] AND the manager's job label (checked in BindEntry), as sp::Classify
    const W cam = G(entry + eView);
    const int kind = cam ? KindOfMode(G(cam + vMode)) : 0;
    if (!kind || !g_cfg.Mode(kind)) { oldWay(pass, entry, arg); return; }
    const W tid = g_tid();
    if ((tid != g_mainTid || !tid) && !MUT(MUT_THREAD)) { g_st.otherThread.fetch_add(1, std::memory_order_relaxed); oldWay(pass, entry, arg); return; }
    ++g_st.draws[kind];
    ++g_fr.draws;
    int ci = -1;
    if (g_fr.e2 && kind == fp::PASS_SHADOW) for (int c = 0; c < g_fr.e2N; ++c) if (g_fr.camPtr[c] == cam) ci = c;
    W text = 0;                                         // job label: first 4 characters, or the length of a shorter one
    if (kind != fp::PASS_SHADOW) if (const W mgr = G(kManager)) {
        const W len = G(mgr + mgLabelLen), at = G(mgr + mgLabelText);
        text = !at || !len ? 0 : len >= 4 ? G(at) : B8(at) | (len >= 2 ? B8(at + 1) << 8 : 0) | (len >= 3 ? B8(at + 2) << 16 : 0);
    }
    if (cam != g_fr.runCam || kind != g_fr.runKind || text != g_fr.runLabel) {   // a new run: the state templates of earlier runs don't count
        if (g_cfg.abFrames > 0) AbRunEnd();
        const int c = g_fr.e2Run;                       // E2: the cascade before this one is complete
        if (c >= 0 && g_fr.e2Objs[c] && !g_fr.e2Sent[c]) { g_fr.e2Wait = c; g_rec.flush(); }
        g_fr.e2Run = ci;
        g_fr.runCam = cam;
        g_fr.runLabel = text;
        g_fr.runSlot = LabelSlot(text, static_cast<W>(kind));
        g_fr.runKind = kind;
        g_fr.stamp = ++g_stampAll & 0x7FFFFFFFu;
        if (g_cfg.abFrames > 0) g_ab.runFrom = __rdtsc();
    }
    if (ci >= 0) {                                      // the cascade goes on: its range waits behind this entry
        ++g_fr.e2Bound[ci];
        g_fr.e2Wait = -1;
        g_pending = g_fr.pendCount ? 1u : 0u;
    }
    ++g_label[g_fr.runSlot].draws;
    BindEntry(kind, cam, ci, pass, entry, arg, oldWay);
    if (ci >= 0 && g_fr.e2Objs[ci] && !g_fr.e2Sent[ci] && (!g_fr.e2Out[ci] || MUT(MUT_E2EARLY))) {
        g_fr.e2Wait = ci;                               // goes out before the first record that is not one of this cascade's entries
        g_pending = 1;
    }
    if (g_cfg.abFrames > 0) g_ab.runTo = __rdtsc();
}

// ------------------------------------------------------------------ E2
int WalkBegin(const W* cams, int n) {
    if (!g_on || !g_cfg.walk || !g_cfg.mode || n < 1 || n > 4) return WALK_OFF;
    const W tid = g_tid();
    if (!tid || tid != g_mainTid || g_fr.e2 || g_fr.objects || g_fr.cameras) return WALK_OFF;
    if (g_genReq.load(std::memory_order_relaxed)) ProcessGen();
    if (!g_fr.decided) DecideFrame();
    if (g_fr.reason != R_PACKET || Blocked()) return WALK_OFF;
    if (!g_fr.open) OpenSlot();
    if (g_fr.open < 0) return WALK_OFF;
    for (int i = 0; i < n; ++i) CameraIndex(cams[i], fp::PASS_SHADOW);      // cascade i = camera i of the slot = bit i of the masks
    if (g_fr.cameras != static_cast<W>(n)) return WALK_OFF;                 // the same camera twice
    const bool compare = g_cfg.walk == WALK_COMPARE || g_cfg.mode == fp::MODE_COMPARE || g_fr.mode == fp::MODE_COMPARE;
    g_fr.e2 = compare ? WALK_COMPARE : WALK_NEW;
    g_fr.e2N = n;
    g_fr.e2First = g_fr.objects;
    ++g_st.e2Frames;
    return g_fr.e2;
}

W WalkObject(W pass, W sec, W idx, W node, const W* world, W mask) {
    W pg = 0;
    PassInfo* pi = PassOf(pass, fp::PASS_SHADOW, pg);
    if (!pi || pi->reason || pi->visPS != kNone || pi->visVS != kNone || pi->lightCount != kNone || pi->fadeReg != kNone || pi->noWorld || pi->perObj || pi->leftLights || pi->clip || pi->hiStages || pi->moving) return 0;   // (atlas shaders read none of these)
    Key* kp = FindKey(sec, idx, pg);
    if (!kp) return 0;
    Key& k = *kp;
    Refresh(k, *pi);
    if (k.reason || k.dyn || k.own || k.state != KS_READY) return 0;
    if (!Affine(world, *pi)) return 0;
    const bool take = g_fr.e2 == WALK_NEW;
    if (take && !Verified(k)) return 0;
    if (k.tableGen != g_tableGen && !AssignTables(k)) { RequestFull(2); return 0; }
    if (MaterialBad(k.matIdx) || g_matFull[k.matIdx] || g_fr.objects >= fp::kMaxObjects) return 0;
    if (pi->lightStage != kNone) {
        W tex = 0;
        if (!LightTexture(pi->pass, node, tex) || tex != k.lightTex) return 0;
    }
    if (take) {
        // The host draws with the state of one old-way draw per cascade and pass group: the first object of a group goes the old way.
        const W word104 = Word104(sec);
        E2Group& t = g_e2Group[k.grp];
        if (t.stamp != g_frameSerial) t = E2Group{g_frameSerial, 0, word104};
        if (t.word104 != word104 && !MUT(MUT_E2WORD)) return 0;
        const W first = MUT(MUT_E2TEMPL) ? 0u : mask & ~t.cams;
        t.cams |= first;
        for (int c = 0; c < g_fr.e2N; ++c) if (first >> c & 1) ++g_fr.e2Out[c];
        mask &= ~first;
        if (!mask) return 0;
    }
    Gathered o{};
    const W one = 0x3F800000u, none = 0xBF800000u;
    std::memcpy(&o.extra.visibility, &one, 4);
    std::memcpy(&o.extra.fade, &none, 4);
    RowsOf(world, o.rows);
    const W bits = MUT(MUT_E2MASK) ? 15u : mask;
    const W i = Append(k, fp::OF_MULTI | bits << fp::OF_MASK_SHIFT, g_fr.e2Count, o);
    ++g_fr.e2Count;
    ++g_st.e2Objects;
    for (int c = 0; c < g_fr.e2N; ++c) if (mask >> c & 1) { ++g_fr.e2Objs[c]; ++g_st.e2Cascades; ++g_fr.draws; }
    if (!take) { E2Note(k, node, mask, i); return 0; }
    return mask;
}

void WalkEnd() {
    if (g_fr.e2) Slot(g_fr.slot)->objects = g_fr.objects;                   // complete before the first OP_FP_CASCADE
}
W FrameSerial() { return g_frameSerial; }
std::uint64_t LearnedTotal() { return g_st.learned; }   // hitch_1412: read only
void WalkTicks(std::uint64_t ticks) { if (g_cfg.abFrames > 0) g_ab.walk[AbOld() ? 0 : 1] += ticks; }

// ------------------------------------------------------------------ log
void LogStats(bool atExit) {
    if (!g_log || !g_keys || !g_cfg.Any()) return;
    using ull = unsigned long long;
    char line[2048];
    const auto size = static_cast<int>(sizeof line);
    for (int kind = 1; kind < kPassKinds; ++kind) {
        if (!g_cfg.Mode(kind)) continue;
        const std::uint64_t* why = g_st.reason[kind];
        const std::uint64_t walked = kind == fp::PASS_SHADOW && g_cfg.walk == WALK_NEW && g_cfg.mode == fp::MODE_NEW ? g_st.e2Cascades : 0;
        // entries for which the exe makes no draw call are no draws;
        // draws of GUI / POST effects ([r7] gui, post) are engine ops: the host draws them with its own code, they are no draws of this pass
        const std::uint64_t all = g_st.draws[kind] + walked - why[R_R7GROUP] - why[R_EMPTY], d = all ? all : 1;
        const auto pm = static_cast<unsigned>((why[R_PACKET] + walked) * 1000 / d);   // per mille (integers only)
        int len = std::snprintf(line, sizeof line, "frame_packet %s%s: mode %d frames %llu, draws %llu, packet %llu (%u.%u %%), old-way by reason:", kKindName[kind],
            atExit ? " (exit)" : "", g_cfg.Mode(kind), ull(g_st.frames), ull(all), ull(why[R_PACKET] + walked), pm / 10, pm % 10);
        for (int r = 1; r < R_COUNT && len < size - 64; ++r) if (why[r]) len += std::snprintf(line + len, sizeof line - len, " %s=%llu", kReasonName[r], ull(why[r]));
        if (g_hdr && len < size - 160)
            std::snprintf(line + len, sizeof line - len, " | host: compared equal %u, bad %u, drawn from the packet %u, not drawn %u",
                g_hdr->passMatched[kind], g_hdr->passBad[kind], g_hdr->passNew[kind], g_hdr->passNotDrawn[kind]);
        g_log("%s", line);
    }
    {
        int at = std::snprintf(line, sizeof line, "frame_packet labels%s (pass:label packet / draws):", atExit ? " (exit)" : "");
        for (const LabelRow& l : g_label) {
            if (!l.draws || at >= size - 80) continue;
            char t[5] = {};
            for (int i = 0; i < 4; ++i) { const char ch = static_cast<char>(l.text >> (8 * i)); t[i] = ch >= ' ' && ch < 127 ? ch : ch ? '?' : 0; }
            at += std::snprintf(line + at, sizeof line - at, " %s:'%s'[%X] %llu / %llu", kKindName[l.kind < kPassKinds ? l.kind : 0], t, l.text, ull(l.packet), ull(l.draws));
        }
        g_log("%s", line);
    }
    int len = std::snprintf(line, sizeof line,
        "frame_packet%s: frames %llu, old way skipped %llu, templates %llu, ranges %llu, slots busy %llu opened %llu, generations %llu (reset %llu mission %llu "
        "native %llu full %llu; full: groups %u passes %u tables %u), keys learned %llu given up %llu, other thread %llu",
        atExit ? " (exit)" : "", ull(g_st.frames), ull(g_st.skipped), ull(g_st.templates), ull(g_st.ranges), ull(g_st.framesSlotBusy), ull(g_st.framesOpened),
        ull(g_st.gens), ull(g_st.genCause[0]), ull(g_st.genCause[1]), ull(g_st.genCause[2]), ull(g_st.genCause[3]), g_fullBy[0], g_fullBy[1], g_fullBy[2], ull(g_st.learned), ull(g_st.evicted),
        ull(g_st.otherThread.load()));
    if (g_hdr && len < size - 400) {
        const fp::Header& h = *g_hdr;
        std::snprintf(line + len, sizeof line - len,
            " | host: open %u cmp frames %u draws %u matched %u bad %u (mesh %u, args %u, world %u, order %u, const %u, shader %u) missing %u extra %u,"
            " new draws %u, no-template %u, tables mesh %u material %u elems %u gen %u",
            h.hostOpen, h.cmpFrames, h.cmpDraws, h.cmpMatched, h.cmpBad, h.cmpBadMesh, h.cmpBadArgs, h.cmpBadWorld, h.cmpBadOrder, h.cmpBadConst,
            h.cmpBadShader, h.cmpMissing, h.cmpExtra, h.newDraws, h.newNoTemplate, h.meshCount, h.materialCount, h.elemCount, h.generation);
    }
    g_log("%s", line);
    {
        int at = std::snprintf(line, sizeof line, "frame_packet changed%s: described %llu (again %llu), materials mended %llu, ids gone %u: keys described again %llu, material entries used again %llu; most in one frame: objects %llu of %u, constants %llu of %u, lights %llu of %u; words that changed:", atExit ? " (exit)" : "", ull(g_st.learned),
            ull(g_st.again), ull(g_st.mended), static_cast<unsigned>(g_deadEpoch - 1), ull(g_st.deadKeys), ull(g_st.matReused), ull(g_st.peakObjects), fp::kMaxObjects, ull(g_st.peakConsts), fp::kMaxConsts, ull(g_st.peakLights), fp::kMaxLights);
        W done[kStaleKinds][(kStaleWords + 31) / 32] = {};
        for (int top = 0; top < 14; ++top) {
            int bk = -1; W bw = 0, best = 0;
            for (int i = 0; i < kStaleKinds; ++i) for (W w = 0; w < kStaleWords; ++w) if (g_staleAt[i][w] > best && !(done[i][w >> 5] >> (w & 31) & 1u)) { best = g_staleAt[i][w]; bk = i; bw = w; }
            if (bk < 0) break;
            done[bk][bw >> 5] |= 1u << (bw & 31);
            at += std::snprintf(line + at, sizeof line - at, " %s+%Xh=%u", kStaleName[bk], 4 * bw, best);
        }
        g_log("%s", line);
    }
    if (g_cfg.cost > 0) {
        static const char* const kStep[kCostSteps] = {"lookup", "watch", "checks", "gather", "state", "append", "mirrors", "| OLD WAY"};
        int at = std::snprintf(line, sizeof line, "frame_packet cost%s (ticks of one object, 1 in %u sampled):", atExit ? " (exit)" : "", kCostEvery);
        for (int i = 0; i < kCostSteps; ++i) at += std::snprintf(line + at, sizeof line - at, " %s %llu (n %llu)", kStep[i], ull(g_cost.n[i] ? g_cost.sum[i] / g_cost.n[i] : 0), ull(g_cost.n[i]));
        g_log("%s", line);
    }
    if (g_cfg.walk)
        g_log("frame_packet E2 (walk %d): frames %llu, objects %llu for %llu cascade draws, ranges %llu (late %llu) | compare: seen %llu, moved %llu, missing %llu, "
              "bound but not from the walk %llu | host: compared %u bad %u, drawn %u, not drawn %u", g_cfg.walk, ull(g_st.e2Frames), ull(g_st.e2Objects),
              ull(g_st.e2Cascades), ull(g_st.e2Ranges), ull(g_st.e2Late), ull(g_st.e2Seen), ull(g_st.e2Bad), ull(g_st.e2Missing), ull(g_st.e2NotInWalk),
              g_hdr ? g_hdr->e2Cmp : 0, g_hdr ? g_hdr->e2CmpBad : 0, g_hdr ? g_hdr->e2Draws : 0, g_hdr ? g_hdr->e2NotDrawn : 0);
    if (atExit) {
        const W bad = g_hdr ? g_hdr->cmpBad + g_hdr->cmpMissing + g_hdr->cmpExtra + g_hdr->newNoTemplate : 0;
        const W walk = static_cast<W>(g_st.e2Bad + g_st.e2Missing) + (g_hdr ? g_hdr->e2CmpBad + g_hdr->e2NotDrawn : 0);
        g_log("BSPCHECK fp_shadow_bad=%u fp_walk_bad=%u fp_packet_draws=%llu (host cmpBad + cmpMissing + cmpExtra + newNoTemplate; walk: moved + missing + host; "
              "shadow %d drsh %d scne %d refl %d walk %d, %s)", bad, walk, ull(g_st.skipped + g_st.e2Cascades), g_cfg.mode, g_cfg.drsh, g_cfg.scne, g_cfg.refl, g_cfg.walk,
              g_hdr ? (g_hdr->hostOpen == 1 ? "host opened the packet" : "host never opened the packet") : "no packet memory");
    }
}

// ------------------------------------------------------------------ test interface
namespace test {
#ifdef FPK_MUTATIONS
int g_mutation = 0;
int MutationCount() { return MUT_COUNT_; }
const char* MutationName(int m) { return m >= 0 && m < MUT_COUNT_ ? kMutName[m] : "?"; }
#endif
Counts Get() {
    Counts c{};
    for (auto d : g_st.draws) c.draws += d;
    c.objects = g_st.objects; c.skipped = g_st.skipped; c.templates = g_st.templates; c.ranges = g_st.ranges;
    c.frames = g_st.frames; c.framesOpened = g_st.framesOpened; c.framesSlotBusy = g_st.framesSlotBusy; c.gens = g_st.gens;
    c.learned = g_st.learned; c.otherThread = g_st.otherThread.load();
    for (int k = 0; k < kPassKinds; ++k) for (int r = 0; r < R_COUNT; ++r) c.reason[r] += g_st.reason[k][r];
    c.e2Objects = g_st.e2Objects; c.e2Cascades = g_st.e2Cascades; c.e2Ranges = g_st.e2Ranges; c.e2Seen = g_st.e2Seen;
    c.e2Bad = g_st.e2Bad; c.e2Missing = g_st.e2Missing; c.e2NotInWalk = g_st.e2NotInWalk; c.e2Late = g_st.e2Late;
    return c;
}
W TableGeneration() { return g_tableGen; }
void Reset() {
    if (!g_keys) return;
    std::memset(g_keys, 0, sizeof(Key) * kKeys);
    std::memset(g_keyTag, 0, sizeof(W) * kKeys);
    std::memset(g_pass, 0, sizeof(PassInfo) * kPasses);
    std::memset(g_passHash, 0, kPassHash * sizeof(W));
    std::memset(g_meshHash, 0, kMeshHash * sizeof(W));
    std::memset(g_matHash, 0, kMatHash * sizeof(W));
    std::memset(g_templStamp, 0, kTemplates * sizeof(W));
    std::memset(g_usedIds, 0, kIdBits / 8);
    std::memset(g_dynIds, 0, kIdBits / 8);
    std::memset(g_deadIds, 0, kIdBits / 8);
    ForgetFreeMats();
    g_passUsed = 0;
    g_genReq.store(0);
    g_tableGen = 1; g_tableWait = 0; g_framesSinceGen = 0; g_frameSerial = 1; g_inFrameEnd = 0;
    std::memset(&g_fr, 0, sizeof g_fr);
    g_stampAll = 1;
    g_fr.stamp = 1;
    g_fr.e2Run = g_fr.e2Wait = -1;
    std::memset(g_matSeen, 0, fp::kMaxMaterials);
    std::memset(g_matFull, 0, fp::kMaxMaterials);
    std::memset(g_staleAt, 0, sizeof g_staleAt);
    std::memset(g_elemHash, 0, kElemHash * sizeof(W));
    std::memset(g_lightHash, 0, kLightHash * sizeof(LightSlot));
    std::memset(g_e2Group, 0, kGroups * sizeof(E2Group));
    std::memset(g_groupHash, 0, kGroupHash * sizeof(GroupSlot));
    g_groupUsed = kPasses;
    std::memset(g_e2Hash, 0, kE2Hash * sizeof(E2Slot));
    g_ab = Ab{};
    g_cost = Cost{};
    std::memset(g_label, 0, sizeof g_label);
    g_st.~Stats();
    new (&g_st) Stats{};
    g_pending = 0; g_mainTid = 0;
    OnDevReset();
}
}  // namespace test
}  // namespace ultra::fpk
