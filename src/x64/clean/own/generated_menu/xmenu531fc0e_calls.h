// xmenu531fc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu531fc0e_types.h"

namespace game::xmenu531fc0e {
constexpr u32 kFunction_4322C0 = 0x4322C0;
constexpr u32 kFunction_MenuPromptRecord_Construct = 0x530F40;
constexpr u32 kFunction_MenuPromptRecord_Destroy = 0x530F90;
constexpr u32 kFunction_NativeStringVector_DestroyStorage = 0x4324A0;
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_MenuPromptScreen = 0xCED2D8;   // table of functions
constexpr u32 kTable_MenuPromptScreen_ = 0xCED3C4;   // table of functions
constexpr u32 kTable_MenuPromptScreen__ = 0xCED38C;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_Fingerprint_Text = 0xCEDB40;   // "Fingerprint_Text"
constexpr u32 kText_Fps = 0xCE7A98;   // "_Fps"
constexpr u32 kText_Fps_Text = 0xCEDB7C;   // "Fps_Text"
constexpr u32 kText_MaxFps_Text = 0xCEDB64;   // "MaxFps_Text"
constexpr u32 kText_MinFps_Text = 0xCEDB70;   // "MinFps_Text"
constexpr u32 kText_PG_1_Text = 0xCEDC48;   // "PG_1_Text"
constexpr u32 kText_PG_1p_Text = 0xCEDC54;   // "PG_1p_Text"
constexpr u32 kText_PG_1s_Text = 0xCEDC3C;   // "PG_1s_Text"
constexpr u32 kText_PG_2_Text = 0xCEDC24;   // "PG_2_Text"
constexpr u32 kText_PG_2p_Text = 0xCEDC30;   // "PG_2p_Text"
constexpr u32 kText_PG_2s_Text = 0xCEDC18;   // "PG_2s_Text"
constexpr u32 kText_PG_3_Text = 0xCEDC00;   // "PG_3_Text"
constexpr u32 kText_PG_3p_Text = 0xCEDC0C;   // "PG_3p_Text"
constexpr u32 kText_PG_3s_Text = 0xCEDBF4;   // "PG_3s_Text"
constexpr u32 kText_PG_4_Text = 0xCEDBDC;   // "PG_4_Text"
constexpr u32 kText_PG_4p_Text = 0xCEDBE8;   // "PG_4p_Text"
constexpr u32 kText_PG_4s_Text = 0xCEDBD0;   // "PG_4s_Text"
constexpr u32 kText_PG_5_Text = 0xCEDBB8;   // "PG_5_Text"
constexpr u32 kText_PG_5p_Text = 0xCEDBC4;   // "PG_5p_Text"
constexpr u32 kText_PG_5s_Text = 0xCEDBAC;   // "PG_5s_Text"
constexpr u32 kText_PG_6_Text = 0xCEDB94;   // "PG_6_Text"
constexpr u32 kText_PG_6p_Text = 0xCEDBA0;   // "PG_6p_Text"
constexpr u32 kText_PG_6s_Text = 0xCEDB88;   // "PG_6s_Text"
constexpr u32 kText_S = 0xCED3AC;   // "@#S"
constexpr u32 kText_Warning_Text = 0xCEDB54;   // "Warning_Text"
constexpr u32 kText__0_S = 0xCED3B0;   // "0#S"
constexpr u32 kText_globals_accept = 0xCED4D4;   // "globals.accept"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_dialog_accept = 0xCED454;   // "globals.dialog_accept"
constexpr u32 kText_globals_dialog_back = 0xCED3EC;   // "globals.dialog_back"
constexpr u32 kText_globals_dialog_exitgame = 0xCED400;   // "globals.dialog_exitgame"
constexpr u32 kText_globals_dialog_exittomenu = 0xCED418;   // "globals.dialog_exittomenu"
constexpr u32 kText_globals_dialog_no = 0xCED46C;   // "globals.dialog_no"
constexpr u32 kText_globals_dialog_restartmission = 0xCED434;   // "globals.dialog_restartmission"
constexpr u32 kText_globals_dialog_yes = 0xCED480;   // "globals.dialog_yes"
constexpr u32 kText_globals_exitgame = 0xCED494;   // "globals.exitgame"
constexpr u32 kText_globals_exittomenu = 0xCED4A8;   // "globals.exittomenu"
constexpr u32 kText_globals_no = 0xCED4E4;   // "globals.no"
constexpr u32 kText_globals_restartmission = 0xCED4BC;   // "globals.restartmission"
constexpr u32 kText_globals_yes = 0xCED4F0;   // "globals.yes"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE221C = global<s32>(0xCE221C);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FingerprintPayload_GetData(Word self) { return call<s32>(0xBE9620, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 function_530E30() { return call<s32>(0x530E30, 0); }
inline s32 MenuPromptRecord_CopyConstruct(Word self, Word a1) { return call<s32>(0x531C90, self, {a1}); }
inline u8* MenuPromptScreen_Complete(Word self, Word a1) { return call<u8*>(0x532C50, self, {a1}); }
inline FingerprintPayload* FingerprintPayload_GetSingleton(Word self) { return call<FingerprintPayload*>(0x53BC00, self); }
inline s32 TMPL_Rec30_Assign(Word self, Word a1) { return callVia<s32>(k3_0053E460, 0x53E460, self, {a1}); }
}
}
