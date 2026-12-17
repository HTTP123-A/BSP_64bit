// xsounda882c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda882c0e_types.h"

namespace game::xsounda882c0e {
constexpr u32 kTable_SoundAuxiliaryTree = game::exe::var::rdata::rdata_D5B460;   // table of functions
constexpr u32 kTable_SoundSystem = game::exe::var::rdata::rdata_D5B44C;   // table of functions
inline Ref<Object_3>& g_F8BBCC = global<Ref<Object_3>>(game::exe::var::mission::dialogs);
namespace exe {
inline s32 SoundSystem_Close(Word self, Word edi_) { return callWith<s32>(game::exe::fn::sound::BSP_SoundSystem_Close, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 SoundConfigurationEffects_Shutdown(Word self) { return callVia<s32>(k3_00A7F560, game::exe::fn::sound::BSP_SoundConfigurationEffects_Shutdown, self); }
inline s32 SoundSystem_DestructBase(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sound::BSP_SoundSystem_DestructBase, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SoundSampleCache_ClearAndResetWord(Word self) { return callVia<s32>(k3_00A82C00, game::exe::fn::sound::BSP_SoundSampleCache_ClearAndResetWord, self); }
inline s32 SoundAuxiliaryTree_RegisterSingletonBase_Provisional(Word self) { return callVia<s32>(k3_00A880E0, game::exe::fn::sound::BSP_SoundAuxiliaryTree_RegisterSingletonBase_Pro, self); }
inline s32 SoundAuxiliaryTree_UnregisterSingletonBase_Provisional(Word self) { return callVia<s32>(k3_00A88180, game::exe::fn::sound::BSP_SoundAuxiliaryTree_UnregisterSingletonBase_P, self); }
inline Object_6* STL_SoundNameTree_AllocateBlackNode_Provisional() { return callVia<Object_6*>(k3_00A88270, game::exe::fn::sound::STL_SoundNameTree_AllocateBlackNode_Provisional, 0); }
inline s32 STL_SoundSampleTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A88490, game::exe::fn::sound::STL_SoundSampleTree_EraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
}
}
