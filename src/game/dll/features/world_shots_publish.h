// world_shots_publish.h - projectiles + gun state for BSP.exe, the worker's side (claude_sub world_projectiles, 14/12/2026). CHUA THU in game.
#pragma once
namespace ultra::wshots {
void Attach();     // main.cpp, after world::Attach(): takes BSP_WORLD_SHOTS; the bullets' flight works without it, too
void FrameEnd();   // r4shadow FrameEnd (game thread): one frame when the fixed-step counter moved
}  // namespace ultra::wshots
