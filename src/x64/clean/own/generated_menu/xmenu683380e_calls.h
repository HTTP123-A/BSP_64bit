// xmenu683380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu683380e_types.h"

namespace game::xmenu683380e {
constexpr u32 kFunction_LogoSequence_OnMovieComplete = 0x685060;
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kText_GVMainMenu = 0xCF77C0;   // "GVMainMenu"
constexpr u32 kText_Ph = 0xCF76D0;   // "@Ph"
constexpr u32 kText_def = 0xCF779C;   // ".def"
constexpr u32 kText_globals = 0xCF7774;   // "globals"
constexpr u32 kText_sound_music_creditsfinal_fsb = 0xCF777C;   // "sound/music/creditsfinal.fsb"
constexpr u32 kText_sound_music_titlescreen_fsb = 0xCF77A4;   // "sound/music/titlescreen.fsb"
inline s32& g_E08874 = global<s32>(0xE08874);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MoviePlayer>& g_E18D48 = global<Ref<MoviePlayer>>(0xE18D48);
inline u8& g_E19894 = global<u8>(0xE19894);
inline Ref<MainMenu>& g_E198AC = global<Ref<MainMenu>>(0xE198AC);
inline s32& g_E198B0 = global<s32>(0xE198B0);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(0xF8BC4C);
inline Ref<Object_40>& g_1090AB0 = global<Ref<Object_40>>(0x1090AB0);
namespace exe {
inline s32 Localization_ReloadTables(Word self, Word ebx_, Word a1) { return callWith<s32>(0xAA06D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, 0xAA0D30, self, {a1}); }
inline s32 GuiManager_SetEnabled(Word self, Word a1) { return call<s32>(0xAA0E00, self, {a1}); }
inline Object_6* GuiWidget_GetSize(Word self) { return call<Object_6*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<s32>(0xBD1A60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, 0xBDCB30, self); }
inline s32 FileBlockScope_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0AE0, 0xBE0AE0, self, {a1, a2}); }
inline s32 FileStore_CacheFromVFS(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE7AB0, 0xBE7AB0, self, {a1, a2}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, 0xBE80B0, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, 0x425F80, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, 0x426500, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return call<s32>(0x4BEF00, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 Game_OnInitOnce(Word self, Word ebx_, Word a1) { return callWith<s32>(0x4DD5B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 MoviePlayer_SetCompletion(Word self, Word a1) { return call<s32>(0x4F8970, self, {a1}); }
inline s32 MoviePlayer_Play(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004F8A20, 0x4F8A20, self, {a1, a2, a3, a4}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, 0x4FC150, self); }
inline Object_38* TacticalLibraryScreen_Construct(Word self) { return callVia<Object_38*>(k3_005098B0, 0x5098B0, self); }
inline Object_32* BriefingScreen_Construct(Word self) { return call<Object_32*>(0x51E4D0, self); }
inline Object_34* CreditsScreen_Construct(Word self) { return callVia<Object_34*>(k3_0052FCE0, 0x52FCE0, self); }
inline Object_36* LeaderboardsScreen_Construct(Word self) { return callVia<Object_36*>(k3_00563370, 0x563370, self); }
inline s32 LoadingScreen_ReportProgress(Word a1) { return callVia<s32>(k3_0057BEC0, 0x57BEC0, 0, {a1}); }
inline Object_26* MainMenuScreen_Construct(Word self) { return callVia<Object_26*>(k3_005902E0, 0x5902E0, self); }
inline Object_28* MissionTreeScreen_Construct(Word self) { return call<Object_28*>(0x5CA880, self); }
inline Object_30* RewardsScreen_Construct(Word self) { return callVia<Object_30*>(k3_00626630, 0x626630, self); }
inline s32 GuiScroller_SyncThumbPosition(Word self) { return callVia<s32>(k3_00683440, 0x683440, self); }
inline bool FrontEndManager_ApplyInterfaceRequest(Word self, Word a1, Word a2) { return callVia<bool>(k3_00684600, 0x684600, self, {a1, a2}); }
inline s32 function_684C40(Word self, Word a1, Word a2) { return call<s32>(0x684C40, self, {a1, a2}); }
inline s32 MainMenu_RegisterLocalisationTables() { return call<s32>(0x686240, 0); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
