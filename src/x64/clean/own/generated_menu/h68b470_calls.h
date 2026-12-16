#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h68b470_types.h"

namespace game::h68b470 {
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline s32& g_E18D1C = global<s32>(0xE18D1C);
inline s32& g_E18D20 = global<s32>(0xE18D20);
inline Ref<Object_2>& g_E198C4 = global<Ref<Object_2>>(0xE198C4);
namespace exe {
inline s32 Game_GetControlledVehicle() { return call<s32>(0x4B4B00, 0); }
inline s32 GameInputContexts_PushLevel_4D8AE0(Word a1, Word a2) { return callVia<s32>(k3_004D8AE0, 0x4D8AE0, 0, {a1, a2}); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2) { return callVia<s32>(k3_004D8B70, 0x4D8B70, 0, {a1, a2}); }
inline s32 FrontEndScreens_SetLevel2Set(Word a1) { return callVia<s32>(k3_004F85D0, 0x4F85D0, 0, {a1}); }
inline s32 FrontEndScreens_SetLevel3Set(Word a1) { return callVia<s32>(k3_004F8670, 0x4F8670, 0, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return call<s32>(0x51E8E0, self); }
inline s32 InGameInterface_RequestSceneForUnit(Word self, Word a1) { return call<s32>(0x68AA40, self, {a1}); }
inline s32 InGameInterface_RestoreHudScreenSet(Word self) { return callVia<s32>(k3_0068AC30, 0x68AC30, self); }
}
}
