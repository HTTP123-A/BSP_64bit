// xrender98db80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender98db80e_types.h"

namespace game::xrender98db80e {
constexpr u32 kTable_StdCtypeChar = game::exe::var::rdata::rdata_D1D48C;   // table of functions
constexpr u32 kTable_facet_locale_std = game::exe::var::rdata::rdata_D692B8;   // table of functions
constexpr u32 kTable_vtable_D1D46C = game::exe::var::rdata::rdata_D1D46C;   // table of functions
constexpr u32 kText_bad_locale_name = game::exe::var::text::bad_locale_name;   // "bad locale name"
namespace exe {
inline s32 function_98FB50(Word self) { return callVia<s32>(k3_0098FB50, game::exe::fn::render::fn_98FB50, self); }
inline s32 std_runtime_error_ctor(Word self, Word a1) { return callVia<s32>(k3_00990910, game::exe::fn::other::std_runtime_error_ctor_00990910, self, {a1}); }
inline Object_6* std_Locinfo_ctor(Word self, Word a1) { return callVia<Object_6*>(k3_00990B60, game::exe::fn::other::std_Locinfo_ctor_00990b60, self, {a1}); }
inline Object_11* Getctype(Word a1) { return call<Object_11*>(game::exe::fn::other::Getctype, 0, {a1}); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_BF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(game::exe::fn::other::fn_BF59B4, self); }
inline s32 function_BF5BFD(Word a1) { return call<s32>(game::exe::fn::other::fn_BF5BFD, 0, {a1}); }
inline s32 function_BF5D5C(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF5D5C, 0, {a1, a2}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception_00bf63a6, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
}
}
