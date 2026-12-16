#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h62b110_types.h"

namespace game::h62b110 {
inline u8& g_E08700 = global<u8>(0xE08700);
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
inline s32& g_E19610 = global<s32>(0xE19610);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(0xE198AC);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_6>& g_F8A2FC = global<Ref<Object_6>>(0xF8A2FC);
namespace exe {
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 MainMenu_PublishMissionSelection() { return call<s32>(0x580940, 0); }
inline s32 RewardsScreen_RefreshPage(Word self, Word a1) { return call<s32>(0x621C60, self, {a1}); }
inline s32 STL_Vector_Erase(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6258A0, self, {a1, a2, a3}); }
inline s32 RewardsScreen_FillRankPage(Word self) { return call<s32>(0x62A970, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
}
}
