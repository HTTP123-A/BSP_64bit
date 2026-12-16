// xshared4d48a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4d48a0e_types.h"

namespace game::xshared4d48a0e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kTable_GameParticipant = 0xCE7794;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_CameraPath = 0xCE851C;   // "CameraPath"
constexpr u32 kText_MovieCamLookat = 0xCE89B8;   // "MovieCamLookat"
constexpr u32 kText_MovieCamPos = 0xCE8830;   // "MovieCamPos"
constexpr u32 kText_NavPoint = 0xCE86A8;   // "NavPoint"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_F8998C = global<s32>(0xF8998C);
inline s32& g_F8A71C = global<s32>(0xF8A71C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32* PooledStringList_AllocateSentinel() { return call<s32*>(0x4C3020, 0); }
inline s32 STL_ParticipantPairList_AllocateSentinel() { return call<s32>(0x4C3180, 0); }
inline s32 TMPL_RefPtrRange_Release_4CE580(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE580, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE5C0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE5C0, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE600, self, edx_, {a1, a2}); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x4D26A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 STL_ParticipantPairList_InsertCopiesAtBegin(Word self, Word a1, Word a2) { return call<s32>(0x4D2920, self, {a1, a2}); }
inline Object_10* function_4D3CD0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_10*>(0x4D3CD0, self, {a1, a2, a3, a4}); }
inline s32 Game_SetUserPresenceContextForMode(Word self) { return call<s32>(0x4D8000, self); }
inline s32 Session_BroadcastGameClosed(Word self, Word a1) { return callVia<s32>(k3_007728B0, 0x7728B0, self, {a1}); }
}
}
