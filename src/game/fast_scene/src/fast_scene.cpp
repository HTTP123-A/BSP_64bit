// fast_scene.cpp (claude3 modern_algos_1312 p6, 13/12/2026; CHUA THU in game). Entries, switches and report of fast_scene.h.
// [fast_scene] enabled=0|1|2 (default 0 = nothing installed, no cost; 1 = on; 2 = on + compare with the exe's small functions)
//   traverse=1 node=1 group=1 object=1 mesh=1 collect=1 particle=1 lod=1   one key per exe function (with enabled only)
//   prefetch=1   order of the last walk of the same camera as a prefetch hint
// Every part replaces the jump (a C++ port of before) or the first bytes of one exe function; needs no other section.
#include "ultra.h"
#include "fast_scene.h"
#include "cascade_walk.h"
#include "../../../dll/features/frame_packet_core.h"   // [frame_packet] walk: one walk for the 4 shadow cascades
#include <cstring>

namespace fast_scene {
Stats st; long mode, prefetch; u32 live, origCollect, origParticle;
Walk walk; volatile long walkTid; u32 g_noHint;
#define B2(i) ((i & 1) | (i & 2) << 1 | (i & 4) << 2 | (i & 8) << 3 | (i & 16) << 4 | (i & 32) << 5 | (i & 64) << 6 | (i & 128) << 7)
#define B8(i) B2((i)), B2((i + 1)), B2((i + 2)), B2((i + 3)), B2((i + 4)), B2((i + 5)), B2((i + 6)), B2((i + 7))
#define B64(i) B8(i), B8(i + 8), B8(i + 16), B8(i + 24), B8(i + 32), B8(i + 40), B8(i + 48), B8(i + 56)
const uint16_t kEven[256] = {B64(0), B64(64), B64(128), B64(192)};   // bit i -> bit 2i

namespace {
View g_views[kViews]; u32 g_nextView;
volatile long g_logged;

// entries with the exe's convention: thiscall, callee removes the stack arguments
void __fastcall HTraverse(u32 scene, u32, u32 ctx) { Traverse(scene, ctx); }
void __fastcall HNode(u32 n, u32, u32 ctx, float a, float b, u32 flags) { DrawNode(n, ctx, a, b, flags); }
void __fastcall HGroup(u32 n, u32, u32 ctx, float, float b, u32 flags) { DrawGroup(n, ctx, b, flags); }
void __fastcall HObject(u32 n, u32, u32 ctx, float a, float b, u32 flags) { DrawObject(n, ctx, a, b, flags); }
void __fastcall HParticles(u32 n, u32, u32 ctx, float a, float b, u32 flags) { DrawParticles(n, ctx, a, b, flags); }
void __fastcall HLod(u32 n, u32, u32 ctx, float a, float b, u32 flags) { DrawLod(n, ctx, a, b, flags); }
void __fastcall HMesh(u32 mesh, u32, u32 ctx, u32 node, float value, float second, u32 flags) { DrawMesh(mesh, ctx, node, value, second, flags); }
void __fastcall HCollect(u32 list, u32, u32 entry) { PerMesh pm; pm.distOk = pm.zOk = false; Collect(list, entry, pm); }

// the overwritten first bytes, then the rest of the exe's function
u32 g_collectBody = 0xB1DFF7, g_particleBody = 0xAF73A5;
__declspec(naked) void TrampCollect() { __asm { push -1 } __asm { push 0CBCB0Bh } __asm { jmp dword ptr [g_collectBody] } }
__declspec(naked) void TrampParticle() { __asm { push ebx } __asm { mov ebx, [esp + 8] } __asm { jmp dword ptr [g_particleBody] } }

struct Site { u32 bit, va; u8 n, bytes[9]; const void* fn; const char* key; u32* orig; const void* tramp; };
const Site kSites[] = {
    {P_TRAVERSE, 0xB72190, 5, {0xF3, 0x0F, 0x10, 0x41, 0x18}, reinterpret_cast<const void*>(&HTraverse), "traverse", nullptr, nullptr},
    {P_NODE, 0xB6D990, 5, {0x57, 0x8B, 0xF9, 0xF3, 0x0F}, reinterpret_cast<const void*>(&HNode), "node", nullptr, nullptr},
    {P_GROUP, 0xB8EF10, 8, {0x83, 0xEC, 0x18, 0x53, 0x8B, 0x5C, 0x24, 0x20}, reinterpret_cast<const void*>(&HGroup), "group", nullptr, nullptr},
    {P_OBJECT, 0xB748E0, 7, {0x83, 0xEC, 0x34, 0x8B, 0x44, 0x24, 0x38}, reinterpret_cast<const void*>(&HObject), "object", nullptr, nullptr},
    {P_MESH, 0xB72F80, 7, {0x83, 0xEC, 0x18, 0x8B, 0x44, 0x24, 0x1C}, reinterpret_cast<const void*>(&HMesh), "mesh", nullptr, nullptr},
    {P_COLLECT, 0xB1DFF0, 7, {0x6A, 0xFF, 0x68, 0x0B, 0xCB, 0xCB, 0x00}, reinterpret_cast<const void*>(&HCollect), "collect", &origCollect, reinterpret_cast<const void*>(&TrampCollect)},
    {P_PARTICLE, 0xAF73A0, 5, {0x53, 0x8B, 0x5C, 0x24, 0x08}, reinterpret_cast<const void*>(&HParticles), "particle", &origParticle, reinterpret_cast<const void*>(&TrampParticle)},
    {P_LOD, 0xAE23F0, 7, {0x53, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10}, reinterpret_cast<const void*>(&HLod), "lod", nullptr, nullptr},
};
__forceinline u32 Va(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }

bool Place(const Site& s) {
    u8* e = reinterpret_cast<u8*>(static_cast<uintptr_t>(s.va));
    const bool fresh = !memcmp(e, s.bytes, s.n);
    if (!fresh && e[0] != 0xE9) { ultra::Log("FASTSCENE: unknown bytes at %08X, part '%s' not installed", s.va, s.key); return false; }
    if (s.orig) *s.orig = fresh ? Va(s.tramp) : s.va + 5 + R(s.va + 1);
    const u32 rel = Va(s.fn) - (s.va + 5); DWORD old;
    if (!VirtualProtect(e, s.n, PAGE_EXECUTE_READWRITE, &old)) return false;
    e[0] = 0xE9; memcpy(e + 1, &rel, 4);
    if (fresh) for (u32 i = 5; i < s.n; ++i) e[i] = 0x90;
    VirtualProtect(e, s.n, old, &old); FlushInstructionCache(GetCurrentProcess(), e, s.n);
    return true;
}
void Flush() {
    ultra::Log("FASTSCENE walks=%ld nodes=%ld groups=%ld objects=%ld meshes=%ld entries=%ld particles=%ld lods=%ld exe_collect=%ld order known %.1f%% checks=%ld bad=%ld",
               st.walks, st.nodes, st.groups, st.objects, st.meshes, st.entries, st.particles, st.lods, st.slow,
               st.steps ? 100.0 * static_cast<double>(st.hits) / static_cast<double>(st.steps) : 0.0, st.checks, st.bad);
    if (mode > 1) ultra::Log("BSPCHECK fast_scene_calls=%ld fast_scene_bad=%ld", st.checks, st.bad);
}
}  // namespace

extern "C" void fast_scene_differs(const char* what, u32 a, u32 b) {
    ++st.bad;
    if (_InterlockedIncrement(&g_logged) <= 20) ultra::Log("FASTSCENE differs: %s exe %08X ours %08X", what, a, b);
}

void CheckLive() {                                             // another hook in front of ours (view_cull) keeps being called
    u32 l = 0;
    for (const Site& s : kSites)
        if (Rd<u8>(s.va) == 0xE9 && R(s.va + 1) == Va(s.fn) - (s.va + 5)) l |= s.bit;
    live = l;
}
View* ViewOf(u32 cam, u32 frame) {                      // nullptr: an outer walk (further up the stack) uses it
    for (View& v : g_views) if (v.cam == cam) return v.busy > frame ? nullptr : &v;
    View& v = g_views[g_nextView++ % kViews];
    if (v.busy > frame) return nullptr;
    v.cam = cam;                                               // the old order stays: the top list is the same for all cameras
    return &v;
}

__declspec(noinline) void Draw(u32 n, u32 ctx, float a, float b, u32 flags, u32* hint) {
    const u32 fn = R(R(n) + 0x20);
    *hint = n;
    switch (fn) {
    case 0xB6D990: if (live & P_NODE) { DrawNode(n, ctx, a, b, flags); return; } break;
    case 0xB8EF10: if (live & P_GROUP) { DrawGroup(n, ctx, b, flags); return; } break;
    case 0xB748E0: if (live & P_OBJECT) { if (const u32 m = R(n + 0x180)) *hint = m; DrawObject(n, ctx, a, b, flags); return; } break;
    case 0xAF73A0: if (live & P_PARTICLE) { *hint = R(n + 0x18C); DrawParticles(n, ctx, a, b, flags); return; } break;
    case 0xAE23F0: if (live & P_LOD) { DrawLod(n, ctx, a, b, flags); return; } break;
    }
    Exe<void>(fn, n, ctx, a, b, flags);
}

static void TraverseOne(u32 scene, u32 ctx);
void Traverse(u32 scene, u32 ctx) {
    ++st.walks;
    CheckLive();
    if (!ultra::fpk::g_on || R(R(ctx + 8) + 0x198) != 2) { TraverseOne(scene, ctx); return; }
    const unsigned long long from = ultra::fpk::Cfg().abFrames > 0 ? __rdtsc() : 0;
    if (!CascadeWalk(scene, ctx)) TraverseOne(scene, ctx);
    if (from) ultra::fpk::WalkTicks(__rdtsc() - from);
}
static void TraverseOne(u32 scene, u32 ctx) {
    const float a = F(scene + 0x18);
    const u32 cam = R(ctx + 8);
    u32 n = R(scene + 0xC);
    const long tid = static_cast<long>(__readfsdword(0x24)), was = prefetch ? _InterlockedCompareExchange(&walkTid, tid, 0) : -1;
    const u32 frame = Va(_AddressOfReturnAddress());
    View* v = was == 0 || was == tid ? ViewOf(cam, frame) : nullptr;   // another thread walks right now: without hints
    if (!v) {
        if (was == 0) walkTid = 0;
        for (; n; n = R(n + 0x3C)) if (R(cam + 0x19C) & R(n + 0x48)) Draw(n, ctx, a, 1.0f, 0, &g_noHint);
        return;
    }
    const Walk outer = walk;                                   // a walk inside a walk (another view): put the outer one back
    v->busy = frame;
    walk.top.begin(&v->top); walk.nodes.begin(&v->nodes); walk.ents.begin(&v->ents);
    for (; n; n = R(n + 0x3C)) {
        const u32 p = walk.top.pos;
        TopTrail::Ent& e = walk.top.step(n, [](const TopTrail::Ent&) {});
        e.w[1] = walk.nodes.w; e.w[2] = walk.ents.w;
        if (walk.top.pos > p) { const TopTrail::Ent& o = walk.top.old[walk.top.pos - 1]; walk.nodes.at(o.w[1]); walk.ents.at(o.w[2]); }
        u32* hint = NodeStep(n);
        if (R(cam + 0x19C) & R(n + 0x48)) Draw(n, ctx, a, 1.0f, 0, hint);
    }
    walk.top.end(); walk.nodes.end(); walk.ents.end();
    v->busy = 0;
    walk = outer; walkTid = was;
}

void Install() {
    mode = ultra::IniInt("fast_scene", "enabled", 0);
    if (mode <= 0) return;
    prefetch = ultra::IniInt("fast_scene", "prefetch", 1);
    u32 want = 0, done = 0;
    for (const Site& s : kSites) if (ultra::IniInt("fast_scene", s.key, 1)) { want |= s.bit; if (Place(s)) done |= s.bit; }
    CheckLive();
    ultra::AddFlush(&Flush);
    ultra::Log("FASTSCENE: scene walk in plain C++, parts %02X of %02X, prefetch=%ld, %s (CHUA THU)", done, want, prefetch, mode > 1 ? "comparing" : "no compare");
    ultra::CompRegister("fast_scene", "replace", [](ultra::CompStats& c) { c.calls = st.entries; c.fallback = st.slow; c.bad = st.bad; });
}
}  // namespace fast_scene
