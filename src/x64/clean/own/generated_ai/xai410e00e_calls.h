// xai410e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai410e00e_types.h"

namespace game::xai410e00e {
constexpr u32 kTable_BotStateRegistry = game::exe::var::rdata::rdata_CE37DC;   // table of functions
constexpr u32 kTable_logic_error_std = game::exe::var::rdata::rdata_D69248;   // table of functions
constexpr u32 kText_freq = game::exe::var::text::freq;   // "freq"
constexpr u32 kText_stateIndex = game::exe::var::text::stateIndex;   // "stateIndex"
constexpr u32 kText_time = game::exe::var::text::time;   // "time"
constexpr u32 kText_undefined_state_name = game::exe::var::text::undefined_state_name;   // "undefined state name"
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception_00bf63a6, self, {a1}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return callVia<s32>(k3_00BF6454, game::exe::fn::other::BSP_AllocatorExceptionBase_Cleanup, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, game::exe::fn::files::BSP_ArchiveWriterRef_Destroy, self); }
inline s32 BotStateRegistry_IndexOf(Word self, Word a1) { return callVia<s32>(k3_00411350, game::exe::fn::other::BSP_BotStateRegistry_IndexOf, self, {a1}); }
inline s32 BotStateRegistry_FindName(Word self, Word a1) { return callVia<s32>(k3_004113C0, game::exe::fn::other::BSP_BotStateRegistry_FindName, self, {a1}); }
}
}
