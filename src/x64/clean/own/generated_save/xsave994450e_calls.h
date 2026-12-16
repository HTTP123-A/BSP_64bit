// xsave994450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave994450e_types.h"

namespace game::xsave994450e {
constexpr u32 kTable_BotCondition = 0xD1E9F0;   // table of functions
constexpr u32 kTable_BotConditionTimed = 0xD1EA00;   // table of functions
constexpr u32 kTable_BotCondition_ = 0xD1EA30;   // table of functions
constexpr u32 kTable_DownloadManager = 0xD1D7D8;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Remove_active_content_package_s = 0xD1D788;   // "Remove active content package (%s)"
constexpr u32 kText_Unmount_active_content_dir_s_mpkg_s = 0xD1D7AC;   // "Unmount active content (dir: %s)(mpkg: %s)"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_entityPair = 0xD1EA88;   // "entityPair"
constexpr u32 kText_farAway = 0xD1EA60;   // "farAway"
constexpr u32 kText_simpletimed = 0xD1EA10;   // "simpletimed"
constexpr u32 kText_timed = 0xD1EA28;   // "timed"
constexpr u32 kText_turnAway = 0xD1EA7C;   // "turnAway"
constexpr u32 kText_turnTo = 0xD1EA74;   // "turnTo"
constexpr u32 kText_turnToHdg = 0xD1EA68;   // "turnToHdg"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
inline s32& g_F87574 = global<s32>(0xF87574);
inline s32& g_F87578 = global<s32>(0xF87578);
inline s32& g_F8757C = global<s32>(0xF8757C);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline s32& g_10904D8 = global<s32>(0x10904D8);
inline Ref<BSP>& g_109CEEC = global<Ref<BSP>>(0x109CEEC);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 DownloadManager_ResetEnumeration(Word self) { return call<s32>(0x994450, self); }
inline s32 DownloadManagerBase_Construct(Word self) { return call<s32>(0x994540, self); }
inline s32 ContentPackageRecord_Destruct(Word self) { return call<s32>(0x9946D0, self); }
inline String* ContentPath_Compose(Word a1, Word a2, Word a3) { return callVia<String*>(k3_00994770, 0x994770, 0, {a1, a2, a3}); }
inline ContentPackageRecord* ContentPackageRecord_CopyConstruct(Word self, Word a1) { return callVia<ContentPackageRecord*>(k3_00994850, 0x994850, self, {a1}); }
inline s32 ContentPackageArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00994920, 0x994920, self, {a1}); }
inline s32 ContentPackageArray_PushBack(Word self, Word a1) { return callVia<s32>(k3_00994A00, 0x994A00, self, {a1}); }
inline s32 ContentPackageArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00994A80, 0x994A80, self, {a1}); }
inline s32 ContentPackageArray_Assign(Word self, Word a1) { return callVia<s32>(k3_00994DC0, 0x994DC0, self, {a1}); }
inline s32 ContentPackageList_Destruct(Word self) { return callVia<s32>(k3_00994E10, 0x994E10, self); }
inline BotCondition* BotConditionTurnTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<BotCondition*>(k3_00996720, 0x996720, self, {a1, a2, a3, a4, a5}); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 function_A4D3F8(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D3F8, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D4A6(Word a1) { return call<s32>(0xA4D4A6, 0, {a1}); }
inline s32 function_A4D4AC(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D4AC, 0, {a1, a2, a3, a4}); }
inline s32 function_A4D4B2(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D4B2, 0, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_RemoveContentPackageName(Word self, Word a1) { return callVia<s32>(k3_00BDD020, 0xBDD020, self, {a1}); }
inline bool UnmountNativeVfsName(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BE0750, 0xBE0750, self, {a1, a2}); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(0x436630, self, {a1}); }
inline bool NativeString_MatchesAtOffset(Word self, Word a1, Word a2) { return callVia<bool>(k3_0043E9A0, 0x43E9A0, self, {a1, a2}); }
inline Object_15* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<Object_15*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 BotCondition_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_007B5C70, 0x7B5C70, self, {a1}); }
inline BotCondition* BotCondition_PointOffNose_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<BotCondition*>(k3_007B5D30, 0x7B5D30, self, {a1, a2, a3, a4}); }
inline BotCondition* BotCondition_PointDistance_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<BotCondition*>(k3_007B5E20, 0x7B5E20, self, {a1, a2, a3}); }
}
}
