// xmission5942a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission5942a0e_types.h"

namespace game::xmission5942a0e {
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 MissionScoreRecord_Destruct(Word self) { return callVia<s32>(k3_00593570, game::exe::fn::script::BSP_MissionScoreRecord_Destruct, self); }
inline s32 MissionScoreRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00593CA0, game::exe::fn::script::BSP_MissionScoreRecord_Assign, self, {a1}); }
inline s32 function_5C4A40(Word self, Word a1) { return callVia<s32>(k3_005C4A40, game::exe::fn::other::fn_5C4A40, self, {a1}); }
inline u8 MissionProgress_IsCompleted(Word self, Word a1) { return callVia<u8>(k3_0090C560, game::exe::fn::script::BSP_MissionProgress_IsCompleted, self, {a1}); }
}
}
