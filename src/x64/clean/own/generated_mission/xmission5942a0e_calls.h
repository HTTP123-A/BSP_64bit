// xmission5942a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission5942a0e_types.h"

namespace game::xmission5942a0e {
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, 0x506C80, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline s32 MissionScoreRecord_Destruct(Word self) { return callVia<s32>(k3_00593570, 0x593570, self); }
inline s32 MissionScoreRecord_Assign(Word self, Word a1) { return call<s32>(0x593CA0, self, {a1}); }
inline s32 function_5C4A40(Word self, Word a1) { return call<s32>(0x5C4A40, self, {a1}); }
inline u8 MissionProgress_IsCompleted(Word self, Word a1) { return callVia<u8>(k3_0090C560, 0x90C560, self, {a1}); }
}
}
