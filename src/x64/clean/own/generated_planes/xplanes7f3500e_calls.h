// xplanes7f3500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7f3500e_types.h"

namespace game::xplanes7f3500e {
constexpr u32 kTable_SmallReconPlaneUnitInstance = 0xD0BA80;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance_ = 0xD0BA68;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance__ = 0xD0BA60;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance___ = 0xD0BA5C;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance____ = 0xD0BA54;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance_____ = 0xD0BA3C;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance______ = 0xD0BA38;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance_______ = 0xD0B9F8;   // table of functions
constexpr u32 kText_InferiorFailure = 0xCF0B74;   // "InferiorFailure"
inline Ref<World>& g_E188A8 = global<Ref<World>>(0xE188A8);
inline Ref<PlaneSquadron>& g_E188D8 = global<Ref<PlaneSquadron>>(0xE188D8);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
namespace exe {
inline PlaneSquadronTickableEntity* operator_new(Word a1) { return call<PlaneSquadronTickableEntity*>(0xBF55BE, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 Game_SetControlledUnit(Word self) { return callVia<s32>(k3_004C0890, 0x4C0890, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return call<s32>(0x565FB0, self, {a1}); }
inline s32 function_6D4E40(Word self, Word a1) { return call<s32>(0x6D4E40, self, {a1}); }
inline Unit* ReconPlaneUnitInstance_Construct(Word self, Word a1) { return callVia<Unit*>(k3_0074E0F0, 0x74E0F0, self, {a1}); }
inline s32 UnitInstance_OnKilledLua(Word self) { return callVia<s32>(k3_0077D270, 0x77D270, self); }
inline Object_3* PlaneSquadronTickableEntity_Construct(Word self, Word a1) { return callVia<Object_3*>(k3_007F2C60, 0x7F2C60, self, {a1}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, 0x9553D0, self, {a1}); }
}
}
