// xmenu8d6c00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu8d6c00e_types.h"

namespace game::xmenu8d6c00e {
constexpr u32 kFunction_Settings_CompleteProfileSave = game::exe::fn::other::BSP_Settings_CompleteProfileSave;
constexpr u32 kTable_GameSettings = game::exe::var::rdata::rdata_D15D58;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_BM = game::exe::var::text::BM;   // "BM"
constexpr u32 kText_BO = game::exe::var::text::BO;   // "BO"
constexpr u32 kText_BU = game::exe::var::text::BU;   // "BU"
constexpr u32 kText_BW = game::exe::var::text::BW;   // "BW"
constexpr u32 kText_GA_AI = game::exe::var::text::GA_AI;   // "GA_AI"
constexpr u32 kText_GA_DN = game::exe::var::text::GA_DN;   // "GA_DN"
constexpr u32 kText__2f = game::exe::var::rdata::rdata_D16348;   // "%.2f"
constexpr u32 kText__2f_2f_2f = game::exe::var::text::n2f_2f_2f;   // "%.2f, %.2f, %.2f"
constexpr u32 kText_bin_u_bytes = game::exe::var::text::bin_u_bytes;   // "(bin %u bytes)"
constexpr u32 kText_floatarray_count_u = game::exe::var::text::floatarray_count_u;   // "(floatarray count=%u)"
constexpr u32 kText_i = game::exe::var::rdata::rdata_CE4BF8;   // "%i"
constexpr u32 kText_intarray_count_u = game::exe::var::text::intarray_count_u;   // "(intarray count=%u)"
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_none = game::exe::var::text::none_D16350;   // "(none)"
constexpr u32 kText_vec3array_count_u = game::exe::var::text::vec3array_count_u;   // "(vec3array count=%u)"
inline s32& g_E0C97C = global<s32>(game::exe::var::data::falseText);
inline s32& g_E0C980 = global<s32>(game::exe::var::data::trueText);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_F88958 = global<s32>(game::exe::var::mission::whenSettingsRead);
inline u8& g_F89458 = global<u8>(game::exe::var::data::buffer);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<StorageManager>& g_109CECC = global<Ref<StorageManager>>(game::exe::var::mission::storage);
namespace exe {
inline s32 TRIV_body(Word self) { return callVia<s32>(k3_00A3E500, game::exe::fn::other::TRIV_body_00a3e500, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StorageOperation_RequestSingleWrite(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD3E10, game::exe::fn::mission::storageWriteOne, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_12* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_12*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 ProfileManager_ConstructEmptySaveName(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_ProfileManager_ConstructEmptySaveName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
template <class... A> s32 FormatString512(A... a) { return callVia<s32>(k3_004B7F70, game::exe::fn::other::BSP_FormatString512, 0, {Word(a)...}); }
inline s32 StorageManager_GetNewestSlotName(Word self, Word a1) { return callVia<s32>(k3_004C5E00, game::exe::fn::other::BSP_StorageManager_GetNewestSlotName, self, {a1}); }
inline Object_22* function_4C8B80(Word self, Word a1, Word a2) { return callVia<Object_22*>(k3_004C8B80, game::exe::fn::shared::fn_4C8B80, self, {a1, a2}); }
inline bool NativeString_HasPrefixAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00553C80, game::exe::fn::other::BSP_NativeString_HasPrefixAt, self, {a1, a2}); }
inline s32 function_58D540(Word self, Word a1) { return callVia<s32>(k3_0058D540, game::exe::fn::other::fn_58D540, self, {a1}); }
inline s32 StorageOperation_RunContinuation(Word self) { return callVia<s32>(k3_006ADB50, game::exe::fn::mission::afterStorage, self); }
inline bool PlayerProfile_HasNonemptySaveName(Word self) { return callVia<bool>(k3_007F8CA0, game::exe::fn::files::BSP_PlayerProfile_HasNonemptySaveName, self); }
inline s32 Settings_RestoreSelectedUserControls(Word self) { return callVia<s32>(k3_008D45D0, game::exe::fn::other::BSP_Settings_RestoreSelectedUserControls, self); }
inline bool function_8DC4A0(Word self, Word a1) { return callVia<bool>(k3_008DC4A0, game::exe::fn::other::fn_8DC4A0, self, {a1}); }
inline Object_12* function_8EE990(Word self) { return callVia<Object_12*>(k3_008EE990, game::exe::fn::other::fn_8EE990, self); }
inline Object_12* function_8EE9B0(Word self) { return callVia<Object_12*>(k3_008EE9B0, game::exe::fn::other::fn_8EE9B0, self); }
inline s32 SceneProperty_ArrayElementCount(Word self) { return callVia<s32>(k3_008EF7F0, game::exe::fn::other::BSP_SceneProperty_ArrayElementCount, self); }
inline s32 function_8EFD40(Word self, Word a1) { return callVia<s32>(k3_008EFD40, game::exe::fn::other::fn_8EFD40, self, {a1}); }
inline s32 function_8EFD90(Word self, Word a1) { return callVia<s32>(k3_008EFD90, game::exe::fn::other::fn_8EFD90, self, {a1}); }
inline s32 function_8EFF30(Word self) { return callVia<s32>(k3_008EFF30, game::exe::fn::other::fn_8EFF30, self); }
inline s32 SceneEnumDecl_FindNameByValue(Word self, Word a1) { return callVia<s32>(k3_008F0D80, game::exe::fn::other::BSP_SceneEnumDecl_FindNameByValue, self, {a1}); }
inline s32 function_8F4B00(Word self, Word a1) { return callVia<s32>(k3_008F4B00, game::exe::fn::menu::fn_8F4B00, self, {a1}); }
inline s32 MissionScoring_GrantAward(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0090EDE0, game::exe::fn::mission::grantAward, self, {a1, a2, a3, a4}); }
}
}
