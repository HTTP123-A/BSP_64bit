// short_path.cpp (short_path_build_1312 helper B, DX11 13/12) - the short draw path. CHUA THU in game.
// Port of OLDJOB\proto\short_path.cpp (sync design) to the production interface: a fast draw builds ONE sp::Program = the
// exact device calls the old way would make (order and arguments of bind_geometry.cpp -> exe setters -> apply_state.cpp
// -> draw slot), and keeps every guest side effect of the old way exact (renderer caches + statistics counters, refcounts,
// constant mirror, node world / inverse caches, [108FBF4h]).
//
// Old way (authority for the order): HYB modules\render_core\bind_geometry.cpp bindGeometryAndDraw (B44750),
// apply_state.cpp applyStateAndDraw / Constants::run (B43410), and the exe setters (J\facts\B_exe_setters.md).
//
// Side effects and submit (brief step 3): a fast draw
//   1. decides every old-way reason first (nothing written),
//   2. simulates the setters: renderer cache / counter stores go straight to the renderer WITH an undo log; AddRef /
//      Release are only listed (deferred); a Release that would reach 0 (destructor) = old way (R_LASTREF), decided here,
//   3. runs the constant program on the mirror and the node caches (no undo: see below), builds the Program,
//   4. g_recorder.submit(prog). false -> undo log replayed backwards (renderer bytes exactly as before) and the old way
//      runs; true -> the listed AddRef / Release are made (same exe functions, same order as the old way).
//   Mirror registers and node world / inverse caches written in 3. before a failed submit: the old way that follows runs
//   the same Constants::run on the same inputs and writes the same bytes to the same addresses before anything reads
//   them (nothing between our write and its write reads the mirror or a node cache; same thread). Checked offline by
//   random submit failures (test --submit-fail) with byte-identical records and guest state.
// Checking mode (mode 2, or mode 1 during short_check_frames): the prediction runs on private copies (renderer bytes,
// both mirrors, [108FBF4h], node cache overlay) and writes nothing; then captureBegin, old way, captureEnd, compare.
#include "short_path.h"
#include "short_path_layout.h"
#include <cstring>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <array>
#include <new>
#include <intrin.h>

