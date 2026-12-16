#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h690fd0_types.h"

namespace game::h690fd0 {
constexpr u32 kText_AAAAAA = 0xCF3F58;   // "AAAAAA"
constexpr u32 kText_Nem_sikerult_vegrehajtani_a_s_lua_paranc = 0xCF7C1C;   // "Nem sikerult vegrehajtani a: %s lua parancsot a HintSystemben."
constexpr u32 kText_cooldown = 0xCF7C5C;   // "cooldown"
constexpr u32 kText_hints_missionhint = 0xCF7AEC;   // "hints.missionhint"
constexpr u32 kText_missionunique = 0xCF7BD8;   // "missionunique"
constexpr u32 kText_pc = 0xCEBD30;   // "_pc"
constexpr u32 kText_s_lua_parancs_vegrehajtva_a_HintSystembe = 0xCF7BF0;   // "%s lua parancs vegrehajtva a HintSystemben."
constexpr u32 kText_unique = 0xCF7BE8;   // "unique"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(0xE198C4);
inline s32& g_F8898C = global<s32>(0xF8898C);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(0xF8BC4C);
namespace exe {
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return call<s32>(0xA9FAD0, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word a1, Word a2) { return call<s32>(0x4254B0, 0, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline u8 NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<u8>(k3_00435C40, 0x435C40, self, {a1}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, 0x436430, self); }
inline String* NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<String*>(0x436630, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, 0x444BE0, self, {a1}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline Ref<char>* PooledStringList_AllocateSentinel() { return call<Ref<char>*>(0x4C3020, 0); }
inline s32 HintDefinition_Destruct(Word self) { return call<s32>(0x4C8F00, self); }
inline s32 NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<s32>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0990, 0x4D0990, self, {a1, a2, a3}); }
inline s32 RenderAliasList_AppendCopiedString(Word self, Word a1) { return callVia<s32>(k3_004D2660, 0x4D2660, self, {a1}); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x4D26A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_54D3C0(Word self) { return callVia<s32>(k3_0054D3C0, 0x54D3C0, self); }
inline s32 HudHintsScreen_ShowHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x54E020, self, {a1, a2, a3, a4}); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, 0x54E610, self); }
inline Object_15* function_5FD4B0(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_005FD4B0, 0x5FD4B0, self, {a1, a2}); }
inline s32 HintDefinition_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005FE010, 0x5FE010, self, {a1}); }
inline s32 function_5FFB20(Word self, Word a1) { return callVia<s32>(k3_005FFB20, 0x5FFB20, self, {a1}); }
inline Length_error_std* STL_StringMapCI_Subscript(Word self, Word a1) { return call<Length_error_std*>(0x6002B0, self, {a1}); }
inline Object_7* AwardTracker_FindHintDefinition(Word self, Word a1, Word a2) { return call<Object_7*>(0x68E450, self, {a1, a2}); }
inline Object_12* AwardTracker_FindCooldown(Word self, Word a1, Word a2) { return call<Object_12*>(0x68E4C0, self, {a1, a2}); }
inline s32 AwardTracker_TouchRecentHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068EA70, 0x68EA70, self, {a1, a2}); }
inline s32 STL_Deque_NativeString_PushBack(Word self, Word a1) { return call<s32>(0x68EB90, self, {a1}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline bool AwardTracker_StoredHintListContains(Word self, Word a1) { return call<bool>(0x7F8E00, self, {a1}); }
inline s32 AwardTracker_StoredHintList_PushBack(Word self, Word a1) { return callVia<s32>(k3_007FAE20, 0x7FAE20, self, {a1}); }
}
}
