#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9b1d70_types.h"

namespace game::h9b1d70 {
namespace exe {
inline void landingSpeedLimit(Word command) { callWith<s32>(0x12519E0, {{&Cpu::eax, command}}, {}); }        // a patch of the mod (JETLAND): keeps all registers
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, self); }
inline void BotStateLandBegin_Steer(Word self, Word elapsed) { callVia<s32>(k3_009B1420, game::exe::fn::other::BSP_BotStateLandBegin_Steer, self, {elapsed}); }
}
}
