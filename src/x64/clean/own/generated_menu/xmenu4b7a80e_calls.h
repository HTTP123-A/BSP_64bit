// xmenu4b7a80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4b7a80e_types.h"

namespace game::xmenu4b7a80e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kText_collectgarbage_collect = game::exe::var::text::collectgarbage_collect;   // "collectgarbage("collect")"
constexpr u32 kText_s_04d = game::exe::var::text::s_04d;   // "%s%04d"
inline s32& g_E08210 = global<s32>(game::exe::var::data::data_E08210);
inline s32& g_E188B8 = global<s32>(game::exe::var::data::data_E188B8);
inline s32& g_E1899C = global<s32>(game::exe::var::data::data_E1899C);
inline s32& g_E18D80 = global<s32>(game::exe::var::data::data_E18D80);
inline s32& g_E19610 = global<s32>(game::exe::var::menu::modeResetValue);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_6>& g_E198B8 = global<Ref<Object_6>>(game::exe::var::menus::options);
inline Ref<Object_20>& g_F8A2FC = global<Ref<Object_20>>(game::exe::var::networkSession);
inline Ref<Object_9>& g_F8BBF4 = global<Ref<Object_9>>(game::exe::var::inputDevices);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF94C6(Word a1) { return call<s32>(game::exe::fn::other::fn_BF94C6, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 CutscenePlayer_Destruct(Word self) { return callVia<s32>(k3_0045D930, game::exe::fn::other::BSP_CutscenePlayer_Destruct, self); }
template <class... A> s32 FormatString512(A... a) { return callVia<s32>(k3_004B7F70, game::exe::fn::other::BSP_FormatString512, 0, {Word(a)...}); }
inline s32 FrontEndFrame_Construct(Word self) { return callVia<s32>(k3_00517D10, game::exe::fn::app::BSP_FrontEndFrame_Construct, self); }
inline MultiMenu* MultiMenu_Construct(Word self) { return callVia<MultiMenu*>(k3_006887E0, game::exe::fn::hud::BSP_MultiMenu_Construct, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 MultiMenu_PopRequestInterfaceUpTo(Word self, Word a1) { return callVia<s32>(k3_00688B20, game::exe::fn::hud::BSP_MultiMenu_PopRequestInterfaceUpTo, self, {a1}); }
inline Object_6* OptionsMenu_Construct(Word self) { return callVia<Object_6*>(k3_00689800, game::exe::fn::hud::BSP_OptionsMenu_Construct, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
}
}
