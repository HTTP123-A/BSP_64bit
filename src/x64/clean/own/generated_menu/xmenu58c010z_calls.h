// xmenu58c010z_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu58c010z_types.h"

namespace game::xmenu58c010z {
constexpr u32 kFunction_MainMenu_RemoveFileStoreFile = 0x588460;
constexpr u32 kText_Icon = 0xCED1BC;   // "_Icon"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_continue = 0xCEB460;   // "globals.continue"
constexpr u32 kText_mission_mapflag = 0xCEFB90;   // "mission_mapflag_"
constexpr u32 kText_mission_mappoint = 0xCEFBA4;   // "mission_mappoint_"
constexpr u32 kText_sound_messages = 0xCEFBB8;   // "sound/messages/"
constexpr u32 kText_streamed_dialogs = 0xCEFBC8;   // "/streamed_dialogs/"
inline s32& g_E08874 = global<s32>(0xE08874);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E194D8 = global<s32>(0xE194D8);
inline s32& g_E194DC = global<s32>(0xE194DC);
inline Ref<Object_6>& g_E198AC = global<Ref<Object_6>>(0xE198AC);
namespace exe {
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline Object_14* GuiWidget_GetSize(Word self) { return call<Object_14*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return call<s32>(0xAAE320, self, {a1, a2}); }
inline s32 GuiMovie_Start(Word self) { return callVia<s32>(k3_00AB0EB0, 0xAB0EB0, self); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool FileStore_RequestFile(Word self, Word a1, Word a2) { return call<bool>(0xBE7CD0, self, {a1, a2}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, 0xBE80B0, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, 0x4FC150, self); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline Object_9* function_580650() { return callVia<Object_9*>(k3_00580650, 0x580650, 0); }
inline Object_5* MainMenu_GetSelectedMission() { return call<Object_5*>(0x5806A0, 0); }
inline s32 MainMenu_ClearObjectiveRows(Word self) { return call<s32>(0x583E50, self); }
inline bool MissionRecord_IsCompleted(Word self) { return call<bool>(0x5C2F70, self); }
inline s32 MissionTreeScreen_MissionIndexOf(Word self, Word a1) { return call<s32>(0x5C3850, self, {a1}); }
inline s32 MissionTreeScreen_GetSelectedMission(Word self) { return callVia<s32>(k3_005C3870, 0x5C3870, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline s32 GameSettings_GetVoiceLanguageName(Word self, Word ebx_) { return callWith<s32>(0x8D57A0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