namespace sp {
Recorder g_recorder{};
volatile int g_on = 0;

namespace {
using W = std::uint32_t;
using namespace lay;

// ------------------------------------------------------------------ guest memory, exe calls, thread id
std::uintptr_t g_base = 0;   // 0 in the game DLL (linear guest memory, as render_core_game32.cpp kLinear)
inline unsigned char* M(W a) { return reinterpret_cast<unsigned char*>(g_base + a); }
inline W G(W a) { W v; std::memcpy(&v, M(a), 4); return v; }
inline unsigned char B8(W a) { return *M(a); }
inline float F(W a) { float f; std::memcpy(&f, M(a), 4); return f; }
inline int S16(W a) { std::int16_t v; std::memcpy(&v, M(a), 2); return v; }
inline W Ld(const unsigned char* p) { W v; std::memcpy(&v, p, 4); return v; }

#if defined(_M_IX86)
// Same convention as render_core_game32.cpp Invoke: args pushed right to left, ECX = receiver, ESP restored from ESI
// (works for thiscall, stdcall and cdecl callees).
__declspec(noinline) W NativeInvoke(W target, W receiver, const W* args, W count) {
    W result;
    __asm {
        mov esi, esp
        mov eax, args
        mov edx, count
        test edx, edx
        jz invokeTarget
    pushArg:
        dec edx
        push dword ptr [eax+edx*4]
        test edx, edx
        jnz pushArg
    invokeTarget:
        mov ecx, receiver
        call target
        mov esp, esi
        mov result, eax
    }
    return result;
}
W NativeThread() { return __readfsdword(0x24); }
#else
W NativeInvoke(W, W, const W*, W) { return 0; }   // x64 builds: the offline test always installs its own (test::SetGuest)
W NativeThread() { return 1; }
#endif
test::InvokeFn g_invoke = NativeInvoke;
W (*g_tid)() = NativeThread;

void AddRefObj(W obj) { W a = obj + 4; g_invoke(G(kAddRef), 0, &a, 1); }                // apply_state.cpp:31-35
void ReleaseObj(W obj) {
    W a = obj + 4;
    if (!g_invoke(G(kRelease), 0, &a, 1)) g_invoke(G(G(obj)), obj, nullptr, 0);         // vslot 0 on zero
}

// ------------------------------------------------------------------ settings, reasons, counters
Settings g_set{};
void (*g_log)(const char*, ...) = nullptr;
#define SPLOG(...) do { if (g_log) g_log(__VA_ARGS__); } while (0)

enum Reason : int {
    R_FAST = 0, R_SKIN, R_INSTANCED, R_CALLBACK, R_CLIP, R_SPECIAL, R_PARAMS, R_MISSINGTEX, R_GROUPBUSY, R_WORKER, R_THREAD,
    R_GROUP_UNKNOWN, R_GROUP_OFF, R_MISS, R_STALE, R_GEN, R_BIG, R_SUBMIT, R_NOREC, R_STATS, R_NOTREADY, R_LIGHTLIST,
    R_NOSTREAM, R_CLASS, R_LASTREF, R_FULL, R_AB, R_STREAMCLASS, R_GROUP_UNCERTAIN, R_COUNT
};
const char* const kReasonName[R_COUNT] = {"fast", "skin", "instancing", "callback", "clip", "special_pass", "effect_params",
    "missing_texture", "r7group", "loading_worker", "not_main_thread", "group_unknown", "group_off", "miss", "stale",
    "generation", "too_long", "submit_false", "no_recorder", "stats_on", "stream_not_ready", "light_list_empty",
    "no_stream", "class", "last_ref", "table_full", "ab_old_half", "stream_class", "group_uncertain"};
const char* const kGroupName[GR_COUNT] = {"shadow", "reflect", "drsh", "scne", "unknown"};

enum DiffKind : int { DK_RS, DK_SS, DK_STREAM, DK_FREQ, DK_INDEX, DK_DECL, DK_VS, DK_PS, DK_TEX, DK_VSC, DK_PSC, DK_ARGS, DK_CLIP,
                      DK_GUEST, DK_COUNT };
const char* const kDiffName[DK_COUNT] = {"RS", "SS", "stream", "freq", "index", "decl", "VS", "PS", "texture", "vsc", "psc",
                                         "args", "clip", "guest"};
constexpr int kDiffLines = 20, kDiffLineLen = 200;

struct Stats {
    std::uint64_t draws[GR_COUNT], fast[GR_COUNT], reason[GR_COUNT][R_COUNT];
    std::uint64_t builds, flushes, compared, diffs[DK_COUNT], submitFail, undone, otherThread, capMissing, engineAbsent;
    std::uint64_t pathTicks, fastTicks;
};
Stats g_st{};
char (*g_diffText)[kDiffLines][kDiffLineLen] = nullptr;   // [DK_COUNT][20] first difference lines (allocated at Configure)
int g_diffLines[DK_COUNT], g_diffLogged[DK_COUNT];   // kept / already written to the log

// ------------------------------------------------------------------ getter decoding (class checks from the exe bytes)
// A vtable slot is accepted only when its function is one of the exe's plain getters:
//   8B 41 d8 C3                       mov eax,[ecx+d8]; ret                  (B48CD0, B48CE0, B48D10, B4B840, B4B9F0, B5FF00, B3CF90 ...)
//   8B 81 d32 C3                      mov eax,[ecx+d32]; ret
//   8B 49 d8 8B 01 8B 50 s8 FF E2     mov ecx,[ecx+d8]; mov eax,[ecx]; mov edx,[eax+s8]; jmp edx   (B48CF0, B48DC0)
// Anything else (hooked, other class) = unknown -> old way (R_CLASS). Decoded shapes are cached per function address.
struct GetterShape { W fn; std::int32_t field; std::int32_t sub; std::int32_t subSlot; };   // field < 0: unknown
constexpr int kShapeCache = 64;
thread_local GetterShape g_shape[kShapeCache];   // several threads predict (d3d9/short_many.h)
// The same getters with OUR jump on them (the ports hook them at start, so their first bytes are E9): the shape comes from this table, taken from the
// vanilla exe. The C++ versions return the same field. (DX11 13/12: without it every draw ended as "class", B48D10 is hooked; a68 check flight.)
struct HookedGetter { W fn; unsigned char field; signed char sub = -1, subSlot = -1; };   // sub >= 0: tail call of [ecx+sub]'s vslot subSlot
const HookedGetter kHookedGetter[] = {
    {0xB48CD0, 0x64}, {0xB48CE0, 0x68}, {0xB48D10, 0x5C},                      // vertex stream: count, declaration, offset
    {0xB4B840, 0x28}, {0xB4B9F0, 0x28}, {0xB5FF00, 0x40},                      // physical vertex / index buffer, vertex layout
    {0xB3CF90, 0x10}, {0xB3D0C0, 0x10}, {0xB3CEA0, 0x10}, {0xB3CD10, 0x1C},    // textures D61870, D618B0, D61948, D619A0
    {0xB48CF0, 0, 0x58, 0x1C}, {0xB48DC0, 0, 0x08, 0x1C}};                     // native vertex / index buffer: [last46] g3 hooks them since A74
int g_unknownLogged = 0;
GetterShape Decode(W fn) {
    GetterShape& s = g_shape[(fn >> 4) & (kShapeCache - 1)];
    if (s.fn == fn && fn) return s;
    GetterShape r{fn, -1, -1, -1};
    if (fn >= 0x10000) {
        const unsigned char* b = M(fn);
        if (b[0] == 0x8B && b[1] == 0x41 && b[3] == 0xC3) r.field = b[2];
        else if (b[0] == 0x8B && b[1] == 0x81 && b[6] == 0xC3) { W d; std::memcpy(&d, b + 2, 4); if (d < 0x10000) r.field = static_cast<std::int32_t>(d); }
        else if (b[0] == 0x8B && b[1] == 0x49 && b[3] == 0x8B && b[4] == 0x01 && b[5] == 0x8B && b[6] == 0x50 && b[8] == 0xFF && b[9] == 0xE2) {
            r.sub = b[2]; r.subSlot = b[7]; r.field = 0;
        } else if (b[0] == 0xE9) {
            for (const HookedGetter& h : kHookedGetter) if (h.fn == fn) { r.field = h.field; r.sub = h.sub; r.subSlot = h.subSlot; }
        }
        if (r.field < 0 && g_unknownLogged < 16) { ++g_unknownLogged; SPLOG("short_path: %08X is no known getter (first bytes %02X %02X %02X %02X %02X)", fn, b[0], b[1], b[2], b[3], b[4]); }
    }
    s = r;
    return r;
}
// value of 'obj->vslot(slot)()' for a plain getter class; false = unknown class (or null object)
bool Getter(W obj, W slot, W& out) {
    if (!obj) return false;
    GetterShape s = Decode(G(G(obj) + slot));
#ifdef SP_MUTATIONS
    if (test::g_mutation == 27 /*decode*/ && s.field < 0) { out = G(obj + 0x28); return true; }
#endif
    if (s.field < 0) return false;
    if (s.sub < 0) { out = G(obj + static_cast<W>(s.field)); return true; }
    W o2 = G(obj + static_cast<W>(s.sub));
    if (!o2) return false;
    GetterShape s2 = Decode(G(G(o2) + static_cast<W>(s.subSlot)));
    if (s2.field < 0 || s2.sub >= 0) return false;
    out = G(o2 + static_cast<W>(s2.field));
    return true;
}

// light shadow-map owner vslot 8 = A8FCF0 (class D5B5D8h), NOT a getter (offsets.tsv ownerTexSlot):
//   mov eax,[F8BBF0h]; cmp byte [eax+0Ch],0; je L; cmp byte [eax+0Dh],0; je L; mov ecx,eax; jmp A8FDB0 (mov eax,[ecx+18h]; ret)
//   L: mov eax,[ecx+384h]; ret
// Replicated only when the slot holds A8FCF0 and both functions still have these exact bytes; else old way (R_CLASS).
const unsigned char kLightFn[31] = {0xA1, 0xF0, 0xBB, 0xF8, 0x00, 0x80, 0x78, 0x0C, 0x00, 0x74, 0x0D, 0x80, 0x78, 0x0D, 0x00, 0x74,
                                    0x07, 0x8B, 0xC8, 0xE9, 0xA8, 0x00, 0x00, 0x00, 0x8B, 0x81, 0x84, 0x03, 0x00, 0x00, 0xC3};
const unsigned char kLightFn2[4] = {0x8B, 0x41, 0x18, 0xC3};
int g_lightFnOk = -1;   // -1 unchecked, 0 bytes differ, 1 equal
bool LightTex(W owner, W& out) {
    if (G(G(owner) + vtLightTex) != kFnLightTex) return false;
    if (g_lightFnOk < 0)
        g_lightFnOk = (!std::memcmp(M(kFnLightTex), kLightFn, 5) || B8(kFnLightTex) == 0xE9) &&   // first 5 bytes: the exe's, or our own jump
                      !std::memcmp(M(kFnLightTex + 5), kLightFn + 5, sizeof kLightFn - 5) && !std::memcmp(M(kFnLightTex2), kLightFn2, sizeof kLightFn2);
    if (!g_lightFnOk) return false;
    const W g = G(kLightGlobal);
    out = B8(g + lgOn1) && B8(g + lgOn2) ? G(g + lgTex) : G(owner + loTex);
    return true;
}

// ------------------------------------------------------------------ mutation check (offline test only)
#ifdef SP_MUTATIONS
enum Mut : int {
    MUT_NONE, MUT_SNAP_SECTION, MUT_SNAP_PASS, MUT_SNAP_MATERIAL, MUT_SNAP_OWNER, MUT_SNAP_DESC, MUT_GEN, MUT_SKIN, MUT_CLIP,
    MUT_LIGHTLIST, MUT_STATS, MUT_NOTREADY, MUT_LASTMAT, MUT_STREAM_CACHE, MUT_STREAM_EQUAL, MUT_FREQ, MUT_LAYOUT, MUT_INDEX,
    MUT_BASE, MUT_BLOCK, MUT_RSSS_VALUES, MUT_SHADER, MUT_TEX, MUT_CLIPOFF, MUT_COUNTERS, MUT_MIRROR, MUT_NODECACHE,
    MUT_DECODE, MUT_REFS, MUT_LASTREF, MUT_UNDO, MUT_DRAWCHECK, MUT_ENGINE, MUT_WORKER, MUT_COUNT_
};
const char* const kMutName[MUT_COUNT_] = {"none", "snap_section", "snap_pass", "snap_material", "snap_owner", "snap_desc",
    "generation", "skin_check", "clip_check", "lightlist_check", "stats_check", "notready_check", "lastMaterial",
    "stream_cache", "stream_equal_path", "freq_cache", "layout_cache", "index_cache", "base_vertex", "block_cache",
    "rs_ss_values", "shader_cache", "texture_cache", "clip_off", "counters", "mirror_write", "node_cache", "decode",
    "refs", "lastref_check", "undo", "draw_checks", "engine_draw", "worker_check"};
static_assert(MUT_DECODE == 27, "Getter() uses 27");
#define MUT(m) (::sp::test::g_mutation == (m))
#else
#define MUT(m) false
#endif

// ------------------------------------------------------------------ packets
// Key (pass, section). Holds +1 ref on both (H10): no address reuse while the packet lives. The snapshot = every word a
// cached field was derived from, compared per draw in build order (a changed pointer fails before its target is read).
// Natives, stream offsets, the index object, node / view / light / desc-register data are read live per draw.
constexpr int kPackets = sizeof(void*) == 8 ? 32768 : 4096, kProbe = 32, kMaxTex = 16, kMaxSnapPerPacket = 96, kSnapPool = kPackets * kMaxSnapPerPacket;
// snapshot area of packet i = g_snap[i * kMaxSnapPerPacket ...] (fixed: a rebuild reuses it, no pool to exhaust)
enum SnapGroup : std::uint8_t { SG_SECTION, SG_PASS, SG_MATERIAL, SG_OWNER, SG_DESC };
struct Snap { W addr, value; };
struct Packet {
    W pass, section;                 // pass == 0: empty slot
    W gen, recGen;                   // g_gen / *g_recorder.generation at build (0 = never built)
    std::uint32_t snapOff;
    std::uint16_t snapN;
    std::uint8_t reason, nStreams, nTex, special, refs, pad;
    std::int32_t stencil;
    W stream[4];
    W layout, rsBlock, ssBlock, vs, ps, owner, descVS, descPS;
    W texStage[kMaxTex], texObj[kMaxTex];
};
Packet* g_pk = nullptr;
Snap* g_snap = nullptr;
std::uint8_t* g_snapGroup = nullptr;
std::uint32_t g_packetsUsed = 0;
W g_gen = 1;
W RecGen() { return g_recorder.generation ? *g_recorder.generation : 0; }

Packet* Find(W pass, W section, bool& full) {
    std::uint32_t h = (pass * 0x9E3779B1u) ^ (section * 0x85EBCA77u);
    h ^= h >> 15;
    full = false;
    for (int i = 0; i < kProbe; ++i) {
        Packet& p = g_pk[(h + i) & (kPackets - 1)];
        if (p.pass == pass && p.section == section) return &p;
        if (!p.pass) {
            std::memset(&p, 0, sizeof p);
            p.pass = pass; p.section = section;
            ++g_packetsUsed;
            return &p;
        }
    }
    full = true;
    return nullptr;
}

void ReleasePackets() {   // every packet's refs, table cleared (caller bumps g_gen)
    if (!g_pk) return;
    for (int i = 0; i < kPackets; ++i) {
        Packet& p = g_pk[i];
        if (p.pass && p.refs) { ReleaseObj(p.section); ReleaseObj(p.pass); }
        p.pass = 0;
    }
    g_packetsUsed = 0;
}

// build: direct read of the same fields the old way reads (proto PROTO.md "why direct"); returns the packet reason
// keep = false: for one draw now, any thread, p is the caller's own: no references, no snapshot
void Build(Packet& p, W pass, W sec, bool keep = true) {
    if (keep) ++g_st.builds;
    else { p.pass = pass; p.section = sec; }
    if (keep && !p.refs) { AddRefObj(pass); AddRefObj(sec); p.refs = 1; }
    p.gen = g_gen;
    p.recGen = RecGen();
    p.reason = 0;
    p.snapOff = keep ? static_cast<std::uint32_t>(&p - g_pk) * kMaxSnapPerPacket : 0;
    p.snapN = 0;
    auto old = [&](int r) { if (!p.reason) p.reason = static_cast<std::uint8_t>(r); };
    auto snap = [&](SnapGroup g, W addr) {
#ifdef SP_MUTATIONS
        if (test::g_mutation >= MUT_SNAP_SECTION && test::g_mutation <= MUT_SNAP_DESC && g == test::g_mutation - MUT_SNAP_SECTION) return;
#endif
        if (!keep) return;
        if (p.snapN >= kMaxSnapPerPacket) { old(R_BIG); return; }
        const std::uint32_t k = p.snapOff + p.snapN++;
        g_snap[k] = {addr, G(addr)};
        g_snapGroup[k] = g;
    };
    // section (bind_geometry.cpp:139-148, 166-172)
    for (W off : {sStreamCount, sInstances, sMaterial, sLayout, static_cast<W>(sIndexed & ~3u)}) snap(SG_SECTION, sec + off);
    int n = static_cast<int>(G(sec + sStreamCount));
    if (n <= 0) old(R_NOSTREAM);
    if (n > 4) { old(R_BIG); n = 0; }
    if (G(sec + sInstances)) old(R_INSTANCED);
    p.nStreams = static_cast<std::uint8_t>(n < 0 ? 0 : n);
    for (int i = 0; i < p.nStreams; ++i) {
        snap(SG_SECTION, sec + sStreams + 4 * i);
        p.stream[i] = G(sec + sStreams + 4 * i);
        if (!p.stream[i]) { old(R_NOSTREAM); continue; }
        snap(SG_SECTION, p.stream[i]);   // vtable word (class checked here; a new object at this address = rebuild)
        if (G(p.stream[i]) != kVtStream) old(R_STREAMCLASS);
    }
    p.layout = G(sec + sLayout);
    if (p.layout) {
        snap(SG_SECTION, p.layout);
        if (G(p.layout) != kVtLayout) old(R_CLASS);
    }
    // pass (apply_state.cpp:411-421, Constants::run)
    for (W off : {pOwner, pRS, pSS, pTexEntries, pTexCount, pVS, pPS, pParams, pDescVS, pDescPS, pLightStage, pShadowStage})
        snap(SG_PASS, pass + off);
    p.owner = G(pass + pOwner);
    if (G(pass + pParams)) old(R_PARAMS);
    p.rsBlock = G(pass + pRS);
    p.ssBlock = G(pass + pSS);
    p.vs = G(pass + pVS);
    p.ps = G(pass + pPS);
    p.descVS = G(pass + pDescVS);
    p.descPS = G(pass + pDescPS);
    // material (section +20h): word104, callback, effect -> special pass (B45372..B45384)
    const W mat = G(sec + sMaterial);
    snap(SG_MATERIAL, mat + maWord104);
    snap(SG_MATERIAL, mat + maCallback);
    snap(SG_MATERIAL, mat + maEffect);
    p.stencil = static_cast<std::int32_t>(G(mat + maWord104));
    if (G(mat + maCallback)) old(R_CALLBACK);
    if (const W eff = G(mat + maEffect)) { snap(SG_MATERIAL, eff + oSpecialPass); p.special = G(eff + oSpecialPass) == pass; }
    // textures (apply_state.cpp textures())
    snap(SG_DESC, p.descPS + dMask);
    const W mask = G(p.descPS + dMask), count = G(pass + pTexCount);
    W vertex = 16, pixel = 0;
    p.nTex = 0;
    for (W i = 0; i < count; ++i) {
        const W entry = G(pass + pTexEntries) + 8 * i;
        snap(SG_PASS, entry);
        snap(SG_PASS, entry + 4);
        if (!(mask & (1u << (i % 32))) && !B8(entry + 4)) { ++pixel; continue; }
        W index = G(entry), tex = 0;
        if (static_cast<int>(index) < 0) {
            index = ~index;
            snap(SG_OWNER, p.owner + oTexCount);
            if (static_cast<int>(index) < S16(p.owner + oTexCount)) { snap(SG_OWNER, p.owner + oTex + 4 * index); tex = G(p.owner + oTex + 4 * index); }
            if (!tex) old(R_MISSINGTEX);   // the old way AddRefs the owner's default texture every draw
        } else {
            snap(SG_MATERIAL, mat + maTexCount);
            if (static_cast<int>(index) < S16(mat + maTexCount)) { snap(SG_MATERIAL, mat + maTex + 4 * index); tex = G(mat + maTex + 4 * index); }
        }
        const W stage = B8(entry + 4) ? vertex++ : pixel++;
        if (p.nTex >= kMaxTex) { old(R_BIG); break; }
        p.texStage[p.nTex] = stage;
        p.texObj[p.nTex] = tex;
        ++p.nTex;
    }
}

// ------------------------------------------------------------------ prediction context
constexpr int kMaxUndo = 512, kMaxRef = 96, kMaxNodes = 96, kMirrorBytes = 256 * 16;
constexpr W kNodeBytes = kNodeCacheTo - kNodeCacheFrom;
constexpr W kUnknown = 0xFFFFFFFF;   // cache slot of a free prediction: nobody knows what the renderer has there, so it is set
struct NodeOv { W node; unsigned char d[kNodeBytes]; };
struct Ctx {
    bool check;
    bool free = false;           // free prediction on a private renderer copy (any thread): references are settled later by its owner
    void (*keep)(void* to, W node, bool inverse, const float* m) = nullptr;   // free: a node matrix made here. Never written into the game's memory by this thread
    void* keepTo = nullptr;
    int abort;
    Program* prog;
    unsigned char* R;            // renderer view (real renderer, or the checking copy)
    unsigned char* vsm;          // mirror views
    unsigned char* psm;
    unsigned char* last;         // [108FBF4h] view
    int nUndo;
    struct Undo { unsigned char* p; W v; } undo[kMaxUndo];
    int nRef;
    struct Ref { W obj; int delta; W before; } ref[kMaxRef];
    int nNode;
    NodeOv* node;                // checking mode overlay (kMaxNodes)
};
Ctx g_ctx;
Program* g_prog = nullptr;       // prediction
Program* g_cap = nullptr;        // checking mode capture
unsigned char* g_rcopy = nullptr;   // checking mode: renderer bytes
unsigned char* g_vcopy = nullptr;   // checking mode: VS + PS mirror copies (+ a little room)
NodeOv* g_nodes = nullptr;
unsigned char g_lastCopy[4];
alignas(16) unsigned char g_mutMirror[2][kMirrorBytes + 256];

inline void Abort(Ctx& c, int r) { if (!c.abort) c.abort = r; }
inline bool Logged(Ctx& c) {
    if (c.check) return true;
    if (c.nUndo >= kMaxUndo) { Abort(c, R_BIG); return false; }
    return true;
}
inline void St(Ctx& c, unsigned char* p, W v) {
    if (!c.check) { if (!Logged(c)) return; c.undo[c.nUndo++] = {p, Ld(p)}; }
    std::memcpy(p, &v, 4);
}
inline void StB(Ctx& c, unsigned char* p, unsigned char v) {
    if (!c.check) { if (!Logged(c)) return; c.undo[c.nUndo++] = {p, Ld(p)}; }
    *p = v;
}
inline void Count(Ctx& c, W off, W n = 1) {
    if (MUT(MUT_COUNTERS)) return;
    St(c, c.R + off, Ld(c.R + off) + n);
}
void UndoAll(Ctx& c) {
    for (int i = c.nUndo - 1; i >= 0; --i) std::memcpy(c.undo[i].p, &c.undo[i].v, 4);
    c.nUndo = 0;
}
// deferred AddRef / Release; a Release that would reach 0 (destructor, possibly a native Release) = old way
void RefOp(Ctx& c, W obj, int delta) {
    if (c.free) return;
    if (MUT(MUT_REFS) && !c.check) return;
    if (c.nRef >= kMaxRef) { Abort(c, R_BIG); return; }
    int net = 0;
    W before = G(obj + 4);
    for (int i = 0; i < c.nRef; ++i) if (c.ref[i].obj == obj) { net += c.ref[i].delta; before = c.ref[i].before; }
    if (delta < 0 && static_cast<int>(before) + net <= 1 && !MUT(MUT_LASTREF)) { Abort(c, R_LASTREF); return; }
    c.ref[c.nRef++] = {obj, delta, before};
}
bool SwapRef(Ctx& c, unsigned char* slot, W obj) {   // B23710 / the setters: store, AddRef new, Release old
    const W prev = Ld(slot);
    if (prev == obj) return false;
    St(c, slot, obj);
    if (obj) RefOp(c, obj, +1);
    if (prev) RefOp(c, prev, -1);
    return true;
}

// The op writer: the ONLY place that appends to the Program (a compact record can replace it later).
void PutOp(Ctx& c, std::uint8_t kind, W a, W b, W cc, W d, W e, W g, const void* p, W floats) {
    Program& pr = *c.prog;
    if (pr.n >= kMaxOps) { Abort(c, R_BIG); return; }
    Op& o = pr.op[pr.n];
    o.kind = kind; o.pad0 = o.pad1 = o.pad2 = 0;
    o.a = a; o.b = b; o.c = cc; o.d = d; o.e = e; o.g = g;
    if (floats) {
        if (pr.nConsts + static_cast<int>(floats) > kMaxConstFloats) { Abort(c, R_BIG); return; }
        float* dst = pr.consts + pr.nConsts;
        std::memcpy(dst, p, 4 * floats);
        pr.nConsts += static_cast<int>(floats);
        o.p = dst;
    } else o.p = p;
    ++pr.n;
}
inline void Op1(Ctx& c, std::uint8_t kind, W a, W b = 0, W cc = 0, W d = 0, W e = 0, W g = 0) { PutOp(c, kind, a, b, cc, d, e, g, nullptr, 0); }
inline void OpP(Ctx& c, std::uint8_t kind, W a, W native) { PutOp(c, kind, a, 0, 0, 0, 0, 0, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(native)), 0); }

// ------------------------------------------------------------------ the exe setters (facts\B_exe_setters.md)
void SimRS(Ctx& c, W key, W v) {                                   // B24460
    unsigned char* valid = c.R + rRSValid + key;
    unsigned char* slot = c.R + rRSValue + 4 * key;
    if (*valid && Ld(slot) == v) return;
    if (!MUT(MUT_RSSS_VALUES)) { StB(c, valid, 1); St(c, slot, v); }
    Op1(c, OK_RS, key, v);
    Count(c, cRS);
}
void SimSS(Ctx& c, W stage, W key, W v) {                          // B24610
    const W bank = stage * rSSBank;
    unsigned char* valid = c.R + rSSValid + bank + key;
    unsigned char* slot = c.R + rSSValue + bank + 4 * key;
    if (*valid && Ld(slot) == v) return;
    if (!MUT(MUT_RSSS_VALUES)) { StB(c, valid, 1); St(c, slot, v); }
    Op1(c, OK_SS, stage < 16 ? stage : stage + 0xF1, key, v);
    Count(c, cSS);
}
bool StreamInfo(W s, W& native, W& offset, W& stride) {
    W layout;
    if (!Getter(s, vtStreamNative, native) || !Getter(s, vtStreamDecl, layout) || !Getter(s, vtStreamOffset, offset)) return false;
    stride = G(layout + layStride);
    return true;
}
void SimStream(Ctx& c, W slot, W s) {                              // B24840
    unsigned char* e = c.R + rStream + 16 * slot;
    const W cur = Ld(e);
    if (cur == s) return;
    W native = 0, offset = 0, stride = 0;
    if (s && !StreamInfo(s, native, offset, stride)) { Abort(c, R_CLASS); return; }
    if (cur && cur != kUnknown && s && !MUT(MUT_STREAM_EQUAL)) {
        W nativeCur;
        if (!Getter(cur, vtStreamNative, nativeCur)) { Abort(c, R_CLASS); return; }
        if (nativeCur == native && Ld(e + 4) == stride && Ld(e + 8) == offset) {   // B23710: the cache takes the object only
            if (!MUT(MUT_STREAM_CACHE)) SwapRef(c, e, s);
            return;
        }
    }
    if (!MUT(MUT_STREAM_CACHE)) { SwapRef(c, e, s); St(c, e + 8, offset); St(c, e + 4, stride); }
    PutOp(c, OK_STREAM, slot, offset, stride, 0, 0, 0, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(native)), 0);
    Count(c, cStream);
}
void SimFreq(Ctx& c, W slot, W v) {                                // B24A40
    unsigned char* e = c.R + rStream + 16 * slot + 0xC;
    if (Ld(e) == v) return;
    if (!MUT(MUT_FREQ)) St(c, e, v);
    Op1(c, OK_FREQ, slot, v);
}
void SimClipOff(Ctx& c) {                                          // B25080
    if (MUT(MUT_CLIPOFF)) return;
    const W base = Ld(c.R + rClipBase);
    SimRS(c, rsClip, (1u << (base & 31)) - 1);
    St(c, c.R + rClipCount, Ld(c.R + rClipBase));
}
void SimLayout(Ctx& c, W l) {                                      // B23F20
    unsigned char* slot = c.R + rLayout;
    if (Ld(slot) == l) return;
    W native = 0;
    if (l && !Getter(l, vtLayoutNative, native)) { Abort(c, R_CLASS); return; }
    if (!MUT(MUT_LAYOUT)) SwapRef(c, slot, l);
    if (l) OpP(c, OK_DECL, 0, native);
    Count(c, cDecl);
}
void SimIndices(Ctx& c, W idx, W base) {                           // B24B00
    if (!MUT(MUT_BASE)) St(c, c.R + rBase, base);
    unsigned char* slot = c.R + rIndex;
    if (Ld(slot) == idx) return;
    W native = 0;
    if (idx && !Getter(idx, vtIndexNative, native)) { Abort(c, R_CLASS); return; }
    if (!MUT(MUT_INDEX)) SwapRef(c, slot, idx);
    OpP(c, OK_INDICES, 0, native);
    Count(c, cIndex);
}
void SimBlock(Ctx& c, W obj, bool sampler) {                       // apply_state.cpp:36-50
    unsigned char* slot = c.R + (sampler ? rSSBlock : rRSBlock);
    const W old = Ld(slot);
    if (old == obj) return;
    if (!MUT(MUT_BLOCK)) {
        St(c, slot, obj);
        if (obj) RefOp(c, obj, +1);
        if (old) RefOp(c, old, -1);
    }
    for (int i = 0; obj && i < static_cast<int>(G(obj + bkCount)); ++i) {
        const W entry = G(obj + bkEntries) + i * (sampler ? 12u : 8u);
        if (sampler) SimSS(c, G(entry), G(entry + 4), G(entry + 8));
        else SimRS(c, G(entry), G(entry + 4));
        if (c.abort) return;
    }
    Count(c, sampler ? cSSBlock : cRSBlock);
}
void SimShader(Ctx& c, W obj, bool pixel) {                        // B21D10 / B21C20
    unsigned char* slot = c.R + (pixel ? rPS : rVS);
    const W cur = Ld(slot);
    if (cur && cur != kUnknown && obj && G(cur + 8) == G(obj + 8)) return;
    if (!MUT(MUT_SHADER)) St(c, slot, obj);
    if (obj) OpP(c, pixel ? OK_PS : OK_VS, 0, G(obj + 8));
    else if (cur) OpP(c, pixel ? OK_PS : OK_VS, 0, 0);
    else return;
    Count(c, pixel ? cPS : cVS);
}
void SimTex(Ctx& c, W stage, W tex) {                              // B24710 (renderer vt+130h)
    unsigned char* slot = c.R + rTex + rTexStride * stage;
    if (Ld(slot) == tex) return;
    W native = 0;
    if (tex && !Getter(tex, vtTexNative, native)) { Abort(c, R_CLASS); return; }
    if (!MUT(MUT_TEX)) SwapRef(c, slot, tex);
    OpP(c, OK_TEX, stage < 16 ? stage : stage + 0xF1, native);
    Count(c, cTex);
}
void SimUpload(Ctx& c, W start, W count, bool pixel) {             // B21820 / B218C0
    if (!count) return;
    if (start + count > 256) { Abort(c, R_BIG); return; }
    const unsigned char* data = (pixel ? c.psm : c.vsm) + 16 * start;
    PutOp(c, pixel ? OK_PSC : OK_VSC, start, count, 0, 0, 0, 0, data, 4 * count);
    Count(c, pixel ? cPSC : cVSC);
    Count(c, pixel ? cPSCBytes : cVSCBytes, count << 4);
}
void SimDrawIdx(Ctx& c, W prim, W minV, W numV, W start, W primCount) {   // r7rec DrawIdxHook, then B24010
    if (!MUT(MUT_ENGINE)) Op1(c, OK_ENGINE_DRAW, 1, prim, minV, numV, start, primCount);
    if (!MUT(MUT_DRAWCHECK)) {
        if (Ld(c.R + rNoDraw) || c.R[rNoDrawByte]) return;
        if (!numV || !primCount) return;
        if (const W s0 = Ld(c.R + rStream)) {
            W vertices;
            if (!Getter(s0, vtStreamCount, vertices)) { Abort(c, R_CLASS); return; }
            if (numV > vertices && G(s0 + stFlags) == kStreamDynFlags) return;
        }
    }
    Op1(c, OK_DRAW_IDX, prim, Ld(c.R + rBase), minV, numV, start, primCount);
}
void SimDraw(Ctx& c, W prim, W start, W primCount) {              // r7rec DrawHook, then B21B40
    if (!MUT(MUT_ENGINE)) Op1(c, OK_ENGINE_DRAW, 0, prim, start, 0, 0, primCount);
    if (!MUT(MUT_DRAWCHECK)) {
        if (Ld(c.R + rNoDraw) || c.R[rNoDrawByte]) return;
        if (!primCount) return;
    }
    Op1(c, OK_DRAW, prim, 0, start, 0, 0, primCount);
}

