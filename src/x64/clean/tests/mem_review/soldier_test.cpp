// soldier_test.cpp - the name of a movement (LandingTroopClasses: AnimDie, AnimRun ...) that the model of the soldier has not, or a model without any: anim_cpp/pose.h 4B0F80.
// flags: -iquote../game/animation -I../game/ui/gui/support_rings
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/ui/gui/gui_abi.h"
#include "../../own/gui_call.cpp"
#include "../../../../game/animation/anim_cpp/pose.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static int shown; static s32 found;
TEST("a movement the soldier's model has not") {
    const u32 s = block(0x1B0), object = block(0x170), holder = block(0x10), node = block(0x200), animator = block(0x40), list = block(0x20), speed = block(4); auto* soldier = x32::gp<anim::pose::Soldier>(s); word(s + 0x178) = object; word(object + 0x160) = holder; word(holder + 12) = node; soldier->animated = 1; soldier->animation = 5; word(s + 0x188) = block(0x40);
    stub(fn::scene::movementNumber, [](Cpu& c) { answer(c, u32(found)); }); stub(fn::shared::fn_B6DC90, [](Cpu& c) { CHECK(s32(arg(c, 0)) >= 0); answerFloat(c, 2.0); }); stub(fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, [=](Cpu& c) { answer(c, speed); }); word(node) = block(0x80); for (u32 k = 0; k < 0x80; k += 4) word(word(node) + k) = 0x100; stub(0x100, [](Cpu& c) { ++shown; });
    auto* name = x32::gp<anim::NativeString>(block(8)); found = -1; anim::pose::startSoldier(soldier, 0, name, 0, 1); CHECK(shown == 0); word(node + 0x130) = animator; word(animator + 0x2C) = list; anim::pose::startSoldier(soldier, 0, name, 0, 1); CHECK(shown == 0); word(list + 0x10) = 3;
    anim::pose::startSoldier(soldier, 0, name, 0, 1); CHECK(soldier->animation == 0); CHECK(guest_test::logged == 1); found = 2; anim::pose::startSoldier(soldier, 0, name, 0, 1); CHECK(soldier->animation == 2); CHECK(guest_test::logged == 1);
}
