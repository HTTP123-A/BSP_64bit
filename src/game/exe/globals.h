// globals.h - made by tools/build/exe_names.py from exe.tsv: do not edit, change exe.tsv.
// The variables of the game that our C++ reads or writes: exe::helmDelay() = 4.
#pragma once
#include "call_conv.h"

namespace exe {
inline s32& stepNumber() { return variable<s32>(0xF876B0); }   // fixed steps since the start (ai/ai/game_calls.h reads it as volatile uint32_t)
inline s32& helmDelay() { return variable<s32>(0xE0B51C); }   // steps between an order and its effect
inline game::Vec3& nowhere() { return variable<game::Vec3>(0xF87574); }   // the place of a unit that has none
inline float& liftRoom() { return variable<float>(0xE08FC8); }   // metres ? around the lift where no plane may stand
}  // namespace exe