// Is [node+130h] of the class whose animator fills [node+190h] (vslot 0Ch with [10900FCh])? One answer per class (vtable). Learned by a game call on the
// game's thread; a free prediction that meets an unknown class gives up (R_SKIN) and the old way that follows there teaches it (LearnSkin).
constexpr W kSkinKind = 0x10900FC, nSkinData = 0x190, skSkeleton = 0x34, skBones = 8;
struct SkinClass { volatile W table; volatile long yes; };
SkinClass g_skinClass[32];
int SkinKind(W skin) {
    const W t = G(skin);
    for (SkinClass& k : g_skinClass) { const W x = k.table; if (x == t) return static_cast<int>(k.yes); if (!x) break; }
    return -1;
}
int LearnSkin(W skin) {
    const int known = SkinKind(skin);
    if (known >= 0) return known;
    const W arg = G(kSkinKind), r = g_invoke(G(G(skin) + 0xC), skin, &arg, 1) & 0xFF;
    for (SkinClass& k : g_skinClass) if (!k.table) { k.yes = r != 0; _ReadWriteBarrier(); k.table = G(skin); break; }
    return r != 0;
}

// ------------------------------------------------------------------ Constants::run (apply_state.cpp:267-327), same maths
using Matrix = std::array<float, 16>;
Matrix product(const Matrix& a, const Matrix& b, bool affine = false) {   // apply_state.cpp:115
    Matrix out{};
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < (affine ? 3 : 4); ++col) {
            for (int k = 0; k < (affine ? 3 : 4); ++k)
                out[row * 4 + col] += a[row * 4 + k] * b[k * 4 + col];
            if (affine && row == 3) out[12 + col] += b[12 + col];
        }
    }
    if (affine) out[15] = 1;
    return out;
}
struct Cn {
    Ctx& c;
    W pass, entry, sec, mat, node, descVS, descPS, kind;
    W desc(bool pixel) const { return pixel ? descPS : descVS; }
    unsigned char* mirror(bool pixel) const { return pixel ? c.psm : c.vsm; }
    // node cache bytes [5Ch, 130h): the node itself, or the checking overlay
    unsigned char* N(W obj, W off) {
        if (!c.check) return M(obj + off);
        for (int i = 0; i < c.nNode; ++i) if (c.node[i].node == obj) return c.node[i].d + (off - kNodeCacheFrom);
        if (c.nNode >= kMaxNodes) { Abort(c, R_BIG); return c.node[0].d + (off - kNodeCacheFrom); }
        NodeOv& o = c.node[c.nNode++];
        o.node = obj;
        std::memcpy(o.d, M(obj + kNodeCacheFrom), kNodeBytes);
        return o.d + (off - kNodeCacheFrom);
    }
    static Matrix load(const unsigned char* p) { Matrix m; std::memcpy(m.data(), p, 64); return m; }
    Matrix matrix(W p) const { return load(M(p)); }
    bool room(bool pixel, W off, W bytes) {   // writes stay inside the mirror (the old way would write past it: old way)
        (void)pixel;
        if (off + bytes > static_cast<W>(kMirrorBytes)) { Abort(c, R_BIG); return false; }
        return true;
    }
    void writeMatrix(bool pixel, W off, const Matrix& m, unsigned rows) {   // apply_state.cpp:146
        if (rows < 2 || rows > 4) return;
        if (!room(pixel, off, 16 * rows)) return;
        float t[16];
        for (unsigned i = 0; i < rows; ++i)
            for (unsigned j = 0; j < 4; ++j) t[4 * i + j] = m[4 * j + i];
        std::memcpy(mirror(pixel) + off, t, 16 * rows);
    }
    void copy(bool pixel, W off, W from, W size) { if (size && room(pixel, off, size)) std::memmove(mirror(pixel) + off, M(from), size); }
    void scalar(bool pixel, W off, float x) { if (!room(pixel, off, 16)) return; float v[4] = {x, 0, 0, 0}; std::memcpy(mirror(pixel) + off, v, 16); }
    Matrix world(W obj) {   // apply_state.cpp:153
        if (!(*N(obj, nFlags) & 2)) {
            Matrix m = load(N(obj, nLocal));
            if (W parent = G(obj + nParent)) m = product(m, world(parent), true);
            if (MUT(MUT_NODECACHE) && !c.check) return m;
            if (c.free) { c.keep(c.keepTo, obj, false, m.data()); return m; }
            std::memcpy(N(obj, nWorld), m.data(), 64);
            _ReadWriteBarrier();   // the matrix before its flag: another thread may read both
            const W f = Ld(N(obj, nFlags)) | 2;
            std::memcpy(N(obj, nFlags), &f, 4);
        }
        _ReadWriteBarrier();
        return load(N(obj, nWorld));
    }
    Matrix inverse(W obj) {   // apply_state.cpp:162
        if (!(*N(obj, nFlags) & 8)) {
            Matrix src = world(obj), m = src;
            for (int row = 0; row < 3; ++row) {
                const float* v = src.data() + row * 4;
                float length = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
                for (int col = 0; col < 3; ++col) m[4 * col + row] = v[col] / length;
            }
            for (int j = 0; j < 3; ++j)
                m[12 + j] = -(src[12] * m[j] + src[13] * m[4 + j] + src[14] * m[8 + j]);
            if (MUT(MUT_NODECACHE) && !c.check) return m;
            if (c.free) { c.keep(c.keepTo, obj, true, m.data()); return m; }
            std::memcpy(N(obj, nInv), m.data(), 64);
            _ReadWriteBarrier();
            const W f = Ld(N(obj, nFlags)) | 8;
            std::memcpy(N(obj, nFlags), &f, 4);
        }
        _ReadWriteBarrier();
        return load(N(obj, nInv));
    }
    void variables() {   // apply_state.cpp:177
        const W list = mat + maVarList;
        for (W i = 0; i < G(list + 0x80); ++i) {
            const W var = G(list + i * 4);
            for (bool pixel : {false, true}) {
                const int reg = static_cast<int>(G(var + (pixel ? vaRegPS : vaRegVS) + 4 * kind));
                if (reg < 0) continue;
                if (reg > 255) { Abort(c, R_BIG); return; }
                const W off = 16u * reg, src = G(var + vaSrc);
                if (!B8(var + vaMatrix)) copy(pixel, off, src, 4 * G(var + vaCount));
                else {
                    W rows = 4;
                    if (!pixel) {
                        rows = 0;
                        const W shader = descVS;
                        for (W j = 0; j < G(shader + dTableCount); ++j) {
                            const W e = G(shader + dTable) + 32 * j;
                            if (G(e) == static_cast<W>(reg)) rows = G(e + 4);   // BSP_ShaderConstant_GetRegisterIndex = +0
                        }
                    }
                    if (rows >= 2 && rows <= 4) writeMatrix(pixel, off, matrix(src), rows);
                }
                if (c.abort) return;
            }
        }
    }
    void bones() {   // apply_state.cpp:201
        W start = B8(descVS + dBonesA);
        if (start != 255) {
            const int n = static_cast<int>(G(node + nBoneCount));
            for (int i = 0; i < n && !c.abort; ++i)
                writeMatrix(false, start * 16 + 48 * i, world(G(G(node + nBones) + 4 * i)), 3);
        }
        start = B8(descVS + dBonesB);
        if (start == 255) return;
        if (const W skin = G(node + nSkin)) {   // made beforehand by the animator
            const int kind = SkinKind(skin);
            if (kind < 0) { Abort(c, R_SKIN); return; }
            if (kind) {
                if (const W src = G(node + nSkinData)) copy(false, 16 * start, src, 48 * G(G(skin + skSkeleton) + skBones));
                return;
            }
        }
        const int n = static_cast<int>(G(node + nBoneCount));
        for (int i = 0; i < n && !c.abort; ++i) {
            const W record = G(node + nBones) + 96 * i;
            Matrix absolute = world(G(record));
            Matrix inv = inverse(node);
            writeMatrix(false, 16 * start + 48 * i, product(product(matrix(record + 32), absolute), inv), 3);
        }
    }
    void pairs() {   // apply_state.cpp:223 (the stream vslot 24h getter decoded instead of called)
        W a = B8(descVS + dPairA), b = B8(descVS + dPairB);
        if (a == 255) return;
        W remaining = b - a;
        const W owner = G(G(pass + pOwner) + oBudget);
        W budget = G(owner + (kind == 2 ? bgB : bgA));
        for (W i = 0; i < G(sec + sStreamCount) && remaining && budget; ++i) {
            const W stream = G(sec + sStreams + 4 * i);
            const bool populated = G(stream + stPairs) != 0;
            W layout;
            if (!Getter(stream, vtStreamDecl, layout)) { Abort(c, R_CLASS); return; }
            const int count = std::min(static_cast<int>(G(layout + layCount)), static_cast<int>(b - a));
            if (count <= 0) continue;
            W dA = 16 * a, dB = 16 * b;
            a += count;
            b += count;
            for (int j = 0; j < count; ++j) {
                if (populated) {
                    const W src = G(stream + stPairs) + 32 * j;
                    copy(false, dA, src, 16);
                    copy(false, dB, src + 16, 16);
                } else if (room(false, dA, 16) && room(false, dB, 16)) {
                    for (int k = 0; k < 4; ++k) { const W one = 0x3f800000; std::memcpy(c.vsm + dA + 4 * k, &one, 4); }
                    std::memset(c.vsm + dB, 0, 16);
                }
                --budget;
                --remaining;
                dA += 16;
                dB += 16;
                if (c.abort) return;
            }
        }
    }
    void run() {   // apply_state.cpp:267 (effect params pass+6Ch = old way, checked at build)
        variables();
        if (c.abort) return;
        bones();
        if (c.abort) return;
        pairs();
        if (c.abort) return;
        for (bool pixel : {false, true}) {
            const W reg = B8(desc(pixel) + dWorld);
            if (reg != 255) {
                const unsigned rows = B8(descVS + dWorldRows);
                writeMatrix(pixel, 16 * reg, world(node), rows);
            }
        }
        for (bool pixel : {false, true}) {
            const W reg = B8(desc(pixel) + dScalar);
            if (reg != 255) scalar(pixel, 16 * reg, F(entry + eScalar));
        }
        W reg = B8(descPS + dFade);
        if (reg != 255) {
            const W obj = G(entry + eMesh), n = G(obj + mFadeCount);
            float farValue = n ? F(obj + mFadeBase + 16 * n) : 0.995f;
            float nearValue = farValue * 0.01f;
            float fade = 1 - (F(entry + eDist) - (farValue - nearValue)) * (1 / nearValue);
            scalar(true, 16 * reg, std::clamp(fade, 0.f, 1.f));
        }
        reg = B8(descVS + dInverse);
        if (reg != 255) {
            const unsigned rows = B8(descVS + dInvRows);
            writeMatrix(false, 16 * reg, inverse(node), rows);
        }
        for (bool pixel : {true, false}) {
            reg = B8(desc(pixel) + dColor);
            if (reg != 255) copy(pixel, 16 * reg, mat + maColor, 16);
        }
        if (c.abort) return;
        if (G(pass + pShadowStage) != W(-1))
            SimTex(c, G(pass + pShadowStage), G(G(G(kManager) + mgShadowHolder) + holderTex));
        if (G(pass + pLightStage) != W(-1)) {
            const W head = G(G(node + nLightRoot) + lrHead), it = G(head);   // not empty: checked before
            const W light = G(G(it + itLight) + lShadowOwner);
            W tex;
            if (light) { if (!LightTex(light, tex)) { Abort(c, R_CLASS); return; } }
            else tex = G(pass + pLightDefault);
            SimTex(c, G(pass + pLightStage), tex);
        }
        if (c.abort) return;
        const W lights = node + nLights;
        reg = B8(descVS + dLightCount);
        if (reg == 255) return;
        const W n = static_cast<W>(std::min(static_cast<int>(G(lights + 4)), 4));
        scalar(false, 16 * reg, static_cast<float>(n));
        reg = B8(descVS + dLights);
        if (reg == 255) return;
        for (W i = 0; i < n; ++i) {
            const W light = G(G(lights) + 4 * i), dst = 16 * reg + 32 * i;
            copy(false, dst, light + lA, 16);
            copy(false, dst + 16, light + lB, 16);
        }
    }
};

