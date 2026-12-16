// xai7b80a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai7b80a0e_types.h"

namespace game::xai7b80a0e {
inline u8& g_F874FD = global<u8>(0xF874FD);
namespace exe {
inline float PilotBot_FirstTaskWaitValue(Word self) { return callFloatVia(k3_00999AE0, 0x999AE0, self); }
inline s32 ShipAi_AllocateBrain(Word self) { return callVia<s32>(k3_009F3F20, 0x9F3F20, self); }
inline s32 AvoidZoneRegistry_SelectLayerBySlope(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DF40, 0x41DF40, self, {a1, a2}); }
inline Object_11* GameTuning_GetSingleton(Word self) { return call<Object_11*>(0x42E740, self); }
inline AvoidZoneRegistry* AvoidZoneRegistry_GetSingleton(Word self) { return call<AvoidZoneRegistry*>(0x4C17D0, self); }
inline bool PlaneNeighbours_FriendlyInLineOfFire(Word self) { return call<bool>(0x7DEDB0, self); }
inline Object_16* UnitGunneryAi_Construct(Word self) { return callVia<Object_16*>(k3_00864580, 0x864580, self); }
}
}
