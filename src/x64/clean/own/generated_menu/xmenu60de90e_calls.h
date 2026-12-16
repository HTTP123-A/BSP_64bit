// xmenu60de90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu60de90e_types.h"

namespace game::xmenu60de90e {
constexpr u32 kFunction_HudScoringScreen_ListboxInputFilter = 0x60DBC0;
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_Connection_Group = 0xCEF170;   // "Connection_Group"
constexpr u32 kText_GUI_scoring = 0xCF4B58;   // "GUI_scoring"
constexpr u32 kText_Header_Group = 0xCF4B48;   // "Header_Group"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_Player_Group = 0xCF4B38;   // "Player_Group"
constexpr u32 kText_Player_point_Text = 0xCF4B24;   // "Player_point_Text"
constexpr u32 kText_USN_Icon = 0xCF4B0C;   // "USN_Icon"
constexpr u32 kText_USN_point_Text = 0xCF4AFC;   // "USN_point_Text"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_showgamercard = 0xCEEB80;   // "globals.showgamercard"
constexpr u32 kText_mic_Icon = 0xCF4B18;   // "mic_Icon"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline Ref<Object_27>& g_E198C4 = global<Ref<Object_27>>(0xE198C4);
inline Ref<Object_47>& g_F8A2FC = global<Ref<Object_47>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, 0xA3EAD0, self); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return call<s32>(0xA4D440, 0, {a1, a2, a3}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, 0xA9AC70, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_36* GuiWidget_GetSize(Word self) { return call<Object_36*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiWidget_SetAlphaRecursive(Word self, Word a1) { return call<s32>(0xAA8610, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_4* STL_inst(Word self) { return call<Object_4*>(0x425E50, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline bool XenonSystemManager_IsSignedIntoLive(Word self) { return callVia<bool>(k3_004B44F0, 0x4B44F0, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 HudScoringScreen_Close(Word self) { return callVia<s32>(k3_0060DD10, 0x60DD10, self); }
inline s32 HudScoringScreen_HidePingIcons(Word a1) { return call<s32>(0x60EF50, 0, {a1}); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, 0x65E870, 0, {a1, a2}); }
inline bool VoiceMuteTable_IsMutedOneWay(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00778740, 0x778740, self, {a1, a2, a3, a4}); }
inline bool PlayerRecord_IsTalking(Word self) { return call<bool>(0x7F74B0, self); }
}
}
