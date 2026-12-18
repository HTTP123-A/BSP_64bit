// cascade_walk.cpp (render64_e2_1312 E2, 14/12/2026; CHUA THU in game). See cascade_walk.h.
//
// What the four walks write that somebody reads later (bytes of the exe, work\NOTES.md):
//   - caches that are filled when first needed: node world matrix +F0h / flag +5Ch, node sphere +138h / +13Ch, camera matrices.
//     Filled here by the same functions (Refresh, Sphere, Classify, Cutoff), once instead of four times.
//   - new 40-byte entries in the pool [108FE88h] and in the two lists of each command: kept for everything that is not in the packet.
//   - node classes with their own "draw" or "ready" function (waterdrops BC1230, flags 70AC00, fish 708120, skin B90490, LOD bushes
//     AE23F0): not followed here; each cascade calls the old function, in the old cascade order.
//   No visible flag and no frame stamp is written by any of them.
// Same values as fast_scene.h (the functions are the same or copied line by line), so the set of surfaces per cascade is the same.
#include "ultra.h"
#include "fast_scene.h"
#include "cascade_walk.h"
#include "../../../dll/features/frame_packet_core.h"

namespace fast_scene {
View* ViewOf(u32 cam, u32 frame);

namespace {
namespace fpk = ultra::fpk;
constexpr u32 kJobVt = 0xD5B570;                               // job "walk one shadow cascade": slot 0 = A8AE50
constexpr u32 kPool = 0x109CF08;                               // job pool object; header at +4, {job, argument} from header +24h
constexpr u32 kMaterialDraw = 0xB45360;                        // virtual +14h of the usual effect class: the pass choice followed in PassOf
constexpr u32 kNeed = P_NODE | P_GROUP | P_OBJECT | P_MESH | P_COLLECT;

struct Cascade { u32 cam, ctx, list; float x, y, z, reach; };
struct State {
    Cascade c[4]; int n; u32 view, bits;                       // bits = camera mask +19Ch, equal for all
    bool dry;                                                  // compare: the old walks still run, nothing is written into the queues
    float dist[4];                                             // distance camera - current mesh object
};
State g;
u32 g_doneCtx[4], g_doneFrame; int g_done;                     // cascades the first walk has finished already, and the frame it ran in

template <class Fn> __forceinline void Each(u32 mask, Fn fn) { // the old order: the pool runs its last entry first
    for (int i = g.n - 1; i >= 0; --i) if (mask >> i & 1) fn(i);
}
__forceinline void OldDraw(u32 n, u32 mask, float a, float b, u32* hint) {
    if (!g.dry) Each(mask, [&](int i) { Draw(n, g.c[i].ctx, a, b, 0, hint); });
}

// 0xB45360 for a camera of kind 2: the pass this surface is drawn with, 0 = something else than one plain draw
struct KindOf { u32 vt, yes; };
KindOf g_kind[16]; u32 g_kinds;
bool IsPointLight(u32 light) {                                 // the light's virtual +0Ch with the class id of 0xB7AAE0: depends on its class only
    const u32 vt = R(light);
    for (u32 i = 0; i < g_kinds; ++i) if (g_kind[i].vt == vt) return g_kind[i].yes != 0;
    const u32 yes = Exe<u32>(R(vt + 0xC), light, R(0x109019C)) & 0xFF;
    if (g_kinds < 16) { g_kind[g_kinds].vt = vt; g_kind[g_kinds++].yes = yes; }
    return yes != 0;
}
u32 PassOf(u32 effect, u32 node) {
    if (R(R(effect) + 0x14) != kMaterialDraw) return 0;
    if (const u32 special = R(effect + 0x138)) return special;
    if (const u32 root = R(node + 0x170)) {                    // once per light of the node
        if (R(root + 0x20) != 1) return 0;
        const u32 head = R(root + 0x1C), first = R(head);
        if (first == head || !IsPointLight(R(first + 8))) return 0;
    }
    return R(effect + 0xD0);
}

void Surface(u32 surf, u32 mesh, u32 node, float value, float second, u32 mask, const u32* tag, PerMesh* pm) {
    const u32 mat = R(surf + 0x20), shader = R(mat + 0x7C), par = R(shader + 0xC4);
    if (Walking()) {
        EntTrail::Ent& t = walk.ents.step(surf, PfEnt);
        t.w[1] = mat; t.w[2] = shader; t.w[3] = par;
    }
    u32 take = 0;
    if (!R(surf + 0x5C)) {                                     // (instancing groups: the old way)
        if (Rd<u8>(par + 0x16)) {                              // Collect(): fade with the distance and with the size, drop when invisible
            const u32 n = R(mesh + 0x50);
            const float lim = n ? F(mesh + n * 16 + 4) : F(0xCE77DC), zone = lim * F(par + 0x18);
            float t = 1.0f - (value - (lim - zone)) * (1.0f / zone);
            t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
            u32 seen = 0;
            for (int i = 0; i < g.n; ++i) {
                if (!(mask >> i & 1)) continue;
                const float v = (g.c[i].reach - g.dist[i]) / static_cast<float>(Rd<double>(0xCE4D70));
                const float fade = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v, op = (t * second) * fade;
                if (static_cast<double>(op) < Rd<double>(0xCEB690)) continue;
                seen |= 1u << i;
                if (!(op < 1.0f)) take |= 1u << i;
            }
            mask = seen;
        } else if (!(second < 1.0f)) take = mask;              // fading surfaces go into the other list: the old way
    }
    if (take) {
        if (const u32 pass = PassOf(shader, node)) {
            Refresh(node);
            take = fpk::WalkObject(pass, surf, R(mesh + 0x60), node, reinterpret_cast<const u32*>(static_cast<uintptr_t>(node + 0xF0)), take);
        } else take = 0;
    }
    if (g.dry) return;
    Each(mask & ~take, [&](int i) { Emit(surf, mesh, g.c[i].ctx, g.c[i].cam, node, value, second, tag[i], pm[i]); });
}

// DrawMesh for the cascades of mask; cls = class of the node's sphere per cascade
void Mesh(u32 mesh, u32 node, float value, float second, u32 mask, u32* cls) {
    ++st.meshes;
    if (Rd<u8>(mesh + 0x80)) {
        float s[4]; bool have = false;
        for (int i = 0; i < g.n; ++i) {
            if (!(mask >> i & 1) || (cls[i] & 0x555) == 0x555) continue;
            if (!have) { Refresh(node); SphereXform(P(mesh + 0x84), P(node + 0xF0), s); have = true; }
            if ((cls[i] = Classify(g.c[i].cam, s)) == 0xAAA) mask &= ~(1u << i);
        }
        if (!mask) return;
    }
    PerMesh pm[4];
    for (PerMesh& p : pm) p.zOk = p.distOk = false;
    const auto emit = [&](u32 surf) {
        if (!R(surf + 0x18)) return;
        for (; surf; surf = R(surf + 0x38)) Surface(surf, mesh, node, value, second, mask, cls, pm);
    };
    if (const u32 n = R(mesh + 0x50)) {
        u32 rec = mesh + 0x10; const u32 end = rec + n * 16;
        while (!(value >= F(rec) && F(rec + 4) >= value)) if ((rec += 16) == end) return;
        for (i32 i = static_cast<i32>(R(rec + 8)); i <= static_cast<i32>(R(rec + 0xC)); ++i)
            if (i < static_cast<i32>(R(mesh + 0x58))) emit(R(R(mesh + 0x54) + static_cast<u32>(i) * 4));
    } else {
        u32 p = R(mesh + 0x54); const u32 end = p + R(mesh + 0x58) * 4;
        for (; p != end; p += 4) emit(R(p));
    }
}

void Visit(u32 n, u32 mask, float a, float b, u32* hint);

void Node(u32 n, u32 mask, float a, float b) {                 // DrawNode: no test of the children's mask here
    ++st.nodes;
    if (!(F(n + 0xAC) > 0.0f)) return;
    for (u32 c = R(n + 0x34); c; c = R(c + 0x3C)) Visit(c, mask, a, b * F(n + 0xAC), NodeStep(c));
}
void Group(u32 n, u32 mask, float b) {                         // DrawGroup
    ++st.groups;
    if (!(F(n + 0xAC) > 0.0f)) return;
    u32 s = 0;
    if (Rd<u8>(n + 0x138) & 3) {
        s = Sphere(n);
        for (int i = 0; i < g.n; ++i) if (mask >> i & 1 && Classify(g.c[i].cam, P(s)) == 0xAAA) mask &= ~(1u << i);
        if (!mask) return;
    }
    const float cut = Cutoff(g.view, s ? s : Sphere(n));
    if (!(F(n + 0x184) > cut)) return;
    for (u32 c = R(n + 0x34); c; c = R(c + 0x3C)) {
        u32* hint = NodeStep(c);
        if (g.bits & R(c + 0x48)) Visit(c, mask, cut, F(n + 0xAC) * b, hint);
    }
}
void Object(u32 n, u32 mask, float a, float b) {               // DrawObject
    ++st.objects;
    if (!(F(n + 0xAC) > 0.0f)) return;
    Refresh(n);
    for (int i = 0; i < g.n; ++i) {
        if (!(mask >> i & 1)) continue;
        const Cascade& c = g.c[i];
        const float x = F(n + 0x120) - c.x, y = F(n + 0x124) - c.y, z = F(n + 0x128) - c.z;
        g.dist[i] = Sqrt((x * x + y * y) + z * z);
        if (g.dist[i] > F(n + 0x50)) mask &= ~(1u << i);
    }
    if (!mask) return;
    u32 cls[4] = {}, in = mask;
    if (Rd<u8>(n + 0x138) & 3) {
        const u32 s = Sphere(n);
        for (int i = 0; i < g.n; ++i) if (mask >> i & 1 && (cls[i] = Classify(g.c[i].cam, P(s))) == 0xAAA) in &= ~(1u << i);
    }
    if (in) if (const u32 mesh = R(n + 0x180)) {
        const float cut = R(n + 0xA0) ? a : Cutoff(g.view, Sphere(n));
        Mesh(mesh, n, cut, F(n + 0xAC) * b, in, cls);
    }
    for (u32 c = R(n + 0x34); c; c = R(c + 0x3C)) {
        u32* hint = NodeStep(c);
        if (g.bits & R(c + 0x48)) Visit(c, mask, a, F(n + 0xAC) * b, hint);
    }
}
void Visit(u32 n, u32 mask, float a, float b, u32* hint) {
    const u32 vt = R(n), fn = R(vt + 0x20);
    *hint = n;
    switch (fn) {
    case 0xB6D990: Node(n, mask, a, b); return;
    case 0xB8EF10: Group(n, mask, b); return;
    case 0xB748E0:
        if (const u32 m = R(n + 0x180)) *hint = m;
        if (R(vt + 0x58) == 0x6EF890) { Object(n, mask, a, b); return; }   // "ready" = return true; others may write (waterdrops)
        break;
    case 0xAF73A0: *hint = R(n + 0x18C); ++st.particles; return;           // kind 2: particles cast no shadow
    }
    OldDraw(n, mask, a, b, hint);
}

// the walks of this shadow batch: all pool entries from this one down, same scene, view and camera mask
bool Collect4(u32 scene, u32 ctx) {
    const u32 object = R(kPool);
    if (!object) return false;
    const u32 header = object + 4;
    const u32 last = R(header + 0x20);                         // the entry that runs right now; 0 .. last-1 come after it
    if (last < 1 || last > 3) return false;
    const u32 view = R(ctx + 0xC), bits = R(R(ctx + 8) + 0x19C);
    for (u32 i = 0; i <= last; ++i) {
        const u32 job = R(header + 0x24 + 8 * i), cmd = R(header + 0x28 + 8 * i);
        if (!job || R(job) != kJobVt || !cmd || R(cmd + 4) != scene) return false;
        const u32 x = R(cmd + 0x28), cam = x ? R(x + 8) : 0;
        if (!cam || R(x + 0xC) != view || R(x + 0x10) != cmd || R(cam + 0x198) != 2 || R(cam + 0x19C) != bits) return false;
        for (u32 j = 0; j < i; ++j) if (g.c[j].cam == cam) return false;
        g.c[i].cam = cam; g.c[i].ctx = x; g.c[i].list = cmd;
    }
    if (g.c[last].ctx != ctx) return false;
    g.n = static_cast<int>(last) + 1; g.view = view; g.bits = bits;
    return true;
}
}  // namespace

bool CascadeWalk(u32 scene, u32 ctx) {
    if (g_done) {
        if (g_doneFrame == fpk::FrameSerial()) {
            for (int i = 0; i < g_done; ++i) if (g_doneCtx[i] == ctx) { g_doneCtx[i] = g_doneCtx[--g_done]; return true; }
        } else g_done = 0;                                     // (a batch that never ran to its end: contexts may be used again)
    }
    if (!fpk::Cfg().walk || (live & kNeed) != kNeed || !Collect4(scene, ctx)) return false;
    u32 cams[4];
    for (int i = 0; i < g.n; ++i) cams[i] = g.c[i].cam;
    const int way = fpk::WalkBegin(cams, g.n);
    if (way == fpk::WALK_OFF) return false;
    g.dry = way == fpk::WALK_COMPARE;
    for (int i = 0; i < g.n; ++i) {
        Cascade& c = g.c[i];
        Refresh(c.cam);
        c.x = F(c.cam + 0x120); c.y = F(c.cam + 0x124); c.z = F(c.cam + 0x128); c.reach = F(c.cam + 0x178);
    }
    const float a = F(scene + 0x18);
    const long tid = static_cast<long>(__readfsdword(0x24)), was = prefetch ? _InterlockedCompareExchange(&walkTid, tid, 0) : -1;
    const u32 frame = static_cast<u32>(reinterpret_cast<uintptr_t>(_AddressOfReturnAddress()));
    View* v = was == 0 ? ViewOf(g.c[0].cam, frame) : nullptr;
    if (v) {                                                   // prefetch by the order of the last walk, as Traverse
        v->busy = frame;
        walk.top.begin(&v->top); walk.nodes.begin(&v->nodes); walk.ents.begin(&v->ents);
    } else if (was == 0) walkTid = 0;
    for (u32 n = R(scene + 0xC); n; n = R(n + 0x3C)) {
        u32* hint = &g_noHint;
        if (v) {
            const u32 p = walk.top.pos;
            TopTrail::Ent& e = walk.top.step(n, [](const TopTrail::Ent&) {});
            e.w[1] = walk.nodes.w; e.w[2] = walk.ents.w;
            if (walk.top.pos > p) { const TopTrail::Ent& o = walk.top.old[walk.top.pos - 1]; walk.nodes.at(o.w[1]); walk.ents.at(o.w[2]); }
            hint = NodeStep(n);
        }
        if (g.bits & R(n + 0x48)) Visit(n, (1u << g.n) - 1u, a, 1.0f, hint);
    }
    if (v) { walk.top.end(); walk.nodes.end(); walk.ents.end(); v->busy = 0; walkTid = 0; }
    fpk::WalkEnd();
    if (g.dry) return false;                                   // compare: now the old walk of this cascade, and later those of the others
    g_done = 0; g_doneFrame = fpk::FrameSerial();
    for (int i = 0; i < g.n; ++i) if (g.c[i].ctx != ctx) g_doneCtx[g_done++] = g.c[i].ctx;
    return true;
}
}  // namespace fast_scene