// ------------------------------------------------------------------ the prediction (one draw)
// Returns R_FAST with c.prog filled, or an old-way reason (c.abort set mid-way = stores to undo).
// 'special' out: the draw uses the mode-2 special pass (policy decided by the caller).
int Predict(Ctx& c, W pass, W entry, const Packet& p, bool& special) {
    const W sec = p.section;
    const W view = G(entry + eView), mode = G(view + vMode);
    special = p.special && mode == 2;
    const W node = G(entry + eNode);
    // per-draw old-way reasons, before anything is written
    W offset0;
    if (!Getter(p.stream[0], vtStreamOffset, offset0)) return R_CLASS;
    if (offset0 == W(-1) && !MUT(MUT_NOTREADY)) return R_NOTREADY;   // bind_geometry.cpp:140: returns before any call
    if (B8(p.descVS + dBonesB) != 255 && G(node + nSkin) && !MUT(MUT_SKIN)) {
        if (!c.free) LearnSkin(G(node + nSkin));
        else if (SkinKind(G(node + nSkin)) < 0) return R_SKIN;
    }
    if (G(pass + pLightStage) != W(-1) && !MUT(MUT_LIGHTLIST)) {
        const W head = G(G(node + nLightRoot) + lrHead);
        if (G(head) == head) return R_LIGHTLIST;   // apply_state.cpp:310 throws
    }
    bool clipOff = false;
    if (p.owner != Ld(c.last)) {
        float distance = 0;
        if (B8(p.owner + oClipFlag)) distance = F(p.owner + oClipDist + 4 * mode);
        if (distance > 0 && !MUT(MUT_CLIP)) return R_CLIP;      // enableClip: camera maths + SetClipPlane, old way
        clipOff = true;
    }
    Program& pr = *c.prog;
    pr.n = 0;
    pr.nConsts = 0;
    pr.device = reinterpret_cast<void*>(static_cast<std::uintptr_t>(Ld(c.R + rDevice)));
    pr.pass = pass;
    pr.entry = entry;
    // ---- Bind (bind_geometry.cpp:139-175)
    for (int i = 0; i < p.nStreams && !c.abort; ++i) SimStream(c, static_cast<W>(i), p.stream[i]);
    SimFreq(c, 0, 1);
    SimFreq(c, 1, 1);
    if (clipOff) {
        if (!MUT(MUT_LASTMAT)) St(c, c.last, p.owner);
        SimClipOff(c);
    }
    SimLayout(c, p.layout);
    const W idx = G(G(entry + eMesh) + mIndex);
    const W count = idx ? G(idx + iCount) : 0;
    const W base = G(p.stream[0] + stBaseVertex);
    SimIndices(c, idx, base);
    const bool indexed = idx && B8(sec + sIndexed);
    if (c.abort) return c.abort;
    // ---- Apply (apply_state.cpp:408-437)
    SimBlock(c, p.rsBlock, false);
    if (!c.abort) SimBlock(c, p.ssBlock, true);
    if (p.stencil >= 0) SimRS(c, rsStencil, static_cast<W>(p.stencil));
    SimShader(c, p.vs, false);
    SimShader(c, p.ps, true);
    for (int i = 0; i < p.nTex && !c.abort; ++i) SimTex(c, p.texStage[i], p.texObj[i]);
    if (c.abort) return c.abort;
    Cn cn{c, pass, entry, sec, G(sec + sMaterial), node, p.descVS, p.descPS, mode};
    cn.run();
    if (c.abort) return c.abort;
    W start = G(kRegStart);
    const W vs = B8(p.descVS + dEnd) - start;
    const W ps = B8(p.descPS + dEnd) - start;
    if (static_cast<int>(vs) > 0) {
        SimUpload(c, start, vs, false);
        start = G(kRegStart);
    }
    if (static_cast<int>(B8(p.descPS + dEnd) - start) > 0) SimUpload(c, start, ps, true);
    if (indexed) SimDrawIdx(c, G(sec + sType), G(sec + sFirst), G(sec + sVertices), G(sec + sStart) + count, G(sec + sCount));
    else SimDraw(c, G(sec + sType), G(sec + sFirst) + base, G(sec + sCount));
    return c.abort ? c.abort : R_FAST;
}

