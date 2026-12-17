// xmenu690cd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu690cd0e_types.h"

namespace game::xmenu690cd0e {
constexpr u32 kTable_AirOps = game::exe::vtable::PlanesSlot;   // table of functions
constexpr u32 kTable_AirOps_ = game::exe::vtable::SquadronWatcher;   // table of functions
constexpr u32 kTable_AirOps__ = game::exe::vtable::SlotTarget;   // table of functions
constexpr u32 kText_CAPTURE1STGET = game::exe::var::text::CAPTURE1STGET;   // "CAPTURE1STGET"
constexpr u32 kText_DEVINPUTS = game::exe::var::text::DEVINPUTS;   // "(DEVINPUTS)"
constexpr u32 kText_FE_pc_cs_na = game::exe::var::text::FE_pc_cs_na;   // "FE_pc.cs_na"
constexpr u32 kText_FE_pc_cs_unknown = game::exe::var::text::FE_pc_cs_unknown;   // "FE_pc.cs_unknown"
constexpr u32 kText_LANDING1STGET = game::exe::var::text::LANDING1STGET;   // "LANDING1STGET"
constexpr u32 kText_globals_down = game::exe::var::text::globals_down;   // "|. |^globals.down"
constexpr u32 kText_globals_up = game::exe::var::text::globals_up;   // "|. |^globals.up"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF8020;   // "|.+"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_CF8038;   // "|.-"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline Ref<EntityPose>& g_E188D8 = global<Ref<EntityPose>>(game::exe::var::playerObject);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline Object_6* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_6*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline bool function_48F230(Word self) { return callVia<bool>(k3_0048F230, game::exe::fn::other::fn_48F230, self); }
inline s32 function_48F930(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F930, game::exe::fn::shared::fn_48F930, self, {a1, a2}); }
inline Ref<Object_11>* PooledStringList_AllocateSentinel() { return callVia<Ref<Object_11>*>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline Object_12* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<Object_12*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004D26A0, game::exe::fn::render::BSP_RenderAliasList_InsertRange, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_4DCDB0(Word self, Word a1) { return callVia<s32>(k3_004DCDB0, game::exe::fn::menu::fn_4DCDB0, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline Object_24* function_4FBAD0(Word self, Word a1) { return callVia<Object_24*>(k3_004FBAD0, game::exe::fn::other::fn_4FBAD0, self, {a1}); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return callVia<s32>(k3_00501FA0, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, self); }
inline s32 AwardTable_FindRecord(Word self, Word a1) { return callVia<s32>(k3_0050FC30, game::exe::fn::mission::findAward, self, {a1}); }
inline s32 STL_InputDeviceMap_Index_N9C(Word self, Word a1) { return callVia<s32>(k3_0055C110, game::exe::fn::inputSettings::ofDevice, self, {a1}); }
inline Object_8* function_5FD120(Word self, Word a1) { return callVia<Object_8*>(k3_005FD120, game::exe::fn::other::fn_5FD120, self, {a1}); }
inline s32 function_5FE8B0(Word self, Word a1) { return callVia<s32>(k3_005FE8B0, game::exe::fn::menu::fn_5FE8B0, self, {a1}); }
inline Object_10* function_5FFB20(Word self, Word a1) { return callVia<Object_10*>(k3_005FFB20, game::exe::fn::menu::fn_5FFB20, self, {a1}); }
inline Length_error_std* STL_StringMapCI_Subscript(Word self, Word a1) { return callVia<Length_error_std*>(k3_006002B0, game::exe::fn::script::STL_StringMapCI_Subscript_006002B0, self, {a1}); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return callVia<bool>(k3_0068E600, game::exe::fn::awardTracker::hasHintBeenShown, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline s32 InputSettings_AppendBindingDisplayText(Word self, Word a1, Word a2) { return callVia<s32>(k3_0069E9E0, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText, self, {a1, a2}); }
inline Object_18* STL_DescriptorVectorMap_Index_N28(Word self, Word a1) { return callVia<Object_18*>(k3_006A45C0, game::exe::fn::script::STL_DescriptorVectorMap_Index_N28_006A45C0, self, {a1}); }
inline s32 STL_BitVectorMap_Index_N2C(Word self, Word a1) { return callVia<s32>(k3_006A4CA0, game::exe::fn::other::STL_BitVectorMap_Index_N2C_006A4CA0, self, {a1}); }
inline Object_22* function_6B8CE0(Word self, Word a1, Word a2) { return callVia<Object_22*>(k3_006B8CE0, game::exe::fn::menu::fn_6B8CE0, self, {a1, a2}); }
inline s32 AwardRegistry_EraseActualSubtree(Word self, Word a1) { return callVia<s32>(k3_006B9120, game::exe::fn::other::BSP_AwardRegistry_EraseActualSubtree, self, {a1}); }
inline s32 STL_AwardRegistry_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006B91F0, game::exe::fn::other::STL_AwardRegistry_EraseRange, self, {a1, a2, a3, a4, a5}); }
}
}
