// world_motion.h - motion of all physics bodies by BSP.exe, the worker's side (claude_sub world_motion, 14/12/2026). CHUA THU in game.
#pragma once
#include "../../entry_x64/common/world_motion_link.h"
namespace ultra::wmotion {
void Attach();     // main.cpp, always; without BSP.exe the same kernel runs here; needs the lifts of 0xC41550 / 0xC5B1B0 ([dyn_physics] replace=1)
// planes ([world_motion] planes): BSP.exe's section is open. AskPlanes: game thread only; false = no answer in time, compute here.
bool PlanesReady();                              // BSP.exe answers
bool PlanesIdle();                               // no batch is under way: the buffer may be written
void WakeHost();                                 // BSP.exe's thread sleeps between two steps: wake it, the batches come soon (fast_lists::step_ahead); no wait
wmot::PlaneIn* PlaneBuffer();                    // filled by the caller while no batch is under way
bool AskPlanes(uint32_t count, const wmot::PlaneOut*& out, bool patient);
struct PlaneAsks { uint32_t asked, answered, asleep, busy, late, waitMaxUs; double waitAvgUs; };
PlaneAsks AskedPlanes();
// ships ([world_motion] ships): the same, the buffer is the section's ship part
wmot::ShipIn* ShipBuffer();
bool AskShips(uint32_t count, const wmot::ShipOut*& out, bool patient);
PlaneAsks AskedShips();
struct HostShips { uint32_t batches, ships, us, usMax, fresh, kept, outside; };
HostShips ShipsOfHost();                         // BSP.exe's own counters
}  // namespace ultra::wmotion
