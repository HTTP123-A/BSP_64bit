// xmenu683380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu683380e_types.h"

namespace game::xmenu683380e {
constexpr u32 kFunction_LogoSequence_OnMovieComplete = game::exe::fn::other::BSP_LogoSequence_OnMovieComplete;
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kText_GVMainMenu = game::exe::var::text::GVMainMenu;   // "GVMainMenu"
constexpr u32 kText_Ph = game::exe::var::text::Ph;   // "@Ph"
constexpr u32 kText_def = game::exe::var::text::def;   // ".def"
constexpr u32 kText_globals = game::exe::var::text::globals;   // "globals"
constexpr u32 kText_sound_music_creditsfinal_fsb = game::exe::var::text::sound_music_creditsfinal_fsb;   // "sound/music/creditsfinal.fsb"
constexpr u32 kText_sound_music_titlescreen_fsb = game::exe::var::text::sound_music_titlescreen_fsb;   // "sound/music/titlescreen.fsb"
inline s32& g_E08874 = global<s32>(game::exe::var::menu::menuState);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MoviePlayer>& g_E18D48 = global<Ref<MoviePlayer>>(game::exe::var::moviePlayer);
inline u8& g_E19894 = global<u8>(game::exe::var::data::locked);
inline Ref<MainMenu>& g_E198AC = global<Ref<MainMenu>>(game::exe::var::menus::main);
inline s32& g_E198B0 = global<s32>(game::exe::var::data::data_E198B0);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(game::exe::var::mission::translator);
inline Ref<Object_40>& g_1090AB0 = global<Ref<Object_40>>(game::exe::var::timer);
namespace exe {
inline s32 Localization_ReloadTables(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::localization::reloadTables, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, game::exe::fn::localization::registerTableName, self, {a1}); }
inline s32 GuiManager_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00AA0E00, game::exe::fn::guiManager::setEnabled, self, {a1}); }
inline Object_6* GuiWidget_GetSize(Word self) { return callVia<Object_6*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_StringBuilder_AppendCString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline s32 FileBlockScope_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0AE0, game::exe::fn::other::BSP_FileBlockScope_Construct, self, {a1, a2}); }
inline s32 FileStore_CacheFromVFS(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE7AB0, game::exe::fn::files::BSP_FileStore_CacheFromVFS, self, {a1, a2}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, game::exe::fn::menu::fileStore, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, game::exe::fn::other::BSP_StringBuilder_Destroy, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, game::exe::fn::other::BSP_StringBuilder_Construct, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return callVia<s32>(k3_004BEF00, game::exe::fn::other::BSP_InterfaceRequest_Construct, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 Game_OnInitOnce(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::app::BSP_Game_OnInitOnce, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 MoviePlayer_SetCompletion(Word self, Word a1) { return callVia<s32>(k3_004F8970, game::exe::fn::mission::whenFilmEnds, self, {a1}); }
inline s32 MoviePlayer_Play(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004F8A20, game::exe::fn::mission::playFilm, self, {a1, a2, a3, a4}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, game::exe::fn::menu::files, self); }
inline Object_38* TacticalLibraryScreen_Construct(Word self) { return callVia<Object_38*>(k3_005098B0, game::exe::fn::other::BSP_TacticalLibraryScreen_Construct, self); }
inline Object_32* BriefingScreen_Construct(Word self) { return callVia<Object_32*>(k3_0051E4D0, game::exe::fn::other::BSP_BriefingScreen_Construct, self); }
inline Object_34* CreditsScreen_Construct(Word self) { return callVia<Object_34*>(k3_0052FCE0, game::exe::fn::other::BSP_CreditsScreen_Construct, self); }
inline Object_36* LeaderboardsScreen_Construct(Word self) { return callVia<Object_36*>(k3_00563370, game::exe::fn::other::BSP_LeaderboardsScreen_Construct, self); }
inline s32 LoadingScreen_ReportProgress(Word a1) { return callVia<s32>(k3_0057BEC0, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, 0, {a1}); }
inline Object_26* MainMenuScreen_Construct(Word self) { return callVia<Object_26*>(k3_005902E0, game::exe::fn::hud::BSP_MainMenuScreen_Construct, self); }
inline Object_28* MissionTreeScreen_Construct(Word self) { return callVia<Object_28*>(k3_005CA880, game::exe::fn::script::BSP_MissionTreeScreen_Construct, self); }
inline Object_30* RewardsScreen_Construct(Word self) { return callVia<Object_30*>(k3_00626630, game::exe::fn::other::BSP_RewardsScreen_Construct, self); }
inline s32 GuiScroller_SyncThumbPosition(Word self) { return callVia<s32>(k3_00683440, game::exe::fn::hud::BSP_GuiScroller_SyncThumbPosition, self); }
inline bool FrontEndManager_ApplyInterfaceRequest(Word self, Word a1, Word a2) { return callVia<bool>(k3_00684600, game::exe::fn::other::BSP_FrontEndManager_ApplyInterfaceRequest, self, {a1, a2}); }
inline s32 function_684C40(Word self, Word a1, Word a2) { return callVia<s32>(k3_00684C40, game::exe::fn::other::fn_684C40, self, {a1, a2}); }
inline s32 MainMenu_RegisterLocalisationTables() { return callVia<s32>(k3_00686240, game::exe::fn::hud::BSP_MainMenu_RegisterLocalisationTables, 0); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
}
}
