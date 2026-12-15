// world_publish.h - C1 world mirror, the worker's side (claude2 world64_1412, 14/12/2026). CHUA THU in game. See world_publish.cpp.
#pragma once
#include <stdint.h>
namespace ultra::world {
void Attach();     // main.cpp, right after entry::Attach(): takes BSP.exe's section (BSP_WORLD); hooks hp with or without it
bool PublishNow(uint32_t* frameNo);   // extra frame now (game thread only), FrameEnd's frame of this step is kept (REQUEST world_readers 1)
void FrameEnd();   // r4shadow FrameEnd (game thread, once per frame): publishes one frame when the fixed-step counter moved
}  // namespace ultra::world
