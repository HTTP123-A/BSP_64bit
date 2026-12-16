#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h57a9c0_types.h"

namespace game::h57a9c0 {
constexpr u32 kText_sessionname = 0xCEF244;   // "sessionname"
inline u8& g_E08700 = global<u8>(0xE08700);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_13>& g_F8A2FC = global<Ref<Object_13>>(0xF8A2FC);
namespace exe {
inline s32 NetworkClient_Connect(Word self) { return callVia<s32>(k3_00A39B80, 0xA39B80, self); }
inline s32 LuaObject_SetString(Word self, Word a1, Word a2) { return call<s32>(0xB67630, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(0x436630, self, {a1}); }
inline s32 SessionSearchResult_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00568CE0, 0x568CE0, self, {a1}); }
inline s32 MultiSessionBrowserScreen_SetPage(Word self, Word ebx_, Word a1) { return callWith<s32>(0x57A0F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MultiErrorScreen_SetErrorCode(Word self, Word a1) { return call<s32>(0x5D2E70, self, {a1}); }
inline s32 LobbySettings_CopyStoredOptions(Word self) { return callVia<s32>(k3_005D49E0, 0x5D49E0, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline u32 Session_SetMode(Word self, Word a1) { return call<u32>(0x76FAD0, self, {a1}); }
inline s32 Session_SelectListedServer(Word self, Word a1) { return callVia<s32>(k3_007701F0, 0x7701F0, self, {a1}); }
}
}
