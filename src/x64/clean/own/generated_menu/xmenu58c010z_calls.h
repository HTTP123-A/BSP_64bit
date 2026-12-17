// xmenu58c010z_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu58c010z_types.h"

namespace game::xmenu58c010z {
constexpr u32 kFunction_MainMenu_RemoveFileStoreFile = game::exe::fn::files::BSP_MainMenu_RemoveFileStoreFile;
constexpr u32 kText_Icon = game::exe::var::text::Icon;   // "_Icon"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_continue = game::exe::var::text::globals_continue;   // "globals.continue"
constexpr u32 kText_mission_mapflag = game::exe::var::text::mission_mapflag;   // "mission_mapflag_"
constexpr u32 kText_mission_mappoint = game::exe::var::text::mission_mappoint;   // "mission_mappoint_"
constexpr u32 kText_sound_messages = game::exe::var::text::sound_messages;   // "sound/messages/"
constexpr u32 kText_streamed_dialogs = game::exe::var::text::streamed_dialogs;   // "/streamed_dialogs/"
inline s32& g_E08874 = global<s32>(game::exe::var::menu::menuState);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E194D8 = global<s32>(game::exe::var::data::selectedCampaign);
inline s32& g_E194DC = global<s32>(game::exe::var::data::selectedMission);
inline Ref<Object_6>& g_E198AC = global<Ref<Object_6>>(game::exe::var::menus::main);
namespace exe {
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline Object_14* GuiWidget_GetSize(Word self) { return callVia<Object_14*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AAE320, game::exe::fn::hud::BSP_GuiMovie_SetSource, self, {a1, a2}); }
inline s32 GuiMovie_Start(Word self) { return callVia<s32>(k3_00AB0EB0, game::exe::fn::guiMovie::start, self); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool FileStore_RequestFile(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BE7CD0, game::exe::fn::files::BSP_FileStore_RequestFile, self, {a1, a2}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, game::exe::fn::menu::fileStore, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return callVia<s32>(k3_004215D0, game::exe::fn::effect::appendMuzzle, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, game::exe::fn::menu::files, self); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline Object_9* function_580650() { return callVia<Object_9*>(k3_00580650, game::exe::fn::menu::fn_580650, 0); }
inline Object_5* MainMenu_GetSelectedMission() { return callVia<Object_5*>(k3_005806A0, game::exe::fn::script::BSP_MainMenu_GetSelectedMission, 0); }
inline s32 MainMenu_ClearObjectiveRows(Word self) { return callVia<s32>(k3_00583E50, game::exe::fn::mainMenu::clearObjectiveRows, self); }
inline bool MissionRecord_IsCompleted(Word self) { return callVia<bool>(k3_005C2F70, game::exe::fn::script::BSP_MissionRecord_IsCompleted, self); }
inline s32 MissionTreeScreen_MissionIndexOf(Word self, Word a1) { return callVia<s32>(k3_005C3850, game::exe::fn::script::BSP_MissionTreeScreen_MissionIndexOf, self, {a1}); }
inline s32 MissionTreeScreen_GetSelectedMission(Word self) { return callVia<s32>(k3_005C3870, game::exe::fn::script::BSP_MissionTreeScreen_GetSelectedMission, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline s32 GameSettings_GetVoiceLanguageName(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sound::BSP_GameSettings_GetVoiceLanguageName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
