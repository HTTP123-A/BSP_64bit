// xmission4c5e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4c5e00e_types.h"

namespace game::xmission4c5e00e {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_CE7514;   // table of functions
constexpr u32 kTable_GameRecord = game::exe::var::rdata::rdata_CE78FC;   // table of functions
constexpr u32 kText_GGame_OnInitTitle = game::exe::var::text::GGame_OnInitTitle;   // "GGame::OnInitTitle"
constexpr u32 kText_M = game::exe::var::rdata::rdata_CE78BC;   // " &M"
constexpr u32 kText_ingame_multi_highlatency = game::exe::var::text::ingame_multi_highlatency;   // "ingame.multi_highlatency"
constexpr u32 kText_interface_textures_allbutingame_ats = game::exe::var::text::interface_textures_allbutingame_ats;   // "interface/textures/allbutingame.ats"
constexpr u32 kText_universe_Library = game::exe::var::text::universe_Library;   // "universe\Library\"
inline Ref<PropTreeLibrary>& g_E18678 = global<Ref<PropTreeLibrary>>(game::exe::var::data::data_E18678);
inline Ref<Object_21>& g_E1867C = global<Ref<Object_21>>(game::exe::var::data::data_E1867C);
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(game::exe::var::theGame);
inline Ref<FrontEndScreen>& g_E18D48 = global<Ref<FrontEndScreen>>(game::exe::var::moviePlayer);
inline s32& g_E198B0 = global<s32>(game::exe::var::data::data_E198B0);
inline Ref<Object_8>& g_E198BC = global<Ref<Object_8>>(game::exe::var::menu::destroyAttractValue);
inline Ref<Object_10>& g_E198C8 = global<Ref<Object_10>>(game::exe::var::menu::title);
inline u8& g_E198CC = global<u8>(game::exe::var::data::data_E198CC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
namespace exe {
inline s32 SquadronFreeAttackTargets_Load(Word self) { return callVia<s32>(k3_009F89F0, game::exe::fn::ai::BSP_SquadronFreeAttackTargets_Load, self); }
inline s32 XenonSystemManager_ResetSignInState(Word self) { return callVia<s32>(k3_00A40020, game::exe::fn::other::BSP_XenonSystemManager_ResetSignInState, self); }
inline s32 TextureAtlas_Load(Word self, Word a1) { return callVia<s32>(k3_00AF0060, game::exe::fn::scene::loadAtlas, self, {a1}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline FrontEndFrame* FrontEndFrame_GetOrCreate(Word self) { return callVia<FrontEndFrame*>(k3_004C1AC0, game::exe::fn::menu::frameOwner, self); }
inline s32 function_4CEA30(Word self, Word a1) { return callVia<s32>(k3_004CEA30, game::exe::fn::other::fn_4CEA30, self, {a1}); }
inline s32 function_4CEAD0(Word a1, Word a2) { return callVia<s32>(k3_004CEAD0, game::exe::fn::mission::fn_4CEAD0, 0, {a1, a2}); }
inline Object_18* function_4D0E10(Word a1, Word a2, Word a3) { return callVia<Object_18*>(k3_004D0E10, game::exe::fn::mission::fn_4D0E10, 0, {a1, a2, a3}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 FrontEndFrame_SelectLayoutSet(Word self, Word a1, Word a2) { return callVia<s32>(k3_00518250, game::exe::fn::app::BSP_FrontEndFrame_SelectLayoutSet, self, {a1, a2}); }
inline bool Game_IsSignInStateValid() { return callVia<bool>(k3_0067C8F0, game::exe::fn::other::BSP_Game_IsSignInStateValid, 0); }
inline s32 Game_RebindPrimaryInput() { return callVia<s32>(k3_0067C970, game::exe::fn::camera::BSP_Game_RebindPrimaryInput, 0); }
inline Object_8* AttractScreen_Construct(Word self) { return callVia<Object_8*>(k3_00689D90, game::exe::fn::other::BSP_AttractScreen_Construct, self); }
inline Object_10* TitleScreen_Construct(Word self) { return callVia<Object_10*>(k3_0068D760, game::exe::fn::other::BSP_TitleScreen_Construct, self); }
inline s32 TitleScreen_Skip() { return callVia<s32>(k3_0068D8A0, game::exe::fn::other::BSP_TitleScreen_Skip, 0); }
inline s32 NarrativeList_PushFrontUnlessSame(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007349C0, game::exe::fn::narrativeList::pushFrontUnlessSame, self, {a1, a2, a3}); }
inline s32 PlayerProfile_ResetToDefaults(Word self) { return callVia<s32>(k3_007FDB20, game::exe::fn::files::BSP_PlayerProfile_ResetToDefaults, self); }
inline PropTreeLibrary* PropertyTreeLibrary_ConstructAtStorage(Word self) { return callVia<PropTreeLibrary*>(k3_008F5670, game::exe::fn::other::BSP_PropertyTreeLibrary_ConstructAtStorage, self); }
inline s32 PropTreeLibrary_LoadFolder(Word self, Word a1) { return callVia<s32>(k3_008F7100, game::exe::fn::other::BSP_PropTreeLibrary_LoadFolder, self, {a1}); }
inline s32 MissionPlayerRecords_Reset(Word self) { return callVia<s32>(k3_00916980, game::exe::fn::missionPlayerRecords::reset, self); }
}
}
