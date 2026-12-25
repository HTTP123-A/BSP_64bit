// next_mission_choice_test.cpp - the missile type a player chose for a ship ends with the mission (see next_mission_units_test.cpp for the teardown).
#define text guest_text                                                    // guest_test.h has a function text(), player_text.h a namespace
#include "guest_test.h"
#undef text
#include "../../own/weapons/parts/weapon_groups.h"
TEST("a ship of the next mission has its first missile type ready, not the one chosen for the ship that lay there") {
    using namespace weapon_groups;
    chosenTypes(6)[0x5000] = 970; chosenTypes(7)[0x5000] = 973;
    CHECK(chosenTypes(6).count(0x5000) == 1);                              // the same mission keeps it
    ::mission_end::worldsEnded.fetch_add(1);                               // mission_end.h forgetUnits
    CHECK(chosenTypes(6).count(0x5000) == 0); CHECK(chosenTypes(7).count(0x5000) == 0);
}
