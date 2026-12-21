#pragma once
#include "../generated_shared_layouts/xlayout4c5f10e_calls.h"

namespace game::xlayout4c5f10e::exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D42E, game::exe::fn::network::fn_A4D42E, 0, {a1, a2, a3}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 AllocationStats_LogStartupReport(Word a1) { return callVia<s32>(k3_00BE3FD0, game::exe::fn::other::BSP_AllocationStats_LogStartupReport, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteQword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429180, game::exe::fn::other::BSP_BitCursor_WriteQword, self, {a1, a2}); }
inline s32 GameClassRegistry_ClearGlobals() { return callVia<s32>(k3_004A9AC0, game::exe::fn::other::BSP_GameClassRegistry_ClearGlobals, 0); }
inline s32 GameSingleton_00f87440_Destroy(Word self) { return callVia<s32>(k3_004C0E40, game::exe::fn::app::BSP_GameSingleton_00f87440_Destroy, self); }
inline s32 Singleton_Destroy(Word self) { return callVia<s32>(k3_004C0EF0, game::exe::fn::app::BSP_Singleton_Destroy_00f8753c, self); }
inline Object_5* function_4C1F50() { return callVia<Object_5*>(k3_004C1F50, game::exe::fn::other::fn_4C1F50, 0); }
inline s32 function_4C4CC0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C4CC0, game::exe::fn::network::fn_4C4CC0, self, {a1, a2, a3}); }
inline s32 SessionMessageE4_Destruct(Word self) { return callVia<s32>(k3_004C5F10, game::exe::fn::network::BSP_SessionMessageE4_Destruct, self); }
inline SessionMessageE4* SessionMessageE4_BuildSessionManager(Word self, Word a1, Word a2) { return callVia<SessionMessageE4*>(k3_004C9780, game::exe::fn::network::BSP_SessionMessageE4_BuildSessionManager, self, {a1, a2}); }
inline s32 function_4CC7A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CC7A0, game::exe::fn::network::fn_4CC7A0, 0, {a1, a2, a3}); }
inline s32 AwardRegistry_DestroyActualStorage(Word self) { return callVia<s32>(k3_006B9380, game::exe::fn::other::BSP_AwardRegistry_DestroyActualStorage, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
}
