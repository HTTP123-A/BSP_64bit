#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9a1dc0_types.h"

namespace game::h9a1dc0 {
constexpr u32 kTable_BotApproachCloseToShip = 0xD1F470;   // table of functions
constexpr u32 kTable_LandStateObserverVector = 0xCF5C94;   // table of functions
constexpr u32 kText_beginDist = 0xD1F478;   // "beginDist"
constexpr u32 kText_dropOrdnance = 0xD1F484;   // "dropOrdnance"
constexpr u32 kText_shipName = 0xD1F494;   // "shipName"
namespace exe {
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline Object_6* GameTuning_GetSingleton(Word self) { return call<Object_6*>(0x42E740, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
