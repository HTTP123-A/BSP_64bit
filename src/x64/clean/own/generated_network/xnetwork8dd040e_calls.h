// xnetwork8dd040e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8dd040e_types.h"

namespace game::xnetwork8dd040e {
constexpr u32 kTable_SessionMessage55Entry = 0xD16038;   // table of functions
constexpr u32 kTable_SessionMessage56 = 0xD16050;   // table of functions
constexpr u32 kTable_SessionMessage57 = 0xD16064;   // table of functions
constexpr u32 kTable_SessionMessage58 = 0xD16078;   // table of functions
constexpr u32 kTable_SessionMessage59 = 0xD1608C;   // table of functions
constexpr u32 kTable_SessionMessage60 = 0xD160A0;   // table of functions
constexpr u32 kTable_SessionMessage61 = 0xD160B4;   // table of functions
constexpr u32 kTable_SessionMessage62 = 0xD160C8;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_ID = 0xCE59B4;   // "ID"
constexpr u32 kText_positions = 0xD1603C;   // "positions"
constexpr u32 kText_quiet = 0xD16048;   // "quiet"
constexpr u32 kText_state = 0xCE7324;   // "state"
constexpr u32 kText_text = 0xCF1010;   // "text"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline Object_20* STL_PointerList_AllocateSentinel() { return call<Object_20*>(0x8DB4F0, 0); }
inline ObjectiveEntry* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return call<ObjectiveEntry*>(0x8DB650, 0, {a1, a2, a3}); }
inline ObjectiveEntry* ObjectiveEntry_SelectEntityOrPosKey_Provisional(Word self, Word a1) { return call<ObjectiveEntry*>(0x8DB990, self, {a1}); }
inline s32 function_8DE200(Word self, Word a1) { return call<s32>(0x8DE200, self, {a1}); }
}
}
