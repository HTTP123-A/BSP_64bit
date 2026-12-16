#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h62b110_types.h"

namespace game::h62b110 {
inline u8& g_E08700 = global<u8>(game::exe::var::data::data_E08700);
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
inline s32& g_E19610 = global<s32>(game::exe::var::menu::modeResetValue);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_6>& g_F8A2FC = global<Ref<Object_6>>(game::exe::var::networkSession);
namespace exe {
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 MainMenu_PublishMissionSelection() { return call<s32>(game::exe::fn::script::BSP_MainMenu_PublishMissionSelection, 0); }
inline s32 RewardsScreen_RefreshPage(Word self, Word a1) { return call<s32>(game::exe::fn::other::BSP_RewardsScreen_RefreshPage, self, {a1}); }
inline s32 STL_Vector_Erase(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006258A0, game::exe::fn::other::STL_Vector_Erase_006258A0, self, {a1, a2, a3}); }
inline s32 RewardsScreen_FillRankPage(Word self) { return call<s32>(game::exe::fn::other::BSP_RewardsScreen_FillRankPage, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(game::exe::fn::menu::popNetworkScreen, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(game::exe::fn::menu::setSession, self, {a1}); }
}
}
