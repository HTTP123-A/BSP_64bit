// motion.cpp - the laws of motion over the translation: ships, planes, all physics bodies, collision search of two convex shapes.
// Same sources as the 32-bit game (dll\features\ship_law.h, plane_law.h, world_motion.cpp; entry_x64\common\*_kernel.h; modules\dyn_gjk): read the game's
// objects, compute in plain C++, write back. One program: no batch for BSP.exe, no second round, each call is answered where it is made.
// Switches in clean\replace.ini: motion_ships, motion_planes, motion_gjk (motion_bodies: own/physics/integrate.cpp). A case the C++ does not know (logged) runs the translation.
#include "x64/reg_common.inc"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "gen_src/dll/features/ship_law.h"
#include "gen_src/modules/dyn_gjk/dyn_gjk.h"
#include "gen_src/modules/physics/hook/shipphys.h"
#include <atomic>
#include <vector>
#include "exe/addresses.h"
#include "own/planes/ceilings.h"      // the ceiling of a plane is that of its class
#include "own/planes/arrest_core.h"   // [carrier] arrest: the wire's deceleration in the ground roll (plk::G_ARREST)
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
    slaw::Heel h{}; if (k.heel2) { h.on = true; h.subFade = k.subFade; h.state = ultra::shipphys::HeelOf(&M<u8>(ctrl), &M<u8>(M<u32>(ctrl + 0x1C)), h.unitType); h.step = M<u32>(::game::exe::var::stepNumber); }
    shk::Rec r; float pool[shk::kElem * shk::kElemF + shk::kLeak * shk::kLeakF]; const Keep keep(c, 4);
    if (const char* no = slaw::Gather(r, pool, ctrl, dt, 0.0f, false, pc, t, h, nullptr)) { c.ecx = keep.cx; c.edx = keep.dx; return old_way(c, VA, no); }
    const shk::Rec in = r; shk::Compute(r, t, pool); slaw::Apply(in, r.s, pool + shk::kElemF * r.n, ctrl, h.state);
}
// ---- planes: flight law, void thiscall(controller, float step, float a1, float a2, vector* or 0)
void plane(Cpu& c) {
    const u32 ctl = c.ecx, pc = plaw::PcFlag(); if (pc == ~0u) return old_way(c, ::game::exe::fn::planes::coreLaw, kPrecision);
    const Keep keep(c, 16); plk::Tuning t; plk::Rec r; plaw::GatherTuning(t);
    plaw::Gather(r, ctl, arg(c, 0), arg(c, 1), arg(c, 2), x32::m32(c.esp + 16), false, pc);
    r.ceiling = ceilings::ceilingOf(M<u32>(ctl + 8));                      // not the one ceiling of all planes, nor the exe patch CEILJET (5000 for the jet on the screen)
    if (const arrest::LawHand& wire = arrest::lawHand(); wire.ctl == ctl) { r.flags |= plk::G_ARREST; r.tun518 = wire.decel; }
    const plk::Rec before = r; plk::Compute(r, t); plaw::Apply(r, before, ctl);
}
// ---- bodies: own/physics/integrate.cpp (0xC41550 speeds, 0xC5B1B0 positions, both precisions; same switch motion_bodies)
void put(u32 a, const void* s, size_t n) { memcpy(x32::gp(a), s, n); }
// ---- do two convex shapes touch, and where: bool 0xC53010(solver, contact, shape A), ecx = pose of A, eax = pose of B, edx = shape B; pops 12
const char* shape(gjk::Shape& s, u32 at) {
    switch (M<u32>(M<u32>(at) + 0xC)) {                                    // its support function says what it is
    case ::game::exe::fn::motion::shapeCall: s.kind = gjk::kSphere; break; case ::game::exe::fn::motion::shapeCall2: s.kind = gjk::kBox; break; case ::game::exe::fn::motion::shapeCall3: s.kind = gjk::kCylinder; break;
    case ::game::exe::fn::dyn::triangleShapeVslot3: s.kind = gjk::kTriangle; break; case ::game::exe::fn::dyn::convexMeshShapeSupportPointF64Interface: s.kind = gjk::kHull; break; default: return "a kind of shape this code does not know"; }
    const u32 body = M<u32>(at + 4); if (!body) return "a shape without a body";
    plaw::Read(s.lo, at + 0xC, 24); plaw::Read(s.local, at + 0x34); plaw::Read(s.body, body + 8);
    if (s.kind == gjk::kHull) { const u32 h = M<u32>(at + 0x210); s.hull = {x32::gp<const gjk::HullVertex>(M<u32>(h)), x32::gp<const uint16_t>(M<u32>(h + 0xC)), x32::gp<const int16_t>(h + 0x4A)}; }
    else plaw::Read(s.size, at + 0x210, s.kind == gjk::kTriangle ? 36 : 12);
    return nullptr;
}
void touch(Cpu& c) {
    const u32 pc = plaw::PcFlag(), contact = x32::m32(c.esp + 8); gjk::Shape a, b; const char* no = pc == ~0u ? kPrecision : shape(a, x32::m32(c.esp + 12)); if (!no) no = shape(b, c.edx);
    if (no) return old_way(c, ::game::exe::fn::dyn::generalConvexIntersectComposed, no);
    float pa[12], pb[12]; plaw::Read(pa, c.ecx); plaw::Read(pb, c.eax); gjk::Contact r;
    const bool hit = gjk::Intersect(pc ? 24 : 53, a, pa, b, pb, M<const gjk::Directions>(::game::exe::var::motion::directions), r);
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
        {0x00C53010, "motion_gjk", "shapes_touch", &touch},
    };
    for (x32::Rep& r : rows) x32::rep_own(&r);
    return true;
}();
extern "C" int x64_keep_motion() { return g_reg; }
extern "C" const x32::Fn k3a_007DB680 = &::plane; extern "C" void k3_007DB680(x32::Cpu& c) { k3a_007DB680(c); }   // K3 direct target (batch 6: adapter of this module)
