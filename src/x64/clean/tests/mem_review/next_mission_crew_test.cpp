// next_mission_crew_test.cpp - what the crews on deck remember by the address of a ship ends with the mission, also when the first crew of the next
// mission comes later than the last mission ended (the clock alone says "the same mission" then).
#include "guest_test.h"
#include "../../own/ships/deck_crew.cpp"
using namespace deck_crew;
TEST("a ship of the next mission is not at battle stations because the one that lay there was") {
    stub(0x866440, [](Cpu& c) { answer(c, 0); });                          // no effects here, so no lock of theirs
    forgetAllIfNewMission(10.0f);
    g_ships[0x5000].wasAlert = true;
    forgetAllIfNewMission(11.0f);
    CHECK(g_ships.count(0x5000) == 1);                                     // the same mission keeps it
    ::mission_end::worldsEnded.fetch_add(1);                               // mission_end.h forgetUnits
    forgetAllIfNewMission(60.0f);
    CHECK(g_ships.count(0x5000) == 0);
}
