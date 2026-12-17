#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h57a9c0_types.h"

namespace game::h57a9c0 {
constexpr u32 kText_sessionname = game::exe::var::text::sessionname;   // "sessionname"
inline u8& g_E08700 = global<u8>(game::exe::var::data::data_E08700);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_13>& g_F8A2FC = global<Ref<Object_13>>(game::exe::var::networkSession);
namespace exe {
inline s32 NetworkClient_Connect(Word self) { return callVia<s32>(k3_00A39B80, game::exe::fn::network::BSP_NetworkClient_Connect, self); }
inline s32 LuaObject_SetString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67630, game::exe::fn::luaObject::setString, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<s32>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline s32 SessionSearchResult_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00568CE0, game::exe::fn::network::BSP_SessionSearchResult_CopyConstruct, self, {a1}); }
inline s32 MultiSessionBrowserScreen_SetPage(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::network::BSP_MultiSessionBrowserScreen_SetPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MultiErrorScreen_SetErrorCode(Word self, Word a1) { return callVia<s32>(k3_005D2E70, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, self, {a1}); }
inline s32 LobbySettings_CopyStoredOptions(Word self) { return callVia<s32>(k3_005D49E0, game::exe::fn::network::BSP_LobbySettings_CopyStoredOptions, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline u32 Session_SetMode(Word self, Word a1) { return callVia<u32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
inline s32 Session_SelectListedServer(Word self, Word a1) { return callVia<s32>(k3_007701F0, game::exe::fn::network::BSP_Session_SelectListedServer, self, {a1}); }
}
}
