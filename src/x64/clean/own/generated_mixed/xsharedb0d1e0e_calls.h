// xsharedb0d1e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedb0d1e0e_types.h"

namespace game::xsharedb0d1e0e {
constexpr u32 kTable_CockpitHelper = 0xD61854;   // table of functions
constexpr u32 kTable_RenderSingleton0108FED8 = 0xD61844;   // table of functions
constexpr u32 kTable_SingletonLifetimeClient = 0xD62B50;   // table of functions
constexpr u32 kTable_SystemConstants = 0xD62A3C;   // table of functions
inline s32& g_F8D428 = global<s32>(0xF8D428);
inline s32& g_F8D430 = global<s32>(0xF8D430);
namespace exe {
inline s32 NativePhysicalBufferPool_ReturnSlot(Word self, Word a1) { return call<s32>(0xB49500, self, {a1}); }
inline s32 function_B50010(Word self) { return callVia<s32>(k3_00B50010, 0xB50010, self); }
inline s32 NativeSystemConstants_DestroyBase_Provisional(Word self) { return call<s32>(0xB5BA80, self); }
inline s32 NativeSystemConstants_ResizeRecords_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B5BE10, 0xB5BE10, self, {a1}); }
inline s32 SingletonLifetimeClient_Destruct(Word self) { return call<s32>(0xB61BB0, self); }
inline s32 function_B61C90(Word self) { return callVia<s32>(k3_00B61C90, 0xB61C90, self); }
inline Object_3* Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<Object_3*>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline float AnimatorRegistry_GetFloat(Word self, Word a1) { return callFloat(0xB77480, self, {a1}); }
inline s32 STL_AnimationNameTree_Find(Word self, Word a1, Word a2) { return call<s32>(0xB78310, self, {a1, a2}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
