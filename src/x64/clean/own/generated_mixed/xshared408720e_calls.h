// xshared408720e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared408720e_types.h"

namespace game::xshared408720e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_LuaReader = game::exe::var::rdata::rdata_CE374C;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kTable_logic_error_std = game::exe::var::rdata::rdata_D69248;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
namespace exe {
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(game::exe::fn::other::fn_BF5695, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 AllocatorExceptionBase_DefaultConstruct(Word self) { return callVia<s32>(k3_00BF632F, game::exe::fn::other::BSP_AllocatorExceptionBase_DefaultConstruct, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline CharacterString* LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<CharacterString*>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 LegacySboString_GrowAllocation(Word self, Word a1, Word a2) { return callVia<s32>(k3_004089E0, game::exe::fn::other::BSP_LegacySboString_GrowAllocation, self, {a1, a2}); }
}
}
