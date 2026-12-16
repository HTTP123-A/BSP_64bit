// xmenu580820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu580820e_types.h"

namespace game::xmenu580820e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_FE_main_multiplayer_title = 0xCEF814;   // "FE.main_multiplayer_title"
constexpr u32 kText_FE_multi_cablelost_live = 0xCE7990;   // "FE.multi_cablelost_live"
constexpr u32 kText_GUITestSpeech = 0xCEF890;   // "GUITestSpeech"
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
constexpr u32 kText_bik = 0xCEC130;   // ".bik"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_select = 0xCEB3EC;   // "globals.select"
constexpr u32 kText_movies_FE_bg_0 = 0xCEF7C0;   // "movies\FE_bg_0"
constexpr u32 kText_movies_midwaytheme_bik = 0xCEF7D0;   // "movies/midwaytheme.bik"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32* const table_E08820 = &global<s32>(0xE08820);
inline Ref<u8>& g_E08874 = global<Ref<u8>>(0xE08874);
inline s32& g_E08878 = global<s32>(0xE08878);
inline Ref<MoviePlayer>& g_E18D48 = global<Ref<MoviePlayer>>(0xE18D48);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E194CC = global<s32>(0xE194CC);
inline s32& g_E194DC = global<s32>(0xE194DC);
inline s32& g_E1950C = global<s32>(0xE1950C);
inline u8& g_E19510 = global<u8>(0xE19510);
inline Ref<Object_33>& g_E198AC = global<Ref<Object_33>>(0xE198AC);
inline Ref<Object_27>& g_E198B4 = global<Ref<Object_27>>(0xE198B4);
inline Ref<Object_44>& g_F8A2FC = global<Ref<Object_44>>(0xF8A2FC);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, 0xA7ACF0, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, 0xA7B0A0, self, {a1}); }
inline Ref<Object_35>* SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Ref<Object_35>*>(0xA7E490, self, {a1, a2, a3, a4, a5}); }
inline Ref<Object_14>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<Ref<Object_14>*>(0xA83FD0, self, {a1, a2}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return call<s32>(0xA9CF30, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline Object_7* GuiWidget_GetSize(Word self) { return call<Object_7*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiText*>(0xAAB4C0, self, {a1}); }
inline s32 GuiMovie_Stop(Word self, Word eax_) { return callWith<s32>(0xAAC870, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return call<s32>(0xAAE320, self, {a1, a2}); }
inline s32 GuiMovie_Start(Word self) { return callVia<s32>(k3_00AB0EB0, 0xAB0EB0, self); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiWidget_FitRelativeToSource(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xAC0820, self, edx_, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_Vector12_MoveForward(Word a1, Word a2, Word a3) { return call<s32>(0x419330, 0, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool MoviePlayer_IsNamedClipPlaying(Word self, Word a1) { return call<bool>(0x4F8BA0, self, {a1}); }
inline s32 FrontEndFrame_SetFlag(Word self, Word ebx_) { return callWith<s32>(0x518B90, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MultiMainMenu_ResetFlags(Word self) { return call<s32>(0x5EA7F0, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_EndThumbDrag(Word self) { return callVia<s32>(k3_00683320, 0x683320, self); }
inline s32 GuiScroller_RecaptureBasePositions(Word self) { return callVia<s32>(k3_006833F0, 0x6833F0, self); }
}
}
