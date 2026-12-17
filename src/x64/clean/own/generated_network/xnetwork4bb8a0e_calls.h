// xnetwork4bb8a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork4bb8a0e_types.h"

namespace game::xnetwork4bb8a0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline Ref<s32>& g_E19458 = global<Ref<s32>>(game::exe::var::data::data_E19458);
inline s32& g_E1945C = global<s32>(game::exe::var::data::data_E1945C);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline Ref<Object_16>& g_F87440 = global<Ref<Object_16>>(game::exe::var::data::data_F87440);
inline Ref<Object_16>& g_F8753C = global<Ref<Object_16>>(game::exe::var::data::shipGlobals);
inline Ref<Object_13>& g_F8A2FC = global<Ref<Object_13>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Object_24>& g_F8D394 = global<Ref<Object_24>>(game::exe::var::mission::renderer);
inline Ref<RenderResources>& g_F8D39C = global<Ref<RenderResources>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 function_A4D3F8(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D3F8, game::exe::fn::mission::fn_A4D3F8, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D40A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00A4D40A, game::exe::fn::network::fn_A4D40A, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 function_A4D410(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00A4D410, game::exe::fn::network::fn_A4D410, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_A4D416(Word a1) { return callVia<s32>(k3_00A4D416, game::exe::fn::network::fn_A4D416, 0, {a1}); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 function_A4D428(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00A4D428, game::exe::fn::network::fn_A4D428, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 RenderResources_ResetRemapTextures(Word self) { return callVia<s32>(k3_00B0FEB0, game::exe::fn::render::BSP_RenderResources_ResetRemapTextures, self); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline u8 Game_ParticipantSideHasRoom(Word self, Word a1) { return callVia<u8>(k3_004BB850, game::exe::fn::other::BSP_Game_ParticipantSideHasRoom, self, {a1}); }
inline s32 Game_CreateFriendsEnumerator(Word self) { return callVia<s32>(k3_004BC520, game::exe::fn::other::BSP_Game_CreateFriendsEnumerator, self); }
inline s32 Game_BeginFriendsLeaderboardRead(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004BC580, game::exe::fn::other::BSP_Game_BeginFriendsLeaderboardRead, self, {a1, a2, a3}); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
}
}
