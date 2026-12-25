// squadron_size_test.cpp - a squadron holds five planes: more than that asked for by a script, a scene or a preset is cut. xscript7aaf50e (7F4580), planes/air_base.h setClass.
#include "guest_test.h"
#include "../../own/generated_script/xscript7aaf50e_01.cpp"
#include "../../own/planes/air_base.h"
namespace fn = ::game::exe::fn; struct Enough {}; static int size;
namespace game::planes { void setInitialSize(Squadron*, s32 count) { size = count; throw Enough(); } }     // the function goes on to make that many planes
static int asked(int wingCount) {
    const u32 squadron = block(0x400), scene = block(0x20); word(::game::addressOf(&::game::pointer<game::xscript7aaf50e::PlaneSquadron>(squadron)->scene)) = scene; word(scene + 4) = 1; word(scene + 8) = block(0x114);
    static u32 found; found = block(0x38); word(found + 0xC) = u32(wingCount);
    stub(fn::scenePropertyBag::find, [](Cpu& c) { answer(c, found); }); stub(game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, [](Cpu&) {});
    size = -1; try { game::xscript7aaf50e::PlaneSquadron_AttachLuaSelfAndSpawnPlanes(::game::pointer<game::xscript7aaf50e::PlaneSquadron>(squadron)); } catch (const Enough&) {} return size;
}
TEST("planes of a new squadron") { CHECK(asked(3) == 3); CHECK(asked(5) == 5); CHECK(asked(6) == 5); CHECK(asked(7) == 5); CHECK(asked(1000000) == 5); CHECK(asked(0) == 1); CHECK(asked(-4) == 1); }
TEST("planes of a slot") {
    auto* slot = ::game::pointer<game::planes::Slot>(block(sizeof(game::planes::Slot)));
    game::planes::setClass(slot, nullptr, 7); CHECK(slot->planes == 5); game::planes::setClass(slot, nullptr, 4); CHECK(slot->planes == 4); game::planes::setClass(slot, nullptr, 0); CHECK(slot->planes == 0);
}
