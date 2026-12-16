// xplanes74e440e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes74e440e_types.h"

namespace game::xplanes74e440e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
namespace exe {
inline LargeReconPlaneUnitInstance* operator_new(Word a1) { return call<LargeReconPlaneUnitInstance*>(0xBF55BE, 0, {a1}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline Object_9* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_9*>(k3_004837D0, 0x4837D0, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline s32 UnitInstance_DetachFromEarlyWorldLists(Word self) { return call<s32>(0x6D3620, self); }
inline Unit* LargeReconPlaneUnitInstance_Construct(Word self, Word a1) { return callVia<Unit*>(k3_0074E2D0, 0x74E2D0, self, {a1}); }
inline s32 PlaneUnit_DetachFromWorldLists(Word self) { return callVia<s32>(k3_0074E610, 0x74E610, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return call<s32>(0x928560, self); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, 0x9553D0, self, {a1}); }
}
}
