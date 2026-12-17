// xmenu426250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu426250e_types.h"

namespace game::xmenu426250e {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_ENDGROUP = game::exe::var::text::ENDGROUP;   // "ENDGROUP"
constexpr u32 kText_Memory = game::exe::var::text::Memory;   // "Memory"
constexpr u32 kText_auto__log = game::exe::var::text::auto_log;   // "_auto_.log"
constexpr u32 kText_cB = game::exe::var::text::cB;   // " cB"
constexpr u32 kText_de = game::exe::var::text::de;   // "| |.de |"
constexpr u32 kText_french = game::exe::var::text::french;   // "french"
constexpr u32 kText_german = game::exe::var::text::german;   // "german"
constexpr u32 kText_italian = game::exe::var::text::italian;   // "italian"
constexpr u32 kText_spanish = game::exe::var::text::spanish;   // "spanish"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CE4304;   // "| "
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_CE42FC;   // ", "
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_CE4300;   // ". |"
constexpr u32 kText_x___ = game::exe::var::rdata::rdata_CE42F4;   // "| |"
constexpr u32 kText_x____ = game::exe::var::rdata::rdata_CE42F8;   // "|. "
constexpr u32 kText_x_____ = game::exe::var::rdata::rdata_CE43C0;   // "|.:|"
inline s32* const table_E08100 = &global<s32>(game::exe::var::data::data_E08100);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_StringBuilder_AppendCString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, game::exe::fn::other::BSP_StringBuilder_Destroy, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, game::exe::fn::other::BSP_StringBuilder_Construct, self); }
inline s32 AutoLog_Group(Word a1) { return callVia<s32>(k3_00426E60, game::exe::fn::other::BSP_AutoLog_Group, 0, {a1}); }
inline s32 Camera_ProjectWorldToScreen(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0043A660, game::exe::fn::camera::BSP_Camera_ProjectWorldToScreen, self, edx_, {a1, a2}); }
inline s32 function_43DCA0(Word self, Word a1) { return callVia<s32>(k3_0043DCA0, game::exe::fn::other::fn_43DCA0, self, {a1}); }
inline s32 FixedStringBuilder_Construct(Word self, Word a1) { return callVia<s32>(k3_00851E90, game::exe::fn::other::BSP_FixedStringBuilder_Construct, self, {a1}); }
inline s32 FixedStringBuilder_Destruct(Word self) { return callVia<s32>(k3_00851EC0, game::exe::fn::other::BSP_FixedStringBuilder_Destruct, self); }
inline FixedStringBuilder* FixedStringBuilder_AppendCString(Word self, Word a1) { return callVia<FixedStringBuilder*>(k3_00851F50, game::exe::fn::other::BSP_FixedStringBuilder_AppendCString, self, {a1}); }
inline FixedStringBuilder* FixedStringBuilder_AppendInteger(Word self, Word a1) { return callVia<FixedStringBuilder*>(k3_00851FA0, game::exe::fn::other::BSP_FixedStringBuilder_AppendInteger, self, {a1}); }
inline FixedStringBuilder* FixedStringBuilder_AppendNativeString(Word self, Word a1) { return callVia<FixedStringBuilder*>(k3_00852140, game::exe::fn::other::BSP_FixedStringBuilder_AppendNativeString, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, game::exe::fn::other::BSP_GameSettings_GetLanguageName, self); }
}
}