// ------------------------------------------------------------------ checking mode compare
void DiffLine(int kind, W pass, W entry, const char* field, std::uint64_t expected, std::uint64_t predicted) {
    ++g_st.diffs[kind];
    if (!g_diffText || g_diffLines[kind] >= kDiffLines) return;
    W sec = entry ? G(entry + eSection) : 0;
    std::snprintf(g_diffText[kind][g_diffLines[kind]++], kDiffLineLen, "%s pass=%08X section=%08X entry=%08X field=%s expected=%llX predicted=%llX",
                  kDiffName[kind], pass, sec, entry, field, static_cast<unsigned long long>(expected), static_cast<unsigned long long>(predicted));
}
int KindOf(std::uint8_t k) {
    switch (k) {
    case OK_STREAM: return DK_STREAM; case OK_FREQ: return DK_FREQ; case OK_DECL: return DK_DECL; case OK_INDICES: return DK_INDEX;
    case OK_RS: return DK_RS; case OK_SS: return DK_SS; case OK_TEX: return DK_TEX; case OK_VS: return DK_VS; case OK_PS: return DK_PS;
    case OK_VSC: return DK_VSC; case OK_PSC: return DK_PSC; case OK_CLIP: return DK_CLIP; default: return DK_ARGS;
    }
}
bool CompareOps(const Program& pred, const Program& cap, W pass, W entry) {
    bool capEngine = false;
    for (int i = 0; i < cap.n; ++i) if (cap.op[i].kind == OK_ENGINE_DRAW) capEngine = true;
    if (!capEngine) ++g_st.engineAbsent;   // r7rec draw-slot hooks not installed: the old way made no EOP_DRAW
    int i = 0, j = 0;
    bool same = true;
    char field[48];
    for (;;) {
        while (i < pred.n && !capEngine && pred.op[i].kind == OK_ENGINE_DRAW) ++i;
        if (i >= pred.n && j >= cap.n) break;
        if (i >= pred.n || j >= cap.n) {
            const Op& o = i < pred.n ? pred.op[i] : cap.op[j];
            std::snprintf(field, sizeof field, "%s op %d kind %d", i < pred.n ? "extra" : "missing", i < pred.n ? i : j, o.kind);
            DiffLine(KindOf(o.kind), pass, entry, field, j < cap.n ? cap.op[j].kind : 0, i < pred.n ? pred.op[i].kind : 0);
            return false;
        }
        const Op& e = cap.op[j];
        const Op& q = pred.op[i];
        if (e.kind != q.kind) {
            std::snprintf(field, sizeof field, "op %d kind", j);
            DiffLine(KindOf(e.kind), pass, entry, field, e.kind, q.kind);
            return false;
        }
        const W ev[6] = {e.a, e.b, e.c, e.d, e.e, e.g}, qv[6] = {q.a, q.b, q.c, q.d, q.e, q.g};
        static const char* const kF = "abcdeg";
        for (int k = 0; k < 6; ++k)
            if (ev[k] != qv[k]) { std::snprintf(field, sizeof field, "op %d .%c", j, kF[k]); DiffLine(KindOf(e.kind), pass, entry, field, ev[k], qv[k]); same = false; break; }
        if (e.kind == OK_VSC || e.kind == OK_PSC) {
            if (e.a == q.a && e.b == q.b && e.p && q.p && std::memcmp(e.p, q.p, 16 * e.b)) {
                const unsigned char* x = static_cast<const unsigned char*>(e.p);
                const unsigned char* y = static_cast<const unsigned char*>(q.p);
                W r = 0;
                while (r < e.b && !std::memcmp(x + 16 * r, y + 16 * r, 16)) ++r;
                std::snprintf(field, sizeof field, "op %d c%u", j, e.a + r);
                DiffLine(KindOf(e.kind), pass, entry, field, Ld(x + 16 * r), Ld(y + 16 * r));
                same = false;
            }
        } else if (e.kind == OK_CLIP) {
            if (e.p && q.p && std::memcmp(e.p, q.p, 16)) { DiffLine(DK_CLIP, pass, entry, "plane", 0, 1); same = false; }
        } else if (e.p != q.p) {
            std::snprintf(field, sizeof field, "op %d .p", j);
            DiffLine(KindOf(e.kind), pass, entry, field, reinterpret_cast<std::uintptr_t>(e.p), reinterpret_cast<std::uintptr_t>(q.p));
            same = false;
        }
        ++i;
        ++j;
    }
    return same;
}
bool CompareGuest(Ctx& c, W pass, W entry) {
    bool same = true;
    char field[48];
    const W R = G(kRenderer);
    for (W off = 0; off < kRendererBytes; off += 4)
        if (Ld(M(R + off)) != Ld(c.R + off)) {
            std::snprintf(field, sizeof field, "renderer+%X", off);
            DiffLine(DK_GUEST, pass, entry, field, Ld(M(R + off)), Ld(c.R + off));
            same = false;
            break;
        }
    for (int px = 0; px < 2; ++px) {
        const unsigned char* real = M(px ? kPsMirror : kVsMirror);
        const unsigned char* mine = px ? c.psm : c.vsm;
        if (std::memcmp(real, mine, kMirrorBytes)) {
            W r = 0;
            while (!std::memcmp(real + 16 * r, mine + 16 * r, 16)) ++r;
            std::snprintf(field, sizeof field, "%s mirror c%u", px ? "ps" : "vs", r);
            DiffLine(DK_GUEST, pass, entry, field, Ld(real + 16 * r), Ld(mine + 16 * r));
            same = false;
        }
    }
    if (G(kLastMaterial) != Ld(c.last)) { DiffLine(DK_GUEST, pass, entry, "lastMaterial 108FBF4", G(kLastMaterial), Ld(c.last)); same = false; }
    for (int i = 0; i < c.nNode; ++i) {
        const NodeOv& o = c.node[i];
        if (std::memcmp(M(o.node + kNodeCacheFrom), o.d, kNodeBytes)) {
            W k = 0;
            while (Ld(M(o.node + kNodeCacheFrom + k)) == Ld(o.d + k)) k += 4;
            std::snprintf(field, sizeof field, "node %08X+%X", o.node, kNodeCacheFrom + k);
            DiffLine(DK_GUEST, pass, entry, field, Ld(M(o.node + kNodeCacheFrom + k)), Ld(o.d + k));
            same = false;
            break;
        }
    }
    for (int i = 0; i < c.nRef; ++i) {
        const W obj = c.ref[i].obj;
        int net = 0;
        bool first = true;
        for (int k = 0; k < c.nRef; ++k) if (c.ref[k].obj == obj) { if (k < i) first = false; net += c.ref[k].delta; }
        if (!first) continue;
        const W expect = c.ref[i].before + static_cast<W>(net);
        if (G(obj + 4) != expect) {
            std::snprintf(field, sizeof field, "refcount %08X+4", obj);
            DiffLine(DK_GUEST, pass, entry, field, G(obj + 4), expect);
            same = false;
        }
    }
    return same;
}

