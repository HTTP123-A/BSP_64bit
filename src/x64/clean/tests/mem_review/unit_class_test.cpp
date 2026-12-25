// unit_class_test.cpp - a unit class that does not exist: a number outside the list, a VehicleClass row whose Type is no kind of unit.
// ue_l3_c.h 964790, scd_port.h 4F0520 and 4F0FB0.
#include "guest_env.h"
extern "C" volatile long scd_diag = 0;
#include "../../../../game/world/scene_data/src/scd_port.h"
namespace fn = ::game::exe::fn;
using Env = GuestEnv<scd::CallRet>;
static bool stationary;
static void ground() {
    stub(fn::scenePropertyBag::find, [](Cpu& c) { const u32 p = block(0x38); word(p + 0xC) = 77; answer(c, p); });
    stub(fn::other::BSP_ScenePropertyBag_Contains, [](Cpu& c) { answer(c, stationary); });
    stub(fn::unitClass::byNumber, [](Cpu& c) { CHECK(c.ecx == 77); answer(c, 0); });
}
TEST("a scene unit of a class without a kind is not made") { ground(); Env e; CHECK(scd::unit_create_gen_4f0520(e, text("unit"), 0, block(64), block(0x114)) == 0); }
TEST("a building of a class without a kind is not made") { ground(); Env e; for (const bool s : {false, true}) { stationary = s; CHECK(scd::unit_create_landfort_4f0fb0(e, text("unit"), 0, block(64), block(0x114)) == 0); } }
