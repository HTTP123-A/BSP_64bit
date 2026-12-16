// xmission96cdc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission96cdc0e_types.h"

namespace game::xmission96cdc0e {
constexpr u32 kTable_KillSubscription = 0xD1AF88;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_command = 0xD186C4;   // "command"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_status = 0xCFE998;   // "status"
constexpr u32 kText_target = 0xCFD964;   // "target"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_5* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_5*>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_49A230(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x49A230, self, {a1, a2, a3, a4, a5}); }
inline Object_5* function_966870(Word self) { return call<Object_5*>(0x966870, self); }
inline Object_5* function_966890(Word self) { return call<Object_5*>(0x966890, self); }
inline s32 function_9668C0(Word self, Word a1) { return call<s32>(0x9668C0, self, {a1}); }
inline s32 function_9669E0(Word self) { return call<s32>(0x9669E0, self); }
inline s32 function_969F60(Word self, Word a1) { return call<s32>(0x969F60, self, {a1}); }
inline Object_17* function_96B510(Word a1, Word a2, Word a3) { return call<Object_17*>(0x96B510, 0, {a1, a2, a3}); }
inline s32 function_96BEB0(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0096BEB0, 0x96BEB0, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_96C630(Word self, Word a1, Word a2) { return callVia<s32>(k3_0096C630, 0x96C630, self, {a1, a2}); }
inline s32 function_96F960(Word self, Word a1) { return call<s32>(0x96F960, self, {a1}); }
inline s32 function_970EA0(Word self, Word a1) { return callVia<s32>(k3_00970EA0, 0x970EA0, self, {a1}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x970FF0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9721C0, self, edx_, {a1, a2}); }
inline Object_21* function_973210(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_21*>(0x973210, self, {a1, a2, a3, a4}); }
inline s32 function_9735D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x9735D0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_973940(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x973940, self, {a1, a2, a3, a4, a5}); }
inline s32 function_978EF0(Word self, Word a1) { return call<s32>(0x978EF0, self, {a1}); }
}
}
