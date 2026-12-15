// motion.cpp - the laws of motion over the translation: ships, planes, all physics bodies, collision search of two convex shapes.
// Same sources as the 32-bit game (dll\features\ship_law.h, plane_law.h, world_motion.cpp; entry_x64\common\*_kernel.h; modules\dyn_gjk): read the game's
// objects, compute in plain C++, write back. One program: no batch for BSP.exe, no second round, each call is answered where it is made.
// Switches in clean\replace.ini: motion_ships, motion_planes, motion_bodies, motion_gjk. A case the C++ does not know (logged) runs the translation.
#include "x64/reg_common.inc"
#include "gen_src/dll/features/ship_law.h"
#include "gen_src/entry_x64/common/motion_kernel.h"
#include "gen_src/modules/dyn_gjk/dyn_gjk.h"
#include "gen_src/modules/physics/hook/shipphys.h"
#include <atomic>
#include <vector>
namespace {
using x32::Cpu; using x32::u32; using x32::u8; using plaw::M; using x64::Keep;
// the translated original, with a reason in the log (40 lines in all)
void old_way(Cpu& c, u32 va, const char* why) {
    static std::atomic<int> n; if (n++ < 40) x32::glog("motion: %08X by the translation: %s", va, why);
    x32::core_fn(va)(c);
}
const char* const kPrecision = "x87 is neither at 24 nor at 53 bits";
inline float arg(const Cpu& c, int i) { return x32::mf(c.esp + 4 + 4 * i); }

// ---- ships: the force function of the four controllers (first slot of their tables), void thiscall(controller, float step): water, engine and drag, flooding, dive law.
// Engine speed 0x92D300 and steering 0x92E8C0 are calls of their own in the tick: module shipphys. Heel: HEEL2 when [heel] model=1 and [shipphys] is
// on (its settings and memory are shared), else the older term of the exe file. The kernel holds no scratch words: no mix-up between threads.
template <u32 VA> void ship(Cpu& c) {
    const u32 ctrl = c.ecx, pc = plaw::PcFlag(); const float dt = arg(c, 0);
    if (pc == ~0u) return old_way(c, VA, kPrecision);
    static const struct Const { shk::Tuning t; bool subFade = false, heel2; Const() { memset(&t, 0, sizeof t); slaw::GatherConstants(t); heel2 = ultra::shipphys::HeelLaw(t.heel, subFade); x32::glog("motion: ships on, heel %s", heel2 ? "HEEL2" : t.patch.heel ? "of the exe file" : "none"); } } k;
    if (slaw::ForceOf(ctrl) != VA) return old_way(c, VA, "called for another kind of ship");
    shk::Tuning t = k.t; slaw::GatherTuning(t);
    slaw::Heel h{}; if (k.heel2) { h.on = true; h.subFade = k.subFade; h.state = ultra::shipphys::HeelOf(&M<u8>(ctrl), &M<u8>(M<u32>(ctrl + 0x1C)), h.unitType); h.step = M<u32>(0xF876B0); }
    shk::Rec r; float pool[shk::kElem * shk::kElemF + shk::kLeak * shk::kLeakF]; const Keep keep(c, 4);
    if (const char* no = slaw::Gather(r, pool, ctrl, dt, 0.0f, false, pc, t, h, nullptr)) { c.ecx = keep.cx; c.edx = keep.dx; return old_way(c, VA, no); }
    const shk::Rec in = r; shk::Compute(r, t, pool); slaw::Apply(in, r.s, pool + shk::kElemF * r.n, ctrl, h.state);
}
// ---- planes: flight law, void thiscall(controller, float step, float a1, float a2, vector* or 0)
void plane(Cpu& c) {
    const u32 ctl = c.ecx, pc = plaw::PcFlag(); if (pc == ~0u) return old_way(c, 0x7DB680, kPrecision);
    const Keep keep(c, 16); plk::Tuning t; plk::Rec r; plaw::GatherTuning(t);
    plaw::Gather(r, ctl, arg(c, 0), arg(c, 1), arg(c, 2), x32::m32(c.esp + 16), M<u8>(0x7DBE34) == 0xE9, pc);   // patch CEILJET of the exe file
    const plk::Rec before = r; plk::Compute(r, t); plaw::Apply(r, before, ctl);
}
// ---- bodies: speeds (world in esi) and positions (world in ebx) of every body for one physics step, argument = step. Only at 24 bits, as the game runs them
template <class F> u32 walk(u32 world, F&& f) { u32 n = 0; for (u32 b = M<u32>(world + 0x204); b != world + 0x208; b = M<u32>(b + 0x84)) if (!(M<u32>(b + 0x50) & 0x10)) f(b, M<u32>(b + 4)), ++n; return n; }
motk::World world_of(u32 w, float dt) {
    motk::World g{}; g.dt = dt; plaw::Read(g.gravity, w + 4, 12); g.sleepV = M<float>(w + 0x3C); g.sleepW = M<float>(w + 0x40); g.sleepSteps = M<u32>(w + 0x44);
    g.scale = 100.0f; g.eps = 1.0e-5f; g.sleepDamp = 0.9f; return g;   // the exe's constants 0xD7A220, 0xD7A310, 0xD7A390
}
void put(u32 a, const void* s, size_t n) { memcpy(x32::gp(a), s, n); }
void speeds(Cpu& c) {
    const u32 w = c.esi; if (plaw::PcFlag() != plk::F_PC24) return old_way(c, 0xC41550, "x87 is not at 24 bits");
    thread_local std::vector<motk::VelIn> in; thread_local std::vector<motk::VelOut> out; in.clear();
    walk(w, [&](u32 b, u32 m) { motk::VelIn r{}; r.key = b; r.mkey = m; r.flags = M<u32>(b + 0x50); r.noInertia = M<u8>(m + 0xB4); plaw::Read(r.rot, b + 8, 36); plaw::Read(r.v, m, 24); plaw::Read(r.force, m + 0x38, 24);
        r.invMass = M<float>(m + 0x50); plaw::Read(r.invI, m + 0x54, 12); plaw::Read(r.dampV, m + 0xB8, 8); in.push_back(r); });
    out.resize(in.size()); u32 bad = 0; if (!motk::RunVel(world_of(w, arg(c, 0)), in.data(), out.data(), (u32)in.size(), bad)) return old_way(c, 0xC41550, "a body holds no number");
    for (size_t i = 0; i < in.size(); ++i) { put(in[i].mkey, out[i].v, 24); put(in[i].mkey + 0x60, out[i].t, 36); }
    c.esp += 8;
}
void positions(Cpu& c) {
    const u32 w = c.ebx; if (plaw::PcFlag() != plk::F_PC24) return old_way(c, 0xC5B1B0, "x87 is not at 24 bits");
    thread_local std::vector<motk::PosIn> in; thread_local std::vector<motk::PosOut> out; in.clear();
    if (M<u32>(w + 0x290)) walk(w, [&](u32 b, u32 m) { motk::PosIn r{}; r.key = b; r.mkey = m; r.flags = M<u32>(b + 0x50); r.counter = M<u32>(b + 0x54); plaw::Read(r.pose, b + 8, 48); plaw::Read(r.v, m, 24); plaw::Read(r.pv, m + 0x20, 24);
        plaw::Read(r.maxV, m + 0x18, 8); plaw::Read(r.dampV, m + 0xB8, 8); in.push_back(r); });
    out.resize(in.size()); u32 bad = 0; if (!motk::RunPos(world_of(w, arg(c, 0)), in.data(), out.data(), (u32)in.size(), bad)) return old_way(c, 0xC5B1B0, "a body holds no number");
    for (size_t i = 0; i < in.size(); ++i) { const u32 b = in[i].key, m = in[i].mkey; put(b + 8, out[i].pose, 48); put(b + 0x50, &out[i].flags, 8); put(m, out[i].v, 24); memset(x32::gp(m + 0x20), 0, 24); memset(x32::gp(m + 0x38), 0, 24); }
    c.esp += 8;
}
// ---- do two convex shapes touch, and where: bool 0xC53010(solver, contact, shape A), ecx = pose of A, eax = pose of B, edx = shape B; pops 12
const char* shape(gjk::Shape& s, u32 at) {
    switch (M<u32>(M<u32>(at) + 0xC)) {                                    // its support function says what it is
    case 0xC38970: s.kind = gjk::kSphere; break; case 0xC38470: s.kind = gjk::kBox; break; case 0xC38810: s.kind = gjk::kCylinder; break;
    case 0x405D80: s.kind = gjk::kTriangle; break; case 0xC385B0: s.kind = gjk::kHull; break; default: return "a kind of shape this code does not know"; }
    const u32 body = M<u32>(at + 4); if (!body) return "a shape without a body";
    plaw::Read(s.lo, at + 0xC, 24); plaw::Read(s.local, at + 0x34); plaw::Read(s.body, body + 8);
    if (s.kind == gjk::kHull) { const u32 h = M<u32>(at + 0x210); s.hull = {x32::gp<const gjk::HullVertex>(M<u32>(h)), x32::gp<const uint16_t>(M<u32>(h + 0xC)), x32::gp<const int16_t>(h + 0x4A)}; }
    else plaw::Read(s.size, at + 0x210, s.kind == gjk::kTriangle ? 36 : 12);
    return nullptr;
}
void touch(Cpu& c) {
    const u32 pc = plaw::PcFlag(), contact = x32::m32(c.esp + 8); gjk::Shape a, b; const char* no = pc == ~0u ? kPrecision : shape(a, x32::m32(c.esp + 12)); if (!no) no = shape(b, c.edx);
    if (no) return old_way(c, 0xC53010, no);
    float pa[12], pb[12]; plaw::Read(pa, c.ecx); plaw::Read(pb, c.eax); gjk::Contact r;
    const bool hit = gjk::Intersect(pc ? 24 : 53, a, pa, b, pb, M<const gjk::Directions>(0x109EA50), r);
    if (hit) { M<u32>(contact) = 1; put(contact + 4, &r, sizeof r); }
    c.eax = hit; c.esp += 16;
}
}
// REPLACE() of clean.h does not survive pre_x64.h: the same as a table. rep_own: these rows go before every other owner of the address
static const bool g_reg = [] {
    static x32::Rep rows[] = {
        {0x009329C0, "motion_ships", "ship_surface", &ship<0x9329C0>},
        {0x00937440, "motion_ships", "ship_torpedo_boat", &ship<0x937440>},
        {0x00936DC0, "motion_ships", "ship_submarine", &ship<0x936DC0>},
        {0x00937630, "motion_ships", "ship_landing", &ship<0x937630>},
        {0x007DB680, "motion_planes", "plane_flight_law", &plane},
        {0x00C41550, "motion_bodies", "bodies_speeds", &speeds},
        {0x00C5B1B0, "motion_bodies", "bodies_positions", &positions},
        {0x00C53010, "motion_gjk", "shapes_touch", &touch},
    };
    for (x32::Rep& r : rows) x32::rep_own(&r);
    return true;
}();
extern "C" int x64_keep_motion() { return g_reg; }
