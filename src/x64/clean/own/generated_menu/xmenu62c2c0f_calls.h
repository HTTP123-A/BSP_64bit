// xmenu62c2c0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu62c2c0f_types.h"

namespace game::xmenu62c2c0f {
constexpr u32 kFunction_RewardsScreen_PlayAndRemoveFile = 0x622E00;
constexpr u32 kText_END_Text = 0xCF55E4;   // "END_Text"
constexpr u32 kText_FE_rewards_completed = 0xCF5514;   // "^FE.rewards_completed"
constexpr u32 kText_FE_rewards_failed = 0xCF5500;   // "^FE.rewards_failed"
constexpr u32 kText_FE_rewards_missioncompleted = 0xCF560C;   // "FE.rewards_missioncompleted"
constexpr u32 kText_FE_rewards_missionfailed = 0xCF55F0;   // "FE.rewards_missionfailed"
constexpr u32 kText_FE_scoring_IJN_wins = 0xCF5580;   // "FE.scoring_IJN_wins"
constexpr u32 kText_FE_scoring_USN_wins = 0xCF5594;   // "FE.scoring_USN_wins"
constexpr u32 kText_FE_scoring_badge = 0xCF52A8;   // "FE.scoring_badge"
constexpr u32 kText_FE_scoring_command = 0xCF5388;   // "FE.scoring_command"
constexpr u32 kText_FE_scoring_command_amount = 0xCF5344;   // "FE.scoring_command_amount"
constexpr u32 kText_FE_scoring_command_type = 0xCF5370;   // "FE.scoring_command_type"
constexpr u32 kText_FE_scoring_friendlyhit = 0xCF53C0;   // "FE.scoring_friendlyhit|.: |"
constexpr u32 kText_FE_scoring_mapusage = 0xCF52D4;   // "FE.scoring_mapusage"
constexpr u32 kText_FE_scoring_missionfailed = 0xCF5558;   // "FE.scoring_missionfailed"
constexpr u32 kText_FE_scoring_missionspec = 0xCF5290;   // "FE.scoring_missionspec"
constexpr u32 kText_FE_scoring_partyact = 0xCF539C;   // "FE.scoring_partyact"
constexpr u32 kText_FE_scoring_playeract = 0xCF5424;   // "FE.scoring_playeract"
constexpr u32 kText_FE_scoring_remaining = 0xCF5304;   // "FE.scoring_remaining"
constexpr u32 kText_FE_scoring_suicide = 0xCF52E8;   // "FE.scoring_suicide"
constexpr u32 kText_FE_scoring_unlock_text = 0xCF5208;   // "FE.scoring_unlock_text"
constexpr u32 kText_FE_scoring_unlockedunit = 0xCF5250;   // "FE.scoring_unlockedunit|.: |"
constexpr u32 kText_JAP_Text = 0xCF55CC;   // "JAP_Text"
constexpr u32 kText_RANK = 0xCEF15C;   // "RANK"
constexpr u32 kText_RANK_SR = 0xCF5678;   // "RANK_SR"
constexpr u32 kText_USA_Text = 0xCF55D8;   // "USA_Text"
constexpr u32 kText_award_Icon = 0xCF5284;   // "award_Icon"
constexpr u32 kText_award_detail_Text = 0xCF523C;   // "award_detail_Text"
constexpr u32 kText_award_title_Text = 0xCF5270;   // "award_title_Text"
constexpr u32 kText_back_Icon = 0xCEE5B0;   // "back_Icon"
constexpr u32 kText_backgrnd_Icon = 0xCF5668;   // "backgrnd_Icon"
constexpr u32 kText_clan_Text = 0xCF55C0;   // "clan_Text"
constexpr u32 kText_congrat1_Text = 0xCF5658;   // "congrat1_Text"
constexpr u32 kText_d = 0xCE3A34;   // "%d"
constexpr u32 kText_d_02d = 0xCF52BC;   // "%d:%02d"
constexpr u32 kText_d_02d_02d = 0xCF52C4;   // "%d:%02d:%02d"
constexpr u32 kText_damage_Text = 0xCF5328;   // "damage_Text"
constexpr u32 kText_damage_value_Text = 0xCF53F0;   // "damage_value_Text"
constexpr u32 kText_debriefing_Clipbox = 0xCF5030;   // "debriefing_Clipbox"
constexpr u32 kText_done_by_Text = 0xCF5360;   // "done_by_Text"
constexpr u32 kText_done_by_value_Text = 0xCF5404;   // "done_by_value_Text"
constexpr u32 kText_done_to_Text = 0xCF5334;   // "done_to_Text"
constexpr u32 kText_done_to_value_Text = 0xCF5450;   // "done_to_value_Text"
constexpr u32 kText_flag_Icon = 0xCF55A8;   // "flag_Icon"
constexpr u32 kText_globals_newplayer = 0xCEF794;   // "globals.newplayer"
constexpr u32 kText_globals_obj_hid = 0xCEFCE8;   // "globals.obj_hid"
constexpr u32 kText_header_Text = 0xCF5418;   // "header_Text"
constexpr u32 kText_info_Group = 0xCEEAE4;   // "info_Group"
constexpr u32 kText_kills_Text = 0xCF531C;   // "kills_Text"
constexpr u32 kText_kills_value_Text = 0xCF53DC;   // "kills_value_Text"
constexpr u32 kText_medal_Icon = 0xCF5628;   // "medal_Icon"
constexpr u32 kText_move_Group = 0xCF5024;   // "move_Group"
constexpr u32 kText_name_Text = 0xCEE970;   // "name_Text"
constexpr u32 kText_number_Text = 0xCF4DD0;   // "number_Text"
constexpr u32 kText_primary_Text = 0xCF552C;   // "primary_Text"
constexpr u32 kText_primary_point_value_Text = 0xCF54D0;   // "primary_point_value_Text"
constexpr u32 kText_primary_value_Text = 0xCF54EC;   // "primary_value_Text"
constexpr u32 kText_rank_Icon = 0xCEEE30;   // "rank_Icon"
constexpr u32 kText_rank_Text = 0xCEE964;   // "rank_Text"
constexpr u32 kText_row_line_FrameBox = 0xCF54A4;   // "row_line_FrameBox"
constexpr u32 kText_score_Text = 0xCF55B4;   // "score_Text"
constexpr u32 kText_score_value_Text = 0xCF5634;   // "score_value_Text"
constexpr u32 kText_separator_line_FrameBox = 0xCF54B8;   // "separator_line_FrameBox"
constexpr u32 kText_sound_messages = 0xCEFBB8;   // "sound/messages/"
constexpr u32 kText_streamed_dialogs = 0xCEFBC8;   // "/streamed_dialogs/"
constexpr u32 kText_time_value_Text = 0xCF5648;   // "time_value_Text"
constexpr u32 kText_total_value_Text = 0xCF543C;   // "total_value_Text"
constexpr u32 kText_vline1_FrameBox = 0xCF5494;   // "vline1_FrameBox"
constexpr u32 kText_vline2_FrameBox = 0xCF5484;   // "vline2_FrameBox"
constexpr u32 kText_vline3_FrameBox = 0xCF5474;   // "vline3_FrameBox"
constexpr u32 kText_vline4_FrameBox = 0xCF5464;   // "vline4_FrameBox"
constexpr u32 kText_x = 0xCF52FC;   // "|. (x"
constexpr u32 kText_x_ = 0xCF2928;   // " / "
inline u8& g_E08C88 = global<u8>(0xE08C88);
inline u8& g_E08C89 = global<u8>(0xE08C89);
inline u8& g_E08C8A = global<u8>(0xE08C8A);
inline u8& g_E08C8B = global<u8>(0xE08C8B);
inline u8& g_E08C8C = global<u8>(0xE08C8C);
inline u8& g_E08C8D = global<u8>(0xE08C8D);
inline s32* const table_E08E00 = &global<s32>(0xE08E00);
inline Ref<void>* const table_E0B5E0 = &global<Ref<void>>(0xE0B5E0);
inline Ref<MissionScoring>& g_E188A8 = global<Ref<MissionScoring>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E196C0 = global<s32>(0xE196C0);
inline s32& g_E196C4 = global<s32>(0xE196C4);
inline Ref<Object_22>& g_E198AC = global<Ref<Object_22>>(0xE198AC);
inline s32& g_E19900 = global<s32>(0xE19900);
inline Ref<Object_17>& g_F8A2FC = global<Ref<Object_17>>(0xF8A2FC);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return call<s32>(0xA9CEB0, self, {a1, a2}); }
inline s32 GuiListbox_InsertRowWithData(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA9DA30, self, {a1, a2, a3, a4}); }
inline Object_32* GuiWidget_GetSize(Word self) { return call<Object_32*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return call<Vec3*>(0xAA67F0, self); }
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return call<s32>(0xAA78F0, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GUI_SetStateTexture(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB44B0, 0xAB44B0, self, {a1, a2, a3}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool FileStore_RequestFile(Word self, Word a1, Word a2) { return call<bool>(0xBE7CD0, self, {a1, a2}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, 0xBE80B0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline float Float_ClampByPointer(Word self, Word edx_, Word a1) { return callFloatRegisters(0x4155B0, self, edx_, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<s32>(0x4263B0, self, {a1, a2}); }
inline float HudDigitGauge_RoundValue(Word a1) { return callFloat(0x4396F0, 0, {a1}); }
inline s32 NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Text_FormatPlayTime(Word self, Word edi_, Word a1) { return callWith<s32>(0x43CC20, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline s32 MissionScoring_GetCommitRecord(Word self) { return callVia<s32>(k3_004B4750, 0x4B4750, self); }
inline s32 RawStringTree_Increment(Word self) { return call<s32>(0x4BE730, self); }
inline Object_26* NativeStringSet_Find(Word self, Word a1, Word a2) { return callVia<Object_26*>(k3_004C7F10, 0x4C7F10, self, {a1, a2}); }
inline s32 IconAtlas_ApplyById(Word self, Word a1, Word a2) { return callVia<s32>(k3_004FB150, 0x4FB150, self, {a1, a2}); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return call<s32>(0x4FBD20, self); }
inline s32 IconAtlas_ApplyByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_004FC070, 0x4FC070, self, {a1, a2}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, 0x4FC150, self); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return call<s32>(0x501FA0, self); }
inline s32 Profile_GetNamedCounter(Word self, Word a1) { return callVia<s32>(k3_005097D0, 0x5097D0, self, {a1}); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, 0x50A210, self, {a1}); }
inline Object_40* AwardTable_FindRecord(Word self, Word a1) { return callVia<Object_40*>(k3_0050FC30, 0x50FC30, self, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 CreditsScreen_PushWidget(Word self, Word a1) { return call<s32>(0x52ED20, self, {a1}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline bool NativeString_HasPrefixAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00553C80, 0x553C80, self, {a1, a2}); }
inline u8 SessionFilter_ReadRankSetting(Word self) { return callVia<u8>(k3_00574050, 0x574050, self); }
inline s32 function_57F010(Word self) { return call<s32>(0x57F010, self); }
inline s32 function_57F350(Word self) { return call<s32>(0x57F350, self); }
inline s32 function_57F430(Word self) { return call<s32>(0x57F430, self); }
inline s32 function_57F4A0(Word self) { return call<s32>(0x57F4A0, self); }
inline s32 PlayerProfile_CopyMissionId68(Word self, Word a1) { return callVia<s32>(k3_00586150, 0x586150, self, {a1}); }
inline s32 STL_MissionKillCounterTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x593180, self, {a1, a2, a3, a4, a5}); }
inline s32 function_593480(Word self, Word a1) { return call<s32>(0x593480, self, {a1}); }
inline MissionScore* STL_MissionScoreMap_Index(Word self, Word a1) { return callVia<MissionScore*>(k3_00594A70, 0x594A70, self, {a1}); }
inline s32 MissionRecord_SideIndex(Word self) { return callVia<s32>(k3_005C27E0, 0x5C27E0, self); }
inline MissionRecord* MissionTreeScreen_GetSelectedMission(Word self) { return callVia<MissionRecord*>(k3_005C3870, 0x5C3870, self); }
inline bool MissionTreeScreen_IsGroupCompleted(Word self, Word a1) { return callVia<bool>(k3_005C3BE0, 0x5C3BE0, self, {a1}); }
inline bool MissionTree_AdvanceToNextMission(Word self) { return call<bool>(0x5C3DE0, self); }
inline u8* function_61C960(Word self, Word a1) { return callVia<u8*>(k3_0061C960, 0x61C960, self, {a1}); }
inline s32 function_61E350(Word self) { return callVia<s32>(k3_0061E350, 0x61E350, self); }
inline s32 function_61E610(Word self, Word a1, Word a2) { return callVia<s32>(k3_0061E610, 0x61E610, self, {a1, a2}); }
inline bool Profile_HasPendingAwards(Word self) { return callVia<bool>(k3_0061EB80, 0x61EB80, self); }
inline s32 function_61EBC0(Word self, Word a1, Word a2) { return call<s32>(0x61EBC0, self, {a1, a2}); }
inline s32 function_61EC70(Word self, Word a1, Word a2) { return call<s32>(0x61EC70, self, {a1, a2}); }
inline Object_37* function_61F340(Word self, Word a1, Word a2) { return call<Object_37*>(0x61F340, self, {a1, a2}); }
inline s32 RewardsScreen_CollectVehicleUnlocks(Word self, Word edi_, Word a1, Word a2) { return callWith<s32>(0x622360, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 RewardsScreen_StepPage(Word self, Word a1) { return callVia<s32>(k3_00622E30, 0x622E30, self, {a1}); }
inline s32* function_625900(Word self, Word a1) { return callVia<s32*>(k3_00625900, 0x625900, self, {a1}); }
inline s32 function_625A50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00625A50, 0x625A50, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_RewardsScoreRows_Sort(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x625D10, self, edx_, {a1}); }
inline s32 function_6277C0(Word self) { return callVia<s32>(k3_006277C0, 0x6277C0, self); }
inline s32 function_6278D0(Word self, Word a1) { return call<s32>(0x6278D0, self, {a1}); }
inline s32 RewardsScreen_BuildScoreRows(Word self) { return callVia<s32>(k3_0062A0B0, 0x62A0B0, self); }
inline s32 RewardsScreen_FillRankPage(Word self) { return call<s32>(0x62A970, self); }
inline s32 STL_Map_Subscript(Word self, Word a1) { return call<s32>(0x62BB60, self, {a1}); }
inline s32 STL_Map_Subscript_62C170(Word self, Word a1) { return call<s32>(0x62C170, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline bool PlayerProfile_HasUnseenUnlock(Word self) { return callVia<bool>(k3_007F93F0, 0x7F93F0, self); }
inline s32 Profile_FlushPendingUnlocks(Word self) { return callVia<s32>(k3_007FB990, 0x7FB990, self); }
inline s32 Rewards_EvaluateRankAward(Word self, Word a1) { return call<s32>(0x7FCD90, self, {a1}); }
inline u32 GameSettings_GetVoiceLanguageName(Word self, Word ebx_) { return callWith<u32>(0x8D57A0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool MissionScore_IsCompleted(Word self) { return callVia<bool>(k3_009052D0, 0x9052D0, self); }
inline s32 ScoreTable_MapUsagePoints(Word self, Word a1) { return callVia<s32>(k3_009064D0, 0x9064D0, self, {a1}); }
inline s32 MissionProgress_SumMultiScores(Word self) { return callVia<s32>(k3_0090BF50, 0x90BF50, self); }
inline bool ScoreTable_IsBadgeEarned(Word a1, Word a2) { return call<bool>(0x90C000, 0, {a1, a2}); }
inline s32 ScoreTable_RemainingUnitPoints(Word self, Word a1, Word a2) { return callVia<s32>(k3_00910500, 0x910500, self, {a1, a2}); }
inline s32 ScoreTable_SuicidePoints(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00910570, 0x910570, self, {a1, a2, a3}); }
inline s32 ScoreTable_KillPoints(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00911C00, 0x911C00, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 ScoreTable_DamagePoints(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x911CE0, self, {a1, a2, a3, a4, a5, a6}); }
}
}
