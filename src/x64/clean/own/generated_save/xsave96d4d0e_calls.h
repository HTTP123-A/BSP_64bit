// xsave96d4d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave96d4d0e_types.h"

namespace game::xsave96d4d0e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_areaexclusion = 0xD1AFD4;   // "areaexclusion"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_map_set_T_too_long = 0xCE47BC;   // "map/set<T> too long"
constexpr u32 kText_newLevel = 0xD1AFBC;   // "newLevel"
constexpr u32 kText_oldLevel = 0xD1AFC8;   // "oldLevel"
constexpr u32 kText_player = 0xD199D0;   // "player"
constexpr u32 kText_position = 0xD04E40;   // "position"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 function_9699A0(Word self, Word a1) { return call<s32>(0x9699A0, self, {a1}); }
inline s32 function_9699F0(Word self, Word a1) { return call<s32>(0x9699F0, self, {a1}); }
inline s32 function_969B50(Word self) { return call<s32>(0x969B50, self); }
inline s32 function_969FE0(Word self) { return call<s32>(0x969FE0, self); }
inline s32 function_96A070(Word self) { return call<s32>(0x96A070, self); }
inline s32 function_96A170(Word self) { return call<s32>(0x96A170, self); }
inline s32 function_96A200(Word self) { return call<s32>(0x96A200, self); }
inline Object_18* function_96B640(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_18*>(k3_0096B640, 0x96B640, 0, {a1, a2, a3, a4, a5}); }
inline s32 Warning_SaveArchive(Word self, Word a1) { return call<s32>(0x96CF10, self, {a1}); }
inline s32 function_96F0E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x96F0E0, self, {a1, a2, a3, a4, a5}); }
inline Object_23* function_96F2C0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_23*>(0x96F2C0, self, {a1, a2, a3, a4}); }
inline Object_17* function_96F6A0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_0096F6A0, 0x96F6A0, self, {a1, a2, a3, a4}); }
inline s32 function_971250(Word self, Word a1, Word a2) { return call<s32>(0x971250, self, {a1, a2}); }
inline Object_24* function_971310(Word self, Word a1, Word a2) { return callVia<Object_24*>(k3_00971310, 0x971310, self, {a1, a2}); }
inline s32 Warning_LoadArchive(Word self, Word a1) { return call<s32>(0x9768F0, self, {a1}); }
inline s32 EntityWarning_LoadArchive(Word self, Word a1) { return callVia<s32>(k3_00976C60, 0x976C60, self, {a1}); }
}
}
