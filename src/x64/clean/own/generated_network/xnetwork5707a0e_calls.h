// xnetwork5707a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5707a0e_types.h"

namespace game::xnetwork5707a0e {
constexpr u32 kTable_SessionSearchResult = 0xCEED04;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline bool SessionRecord_LessBySortKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_0056A870, 0x56A870, self, {a1, a2}); }
inline s32 STL_WString_AssignSubstr(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x56F160, self, {a1, a2, a3}); }
inline s32 STL_WString_Clear(Word self) { return call<s32>(0x56F280, self); }
inline s32 SessionRecord_Reset(Word self) { return callVia<s32>(k3_005707A0, 0x5707A0, self); }
inline SessionRecord* SessionRecord_CopyConstruct(Word self, Word a1) { return call<SessionRecord*>(0x570A30, self, {a1}); }
inline SessionRecord* SessionRecord_Assign(Word self, Word a1) { return callVia<SessionRecord*>(k3_00571A20, 0x571A20, self, {a1}); }
}
}
