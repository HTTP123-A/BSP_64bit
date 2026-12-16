// xshared408720e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared408720e_types.h"

namespace game::xshared408720e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_LuaReader = 0xCE374C;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kTable_logic_error_std = 0xD69248;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
namespace exe {
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(0xBF5695, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 AllocatorExceptionBase_DefaultConstruct(Word self) { return call<s32>(0xBF632F, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF672C, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline CharacterString* LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<CharacterString*>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 LegacySboString_GrowAllocation(Word self, Word a1, Word a2) { return callVia<s32>(k3_004089E0, 0x4089E0, self, {a1, a2}); }
}
}
