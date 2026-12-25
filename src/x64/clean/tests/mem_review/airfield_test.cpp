// airfield_test.cpp - an airfield whose last hangar is gone still forgets the planes that were lost in its landing pattern: planes/airfield.cpp.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/planes/airfield.cpp"
namespace fn = ::game::exe::fn;
TEST("a dead airfield forgets lost planes") {
    guest_test::lenient = true; static int moved, forgot; stub(fn::airBase::move, [](Cpu&) { ++moved; }); static u32 side; stub(fn::other::BSP_AirOpsBlock_CompactQueueRecords, [](Cpu& c) { ++forgot; side = c.ecx; });
    const u32 field = block(sizeof(game::planes::Airfield) + 0x1000); const u32 table = block(0x400); word(field) = table; for (u32 i = 0; i < 0x100; ++i) word(table + 4 * i) = 0x100 + i; auto* a = x32::gp<game::planes::Airfield>(field);
    game::planes::step(x32::gp<u8>(field + 0x310), 0.05f); CHECK(moved == 1 && forgot == 0); a->dead = 1; game::planes::step(x32::gp<u8>(field + 0x310), 0.05f); CHECK(moved == 1 && forgot == 1); CHECK(side == ::game::addressOf(&a->airSide));
}
