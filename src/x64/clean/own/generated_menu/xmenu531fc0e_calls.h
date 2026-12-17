// xmenu531fc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu531fc0e_types.h"

namespace game::xmenu531fc0e {
constexpr u32 kFunction_4322C0 = game::exe::fn::shared::fn_4322C0;
constexpr u32 kFunction_MenuPromptRecord_Construct = game::exe::fn::hud::BSP_MenuPromptRecord_Construct;
constexpr u32 kFunction_MenuPromptRecord_Destroy = game::exe::fn::hud::BSP_MenuPromptRecord_Destroy;
constexpr u32 kFunction_NativeStringVector_DestroyStorage = game::exe::fn::other::BSP_NativeStringVector_DestroyStorage;
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_MenuPromptScreen = game::exe::var::rdata::rdata_CED2D8;   // table of functions
constexpr u32 kTable_MenuPromptScreen_ = game::exe::var::rdata::menuPromptScreenVtable;   // table of functions
constexpr u32 kTable_MenuPromptScreen__ = game::exe::var::rdata::promptThirdVtable;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_Fingerprint_Text = game::exe::var::text::Fingerprint_Text;   // "Fingerprint_Text"
constexpr u32 kText_Fps = game::exe::var::text::Fps;   // "_Fps"
constexpr u32 kText_Fps_Text = game::exe::var::text::Fps_Text;   // "Fps_Text"
constexpr u32 kText_MaxFps_Text = game::exe::var::text::MaxFps_Text;   // "MaxFps_Text"
constexpr u32 kText_MinFps_Text = game::exe::var::text::MinFps_Text;   // "MinFps_Text"
constexpr u32 kText_PG_1_Text = game::exe::var::text::PG_1_Text;   // "PG_1_Text"
constexpr u32 kText_PG_1p_Text = game::exe::var::text::PG_1p_Text;   // "PG_1p_Text"
constexpr u32 kText_PG_1s_Text = game::exe::var::text::PG_1s_Text;   // "PG_1s_Text"
constexpr u32 kText_PG_2_Text = game::exe::var::text::PG_2_Text;   // "PG_2_Text"
constexpr u32 kText_PG_2p_Text = game::exe::var::text::PG_2p_Text;   // "PG_2p_Text"
constexpr u32 kText_PG_2s_Text = game::exe::var::text::PG_2s_Text;   // "PG_2s_Text"
constexpr u32 kText_PG_3_Text = game::exe::var::text::PG_3_Text;   // "PG_3_Text"
constexpr u32 kText_PG_3p_Text = game::exe::var::text::PG_3p_Text;   // "PG_3p_Text"
constexpr u32 kText_PG_3s_Text = game::exe::var::text::PG_3s_Text;   // "PG_3s_Text"
constexpr u32 kText_PG_4_Text = game::exe::var::text::PG_4_Text;   // "PG_4_Text"
constexpr u32 kText_PG_4p_Text = game::exe::var::text::PG_4p_Text;   // "PG_4p_Text"
constexpr u32 kText_PG_4s_Text = game::exe::var::text::PG_4s_Text;   // "PG_4s_Text"
constexpr u32 kText_PG_5_Text = game::exe::var::text::PG_5_Text;   // "PG_5_Text"
constexpr u32 kText_PG_5p_Text = game::exe::var::text::PG_5p_Text;   // "PG_5p_Text"
constexpr u32 kText_PG_5s_Text = game::exe::var::text::PG_5s_Text;   // "PG_5s_Text"
constexpr u32 kText_PG_6_Text = game::exe::var::text::PG_6_Text;   // "PG_6_Text"
constexpr u32 kText_PG_6p_Text = game::exe::var::text::PG_6p_Text;   // "PG_6p_Text"
constexpr u32 kText_PG_6s_Text = game::exe::var::text::PG_6s_Text;   // "PG_6s_Text"
constexpr u32 kText_S = game::exe::var::rdata::promptListListenerVtable;   // "@#S"
constexpr u32 kText_Warning_Text = game::exe::var::text::Warning_Text;   // "Warning_Text"
constexpr u32 kText__0_S = game::exe::var::rdata::promptWidgetListenerVtable;   // "0#S"
constexpr u32 kText_globals_accept = game::exe::var::text::globals_accept;   // "globals.accept"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_dialog_accept = game::exe::var::text::globals_dialog_accept;   // "globals.dialog_accept"
constexpr u32 kText_globals_dialog_back = game::exe::var::text::globals_dialog_back;   // "globals.dialog_back"
constexpr u32 kText_globals_dialog_exitgame = game::exe::var::text::globals_dialog_exitgame;   // "globals.dialog_exitgame"
constexpr u32 kText_globals_dialog_exittomenu = game::exe::var::text::globals_dialog_exittomenu;   // "globals.dialog_exittomenu"
constexpr u32 kText_globals_dialog_no = game::exe::var::text::globals_dialog_no;   // "globals.dialog_no"
constexpr u32 kText_globals_dialog_restartmission = game::exe::var::text::globals_dialog_restartmission;   // "globals.dialog_restartmission"
constexpr u32 kText_globals_dialog_yes = game::exe::var::text::globals_dialog_yes;   // "globals.dialog_yes"
constexpr u32 kText_globals_exitgame = game::exe::var::text::globals_exitgame;   // "globals.exitgame"
constexpr u32 kText_globals_exittomenu = game::exe::var::text::globals_exittomenu;   // "globals.exittomenu"
constexpr u32 kText_globals_no = game::exe::var::text::globals_no;   // "globals.no"
constexpr u32 kText_globals_restartmission = game::exe::var::text::globals_restartmission;   // "globals.restartmission"
constexpr u32 kText_globals_yes = game::exe::var::text::globals_yes;   // "globals.yes"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FingerprintPayload_GetData(Word self) { return callVia<s32>(k3_00BE9620, game::exe::fn::weapons::BSP_FingerprintPayload_GetData, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 function_530E30() { return callVia<s32>(k3_00530E30, game::exe::fn::other::fn_530E30, 0); }
inline s32 MenuPromptRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00531C90, game::exe::fn::hud::BSP_MenuPromptRecord_CopyConstruct, self, {a1}); }
inline u8* MenuPromptScreen_Complete(Word self, Word a1) { return callVia<u8*>(k3_00532C50, game::exe::fn::menu::finishPrompt, self, {a1}); }
inline FingerprintPayload* FingerprintPayload_GetSingleton(Word self) { return callVia<FingerprintPayload*>(k3_0053BC00, game::exe::fn::weapons::BSP_FingerprintPayload_GetSingleton, self); }
inline s32 TMPL_Rec30_Assign(Word self, Word a1) { return callVia<s32>(k3_0053E460, game::exe::fn::other::TMPL_Rec30_Assign_0053e460, self, {a1}); }
}
}
