// xai7b80a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai7b80a0e_types.h"

namespace game::xai7b80a0e {
inline u8& g_F874FD = global<u8>(game::exe::var::anyHoming);
namespace exe {
inline float PilotBot_FirstTaskWaitValue(Word self) { return callFloatVia(k3_00999AE0, game::exe::fn::planes::BSP_PilotBot_FirstTaskWaitValue, self); }
inline s32 ShipAi_AllocateBrain(Word self) { return callVia<s32>(k3_009F3F20, game::exe::fn::ships::BSP_ShipAi_AllocateBrain, self); }
inline s32 AvoidZoneRegistry_SelectLayerBySlope(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DF40, game::exe::fn::ai::BSP_AvoidZoneRegistry_SelectLayerBySlope, self, {a1, a2}); }
inline Object_11* GameTuning_GetSingleton(Word self) { return callVia<Object_11*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline AvoidZoneRegistry* AvoidZoneRegistry_GetSingleton(Word self) { return callVia<AvoidZoneRegistry*>(k3_004C17D0, game::exe::fn::ai::BSP_AvoidZoneRegistry_GetSingleton, self); }
inline bool PlaneNeighbours_FriendlyInLineOfFire(Word self) { return callVia<bool>(k3_007DEDB0, game::exe::fn::planes::BSP_PlaneNeighbours_FriendlyInLineOfFire, self); }
inline Object_16* UnitGunneryAi_Construct(Word self) { return callVia<Object_16*>(k3_00864580, game::exe::fn::units::gunners, self); }
}
}