// ------------------------------------------------------------------ frame state
W g_mainTid = 0;
std::uint64_t g_frame = 0;
int g_frameMode = 0;       // behaviour of the current frame: 0 = old way (A/B old half), 1 = fast, 2 = checking
int g_checkLeft = 0;
std::uint32_t g_bindsFrame = 0;
std::uint64_t g_lastTsc = 0;
double g_ticksPerMs = 0;   // rdtsc ticks per ms, measured against frameMs
double g_tscSum = 0, g_msSum = 0;
std::uint64_t g_logFrame = 0;
// A/B halves
constexpr int kAbSamples = 8192;
struct Half { std::uint64_t n; double sum, sum2; int fill; float* sample; };
Half g_half[2];            // 0 = fast, 1 = old way
float* g_abBuf = nullptr;
int g_abPhase = 0;         // 0 fast, 1 old
std::uint64_t g_abSince = 0, g_abSwitches = 0;
std::uint64_t g_windowTicksStart = 0, g_windowFastStart = 0, g_windowFrames = 0;

int Policy(int grp) {      // 0 = predict and use, 2 = predict and compare, -1 = old way (reason R_GROUP_*)
    (void)grp;
    return g_frameMode == 2 ? 2 : 0;
}

void FrameModeUpdate() {
    if (g_set.mode == 2) { g_frameMode = 2; return; }
    if (g_set.mode != 1) { g_frameMode = 0; return; }
    if (g_checkLeft > 0) { g_frameMode = 2; return; }
    if (g_set.ab > 0) { g_frameMode = g_abPhase ? 0 : 1; return; }
    g_frameMode = 1;
}
}  // namespace

