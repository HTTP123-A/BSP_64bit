// xmenu580820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu580820e_types.h"

namespace game::xmenu580820e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_FE_main_multiplayer_title = game::exe::var::text::FE_main_multiplayer_title;   // "FE.main_multiplayer_title"
constexpr u32 kText_FE_multi_cablelost_live = game::exe::var::text::FE_multi_cablelost_live;   // "FE.multi_cablelost_live"
constexpr u32 kText_GUITestSpeech = game::exe::var::text::GUITestSpeech;   // "GUITestSpeech"
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
constexpr u32 kText_bik = game::exe::var::text::bik;   // ".bik"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_select = game::exe::var::text::globals_select;   // "globals.select"
constexpr u32 kText_movies_FE_bg_0 = game::exe::var::text::movies_FE_bg_0;   // "movies\FE_bg_0"
constexpr u32 kText_movies_midwaytheme_bik = game::exe::var::text::movies_midwaytheme_bik;   // "movies/midwaytheme.bik"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32* const table_E08820 = &global<s32>(game::exe::var::data::data_E08820);
inline Ref<u8>& g_E08874 = global<Ref<u8>>(game::exe::var::menu::menuState);
inline s32& g_E08878 = global<s32>(game::exe::var::data::shownSession);
inline Ref<MoviePlayer>& g_E18D48 = global<Ref<MoviePlayer>>(game::exe::var::moviePlayer);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E194CC = global<s32>(game::exe::var::data::rowOfPage2);
inline s32& g_E194DC = global<s32>(game::exe::var::data::selectedMission);
inline s32& g_E1950C = global<s32>(game::exe::var::data::data_E1950C);
inline u8& g_E19510 = global<u8>(game::exe::var::data::data_E19510);
inline Ref<Object_33>& g_E198AC = global<Ref<Object_33>>(game::exe::var::menus::main);
inline Ref<Object_27>& g_E198B4 = global<Ref<Object_27>>(game::exe::var::menus::network);
inline Ref<Object_44>& g_F8A2FC = global<Ref<Object_44>>(game::exe::var::networkSession);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, game::exe::fn::mission::findSoundClass, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, game::exe::fn::sound::BSP_SoundManager_FindTypeByName, self, {a1}); }
inline Ref<Object_35>* SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Ref<Object_35>*>(k3_00A7E490, game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, self, {a1, a2, a3, a4, a5}); }
inline Ref<Object_14>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return callVia<Ref<Object_14>*>(k3_00A83FD0, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, self, {a1, a2}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CF30, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline Object_7* GuiWidget_GetSize(Word self) { return callVia<Object_7*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiText*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiMovie_Stop(Word self, Word eax_) { return callWith<s32>(game::exe::fn::menu::stopMovie, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AAE320, game::exe::fn::hud::BSP_GuiMovie_SetSource, self, {a1, a2}); }
inline s32 GuiMovie_Start(Word self) { return callVia<s32>(k3_00AB0EB0, game::exe::fn::guiMovie::start, self); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiWidget_FitRelativeToSource(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00AC0820, game::exe::fn::menu::fitHighlight, self, edx_, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_Vector12_MoveForward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00419330, game::exe::fn::other::STL_Vector12_MoveForward_00419330, 0, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool MoviePlayer_IsNamedClipPlaying(Word self, Word a1) { return callVia<bool>(k3_004F8BA0, game::exe::fn::other::BSP_MoviePlayer_IsNamedClipPlaying, self, {a1}); }
inline s32 FrontEndFrame_SetFlag(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::app::BSP_FrontEndFrame_SetFlag, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MultiMainMenu_ResetFlags(Word self) { return callVia<s32>(k3_005EA7F0, game::exe::fn::hud::BSP_MultiMainMenu_ResetFlags, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_EndThumbDrag(Word self) { return callVia<s32>(k3_00683320, game::exe::fn::hud::BSP_GuiScroller_EndThumbDrag, self); }
inline s32 GuiScroller_RecaptureBasePositions(Word self) { return callVia<s32>(k3_006833F0, game::exe::fn::screen::recaptureScroller, self); }
}
}
