// weapon64.h - the clean weapon code in the running game, switches [world_shots] weapon_turret / weapon_aim / weapon_shot (claude_sub world_projectiles)
#pragma once
#include "../../entry_x64/common/world_shots_link.h"
namespace ultra::weapon64 {
void Install();                     // at the start, before the game's threads run
void Link(::wshots::Block* b);        // the section with BSP.exe; nullptr = none
void FrameEnd();
}
