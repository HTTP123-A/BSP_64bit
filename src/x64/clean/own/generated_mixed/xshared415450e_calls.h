// xshared415450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared415450e_types.h"

namespace game::xshared415450e {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_CE2210 = global<s32>(0xCE2210);
inline s32& g_F8753C = global<s32>(0xF8753C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 STL_allocate_8B(Word self) { return call<s32>(0x413030, self); }
inline s32 STL_Pod8Range_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x419930, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Pod8Range_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x41C580, 0, {a1, a2, a3}); }
inline s32 STL_Pod8Range_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x41D9F0, 0, {a1, a2, a3}); }
inline s32 function_41E2D0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x41E2D0, self, {a1, a2, a3}); }
inline s32 CountedPtrArray_Resize(Word self, Word a1) { return callVia<s32>(k3_0041F370, 0x41F370, self, {a1}); }
inline s32 function_41F4B0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x41F4B0, self, {a1, a2, a3}); }
inline s32 function_41FD60() { return callVia<s32>(k3_0041FD60, 0x41FD60, 0); }
}
}
