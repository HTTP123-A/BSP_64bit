// xships846970e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships846970e_types.h"

namespace game::xships846970e {
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen = 0xCF6544;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x408120, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return call<s32>(0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return call<s32>(0x411700, self, {a1}); }
inline s32 EntityObserver_CopyConstructBase(Word self, Word a1) { return call<s32>(0x796BD0, self, {a1}); }
inline s32 STL_UninitializedFillNShipyardSlots(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x847A50, self, edx_, {a1, a2, a3, a4}); }
inline Object_12* STL_UncheckedCopyShipyardSlots(Word a1, Word a2, Word a3) { return call<Object_12*>(0x847E20, 0, {a1, a2, a3}); }
}
}
