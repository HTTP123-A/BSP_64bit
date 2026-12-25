// without_health.cpp - what a thing of the game does when its health has changed: at 0 it is destroyed. In the class tables of units, buildings and guns.
#include "own/exe/addresses.h"
#include "own/shared/game.h"

namespace units_health {
namespace {
using namespace ::game;
constexpr int kDestroy = 28;                                                 // function of the class table (1: the other computers are told)
struct Thing { u8 unknown000[0x370]; float health; };
AT(Thing, health, 0x370);

// 43F7D0
void dieWithoutHealth(Thing* thing) { if (thing->health <= 0.0f) callVirtual(thing, kDestroy, {1}); }

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::Unit_DieIfHealthDepleted), "units_health", "dieWithoutHealth", GAME_MEMBER(dieWithoutHealth)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace units_health
