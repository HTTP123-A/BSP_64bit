// xmenu5f7050e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5f7050e_types.h"

namespace game::xmenu5f7050e {
constexpr u32 kFunction_5EF4F0 = 0x5EF4F0;
constexpr u32 kFunction_PromptResult_OptionsApply = 0x5F6FB0;
constexpr u32 kFunction_PromptResult_OptionsDefaults = 0x5EFCB0;
constexpr u32 kFunction_PromptResult_OptionsDefaults_ = 0x5EFCD0;
constexpr u32 kFunction_PromptResult_VideoConfirm = 0x5F6FE0;
constexpr u32 kText_FE_clantag_verto = 0xCF3B68;   // "FE.clantag_verto"
constexpr u32 kText_FE_opt_vid_res_confirm = 0xCF3B10;   // "FE.opt_vid_res_confirm"
constexpr u32 kText_FE_xbox_xsm_dlcchanged = 0xCF3B28;   // "FE_xbox.xsm_dlcchanged"
constexpr u32 kText_FE_xbox_xsm_saveconfirm = 0xCF3908;   // "FE_xbox.xsm_saveconfirm"
constexpr u32 kText_ResolutionRevertTimer = 0xCF3AF8;   // "ResolutionRevertTimer"
constexpr u32 kText_arrow_left_Icon = 0xCEB278;   // "arrow_left_Icon"
constexpr u32 kText_attackmove = 0xCECCA8;   // "attackmove"
constexpr u32 kText_fe_clantag_chars = 0xCF3B54;   // "fe.clantag_chars"
constexpr u32 kText_fe_clantag_filter = 0xCF3B40;   // "fe.clantag_filter"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<PlaneSquadron>& g_E188D8 = global<Ref<PlaneSquadron>>(0xE188D8);
inline s32& g_E19650 = global<s32>(0xE19650);
inline Ref<FrontEndScreen>& g_E19698 = global<Ref<FrontEndScreen>>(0xE19698);
inline Ref<Object_8>& g_E198AC = global<Ref<Object_8>>(0xE198AC);
inline Ref<FrontEndManager>& g_E198B8 = global<Ref<FrontEndManager>>(0xE198B8);
inline Ref<Object_27>& g_E198C4 = global<Ref<Object_27>>(0xE198C4);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline float& g_F876A4 = global<float>(0xF876A4);
inline s32& g_F88984 = global<s32>(0xF88984);
inline u8& g_F8899E = global<u8>(0xF8899E);
inline s32& g_F889F8 = global<s32>(0xF889F8);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline float& g_F88C28 = global<float>(0xF88C28);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline s32& g_F8D394 = global<s32>(0xF8D394);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 function_A4D416(Word a1) { return call<s32>(0xA4D416, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return call<s32>(0xA4D42E, 0, {a1, a2, a3}); }
inline s32 function_A4D46A(Word a1) { return call<s32>(0xA4D46A, 0, {a1}); }
inline s32 SoundStream_SetGain(Word self, Word a1) { return callVia<s32>(k3_00A864F0, 0xA864F0, self, {a1}); }
inline s32 SoundStream_Update(Word self, Word a1) { return call<s32>(0xA874D0, self, {a1}); }
inline s32 GuiListbox_SelectRow(Word self, Word a1) { return call<s32>(0xA9C740, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_GetSelectedData(Word self) { return call<s32>(0xA9C990, self); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return call<s32>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline FrontEnd* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<FrontEnd*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 STL_inst(Word self) { return call<s32>(0x425E50, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(0x436630, self, {a1}); }
inline s32 FrontEndScreen_MarkVisibleAndRefresh(Word self) { return call<s32>(0x4B6E30, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline u8 FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<u8>(0x4D92B0, self, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 ControlLayoutScreen_SetPayload(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x527C80, self, {a1, a2, a3, a4}); }
inline s32 NativeString_ConstructByte(Word self, Word a1) { return callVia<s32>(k3_00531030, 0x531030, self, {a1}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline bool MainMenu_CheckAccountGate(Word self) { return callVia<bool>(k3_00585810, 0x585810, self); }
inline bool MainMenu_CheckConnectionGate(Word ebx_) { return callWith<bool>(0x585B40, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 function_59BEB0(Word self) { return call<s32>(0x59BEB0, self); }
inline bool Utf16Char_SanitizeForName(Word a1) { return call<bool>(0x5EF500, 0, {a1}); }
inline s32 OptionsScreen_ResetLanguageState(Word self) { return callVia<s32>(k3_005EF550, 0x5EF550, self); }
inline s32 OptionsScreen_ResetToDefaults(Word self) { return callVia<s32>(k3_005EFAB0, 0x5EFAB0, self); }
inline s32 OptionsScreen_LeaveToMainMenu(Word self) { return callVia<s32>(k3_005F0A80, 0x5F0A80, self); }
inline s32 OptionsScreen_RefreshContentRows(Word self) { return call<s32>(0x5F2D20, self); }
inline s32 OptionsScreen_RefreshVideoRows(Word self) { return call<s32>(0x5F2F20, self); }
inline s32 OptionsScreen_RefreshControlRows(Word self, Word ebx_) { return callWith<s32>(0x5F34D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_BuildContentPage(Word self) { return call<s32>(0x5F3B50, self); }
inline s32 OptionsScreen_BuildControlPage(Word self, Word ebx_) { return callWith<s32>(0x5F40F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_BuildVideoPage(Word self, Word edi_) { return callWith<s32>(0x5F41E0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 OptionsScreen_AdjustFocusedValue(Word self, Word a1) { return call<s32>(0x5F42D0, self, {a1}); }
inline s32 OptionsScreen_RefreshGameRows(Word self, Word ebx_) { return callWith<s32>(0x5F4C90, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_RefreshAudioRows(Word self) { return call<s32>(0x5F4FA0, self); }
inline s32 OptionsScreen_BuildGamePage(Word self, Word ebx_) { return callWith<s32>(0x5F58F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_BuildAudioPage(Word self) { return call<s32>(0x5F59F0, self); }
inline s32 OptionsScreen_ReturnToList(Word self, Word ebx_, Word edi_) { return callWith<s32>(0x5F5E60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 OptionsScreen_CommitSettings(Word self) { return call<s32>(0x5F65C0, self); }
inline s32 OptionsScreen_ConfirmChanges(Word self, Word ebx_, Word a1) { return callWith<s32>(0x5F7050, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool Unit_DirectorFlagsAllow(Word self, Word edx_) { return callRegistersVia<bool>(k3_0071C060, 0x71C060, self, edx_); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, 0x778890, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline bool PlaneSquadron_LeaderIsUncommittedKamikaze(Word self) { return callVia<bool>(k3_007EDA90, 0x7EDA90, self); }
inline s32 Settings_ResetGameDefaults(Word self) { return callVia<s32>(k3_008D41C0, 0x8D41C0, self); }
inline s32 Settings_ResetAudioDefaults(Word self) { return callVia<s32>(k3_008D41F0, 0x8D41F0, self); }
inline s32 Settings_ResetVideoDefaults(Word self, Word a1, Word a2) { return callVia<s32>(k3_008D4520, 0x8D4520, self, {a1, a2}); }
inline s32 Settings_ResetControlDefaults(Word self) { return callVia<s32>(k3_008D4820, 0x8D4820, self); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(0x8D5B50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
