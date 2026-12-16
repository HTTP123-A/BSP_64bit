// xmenuaad9a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaad9a0e_types.h"

namespace game::xmenuaad9a0e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_MovieName = 0xCF1698;   // "MovieName"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 GuiWidget_Update(Word self, Word a1) { return call<s32>(0xAA87B0, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return call<s32>(0xAAAED0, self, {a1}); }
inline s32 GuiMovie_BindVideoTextures(Word self) { return call<s32>(0xAAC820, self); }
inline s32 GuiMovie_UpdateSubtitles(Word self) { return call<s32>(0xAADBA0, self); }
inline String* function_AAE230(Word a1, Word a2, Word a3) { return callVia<String*>(k3_00AAE230, 0xAAE230, 0, {a1, a2, a3}); }
inline String* function_AAE2A0(Word a1, Word a2, Word a3) { return callVia<String*>(k3_00AAE2A0, 0xAAE2A0, 0, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
}
}
