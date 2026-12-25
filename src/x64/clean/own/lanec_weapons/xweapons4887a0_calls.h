// xweapons4887a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons4887a0_types.h"

namespace game::xweapons4887a0 {
constexpr u32 kImport_getChannelsPlaying_System_FMOD_QAG_AW4FMOD_RESULT_PAH_Z = game::exe::var::import::fmodex_getChannelsPlaying_System_FMOD_QAG_AW4FMOD_RESULT_PAH_Z;   // import
constexpr u32 kImport_xlive_5277 = game::exe::var::import::xlive_ordinal_5277;   // import
constexpr u32 kImport_xlive_82 = game::exe::var::import::xlive_ordinal_82;   // import
constexpr u32 kText_AAFLAK = game::exe::var::text::AAFLAK;   // "AAFLAK"
constexpr u32 kText_ARTILLERY = game::exe::var::text::ARTILLERY;   // "ARTILLERY"
constexpr u32 kText_BOMB = game::exe::var::text::BOMB;   // "BOMB"
constexpr u32 kText_DC_PLANE = game::exe::var::text::DC_PLANE;   // "DC_PLANE"
constexpr u32 kText_DC_SHIP = game::exe::var::text::DC_SHIP;   // "DC_SHIP"
constexpr u32 kText_MACHINEGUN = game::exe::var::text::MACHINEGUN;   // "MACHINEGUN"
constexpr u32 kText_PARATROOPER = game::exe::var::text::PARATROOPER;   // "PARATROOPER"
constexpr u32 kText_ROCKET = game::exe::var::text::ROCKET;   // "ROCKET"
constexpr u32 kText_TORPEDO_PLANE = game::exe::var::text::TORPEDO_PLANE;   // "TORPEDO_PLANE"
constexpr u32 kText_TORPEDO_SHIP = game::exe::var::text::TORPEDO_SHIP;   // "TORPEDO_SHIP"
constexpr u32 kText_s_2f_ms_count_d = game::exe::var::text::s_2f_ms_count_d;   // "%s %.2f ms count:%d"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_E15118 = global<s32>(game::exe::var::data::data_E15118);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Plane>& g_E188D8 = global<Ref<Plane>>(game::exe::var::playerObject);
inline Ref<Object_29>& g_E198C4 = global<Ref<Object_29>>(game::exe::var::view);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_9>& g_F89A54 = global<Ref<Object_9>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_8>& g_F89AA8 = global<Ref<Object_8>>(game::exe::var::data::secondUnitTable);
inline Ref<Object_69>& g_F8D394 = global<Ref<Object_69>>(game::exe::var::mission::renderer);
inline s32& g_109CF18 = global<s32>(game::exe::var::data::data_109CF18);
namespace exe {
inline s32 lua_close(Word self) { return callVia<s32>(k3_00A68A90, game::exe::fn::other::lua_close, self); }
inline s32 GuiWidget_DeleteTimedEntry(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::hud::BSP_GuiWidget_DeleteTimedEntry, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 RenderFrameCounters_ClearBank(Word self) { return callVia<s32>(k3_00B0CC10, game::exe::fn::render::BSP_RenderFrameCounters_ClearBank, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(game::exe::fn::crt::stringTooLong, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 function_BF56D4(Word ebp_) { return callWith<s32>(game::exe::fn::crt::invalidStringPosition, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 LegacySboString_GrowAllocation(Word self, Word a1, Word a2) { return callVia<s32>(k3_004089E0, game::exe::fn::other::BSP_LegacySboString_GrowAllocation, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, self); }
template <class... A> s32 DiagnosticPrintf(A... a) { return callVia<s32>(k3_004C7070, game::exe::fn::other::BSP_DiagnosticPrintf, 0, {Word(a)...}); }
inline s32 STL_String_AppendSubstr(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C90D0, game::exe::fn::other::STL_String_AppendSubstr_004c90d0, self, {a1, a2, a3}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline bool AwardHint_IsActive(Word self) { return callVia<bool>(k3_005B5D50, game::exe::fn::other::BSP_AwardHint_IsActive, self); }
inline Object_61* function_616280(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_61*>(k3_00616280, game::exe::fn::other::fn_616280, self, {a1, a2, a3, a4}); }
inline s32* AwardTracker_CopyActiveHintName(Word self, Word a1) { return callVia<s32*>(k3_0068E5B0, game::exe::fn::awardTracker::copyActiveHintName, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Object_44* NativeString_FromUnsigned(Word self, Word a1) { return callVia<Object_44*>(k3_00711370, game::exe::fn::other::BSP_NativeString_FromUnsigned, self, {a1}); }
inline s32 function_71C0B0(Word self, Word a1) { return callVia<s32>(k3_0071C0B0, game::exe::fn::other::fn_71C0B0, self, {a1}); }
inline s32 WeaponDirector_SetPathFollowMode(Word self, Word a1) { return callVia<s32>(k3_0071C1B0, game::exe::fn::weapons::BSP_WeaponDirector_SetPathFollowMode, self, {a1}); }
inline s32 WeaponDirector_ClearOverrideCommand(Word self) { return callVia<s32>(k3_0071E610, game::exe::fn::weapons::BSP_WeaponDirector_ClearOverrideCommand, self); }
inline s32 WeaponDirector_SetOverrideCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071E7F0, game::exe::fn::weapons::BSP_WeaponDirector_SetOverrideCommand, self, {a1, a2}); }
inline s32 WeaponDirector_ClearUserPathPoints(Word self) { return callVia<s32>(k3_0071F5D0, game::exe::fn::weapons::BSP_WeaponDirector_ClearUserPathPoints, self); }
inline s32 WeaponDirector_ApplyAddUserPathPoint(Word self, Word a1) { return callVia<s32>(k3_007207C0, game::exe::fn::weapons::BSP_WeaponDirector_ApplyAddUserPathPoint, self, {a1}); }
inline s32 WeaponDirector_InternalClearPrimaryCommand(Word self, Word a1) { return callVia<s32>(k3_00720850, game::exe::fn::director::clearQueued, self, {a1}); }
inline s32 WeaponDirector_ClearAllCommandSlots(Word self) { return callVia<s32>(k3_00720CA0, game::exe::fn::weapons::BSP_WeaponDirector_ClearAllCommandSlots, self); }
inline s32 GameUnitMessage_ResolveEntityAtField20(Word self) { return callVia<s32>(k3_00720FA0, game::exe::fn::other::BSP_GameUnitMessage_ResolveEntityAtField20, self); }
inline s32 SessionMessage_ResolveTargetEntity(Word self) { return callVia<s32>(k3_00720FE0, game::exe::fn::ai::BSP_SessionMessage_ResolveTargetEntity, self); }
inline CommandTarget* GameUnitMessage_ReadTargetDescriptor(Word self, Word a1) { return callVia<CommandTarget*>(k3_00721030, game::exe::fn::ai::BSP_GameUnitMessage_ReadTargetDescriptor, self, {a1}); }
inline s32 GameUnitMessage_CommandFromOrdinal(Word self) { return callVia<s32>(k3_007216D0, game::exe::fn::other::BSP_GameUnitMessage_CommandFromOrdinal, self); }
inline s32 NetworkPacketStatistics_WriteCsvRow(Word self) { return callVia<s32>(k3_007884D0, game::exe::fn::network::BSP_NetworkPacketStatistics_WriteCsvRow, self); }
inline s32 Plane_OrdnanceIconKind(Word self) { return callVia<s32>(k3_007BCA50, game::exe::fn::planes::BSP_Plane_OrdnanceIconKind, self); }
inline s32 WeaponDirector_StoreFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00836240, game::exe::fn::weapons::BSP_WeaponDirector_StoreFireTarget, self, {a1, a2}); }
inline s32 DebugDraw_ScreenLineRgbaFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00860030, game::exe::fn::render::BSP_DebugDraw_ScreenLineRgbaFloats, self, {a1, a2, a3, a4}); }
inline Object_60* PowerupSlotRecord_Reset(Word self) { return callVia<Object_60*>(k3_008E3710, game::exe::fn::other::BSP_PowerupSlotRecord_Reset, self); }
}
}
