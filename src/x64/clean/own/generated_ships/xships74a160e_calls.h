// xships74a160e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships74a160e_types.h"

namespace game::xships74a160e {
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_9>& g_F89A54 = global<Ref<Object_9>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_8>& g_F89AA8 = global<Ref<Object_8>>(0xF89AA8);
namespace exe {
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 LimboScreen_ShowConfigMessage(Word self) { return call<s32>(0x566050, self); }
inline LandingShip* InGameHudRootScreen_GetSelectedListUnit(Word self) { return callVia<LandingShip*>(k3_00644A60, 0x644A60, self); }
inline s32 SessionMessage_LANDINGSHIP_CREATE_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00749BF0, 0x749BF0, self, {a1, a2, a3, a4}); }
inline s32 LandingShip_LowerRamp(Word self) { return callVia<s32>(k3_0074A420, 0x74A420, self); }
inline s32 function_74A800(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0074A800, 0x74A800, self, edx_, {a1, a2, a3, a4}); }
inline s32 LandingShip_BeginLandingAtPad(Word self, Word a1, Word a2) { return callVia<s32>(k3_0074A990, 0x74A990, self, {a1, a2}); }
inline s32 STL_UninitCopy4C(Word a1, Word a2, Word a3) { return call<s32>(0x74AB30, 0, {a1, a2, a3}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 SessionMessage_SHIP_CREATE_Destruct(Word self) { return callVia<s32>(k3_0080E380, 0x80E380, self); }
inline u8 UnitInstance_HandleMessage(Word self, Word a1) { return call<u8>(0x821E80, self, {a1}); }
}
}