// ------------------------------------------------------------------ public API
namespace {
// GROUP PREDICATE (S1, CHUA THU; facts\group_threads.md a): two independent signals must agree.
//   1. render mode of the draw's camera [[entry+10h]+198h] (B4487E / B44887; written by B6FDF0 SetRenderMode).
//      PROVEN: 2 is set only for the four ShadowBufferCameras (A8E5F9..A8E61C, all 22 B6FDF0 call sites checked).
//   2. the manager job label {u32 length [mgr+684h], char* [mgr+688h]}, mgr = [F8D39Ch], set by job execute B1D950 (B1D9BB)
//      from the cascade submit A8F328 ("SHBU"); B156C0 sets "DRSH" (B15EE9) / "SCNE" (B1612F); ocean "REFL" (B9F670).
//   shadow = mode 2 AND "SHBU" (PROVEN pair). drsh = mode 6 AND "DRSH", scne = mode 0 AND "SCNE", reflect = mode 1 AND "REFL"
//   (SUSPECT: only the label sites were seen). One signal without the other = uncertain: old way, counted (group_uncertain).
int Classify(W entry, bool& uncertain) {
    uncertain = false;
    const W cam = G(entry + eView);
    const W mode = cam ? G(cam + vMode) : 0xFFFFFFFFu;
    const W mgr = G(kManager);
    W label = 0;
    if (mgr && G(mgr + mgLabelLen) == 4 && G(mgr + mgLabelText)) label = G(G(mgr + mgLabelText));
    static const struct { W mode, label; int group; } kMap[] = {
        {2, 0x55424853u /*SHBU*/, GR_SHADOW}, {1, 0x4C464552u /*REFL*/, GR_REFLECT}, {6, 0x48535244u /*DRSH*/, GR_DRSH},
        {0, 0x454E4353u /*SCNE*/, GR_SCNE}};
    for (const auto& k : kMap) {
        const bool m = mode == k.mode, l = label == k.label;
        if (m && l) return k.group;
        if (m != l && (k.group == GR_SHADOW || m)) { uncertain = true; return GR_UNKNOWN; }
    }
    return GR_UNKNOWN;
}
}  // namespace

int GroupOf(std::uint32_t pass, std::uint32_t entry) {
    (void)pass;
    bool uncertain;
    return Classify(entry, uncertain);
}

void Configure(const Settings& s) {
    g_set = s;
    g_log = s.log;
    g_on = 0;
    if (s.mode != 1 && s.mode != 2) { SPLOG("short_path: off (short_path=%d)", s.mode); return; }
    if (!g_pk) {
        g_pk = new (std::nothrow) Packet[kPackets];
        g_snap = new (std::nothrow) Snap[kSnapPool];
        g_snapGroup = new (std::nothrow) std::uint8_t[kSnapPool];
        g_prog = new (std::nothrow) Program;
        g_cap = new (std::nothrow) Program;
        g_rcopy = new (std::nothrow) unsigned char[kRendererBytes + 64];
        g_vcopy = new (std::nothrow) unsigned char[2 * (kMirrorBytes + 256)];
        g_nodes = new (std::nothrow) NodeOv[kMaxNodes];
        g_diffText = new (std::nothrow) char[DK_COUNT][kDiffLines][kDiffLineLen];
        g_abBuf = new (std::nothrow) float[2 * kAbSamples];
        if (!g_pk || !g_snap || !g_snapGroup || !g_prog || !g_cap || !g_rcopy || !g_vcopy || !g_nodes || !g_diffText || !g_abBuf) {
            SPLOG("short_path: out of memory, OFF");
            return;
        }
        std::memset(g_pk, 0, sizeof(Packet) * kPackets);
        g_half[0].sample = g_abBuf;
        g_half[1].sample = g_abBuf + kAbSamples;
    }
    g_checkLeft = s.mode == 1 ? s.checkFrames : 0;
    FrameModeUpdate();
    g_on = s.groups ? 1 : 0;
    SPLOG("short_path: mode %d groups 0x%X check_frames %d ab %d special %d -> %s (CHUA THU)", s.mode, s.groups, s.checkFrames, s.ab,
          s.fastSpecial, g_on ? "ON" : "off (no group)");
}

void Bind(std::uint32_t pass, std::uint32_t entry, std::uint32_t arg, OldWayFn oldWay) {
    const std::uint64_t t0 = __rdtsc();
    const W tid = g_tid();
    if (tid != g_mainTid || !g_mainTid) {   // not the OnFrame thread (or before the first OnFrame): old way
        ++g_st.otherThread;
        oldWay(pass, entry, arg);
        return;
    }
    ++g_bindsFrame;
    bool uncertain;
    const int grp = Classify(entry, uncertain);
    std::uint64_t* reason = g_st.reason[grp];
    ++g_st.draws[grp];
    auto old = [&](int r) {
        ++reason[r];
        oldWay(pass, entry, arg);
        g_st.pathTicks += __rdtsc() - t0;
    };
    if (grp == GR_UNKNOWN && !(g_set.groups & 1u << GR_UNKNOWN)) return old(uncertain ? R_GROUP_UNCERTAIN : R_GROUP_UNKNOWN);
    if (!(g_set.groups & (1u << grp))) return old(R_GROUP_OFF);
    if (g_frameMode == 0) return old(R_AB);
    const bool check = g_frameMode == 2;
    if (B8(kWorker) && !MUT(MUT_WORKER)) return old(R_WORKER);
    if (!g_recorder.submit && !check) return old(R_NOREC);
    if (g_recorder.groupBusy && g_recorder.groupBusy()) return old(R_GROUPBUSY);
    if (B8(G(kManager) + mgStats) && !MUT(MUT_STATS)) return old(R_STATS);   // apply_state.cpp:333 statistics rows
    // packet
    const W sec = G(entry + eSection);
    bool full;
    Packet* p = Find(pass, sec, full);
    if (!p) {
        ++g_st.flushes;
        ReleasePackets();
        ++g_gen;
        return old(R_FULL);
    }
    // Not compared: p->recGen (a native object was destroyed). Packets hold no native pointers, natives are read per draw; with it every packet was thrown
    // away ~5 times a frame (a68 check flight: 16.7 M of 21.4 M draws). Device reset and mission end empty the table and raise g_gen themselves.
    if (p->gen != g_gen) {
        const bool first = p->gen == 0;
        Build(*p, pass, sec);
        return old(first ? R_MISS : R_GEN);
    }
    for (std::uint32_t i = 0; i < p->snapN; ++i) {
        const Snap& s = g_snap[p->snapOff + i];
        if (G(s.addr) != s.value) { Build(*p, pass, sec); return old(R_STALE); }
    }
    if (p->reason) return old(p->reason);
    // prediction
    Ctx& c = g_ctx;
    c.check = check;
    c.abort = 0;
    c.prog = g_prog;
    c.nUndo = 0;
    c.nRef = 0;
    c.nNode = 0;
    c.node = g_nodes;
    const W R = G(kRenderer);
    if (check) {
        std::memcpy(g_rcopy, M(R), kRendererBytes);
        std::memcpy(g_vcopy, M(kVsMirror), kMirrorBytes);
        std::memcpy(g_vcopy + kMirrorBytes + 256, M(kPsMirror), kMirrorBytes);
        std::memcpy(g_lastCopy, M(kLastMaterial), 4);
        c.R = g_rcopy;
        c.vsm = g_vcopy;
        c.psm = g_vcopy + kMirrorBytes + 256;
        c.last = g_lastCopy;
    } else {
        c.R = M(R);
        c.vsm = M(kVsMirror);
        c.psm = M(kPsMirror);
        c.last = M(kLastMaterial);
        if (MUT(MUT_MIRROR)) {
            std::memcpy(g_mutMirror[0], c.vsm, kMirrorBytes);
            std::memcpy(g_mutMirror[1], c.psm, kMirrorBytes);
            c.vsm = g_mutMirror[0];
            c.psm = g_mutMirror[1];
        }
    }
    bool special = false;
    int r = Predict(c, pass, entry, *p, special);
    if (r == R_FAST && special && !g_set.fastSpecial && !check) r = R_SPECIAL;
    if (check) {
        // checking: nothing was written; the old way draws, its device calls are captured and compared
        ++reason[r == R_FAST && special && !g_set.fastSpecial ? R_SPECIAL : r];
        const bool cap = g_recorder.captureBegin && g_recorder.captureEnd;
        if (cap) { g_cap->n = 0; g_cap->nConsts = 0; g_recorder.captureBegin(g_cap); }
        oldWay(pass, entry, arg);
        if (cap) g_recorder.captureEnd();
        if (r == R_FAST) {
            ++g_st.fast[grp];
            ++g_st.compared;
            if (cap) CompareOps(*g_prog, *g_cap, pass, entry);
            else ++g_st.capMissing;
            CompareGuest(c, pass, entry);
        }
        g_st.pathTicks += __rdtsc() - t0;
        return;
    }
    if (r != R_FAST) {
        UndoAll(c);
        ++g_st.undone;
        return old(r);
    }
    if (!g_recorder.submit(*g_prog)) {   // nothing happened: renderer bytes back, the old way runs
        if (!MUT(MUT_UNDO)) UndoAll(c);
        ++g_st.submitFail;
        return old(R_SUBMIT);
    }
    for (int i = 0; i < c.nRef; ++i) {   // the listed AddRef / Release, in the old way's order
        if (c.ref[i].delta > 0) AddRefObj(c.ref[i].obj);
        else ReleaseObj(c.ref[i].obj);
    }
    ++reason[R_FAST];
    ++g_st.fast[grp];
    const std::uint64_t dt = __rdtsc() - t0;
    g_st.pathTicks += dt;
    g_st.fastTicks += dt;
}

