// xships74a160e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships74a160e_types.h"

namespace game::xships74a160e {
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_9>& g_F89A54 = global<Ref<Object_9>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_8>& g_F89AA8 = global<Ref<Object_8>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 LimboScreen_ShowConfigMessage(Word self) { return callVia<s32>(k3_00566050, game::exe::fn::other::BSP_LimboScreen_ShowConfigMessage, self); }
inline LandingShip* InGameHudRootScreen_GetSelectedListUnit(Word self) { return callVia<LandingShip*>(k3_00644A60, game::exe::fn::hud::BSP_InGameHudRootScreen_GetSelectedListUnit, self); }
inline s32 SessionMessage_LANDINGSHIP_CREATE_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00749BF0, game::exe::fn::planes::BSP_SessionMessage_LANDINGSHIP_CREATE_Construct, self, {a1, a2, a3, a4}); }
inline s32 LandingShip_LowerRamp(Word self) { return callVia<s32>(k3_0074A420, game::exe::fn::ship::waitOnBeach, self); }
inline s32 function_74A800(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0074A800, game::exe::fn::ships::fn_74A800, self, edx_, {a1, a2, a3, a4}); }
inline s32 LandingShip_BeginLandingAtPad(Word self, Word a1, Word a2) { return callVia<s32>(k3_0074A990, game::exe::fn::planes::BSP_LandingShip_BeginLandingAtPad, self, {a1, a2}); }
inline s32 STL_UninitCopy4C(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0074AB30, game::exe::fn::app::STL_UninitCopy4C_0074ab30, 0, {a1, a2, a3}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 SessionMessage_SHIP_CREATE_Destruct(Word self) { return callVia<s32>(k3_0080E380, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Destruct, self); }
inline u8 UnitInstance_HandleMessage(Word self, Word a1) { return callVia<u8>(k3_00821E80, game::exe::fn::sceneFile::handleShipMessage, self, {a1}); }
}
}
