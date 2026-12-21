// xlayout688c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout688c70e_types.h"

namespace game::xlayout688c70e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_SessionMessage = game::exe::vtable::QueueMessage;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CF8624;   // table of functions
constexpr u32 kText_GVMultiMenu_Init = game::exe::var::text::GVMultiMenu_Init;   // "GVMultiMenu::Init"
constexpr u32 kText_GVMultiMenu_PushRequestInterface_req_s_s = game::exe::var::text::GVMultiMenu_PushRequestInterface_req_s_s;   // "GVMultiMenu::PushRequestInterface() req:%s set:%s"
inline s32* const table_E08CD8 = &global<s32>(game::exe::var::data::data_E08CD8);
inline s32& g_E08D34 = global<s32>(game::exe::var::data::data_E08D34);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline Ref<Object_20>& g_E198E4 = global<Ref<Object_20>>(game::exe::var::shared::telling);
inline u8& g_F88950 = global<u8>(game::exe::var::data::data_F88950);
inline Ref<Object_31>& g_F8A2FC = global<Ref<Object_31>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 MultiErrorScreen_SetErrorCode(Word self, Word a1) { return callVia<s32>(k3_005D2E70, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, self, {a1}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, self); }
}
}
