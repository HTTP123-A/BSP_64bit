// xmenu44a4c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu44a4c0e_types.h"

namespace game::xmenu44a4c0e {
constexpr u32 kTable_DialogCommandHidePanel = game::exe::var::rdata::rdata_CE4940;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_character = game::exe::var::text::character;   // "character"
constexpr u32 kText_name = game::exe::var::text::name;   // "name"
constexpr u32 kText_panel = game::exe::var::text::panel;   // "panel"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 function_448C10(Word self) { return callVia<s32>(k3_00448C10, game::exe::fn::other::fn_448C10, self); }
inline s32 function_449330(Word self) { return callVia<s32>(k3_00449330, game::exe::fn::other::fn_449330, self); }
inline s32 function_44A790(Word self, Word a1) { return callVia<s32>(k3_0044A790, game::exe::fn::other::fn_44A790, self, {a1}); }
inline s32 PanelSequenceSlot_Assign(Word self, Word a1) { return callVia<s32>(k3_0044C7C0, game::exe::fn::other::BSP_PanelSequenceSlot_Assign, self, {a1}); }
inline s32 function_44D1E0() { return callVia<s32>(k3_0044D1E0, game::exe::fn::menu::fn_44D1E0, 0); }
inline s32 function_44D900(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0044D900, game::exe::fn::other::fn_44D900, self, edx_, {a1, a2, a3, a4}); }
inline Object_24* PanelPalette_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_24*>(k3_0044E7B0, game::exe::fn::other::BSP_PanelPalette_InsertHint, self, {a1, a2, a3, a4}); }
}
}
