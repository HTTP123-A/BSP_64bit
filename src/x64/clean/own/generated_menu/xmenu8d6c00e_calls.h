// xmenu8d6c00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu8d6c00e_types.h"

namespace game::xmenu8d6c00e {
constexpr u32 kFunction_Settings_CompleteProfileSave = 0x8D6B70;
constexpr u32 kTable_GameSettings = 0xD15D58;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_BM = 0xD18724;   // "BM"
constexpr u32 kText_BO = 0xD18720;   // "BO"
constexpr u32 kText_BU = 0xD1872C;   // "BU"
constexpr u32 kText_BW = 0xD18728;   // "BW"
constexpr u32 kText_GA_AI = 0xD187B4;   // "GA_AI"
constexpr u32 kText_GA_DN = 0xD187BC;   // "GA_DN"
constexpr u32 kText__2f = 0xD16348;   // "%.2f"
constexpr u32 kText__2f_2f_2f = 0xD16334;   // "%.2f, %.2f, %.2f"
constexpr u32 kText_bin_u_bytes = 0xD16324;   // "(bin %u bytes)"
constexpr u32 kText_floatarray_count_u = 0xD1630C;   // "(floatarray count=%u)"
constexpr u32 kText_i = 0xCE4BF8;   // "%i"
constexpr u32 kText_intarray_count_u = 0xD162F8;   // "(intarray count=%u)"
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_none = 0xD16350;   // "(none)"
constexpr u32 kText_vec3array_count_u = 0xD162E0;   // "(vec3array count=%u)"
inline s32& g_E0C97C = global<s32>(0xE0C97C);
inline s32& g_E0C980 = global<s32>(0xE0C980);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline s32& g_F88958 = global<s32>(0xF88958);
inline u8& g_F89458 = global<u8>(0xF89458);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<StorageManager>& g_109CECC = global<Ref<StorageManager>>(0x109CECC);
namespace exe {
inline s32 TRIV_body(Word self) { return call<s32>(0xA3E500, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StorageOperation_RequestSingleWrite(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD3E10, 0xBD3E10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_12* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_12*>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 ProfileManager_ConstructEmptySaveName(Word self, Word ebx_) { return callWith<s32>(0x436710, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
template <class... A> s32 FormatString512(A... a) { return call<s32>(0x4B7F70, 0, {Word(a)...}); }
inline s32 StorageManager_GetNewestSlotName(Word self, Word a1) { return callVia<s32>(k3_004C5E00, 0x4C5E00, self, {a1}); }
inline Object_22* function_4C8B80(Word self, Word a1, Word a2) { return callVia<Object_22*>(k3_004C8B80, 0x4C8B80, self, {a1, a2}); }
inline bool NativeString_HasPrefixAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00553C80, 0x553C80, self, {a1, a2}); }
inline s32 function_58D540(Word self, Word a1) { return call<s32>(0x58D540, self, {a1}); }
inline s32 StorageOperation_RunContinuation(Word self) { return call<s32>(0x6ADB50, self); }
inline bool PlayerProfile_HasNonemptySaveName(Word self) { return callVia<bool>(k3_007F8CA0, 0x7F8CA0, self); }
inline s32 Settings_RestoreSelectedUserControls(Word self) { return callVia<s32>(k3_008D45D0, 0x8D45D0, self); }
inline bool function_8DC4A0(Word self, Word a1) { return callVia<bool>(k3_008DC4A0, 0x8DC4A0, self, {a1}); }
inline Object_12* function_8EE990(Word self) { return call<Object_12*>(0x8EE990, self); }
inline Object_12* function_8EE9B0(Word self) { return call<Object_12*>(0x8EE9B0, self); }
inline s32 SceneProperty_ArrayElementCount(Word self) { return callVia<s32>(k3_008EF7F0, 0x8EF7F0, self); }
inline s32 function_8EFD40(Word self, Word a1) { return call<s32>(0x8EFD40, self, {a1}); }
inline s32 function_8EFD90(Word self, Word a1) { return call<s32>(0x8EFD90, self, {a1}); }
inline s32 function_8EFF30(Word self) { return call<s32>(0x8EFF30, self); }
inline s32 SceneEnumDecl_FindNameByValue(Word self, Word a1) { return callVia<s32>(k3_008F0D80, 0x8F0D80, self, {a1}); }
inline s32 function_8F4B00(Word self, Word a1) { return callVia<s32>(k3_008F4B00, 0x8F4B00, self, {a1}); }
inline s32 MissionScoring_GrantAward(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x90EDE0, self, {a1, a2, a3, a4}); }
}
}
