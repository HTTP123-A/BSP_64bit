// xmenuaaebd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaaebd0e_types.h"

namespace game::xmenuaaebd0e {
constexpr u32 kTable_GuiMovie = game::exe::var::rdata::guiMovieVtable;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 UIContext_Construct(Word self, Word a1) { return callVia<s32>(k3_00AA9390, game::exe::fn::menu::constructWidget, self, {a1}); }
inline s32 STL_Vector14hElements_Size(Word self) { return callVia<s32>(k3_00AAC910, game::exe::fn::other::STL_Vector14hElements_Size_00aac910, self); }
inline s32 STL_Vector24hElements_Size(Word self) { return callVia<s32>(k3_00AAC970, game::exe::fn::other::STL_Vector24hElements_Size_00aac970, self); }
inline String* STL_Allocate14hElements(Word self) { return callVia<String*>(k3_00AACD30, game::exe::fn::other::STL_Allocate14hElements_00aacd30, self); }
inline s32 STL_Allocate24hElements(Word self) { return callVia<s32>(k3_00AACD90, game::exe::fn::other::STL_Allocate24hElements_00aacd90, self); }
inline s32 function_AAE0C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE0C0, game::exe::fn::menu::fn_AAE0C0, 0, {a1, a2, a3}); }
inline s32 function_AAE130(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE130, game::exe::fn::menu::fn_AAE130, 0, {a1, a2, a3}); }
inline s32 GuiStringRecord14_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AAE390, game::exe::fn::hud::BSP_GuiStringRecord14_CopyConstruct, self, {a1}); }
inline s32 GuiStringRecord24_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AAE3F0, game::exe::fn::hud::BSP_GuiStringRecord24_CopyConstruct, self, {a1}); }
inline s32 function_AAE520(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE520, game::exe::fn::menu::fn_AAE520, 0, {a1, a2, a3}); }
inline s32 function_AAE580(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE580, game::exe::fn::menu::fn_AAE580, 0, {a1, a2, a3}); }
inline s32 function_AAEB60() { return callVia<s32>(k3_00AAEB60, game::exe::fn::menu::fn_AAEB60, 0); }
inline s32 function_AAEBD0() { return callVia<s32>(k3_00AAEBD0, game::exe::fn::menu::fn_AAEBD0, 0); }
inline s32 function_AAEC40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAEC40, game::exe::fn::menu::fn_AAEC40, 0, {a1, a2, a3}); }
inline s32 function_AAECA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAECA0, game::exe::fn::menu::fn_AAECA0, 0, {a1, a2, a3}); }
inline String* function_AAEE60(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<String*>(k3_00AAEE60, game::exe::fn::menu::fn_AAEE60, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AAEF40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AAEF40, game::exe::fn::other::fn_AAEF40, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AAF080(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAF080, game::exe::fn::other::fn_AAF080, 0, {a1, a2, a3}); }
inline s32 function_AAF0B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAF0B0, game::exe::fn::other::fn_AAF0B0, 0, {a1, a2, a3}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AAF0E0, game::exe::fn::other::STL_inst_00aaf0e0, self, edx_, {a1, a2}); }
inline s32 STL_inst_AAF120(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AAF120, game::exe::fn::other::STL_inst_00aaf120, self, edx_, {a1, a2}); }
inline s32 function_AAF160(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AAF160, game::exe::fn::menu::fn_AAF160, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AAF240(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AAF240, game::exe::fn::other::fn_AAF240, self, edx_, {a1, a2, a3, a4}); }
inline String* function_AAF4A0(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00AAF4A0, game::exe::fn::menu::fn_AAF4A0, self, {a1, a2, a3}); }
inline s32 function_AAF4E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAF4E0, game::exe::fn::menu::fn_AAF4E0, self, {a1, a2, a3}); }
inline String* function_AAF6C0(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00AAF6C0, game::exe::fn::other::fn_AAF6C0, self, {a1, a2, a3}); }
inline s32 function_AAF6F0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAF6F0, game::exe::fn::other::fn_AAF6F0, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
}
}
