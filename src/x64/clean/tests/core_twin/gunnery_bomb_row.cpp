// gunnery_bomb_row.cpp - the row 6E1060 of weapons/shots/flight.cpp alone, for cases_gunnery.cpp: the rest of that file needs the whole weapon module
#include "own/exe/addresses.h"
#include "own/weapons/shots/bomb_picture.h"

namespace weapons::shots {
namespace {
x32::Rep rows[] = {{EXE_ROW(fn::weapons::BSP_BombProjectile_PlaceStepPose), "weapon_flight", "showBomb", GAME_MEMBER(showBomb)}};
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::shots
