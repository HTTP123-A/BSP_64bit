// xai410e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai410e00e_types.h"

namespace game::xai410e00e {
constexpr u32 kTable_BotStateRegistry = 0xCE37DC;   // table of functions
constexpr u32 kTable_logic_error_std = 0xD69248;   // table of functions
constexpr u32 kText_freq = 0xCE37B0;   // "freq"
constexpr u32 kText_stateIndex = 0xCE37B8;   // "stateIndex"
constexpr u32 kText_time = 0xCE37A8;   // "time"
constexpr u32 kText_undefined_state_name = 0xCE37C4;   // "undefined state name"
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF63A6, self, {a1}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return call<s32>(0xBF6454, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, 0x4107B0, self); }
inline s32 BotStateRegistry_IndexOf(Word self, Word a1) { return callVia<s32>(k3_00411350, 0x411350, self, {a1}); }
inline s32 BotStateRegistry_FindName(Word self, Word a1) { return callVia<s32>(k3_004113C0, 0x4113C0, self, {a1}); }
}
}
