// world_flight.h - free flight of the bullets decided by BSP.exe, the worker's side (claude_sub world_projectiles, 14/12/2026). CHUA THU in game.
#pragma once
#include "../../entry_x64/common/world_shots_link.h"
namespace ultra::wshots::flight {
void Install();                             // always on: the bullets of a step in a few jobs
void Link(::wshots::Block* b);              // BSP.exe's section; nullptr = no BSP.exe (started directly, or gone): the same formula here
void FrameEnd();                            // after every frame with a step
}
