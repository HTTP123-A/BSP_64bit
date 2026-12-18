// world_reader.h - C1 readers, the DLL's side (claude_sub world_readers, 14/12/2026). CHUA THU in game. See world_reader.cpp.
#pragma once
#include <stdint.h>
namespace ultra::world::reader {
void AttachEarly();     // main.cpp, BEFORE world::Attach() (which clears BSP_WORLD): opens the section read-only
using FrameFn = void (*)(uint32_t step, bool ok, uint32_t frameNo);   // after the mirror frame was written (ok = written just now)
void ArmEveryStep(FrameFn after);   // ai64: a frame after wave 1 of EVERY fixed step (the bots run in wave 2)
// sensor: a mirror frame of exactly now (game thread; the poses the reader needs must be clean). false + why = no frame
bool Ready(const char*& why);                                    // cheap: is there a mirror at all?
bool FrameNow(uint32_t& frameNo, const char*& why);
bool InFixedStep();     // byte [F876A1]: the exe is inside a fixed step of 0x875BB0
}  // namespace ultra::world::reader
