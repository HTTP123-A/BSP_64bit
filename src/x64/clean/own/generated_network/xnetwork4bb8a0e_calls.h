// xnetwork4bb8a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork4bb8a0e_types.h"

namespace game::xnetwork4bb8a0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline Ref<s32>& g_E19458 = global<Ref<s32>>(0xE19458);
inline s32& g_E1945C = global<s32>(0xE1945C);
inline s32& g_E198C4 = global<s32>(0xE198C4);
inline Ref<Object_16>& g_F87440 = global<Ref<Object_16>>(0xF87440);
inline Ref<Object_16>& g_F8753C = global<Ref<Object_16>>(0xF8753C);
inline Ref<Object_13>& g_F8A2FC = global<Ref<Object_13>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Object_24>& g_F8D394 = global<Ref<Object_24>>(0xF8D394);
inline Ref<RenderResources>& g_F8D39C = global<Ref<RenderResources>>(0xF8D39C);
namespace exe {
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 function_A4D3F8(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D3F8, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D40A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xA4D40A, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 function_A4D410(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0xA4D410, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_A4D416(Word a1) { return call<s32>(0xA4D416, 0, {a1}); }
inline s32 function_A4D422(Word a1) { return call<s32>(0xA4D422, 0, {a1}); }
inline s32 function_A4D428(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xA4D428, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 RenderResources_ResetRemapTextures(Word self) { return callVia<s32>(k3_00B0FEB0, 0xB0FEB0, self); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline u8 Game_ParticipantSideHasRoom(Word self, Word a1) { return callVia<u8>(k3_004BB850, 0x4BB850, self, {a1}); }
inline s32 Game_CreateFriendsEnumerator(Word self) { return callVia<s32>(k3_004BC520, 0x4BC520, self); }
inline s32 Game_BeginFriendsLeaderboardRead(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004BC580, 0x4BC580, self, {a1, a2, a3}); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, 0x4C53E0, self, {a1, a2}); }
}
}
