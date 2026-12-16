// xmenu5d20a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5d20a0e_types.h"

namespace game::xmenu5d20a0e {
constexpr u32 kFunction_4322C0 = 0x4322C0;
constexpr u32 kFunction_FrontEnd_ReadActions_4C_4D_4A = 0x6964B0;
constexpr u32 kFunction_NativeStringVector_DestroyStorage = 0x4324A0;
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_MultiErrorScreen = 0xCF1BC0;   // table of functions
constexpr u32 kText_Accept_Text = 0xCED33C;   // "Accept_Text"
constexpr u32 kText_FE_multi_cablelost_live = 0xCE7990;   // "FE.multi_cablelost_live"
constexpr u32 kText_FE_multi_conlost = 0xCE7968;   // "FE.multi_conlost"
constexpr u32 kText_FE_multi_connerr = 0xCF1B00;   // "FE.multi_connerr"
constexpr u32 kText_FE_multi_connerr_dlcfail = 0xCF1B44;   // "FE.multi_connerr_dlcfail|."
constexpr u32 kText_FE_multi_connerr_full = 0xCF1B7C;   // "FE.multi_connerr_full"
constexpr u32 kText_FE_multi_connerr_publicfull = 0xCF1B60;   // "FE.multi_connerr_publicfull"
constexpr u32 kText_FE_multi_connerr_ranknotfit = 0xCF1B28;   // "FE.multi_connerr_ranknotfit"
constexpr u32 kText_FE_multi_sessoff = 0xCF1B14;   // "FE.multi_sessoff"
constexpr u32 kText_FE_multi_terminated = 0xCE79F4;   // "FE.multi_terminated"
constexpr u32 kText_FE_pc_multi_liveerror = 0xCF1B94;   // "FE_pc.multi_liveerror"
constexpr u32 kText_FE_pc_multi_liveerrorduplicate = 0xCEEB60;   // "FE_pc.multi_liveerrorduplicate"
constexpr u32 kText_MessageLower_Text = 0xCF1BAC;   // "MessageLower_Text"
constexpr u32 kText_Message_Text = 0xCED36C;   // "Message_Text"
constexpr u32 kText_MultiError = 0xCF1AF4;   // "_MultiError"
constexpr u32 kText_No_Text = 0xCED348;   // "No_Text"
constexpr u32 kText_Options_Listbox = 0xCED35C;   // "Options_Listbox"
constexpr u32 kText_P = 0xCF1BE0;   // "P/]"
constexpr u32 kText_Yes_Text = 0xCED350;   // "Yes_Text"
constexpr u32 kText_dialog_BG_FrameBox = 0xCED2F4;   // "dialog_BG_FrameBox"
constexpr u32 kText_globals_accept = 0xCED4D4;   // "globals.accept"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_dialog_accept = 0xCED454;   // "globals.dialog_accept"
constexpr u32 kText_globals_dialog_back = 0xCED3EC;   // "globals.dialog_back"
constexpr u32 kText_globals_dialog_marketplace_pc = 0xCF1C1C;   // "globals.dialog_marketplace_pc"
constexpr u32 kText_globals_dialog_no = 0xCED46C;   // "globals.dialog_no"
constexpr u32 kText_globals_dialog_yes = 0xCED480;   // "globals.dialog_yes"
constexpr u32 kText_globals_marketplace_pc = 0xCF1C3C;   // "globals.marketplace_pc"
constexpr u32 kText_globals_no = 0xCED4E4;   // "globals.no"
constexpr u32 kText_globals_yes = 0xCED4F0;   // "globals.yes"
constexpr u32 kText_ingame_multi_gameclosed_xbox = 0xCE7A08;   // "ingame.multi_gameclosed_xbox"
constexpr u32 kText_ingame_multi_kicked = 0xCE797C;   // "ingame.multi_kicked"
constexpr u32 kText_x = 0xCF1BF4;   // "@/]"
inline s32& g_E08898 = global<s32>(0xE08898);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<FrontEndScreen>& g_E1930C = global<Ref<FrontEndScreen>>(0xE1930C);
inline s32& g_E198C4 = global<s32>(0xE198C4);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline Ref<Object_19>& g_F8A2FC = global<Ref<Object_19>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline GuiWidget* function_A4D446(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<GuiWidget*>(0xA4D446, 0, {a1, a2, a3, a4, a5}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, 0xA9AC70, self, {a1}); }
inline s32 GuiListbox_ClearItems(Word self) { return call<s32>(0xA9BF90, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiManager_ResetScreens(Word self) { return call<s32>(0xAA0F70, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline float* GuiWidget_GetSize(Word self) { return call<float*>(0xAA6740, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalX(Word self, Word a1) { return call<s32>(0xAA78D0, self, {a1}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SubmitUtf16(Word self, Word a1) { return call<s32>(0xAB6AB0, self, {a1}); }
inline s32 TextContext_ClearGlyphChildren(Word self) { return callVia<s32>(k3_00AB80C0, 0xAB80C0, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 STL_inst(Word self) { return call<s32>(0x425E50, self); }
inline Object_11* NativeString_Concat(Word self, Word a1, Word a2) { return call<Object_11*>(0x4261A0, self, {a1, a2}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, 0x436430, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return call<s32>(0x4C5E60, self, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline u8* Game_TogglePauseMenu(Word self) { return callVia<u8*>(k3_004DB030, 0x4DB030, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, 0x531030, self, {a1}); }
inline s32 TextContext_SetGlyphReference(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00531130, 0x531130, self, {a1, a2, a3}); }
inline s32 WideString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_005CF570, 0x5CF570, self, {a1, a2}); }
inline s32 MultiErrorScreen_Dismiss() { return callVia<s32>(k3_005D2010, 0x5D2010, 0); }
inline s32 MultiErrorScreen_LayoutButtons(Word self) { return callVia<s32>(k3_005D20A0, 0x5D20A0, self); }
inline s32 MultiErrorScreen_ShowMessage(Word self) { return call<s32>(0x5D24F0, self); }
inline GuiWidget* Session_SetMode(Word self, Word a1) { return call<GuiWidget*>(0x76FAD0, self, {a1}); }
}
}
