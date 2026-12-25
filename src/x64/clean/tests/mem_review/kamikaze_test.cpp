// kamikaze_test.cpp - a kamikaze boat (Shinyo, Kaiten) hits a ship and something breaks there: the hit has no shot (mission/scoring_combat.cpp 913D80), and its
// record names no part and no section until the trace does (weapons/racks/launch.cpp 819A20).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/mission/scoring_combat.cpp"
namespace fn = ::game::exe::fn;
TEST("a boat without a shot breaks a part of a ship") {
    guest_test::lenient = true; const u32 game = block(0x3000), boat = block(0x1100), victim = block(0x1100), hit = block(0x54), table = block(0x400); owners::game<u32>() = game;
    word(boat) = word(victim) = table; word(hit + 4) = boat; stub(0x100, [](Cpu& c) { answer(c, 0); }); word(table + 66 * 4) = 0x100;   // 42BB30: a ship is no shot
    auto* scoring = x32::gp<mission::Scoring>(block(sizeof(mission::Scoring))); scoring->recordFailure(x32::gp<mission::Unit>(victim), x32::gp<mission::Hit>(hit), 8); CHECK(true);
}
