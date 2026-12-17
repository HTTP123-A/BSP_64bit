// xplanes7f3500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7f3500e_types.h"

namespace game::xplanes7f3500e {
constexpr u32 kTable_SmallReconPlaneUnitInstance = game::exe::var::rdata::rdata_D0BA80;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance_ = game::exe::var::rdata::rdata_D0BA68;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance__ = game::exe::var::rdata::rdata_D0BA60;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance___ = game::exe::var::rdata::rdata_D0BA5C;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance____ = game::exe::var::rdata::rdata_D0BA54;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance_____ = game::exe::var::rdata::rdata_D0BA3C;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance______ = game::exe::var::rdata::rdata_D0BA38;   // table of functions
constexpr u32 kTable_SmallReconPlaneUnitInstance_______ = game::exe::var::rdata::rdata_D0B9F8;   // table of functions
constexpr u32 kText_InferiorFailure = game::exe::var::text::InferiorFailure;   // "InferiorFailure"
inline Ref<World>& g_E188A8 = global<Ref<World>>(game::exe::var::theGame);
inline Ref<PlaneSquadron>& g_E188D8 = global<Ref<PlaneSquadron>>(game::exe::var::playerObject);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
namespace exe {
inline PlaneSquadronTickableEntity* operator_new(Word a1) { return call<PlaneSquadronTickableEntity*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 Game_SetControlledUnit(Word self) { return callVia<s32>(k3_004C0890, game::exe::fn::planes::setControlledUnit, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return callVia<s32>(k3_00565FB0, game::exe::fn::planes::showLostScreen, self, {a1}); }
inline s32 function_6D4E40(Word self, Word a1) { return callVia<s32>(k3_006D4E40, game::exe::fn::other::fn_6D4E40, self, {a1}); }
inline Unit* ReconPlaneUnitInstance_Construct(Word self, Word a1) { return callVia<Unit*>(k3_0074E0F0, game::exe::fn::planes::BSP_ReconPlaneUnitInstance_Construct, self, {a1}); }
inline s32 UnitInstance_OnKilledLua(Word self) { return callVia<s32>(k3_0077D270, game::exe::fn::planes::onKilledInScript, self); }
inline Object_3* PlaneSquadronTickableEntity_Construct(Word self, Word a1) { return callVia<Object_3*>(k3_007F2C60, game::exe::fn::planes::makeSquadron, self, {a1}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, game::exe::fn::unit::setVehicleClass, self, {a1}); }
}
}