void OnFrame(double frameMs) {
    g_mainTid = g_tid();
    if (!g_pk) return;
    const std::uint64_t now = __rdtsc();
    if (g_lastTsc && frameMs > 0.1 && frameMs < 1000) {
        g_tscSum += static_cast<double>(now - g_lastTsc);
        g_msSum += frameMs;
        if (g_msSum > 0) g_ticksPerMs = g_tscSum / g_msSum;
    }
    g_lastTsc = now;
    // A/B: the frame that just ended belongs to the half that was active during it
    if (g_set.mode == 1 && g_set.ab > 0 && g_checkLeft <= 0 && g_frame > 0) {
        Half& h = g_half[g_abPhase];
        if (g_abSince >= 30 && g_bindsFrame >= 1500 && frameMs > 0) {
            ++h.n;
            h.sum += frameMs;
            h.sum2 += frameMs * frameMs;
            h.sample[h.fill++ % kAbSamples] = static_cast<float>(frameMs);
        }
        if (++g_abSince >= static_cast<std::uint64_t>(g_set.ab)) { g_abPhase ^= 1; g_abSince = 0; ++g_abSwitches; }
    }
    ++g_frame;
    g_bindsFrame = 0;
    if (g_checkLeft > 0) --g_checkLeft;
    FrameModeUpdate();
    if (g_frame - g_logFrame >= 600) { LogStats(false); g_logFrame = g_frame; }
}

void OnMissionStart() {
    if (g_set.mode == 1) g_checkLeft = g_set.checkFrames;
    FrameModeUpdate();
}

void ReleaseAll(const char* why) {
    if (!g_pk) return;
    const std::uint32_t n = g_packetsUsed;
    ReleasePackets();
    ++g_gen;
    ++g_st.flushes;
    SPLOG("short_path: release all (%s): %u packets", why ? why : "?", n);
}

void LogStats(bool atExit) {
    if (!g_log || !g_pk) return;
    char line[2048];
    int len = std::snprintf(line, sizeof line, "BSPCHECK short_path:%s mode %d groups 0x%X frame %llu packets %u builds %llu flushes %llu",
                            atExit ? " (exit)" : "", g_set.mode, g_set.groups, static_cast<unsigned long long>(g_frame), g_packetsUsed,
                            static_cast<unsigned long long>(g_st.builds), static_cast<unsigned long long>(g_st.flushes));
    for (int gI = 0; gI < GR_COUNT; ++gI) {
        if (!g_st.draws[gI]) continue;
        len += std::snprintf(line + len, sizeof line - len, " | %s draws %llu fast %llu old", kGroupName[gI],
                             static_cast<unsigned long long>(g_st.draws[gI]), static_cast<unsigned long long>(g_st.fast[gI]));
        for (int r = 1; r < R_COUNT && len < static_cast<int>(sizeof line) - 64; ++r)
            if (g_st.reason[gI][r]) len += std::snprintf(line + len, sizeof line - len, " %s=%llu", kReasonName[r], static_cast<unsigned long long>(g_st.reason[gI][r]));
    }
    const double frames = static_cast<double>(g_frame - g_windowFrames);
    if (g_ticksPerMs > 0 && frames > 0 && len < static_cast<int>(sizeof line) - 96)
        len += std::snprintf(line + len, sizeof line - len, " | ms/frame in path %.3f (fast draws %.3f)",
                             (g_st.pathTicks - g_windowTicksStart) / g_ticksPerMs / frames, (g_st.fastTicks - g_windowFastStart) / g_ticksPerMs / frames);
    if (len < static_cast<int>(sizeof line) - 96)
        std::snprintf(line + len, sizeof line - len, " | other thread %llu submit_false %llu undone %llu",
                      static_cast<unsigned long long>(g_st.otherThread), static_cast<unsigned long long>(g_st.submitFail), static_cast<unsigned long long>(g_st.undone));
    g_log("%s", line);
    g_windowTicksStart = g_st.pathTicks;
    g_windowFastStart = g_st.fastTicks;
    g_windowFrames = g_frame;
    // checking
    std::uint64_t total = 0;
    for (int k = 0; k < DK_COUNT; ++k) total += g_st.diffs[k];
    len = std::snprintf(line, sizeof line, "BSPCHECK short_check:%s compared %llu diffs %llu {", atExit ? " (exit)" : "",
                        static_cast<unsigned long long>(g_st.compared), static_cast<unsigned long long>(total));
    for (int k = 0; k < DK_COUNT; ++k)
        len += std::snprintf(line + len, sizeof line - len, "%s%s %llu", k ? ", " : "", kDiffName[k], static_cast<unsigned long long>(g_st.diffs[k]));
    std::snprintf(line + len, sizeof line - len, "} capture_missing %llu engine_draw_absent %llu", static_cast<unsigned long long>(g_st.capMissing),
                  static_cast<unsigned long long>(g_st.engineAbsent));
    g_log("%s", line);
    if (g_diffText)
        for (int k = 0; k < DK_COUNT; ++k)
            for (; g_diffLogged[k] < g_diffLines[k]; ++g_diffLogged[k]) g_log("BSPCHECK short_check diff %d: %s", g_diffLogged[k] + 1, g_diffText[k][g_diffLogged[k]]);
    // A/B
    if (g_set.mode == 1 && g_set.ab > 0) {
        double mean[2] = {}, var[2] = {}, med[2] = {};
        for (int h = 0; h < 2; ++h) {
            const Half& x = g_half[h];
            if (!x.n) continue;
            mean[h] = x.sum / x.n;
            var[h] = x.n > 1 ? (x.sum2 - x.sum * mean[h]) / (x.n - 1) : 0;
            const int m = std::min(x.fill, kAbSamples);
            static float tmp[kAbSamples];
            std::memcpy(tmp, x.sample, sizeof(float) * m);
            std::nth_element(tmp, tmp + m / 2, tmp + m);
            med[h] = m ? tmp[m / 2] : 0;
        }
        const double se = std::sqrt((g_half[0].n ? var[0] / g_half[0].n : 0) + (g_half[1].n ? var[1] / g_half[1].n : 0));
        g_log("BSPCHECK short_ab: every %d frames, switches %llu (first 30 frames after a switch and frames < 1500 Bind calls dropped) | "
              "fast n %llu mean %.3f median %.3f ms | old n %llu mean %.3f median %.3f ms | old - fast %.3f ms (se %.3f)",
              g_set.ab, static_cast<unsigned long long>(g_abSwitches), static_cast<unsigned long long>(g_half[0].n), mean[0], med[0],
              static_cast<unsigned long long>(g_half[1].n), mean[1], med[1], mean[1] - mean[0], se);
    }
}

// ------------------------------------------------------------------ test interface
namespace test {
#ifdef SP_MUTATIONS
int g_mutation = 0;
int MutationCount() { return MUT_COUNT_; }
const char* MutationName(int m) { return m >= 0 && m < MUT_COUNT_ ? kMutName[m] : "?"; }
#endif
void SetGuest(std::uintptr_t base, InvokeFn invoke, std::uint32_t (*threadId)()) {
    g_base = base;
    if (invoke) g_invoke = invoke;
    if (threadId) g_tid = threadId;
    for (auto& s : g_shape) s = GetterShape{0, -1, -1, -1};
    g_lightFnOk = -1;
}
Counts Get() {
    Counts c{};
    for (int gI = 0; gI < GR_COUNT; ++gI) {
        c.draws[gI] = g_st.draws[gI];
        c.fast[gI] = g_st.fast[gI];
        for (int r = 0; r < R_COUNT; ++r) c.reason[r] += g_st.reason[gI][r];
    }
    c.builds = g_st.builds; c.flushes = g_st.flushes; c.compared = g_st.compared; c.submitFail = g_st.submitFail; c.undone = g_st.undone;
    c.packets = g_packetsUsed;
    for (int k = 0; k < DK_COUNT; ++k) c.diffs += g_st.diffs[k];
    return c;
}
const char* ReasonName(int r) { return r >= 0 && r < R_COUNT ? kReasonName[r] : nullptr; }
void Reset() {
    if (g_pk) { std::memset(g_pk, 0, sizeof(Packet) * kPackets); }
    g_packetsUsed = 0; g_gen = 1;
    g_st = Stats{};
    for (int& n : g_diffLines) n = 0;
    for (int& n : g_diffLogged) n = 0;
    g_mainTid = 0; g_frame = 0; g_bindsFrame = 0; g_logFrame = 0; g_lastTsc = 0; g_tscSum = g_msSum = 0; g_ticksPerMs = 0;
    g_half[0].n = g_half[1].n = 0; g_half[0].sum = g_half[1].sum = g_half[0].sum2 = g_half[1].sum2 = 0; g_half[0].fill = g_half[1].fill = 0;
    g_abPhase = 0; g_abSince = 0; g_abSwitches = 0; g_windowTicksStart = g_windowFastStart = g_windowFrames = 0;
    for (auto& s : g_shape) s = GetterShape{0, -1, -1, -1};
    g_checkLeft = g_set.mode == 1 ? g_set.checkFrames : 0;
    FrameModeUpdate();
}
}  // namespace test
}  // namespace sp
