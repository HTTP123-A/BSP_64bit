// next_mission_flags_test.cpp - what the GPU flags remember by address (a cloth's rest frame, a ship's speed) ends with the mission.
#include "guest_test.h"
#include "../../own/fx/flags.cpp"
namespace x32 {
std::wstring path_map(const std::wstring& guest, bool) { return guest; }
uint32_t path_miss(const std::wstring&) { return 1; }
}
using namespace fx::flags;
TEST("a flag of the next mission does not feel the speed of the ship that lay there") {
    velocityOf(0x5000, {0, 0, 0}, 600.0f);
    velocityOf(0x5000, {5, 0, 0}, 600.5f);
    CHECK(flagw::len(velocityOf(0x5000, {5, 0, 0}, 600.5f)) > 1.0f);       // the same mission keeps it
    ::mission_end::worldsEnded.fetch_add(1);                               // mission_end.h forgetUnits (next_mission_units_test.cpp)
    sendInstance(block(0x400), 0, 1, true);                                // any flag of the next mission; this one has no cloth
    CHECK(flagw::len(velocityOf(0x5000, {900, 0, 0}, 1.0f)) == 0.0f);
}
static void size(u32 cloth, u32 points, float wide) {                      // 2 x 2 points
    word(cloth + kPoints) = points; word(cloth + kColumns) = word(cloth + kRows) = 2;
    const float p[12] = {0, 2, 0, wide, 2, 0, 0, 0, 0, wide, 0, 0};
    memcpy(x32::gp<void>(points), p, sizeof p);
}
TEST("a cloth of the next mission is measured again") {
    const u32 cloth = block(0x200), points = block(0x40);
    flagw::Rest rest;
    size(cloth, points, 3.0f);
    CHECK(restOf(cloth, rest) && flagw::len(rest.fly) > 2.9f);
    size(cloth, points, 1.0f);
    ::mission_end::worldsEnded.fetch_add(1);                               // mission_end.h forgetUnits (next_mission_units_test.cpp)
    sendInstance(block(0x400), 0, 1, true);
    CHECK(restOf(cloth, rest) && flagw::len(rest.fly) < 1.1f);
}
