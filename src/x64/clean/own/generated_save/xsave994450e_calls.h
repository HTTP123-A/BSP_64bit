// xsave994450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave994450e_types.h"

namespace game::xsave994450e {
constexpr u32 kTable_BotCondition = game::exe::var::rdata::rdata_D1E9F0;   // table of functions
constexpr u32 kTable_BotConditionTimed = game::exe::var::rdata::rdata_D1EA00;   // table of functions
constexpr u32 kTable_BotCondition_ = game::exe::var::rdata::rdata_D1EA30;   // table of functions
constexpr u32 kTable_DownloadManager = game::exe::var::rdata::rdata_D1D7D8;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Remove_active_content_package_s = game::exe::var::text::Remove_active_content_package_s;   // "Remove active content package (%s)"
constexpr u32 kText_Unmount_active_content_dir_s_mpkg_s = game::exe::var::text::Unmount_active_content_dir_s_mpkg_s;   // "Unmount active content (dir: %s)(mpkg: %s)"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_entityPair = game::exe::var::text::entityPair;   // "entityPair"
constexpr u32 kText_farAway = game::exe::var::text::farAway;   // "farAway"
constexpr u32 kText_simpletimed = game::exe::var::text::simpletimed;   // "simpletimed"
constexpr u32 kText_timed = game::exe::var::text::timed;   // "timed"
constexpr u32 kText_turnAway = game::exe::var::text::turnAway;   // "turnAway"
constexpr u32 kText_turnTo = game::exe::var::text::turnTo;   // "turnTo"
constexpr u32 kText_turnToHdg = game::exe::var::text::turnToHdg;   // "turnToHdg"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
inline s32& g_F87574 = global<s32>(game::exe::var::nowhere);
inline s32& g_F87578 = global<s32>(game::exe::var::data::data_F87578);
inline s32& g_F8757C = global<s32>(game::exe::var::data::data_F8757C);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline s32& g_10904D8 = global<s32>(game::exe::var::data::data_10904D8);
inline Ref<BSP>& g_109CEEC = global<Ref<BSP>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 DownloadManager_ResetEnumeration(Word self) { return callVia<s32>(k3_00994450, game::exe::fn::other::BSP_DownloadManager_ResetEnumeration, self); }
inline s32 DownloadManagerBase_Construct(Word self) { return callVia<s32>(k3_00994540, game::exe::fn::other::BSP_DownloadManagerBase_Construct, self); }
inline s32 ContentPackageRecord_Destruct(Word self) { return callVia<s32>(k3_009946D0, game::exe::fn::other::BSP_ContentPackageRecord_Destruct, self); }
inline String* ContentPath_Compose(Word a1, Word a2, Word a3) { return callVia<String*>(k3_00994770, game::exe::fn::other::BSP_ContentPath_Compose, 0, {a1, a2, a3}); }
inline ContentPackageRecord* ContentPackageRecord_CopyConstruct(Word self, Word a1) { return callVia<ContentPackageRecord*>(k3_00994850, game::exe::fn::other::BSP_ContentPackageRecord_CopyConstruct, self, {a1}); }
inline s32 ContentPackageArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00994920, game::exe::fn::other::BSP_ContentPackageArray_Reserve, self, {a1}); }
inline s32 ContentPackageArray_PushBack(Word self, Word a1) { return callVia<s32>(k3_00994A00, game::exe::fn::other::BSP_ContentPackageArray_PushBack, self, {a1}); }
inline s32 ContentPackageArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00994A80, game::exe::fn::other::BSP_ContentPackageArray_Resize, self, {a1}); }
inline s32 ContentPackageArray_Assign(Word self, Word a1) { return callVia<s32>(k3_00994DC0, game::exe::fn::other::BSP_ContentPackageArray_Assign, self, {a1}); }
inline s32 ContentPackageList_Destruct(Word self) { return callVia<s32>(k3_00994E10, game::exe::fn::other::BSP_ContentPackageList_Destruct, self); }
inline BotCondition* BotConditionTurnTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<BotCondition*>(k3_00996720, game::exe::fn::other::BSP_BotConditionTurnTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 function_A4D3F8(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D3F8, game::exe::fn::mission::fn_A4D3F8, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D4A6(Word a1) { return callVia<s32>(k3_00A4D4A6, game::exe::fn::network::fn_A4D4A6, 0, {a1}); }
inline s32 function_A4D4AC(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D4AC, game::exe::fn::save::fn_A4D4AC, 0, {a1, a2, a3, a4}); }
inline s32 function_A4D4B2(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D4B2, game::exe::fn::shared::fn_A4D4B2, 0, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_RemoveContentPackageName(Word self, Word a1) { return callVia<s32>(k3_00BDD020, game::exe::fn::files::BSP_VFS_RemoveContentPackageName, self, {a1}); }
inline bool UnmountNativeVfsName(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BE0750, game::exe::fn::files::BSP_UnmountNativeVfsName, self, {a1, a2}); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<s32>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline bool NativeString_MatchesAtOffset(Word self, Word a1, Word a2) { return callVia<bool>(k3_0043E9A0, game::exe::fn::other::BSP_NativeString_MatchesAtOffset, self, {a1, a2}); }
inline Object_15* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<Object_15*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline s32 BotCondition_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_007B5C70, game::exe::fn::other::BSP_BotCondition_ConstructBase, self, {a1}); }
inline BotCondition* BotCondition_PointOffNose_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<BotCondition*>(k3_007B5D30, game::exe::fn::other::BSP_BotCondition_PointOffNose_Construct, self, {a1, a2, a3, a4}); }
inline BotCondition* BotCondition_PointDistance_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<BotCondition*>(k3_007B5E20, game::exe::fn::other::BSP_BotCondition_PointDistance_Construct, self, {a1, a2, a3}); }
}
}
