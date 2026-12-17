#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h690fd0_types.h"

namespace game::h690fd0 {
constexpr u32 kText_AAAAAA = game::exe::var::text::AAAAAA;   // "AAAAAA"
constexpr u32 kText_Nem_sikerult_vegrehajtani_a_s_lua_paranc = game::exe::var::text::Nem_sikerult_vegrehajtani_a_s_lua_paranc_CF7C1C;   // "Nem sikerult vegrehajtani a: %s lua parancsot a HintSystemben."
constexpr u32 kText_cooldown = game::exe::var::text::cooldown;   // "cooldown"
constexpr u32 kText_hints_missionhint = game::exe::var::text::hints_missionhint;   // "hints.missionhint"
constexpr u32 kText_missionunique = game::exe::var::text::missionunique;   // "missionunique"
constexpr u32 kText_pc = game::exe::var::text::pc;   // "_pc"
constexpr u32 kText_s_lua_parancs_vegrehajtva_a_HintSystembe = game::exe::var::text::s_lua_parancs_vegrehajtva_a_HintSystembe;   // "%s lua parancs vegrehajtva a HintSystemben."
constexpr u32 kText_unique = game::exe::var::text::unique;   // "unique"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(game::exe::var::view);
inline s32& g_F8898C = global<s32>(game::exe::var::data::data_F8898C);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(game::exe::var::mission::translator);
namespace exe {
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9FAD0, game::exe::fn::mission::translate, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word a1, Word a2) { return call<s32>(game::exe::fn::planes::complain, 0, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline u8 NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<u8>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, game::exe::fn::other::BSP_WideString_Destruct, self); }
inline String* NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<String*>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, self, {a1}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline Ref<char>* PooledStringList_AllocateSentinel() { return callVia<Ref<char>*>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 HintDefinition_Destruct(Word self) { return callVia<s32>(k3_004C8F00, game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, self); }
inline s32 NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0990, game::exe::fn::render::BSP_RenderAliasList_EraseNode, self, {a1, a2, a3}); }
inline s32 RenderAliasList_AppendCopiedString(Word self, Word a1) { return callVia<s32>(k3_004D2660, game::exe::fn::render::BSP_RenderAliasList_AppendCopiedString, self, {a1}); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004D26A0, game::exe::fn::render::BSP_RenderAliasList_InsertRange, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_54D3C0(Word self) { return callVia<s32>(k3_0054D3C0, game::exe::fn::script::hintSecondsCall, self); }
inline s32 HudHintsScreen_ShowHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0054E020, game::exe::fn::hud::BSP_HudHintsScreen_ShowHint, self, {a1, a2, a3, a4}); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, game::exe::fn::hudHintsScreen::dismiss, self); }
inline Object_15* function_5FD4B0(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_005FD4B0, game::exe::fn::menu::fn_5FD4B0, self, {a1, a2}); }
inline s32 HintDefinition_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005FE010, game::exe::fn::app::BSP_HintDefinition_CopyConstruct_005fe010, self, {a1}); }
inline s32 function_5FFB20(Word self, Word a1) { return callVia<s32>(k3_005FFB20, game::exe::fn::menu::fn_5FFB20, self, {a1}); }
inline Length_error_std* STL_StringMapCI_Subscript(Word self, Word a1) { return callVia<Length_error_std*>(k3_006002B0, game::exe::fn::script::STL_StringMapCI_Subscript_006002B0, self, {a1}); }
inline Object_7* AwardTracker_FindHintDefinition(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_0068E450, game::exe::fn::app::BSP_AwardTracker_FindHintDefinition, self, {a1, a2}); }
inline Object_12* AwardTracker_FindCooldown(Word self, Word a1, Word a2) { return callVia<Object_12*>(k3_0068E4C0, game::exe::fn::other::BSP_AwardTracker_FindCooldown, self, {a1, a2}); }
inline s32 AwardTracker_TouchRecentHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068EA70, game::exe::fn::other::BSP_AwardTracker_TouchRecentHint, self, {a1, a2}); }
inline s32 STL_Deque_NativeString_PushBack(Word self, Word a1) { return callVia<s32>(k3_0068EB90, game::exe::fn::other::STL_Deque_NativeString_PushBack, self, {a1}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline bool AwardTracker_StoredHintListContains(Word self, Word a1) { return callVia<bool>(k3_007F8E00, game::exe::fn::other::BSP_AwardTracker_StoredHintListContains, self, {a1}); }
inline s32 AwardTracker_StoredHintList_PushBack(Word self, Word a1) { return callVia<s32>(k3_007FAE20, game::exe::fn::other::BSP_AwardTracker_StoredHintList_PushBack, self, {a1}); }
}
}
