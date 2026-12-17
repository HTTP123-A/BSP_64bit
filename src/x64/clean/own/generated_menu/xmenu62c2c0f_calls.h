// xmenu62c2c0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu62c2c0f_types.h"

namespace game::xmenu62c2c0f {
constexpr u32 kFunction_RewardsScreen_PlayAndRemoveFile = game::exe::fn::other::BSP_RewardsScreen_PlayAndRemoveFile;
constexpr u32 kText_END_Text = game::exe::var::text::END_Text;   // "END_Text"
constexpr u32 kText_FE_rewards_completed = game::exe::var::text::FE_rewards_completed;   // "^FE.rewards_completed"
constexpr u32 kText_FE_rewards_failed = game::exe::var::text::FE_rewards_failed;   // "^FE.rewards_failed"
constexpr u32 kText_FE_rewards_missioncompleted = game::exe::var::text::FE_rewards_missioncompleted;   // "FE.rewards_missioncompleted"
constexpr u32 kText_FE_rewards_missionfailed = game::exe::var::text::FE_rewards_missionfailed;   // "FE.rewards_missionfailed"
constexpr u32 kText_FE_scoring_IJN_wins = game::exe::var::text::FE_scoring_IJN_wins;   // "FE.scoring_IJN_wins"
constexpr u32 kText_FE_scoring_USN_wins = game::exe::var::text::FE_scoring_USN_wins;   // "FE.scoring_USN_wins"
constexpr u32 kText_FE_scoring_badge = game::exe::var::text::FE_scoring_badge;   // "FE.scoring_badge"
constexpr u32 kText_FE_scoring_command = game::exe::var::text::FE_scoring_command;   // "FE.scoring_command"
constexpr u32 kText_FE_scoring_command_amount = game::exe::var::text::FE_scoring_command_amount;   // "FE.scoring_command_amount"
constexpr u32 kText_FE_scoring_command_type = game::exe::var::text::FE_scoring_command_type;   // "FE.scoring_command_type"
constexpr u32 kText_FE_scoring_friendlyhit = game::exe::var::text::FE_scoring_friendlyhit;   // "FE.scoring_friendlyhit|.: |"
constexpr u32 kText_FE_scoring_mapusage = game::exe::var::text::FE_scoring_mapusage;   // "FE.scoring_mapusage"
constexpr u32 kText_FE_scoring_missionfailed = game::exe::var::text::FE_scoring_missionfailed;   // "FE.scoring_missionfailed"
constexpr u32 kText_FE_scoring_missionspec = game::exe::var::text::FE_scoring_missionspec;   // "FE.scoring_missionspec"
constexpr u32 kText_FE_scoring_partyact = game::exe::var::text::FE_scoring_partyact;   // "FE.scoring_partyact"
constexpr u32 kText_FE_scoring_playeract = game::exe::var::text::FE_scoring_playeract;   // "FE.scoring_playeract"
constexpr u32 kText_FE_scoring_remaining = game::exe::var::text::FE_scoring_remaining;   // "FE.scoring_remaining"
constexpr u32 kText_FE_scoring_suicide = game::exe::var::text::FE_scoring_suicide;   // "FE.scoring_suicide"
constexpr u32 kText_FE_scoring_unlock_text = game::exe::var::text::FE_scoring_unlock_text;   // "FE.scoring_unlock_text"
constexpr u32 kText_FE_scoring_unlockedunit = game::exe::var::text::FE_scoring_unlockedunit;   // "FE.scoring_unlockedunit|.: |"
constexpr u32 kText_JAP_Text = game::exe::var::text::JAP_Text;   // "JAP_Text"
constexpr u32 kText_RANK = game::exe::var::text::RANK;   // "RANK"
constexpr u32 kText_RANK_SR = game::exe::var::text::RANK_SR;   // "RANK_SR"
constexpr u32 kText_USA_Text = game::exe::var::text::USA_Text;   // "USA_Text"
constexpr u32 kText_award_Icon = game::exe::var::text::award_Icon;   // "award_Icon"
constexpr u32 kText_award_detail_Text = game::exe::var::text::award_detail_Text;   // "award_detail_Text"
constexpr u32 kText_award_title_Text = game::exe::var::text::award_title_Text;   // "award_title_Text"
constexpr u32 kText_back_Icon = game::exe::var::text::back_Icon;   // "back_Icon"
constexpr u32 kText_backgrnd_Icon = game::exe::var::text::backgrnd_Icon;   // "backgrnd_Icon"
constexpr u32 kText_clan_Text = game::exe::var::text::clan_Text;   // "clan_Text"
constexpr u32 kText_congrat1_Text = game::exe::var::text::congrat1_Text;   // "congrat1_Text"
constexpr u32 kText_d = game::exe::var::rdata::rdata_CE3A34;   // "%d"
constexpr u32 kText_d_02d = game::exe::var::text::d_02d;   // "%d:%02d"
constexpr u32 kText_d_02d_02d = game::exe::var::text::d_02d_02d;   // "%d:%02d:%02d"
constexpr u32 kText_damage_Text = game::exe::var::text::damage_Text;   // "damage_Text"
constexpr u32 kText_damage_value_Text = game::exe::var::text::damage_value_Text;   // "damage_value_Text"
constexpr u32 kText_debriefing_Clipbox = game::exe::var::text::debriefing_Clipbox;   // "debriefing_Clipbox"
constexpr u32 kText_done_by_Text = game::exe::var::text::done_by_Text;   // "done_by_Text"
constexpr u32 kText_done_by_value_Text = game::exe::var::text::done_by_value_Text;   // "done_by_value_Text"
constexpr u32 kText_done_to_Text = game::exe::var::text::done_to_Text;   // "done_to_Text"
constexpr u32 kText_done_to_value_Text = game::exe::var::text::done_to_value_Text;   // "done_to_value_Text"
constexpr u32 kText_flag_Icon = game::exe::var::text::flag_Icon;   // "flag_Icon"
constexpr u32 kText_globals_newplayer = game::exe::var::text::globals_newplayer;   // "globals.newplayer"
constexpr u32 kText_globals_obj_hid = game::exe::var::text::globals_obj_hid;   // "globals.obj_hid"
constexpr u32 kText_header_Text = game::exe::var::text::header_Text;   // "header_Text"
constexpr u32 kText_info_Group = game::exe::var::text::info_Group;   // "info_Group"
constexpr u32 kText_kills_Text = game::exe::var::text::kills_Text;   // "kills_Text"
constexpr u32 kText_kills_value_Text = game::exe::var::text::kills_value_Text;   // "kills_value_Text"
constexpr u32 kText_medal_Icon = game::exe::var::text::medal_Icon;   // "medal_Icon"
constexpr u32 kText_move_Group = game::exe::var::text::move_Group;   // "move_Group"
constexpr u32 kText_name_Text = game::exe::var::text::name_Text;   // "name_Text"
constexpr u32 kText_number_Text = game::exe::var::text::number_Text;   // "number_Text"
constexpr u32 kText_primary_Text = game::exe::var::text::primary_Text;   // "primary_Text"
constexpr u32 kText_primary_point_value_Text = game::exe::var::text::primary_point_value_Text;   // "primary_point_value_Text"
constexpr u32 kText_primary_value_Text = game::exe::var::text::primary_value_Text;   // "primary_value_Text"
constexpr u32 kText_rank_Icon = game::exe::var::text::rank_Icon;   // "rank_Icon"
constexpr u32 kText_rank_Text = game::exe::var::text::rank_Text;   // "rank_Text"
constexpr u32 kText_row_line_FrameBox = game::exe::var::text::row_line_FrameBox;   // "row_line_FrameBox"
constexpr u32 kText_score_Text = game::exe::var::text::score_Text;   // "score_Text"
constexpr u32 kText_score_value_Text = game::exe::var::text::score_value_Text;   // "score_value_Text"
constexpr u32 kText_separator_line_FrameBox = game::exe::var::text::separator_line_FrameBox;   // "separator_line_FrameBox"
constexpr u32 kText_sound_messages = game::exe::var::text::sound_messages;   // "sound/messages/"
constexpr u32 kText_streamed_dialogs = game::exe::var::text::streamed_dialogs;   // "/streamed_dialogs/"
constexpr u32 kText_time_value_Text = game::exe::var::text::time_value_Text;   // "time_value_Text"
constexpr u32 kText_total_value_Text = game::exe::var::text::total_value_Text;   // "total_value_Text"
constexpr u32 kText_vline1_FrameBox = game::exe::var::text::vline1_FrameBox;   // "vline1_FrameBox"
constexpr u32 kText_vline2_FrameBox = game::exe::var::text::vline2_FrameBox;   // "vline2_FrameBox"
constexpr u32 kText_vline3_FrameBox = game::exe::var::text::vline3_FrameBox;   // "vline3_FrameBox"
constexpr u32 kText_vline4_FrameBox = game::exe::var::text::vline4_FrameBox;   // "vline4_FrameBox"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF52FC;   // "|. (x"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_CF2928;   // " / "
inline u8& g_E08C88 = global<u8>(game::exe::var::data::data_E08C88);
inline u8& g_E08C89 = global<u8>(game::exe::var::data::data_E08C89);
inline u8& g_E08C8A = global<u8>(game::exe::var::data::data_E08C8A);
inline u8& g_E08C8B = global<u8>(game::exe::var::data::data_E08C8B);
inline u8& g_E08C8C = global<u8>(game::exe::var::data::data_E08C8C);
inline u8& g_E08C8D = global<u8>(game::exe::var::data::data_E08C8D);
inline s32* const table_E08E00 = &global<s32>(game::exe::var::data::data_E08E00);
inline Ref<void>* const table_E0B5E0 = &global<Ref<void>>(game::exe::var::data::data_E0B5E0);
inline Ref<MissionScoring>& g_E188A8 = global<Ref<MissionScoring>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E196C0 = global<s32>(game::exe::var::data::data_E196C0);
inline s32& g_E196C4 = global<s32>(game::exe::var::data::data_E196C4);
inline Ref<Object_22>& g_E198AC = global<Ref<Object_22>>(game::exe::var::menus::main);
inline s32& g_E19900 = global<s32>(game::exe::var::mission::awards);
inline Ref<Object_17>& g_F8A2FC = global<Ref<Object_17>>(game::exe::var::networkSession);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CEB0, game::exe::fn::hud::BSP_GuiListbox_SetField124, self, {a1, a2}); }
inline s32 GuiListbox_InsertRowWithData(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A9DA30, game::exe::fn::hud::BSP_GuiListbox_InsertRowWithData, self, {a1, a2, a3, a4}); }
inline Object_32* GuiWidget_GetSize(Word self) { return callVia<Object_32*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return callVia<Vec3*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return callVia<s32>(k3_00AA78F0, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GUI_SetStateTexture(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB44B0, game::exe::fn::render::BSP_GUI_SetStateTexture, self, {a1, a2, a3}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool FileStore_RequestFile(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BE7CD0, game::exe::fn::files::BSP_FileStore_RequestFile, self, {a1, a2}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, game::exe::fn::menu::fileStore, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline float Float_ClampByPointer(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_004155B0, game::exe::fn::other::BSP_Float_ClampByPointer, self, edx_, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<s32>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline float HudDigitGauge_RoundValue(Word a1) { return callFloatVia(k3_004396F0, game::exe::fn::hud::BSP_HudDigitGauge_RoundValue, 0, {a1}); }
inline s32 NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Text_FormatPlayTime(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::hud::BSP_Text_FormatPlayTime, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 MissionScoring_GetCommitRecord(Word self) { return callVia<s32>(k3_004B4750, game::exe::fn::missionScoring::getCommitRecord, self); }
inline s32 RawStringTree_Increment(Word self) { return callVia<s32>(k3_004BE730, game::exe::fn::other::BSP_RawStringTree_Increment_004be730, self); }
inline Object_26* NativeStringSet_Find(Word self, Word a1, Word a2) { return callVia<Object_26*>(k3_004C7F10, game::exe::fn::other::BSP_NativeStringSet_Find, self, {a1, a2}); }
inline s32 IconAtlas_ApplyById(Word self, Word a1, Word a2) { return callVia<s32>(k3_004FB150, game::exe::fn::hud::BSP_IconAtlas_ApplyById, self, {a1, a2}); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return callVia<s32>(k3_004FBD20, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, self); }
inline s32 IconAtlas_ApplyByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_004FC070, game::exe::fn::hud::BSP_IconAtlas_ApplyByName, self, {a1, a2}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, game::exe::fn::menu::files, self); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return callVia<s32>(k3_00501FA0, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, self); }
inline s32 Profile_GetNamedCounter(Word self, Word a1) { return callVia<s32>(k3_005097D0, game::exe::fn::files::BSP_Profile_GetNamedCounter, self, {a1}); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, game::exe::fn::other::BSP_AwardRecord_CopyConstruct, self, {a1}); }
inline Object_40* AwardTable_FindRecord(Word self, Word a1) { return callVia<Object_40*>(k3_0050FC30, game::exe::fn::mission::findAward, self, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 CreditsScreen_PushWidget(Word self, Word a1) { return callVia<s32>(k3_0052ED20, game::exe::fn::hud::BSP_CreditsScreen_PushWidget, self, {a1}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline bool NativeString_HasPrefixAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00553C80, game::exe::fn::other::BSP_NativeString_HasPrefixAt, self, {a1, a2}); }
inline u8 SessionFilter_ReadRankSetting(Word self) { return callVia<u8>(k3_00574050, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, self); }
inline s32 function_57F010(Word self) { return callVia<s32>(k3_0057F010, game::exe::fn::other::fn_57F010, self); }
inline s32 function_57F350(Word self) { return callVia<s32>(k3_0057F350, game::exe::fn::other::fn_57F350, self); }
inline s32 function_57F430(Word self) { return callVia<s32>(k3_0057F430, game::exe::fn::other::fn_57F430, self); }
inline s32 function_57F4A0(Word self) { return callVia<s32>(k3_0057F4A0, game::exe::fn::other::fn_57F4A0, self); }
inline s32 PlayerProfile_CopyMissionId68(Word self, Word a1) { return callVia<s32>(k3_00586150, game::exe::fn::script::BSP_PlayerProfile_CopyMissionId68, self, {a1}); }
inline s32 STL_MissionKillCounterTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00593180, game::exe::fn::script::STL_MissionKillCounterTree_EraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 function_593480(Word self, Word a1) { return callVia<s32>(k3_00593480, game::exe::fn::other::fn_593480, self, {a1}); }
inline MissionScore* STL_MissionScoreMap_Index(Word self, Word a1) { return callVia<MissionScore*>(k3_00594A70, game::exe::fn::script::STL_MissionScoreMap_Index_00594a70, self, {a1}); }
inline s32 MissionRecord_SideIndex(Word self) { return callVia<s32>(k3_005C27E0, game::exe::fn::script::BSP_MissionRecord_SideIndex, self); }
inline MissionRecord* MissionTreeScreen_GetSelectedMission(Word self) { return callVia<MissionRecord*>(k3_005C3870, game::exe::fn::script::BSP_MissionTreeScreen_GetSelectedMission, self); }
inline bool MissionTreeScreen_IsGroupCompleted(Word self, Word a1) { return callVia<bool>(k3_005C3BE0, game::exe::fn::script::BSP_MissionTreeScreen_IsGroupCompleted, self, {a1}); }
inline bool MissionTree_AdvanceToNextMission(Word self) { return callVia<bool>(k3_005C3DE0, game::exe::fn::script::BSP_MissionTree_AdvanceToNextMission, self); }
inline u8* function_61C960(Word self, Word a1) { return callVia<u8*>(k3_0061C960, game::exe::fn::menu::fn_61C960, self, {a1}); }
inline s32 function_61E350(Word self) { return callVia<s32>(k3_0061E350, game::exe::fn::menu::fn_61E350, self); }
inline s32 function_61E610(Word self, Word a1, Word a2) { return callVia<s32>(k3_0061E610, game::exe::fn::menu::fn_61E610, self, {a1, a2}); }
inline bool Profile_HasPendingAwards(Word self) { return callVia<bool>(k3_0061EB80, game::exe::fn::files::BSP_Profile_HasPendingAwards, self); }
inline s32 function_61EBC0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0061EBC0, game::exe::fn::menu::fn_61EBC0, self, {a1, a2}); }
inline s32 function_61EC70(Word self, Word a1, Word a2) { return callVia<s32>(k3_0061EC70, game::exe::fn::menu::fn_61EC70, self, {a1, a2}); }
inline Object_37* function_61F340(Word self, Word a1, Word a2) { return callVia<Object_37*>(k3_0061F340, game::exe::fn::menu::fn_61F340, self, {a1, a2}); }
inline s32 RewardsScreen_CollectVehicleUnlocks(Word self, Word edi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_RewardsScreen_CollectVehicleUnlocks, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 RewardsScreen_StepPage(Word self, Word a1) { return callVia<s32>(k3_00622E30, game::exe::fn::other::BSP_RewardsScreen_StepPage, self, {a1}); }
inline s32* function_625900(Word self, Word a1) { return callVia<s32*>(k3_00625900, game::exe::fn::ai::counterOfCall, self, {a1}); }
inline s32 function_625A50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00625A50, game::exe::fn::menu::fn_625A50, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_RewardsScoreRows_Sort(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00625D10, game::exe::fn::other::STL_RewardsScoreRows_Sort, self, edx_, {a1}); }
inline s32 function_6277C0(Word self) { return callVia<s32>(k3_006277C0, game::exe::fn::menu::fn_6277C0, self); }
inline s32 function_6278D0(Word self, Word a1) { return callVia<s32>(k3_006278D0, game::exe::fn::other::fn_6278D0, self, {a1}); }
inline s32 RewardsScreen_BuildScoreRows(Word self) { return callVia<s32>(k3_0062A0B0, game::exe::fn::other::BSP_RewardsScreen_BuildScoreRows, self); }
inline s32 RewardsScreen_FillRankPage(Word self) { return callVia<s32>(k3_0062A970, game::exe::fn::other::BSP_RewardsScreen_FillRankPage, self); }
inline s32 STL_Map_Subscript(Word self, Word a1) { return callVia<s32>(k3_0062BB60, game::exe::fn::script::STL_Map_Subscript_0062BB60, self, {a1}); }
inline s32 STL_Map_Subscript_62C170(Word self, Word a1) { return callVia<s32>(k3_0062C170, game::exe::fn::script::STL_Map_Subscript_0062C170, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline bool PlayerProfile_HasUnseenUnlock(Word self) { return callVia<bool>(k3_007F93F0, game::exe::fn::files::BSP_PlayerProfile_HasUnseenUnlock, self); }
inline s32 Profile_FlushPendingUnlocks(Word self) { return callVia<s32>(k3_007FB990, game::exe::fn::weapons::BSP_Profile_FlushPendingUnlocks, self); }
inline s32 Rewards_EvaluateRankAward(Word self, Word a1) { return callVia<s32>(k3_007FCD90, game::exe::fn::script::BSP_Rewards_EvaluateRankAward, self, {a1}); }
inline u32 GameSettings_GetVoiceLanguageName(Word self, Word ebx_) { return callWith<u32>(game::exe::fn::sound::BSP_GameSettings_GetVoiceLanguageName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool MissionScore_IsCompleted(Word self) { return callVia<bool>(k3_009052D0, game::exe::fn::script::BSP_MissionScore_IsCompleted, self); }
inline s32 ScoreTable_MapUsagePoints(Word self, Word a1) { return callVia<s32>(k3_009064D0, game::exe::fn::other::BSP_ScoreTable_MapUsagePoints, self, {a1}); }
inline s32 MissionProgress_SumMultiScores(Word self) { return callVia<s32>(k3_0090BF50, game::exe::fn::script::BSP_MissionProgress_SumMultiScores, self); }
inline bool ScoreTable_IsBadgeEarned(Word a1, Word a2) { return callVia<bool>(k3_0090C000, game::exe::fn::other::BSP_ScoreTable_IsBadgeEarned, 0, {a1, a2}); }
inline s32 ScoreTable_RemainingUnitPoints(Word self, Word a1, Word a2) { return callVia<s32>(k3_00910500, game::exe::fn::weapons::BSP_ScoreTable_RemainingUnitPoints, self, {a1, a2}); }
inline s32 ScoreTable_SuicidePoints(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00910570, game::exe::fn::mission::suicidePoints, self, {a1, a2, a3}); }
inline s32 ScoreTable_KillPoints(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00911C00, game::exe::fn::mission::killPoints, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 ScoreTable_DamagePoints(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00911CE0, game::exe::fn::mission::damagePoints, self, {a1, a2, a3, a4, a5, a6}); }
}
}
