#pragma once
#include "h9b1d70_types.h"

namespace game::h9b1d70 {
namespace exe {
inline void landingSpeedLimit(Word command) { callWith<s32>(0x12519E0, {{&Cpu::eax, command}}, {}); }        // a patch of the mod (JETLAND): keeps all registers
inline float PlaneClass_MinControlSpeed(Word self) { return callFloat(0x7C4810, self); }
inline void BotStateLandBegin_Steer(Word self, Word elapsed) { call<s32>(0x9B1420, self, {elapsed}); }
}
}
