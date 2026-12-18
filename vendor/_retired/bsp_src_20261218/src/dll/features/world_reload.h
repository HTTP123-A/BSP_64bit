// world_reload.h - gun reload timers owned by BSP.exe, the worker's side (claude_sub world_projectiles, 14/12/2026).
#pragma once
#include "../../entry_x64/common/world_shots_link.h"
namespace ultra::wshots::reload {
void Install();                             // always on
void Link(::wshots::Block* b);              // BSP.exe's section; nullptr = no BSP.exe (started directly, or gone): the same formula here
void FrameEnd(bool guns);                   // after every frame with a step; guns = there are guns in the world (known with BSP.exe only)
}
