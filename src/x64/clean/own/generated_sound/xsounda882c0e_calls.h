// xsounda882c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda882c0e_types.h"

namespace game::xsounda882c0e {
constexpr u32 kTable_SoundAuxiliaryTree = 0xD5B460;   // table of functions
constexpr u32 kTable_SoundSystem = 0xD5B44C;   // table of functions
inline Ref<Object_3>& g_F8BBCC = global<Ref<Object_3>>(0xF8BBCC);
namespace exe {
inline s32 SoundSystem_Close(Word self, Word edi_) { return callWith<s32>(0xA7E240, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 SoundConfigurationEffects_Shutdown(Word self) { return call<s32>(0xA7F560, self); }
inline s32 SoundSystem_DestructBase(Word self, Word ebx_) { return callWith<s32>(0xA816B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SoundSampleCache_ClearAndResetWord(Word self) { return callVia<s32>(k3_00A82C00, 0xA82C00, self); }
inline s32 SoundAuxiliaryTree_RegisterSingletonBase_Provisional(Word self) { return call<s32>(0xA880E0, self); }
inline s32 SoundAuxiliaryTree_UnregisterSingletonBase_Provisional(Word self) { return call<s32>(0xA88180, self); }
inline Object_6* STL_SoundNameTree_AllocateBlackNode_Provisional() { return call<Object_6*>(0xA88270, 0); }
inline s32 STL_SoundSampleTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA88490, self, {a1, a2, a3, a4, a5}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
}
}
