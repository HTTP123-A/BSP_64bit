// xmission4c5e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4c5e00e_types.h"

namespace game::xmission4c5e00e {
constexpr u32 kTable_CG = 0xCE7514;   // table of functions
constexpr u32 kTable_GameRecord = 0xCE78FC;   // table of functions
constexpr u32 kText_GGame_OnInitTitle = 0xCE7680;   // "GGame::OnInitTitle"
constexpr u32 kText_M = 0xCE78BC;   // " &M"
constexpr u32 kText_ingame_multi_highlatency = 0xCE76B8;   // "ingame.multi_highlatency"
constexpr u32 kText_interface_textures_allbutingame_ats = 0xCE765C;   // "interface/textures/allbutingame.ats"
constexpr u32 kText_universe_Library = 0xCE78E0;   // "universe\Library\"
inline Ref<PropTreeLibrary>& g_E18678 = global<Ref<PropTreeLibrary>>(0xE18678);
inline Ref<Object_21>& g_E1867C = global<Ref<Object_21>>(0xE1867C);
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(0xE188A8);
inline Ref<FrontEndScreen>& g_E18D48 = global<Ref<FrontEndScreen>>(0xE18D48);
inline s32& g_E198B0 = global<s32>(0xE198B0);
inline Ref<Object_8>& g_E198BC = global<Ref<Object_8>>(0xE198BC);
inline Ref<Object_10>& g_E198C8 = global<Ref<Object_10>>(0xE198C8);
inline u8& g_E198CC = global<u8>(0xE198CC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
namespace exe {
inline s32 SquadronFreeAttackTargets_Load(Word self) { return call<s32>(0x9F89F0, self); }
inline s32 XenonSystemManager_ResetSignInState(Word self) { return callVia<s32>(k3_00A40020, 0xA40020, self); }
inline s32 TextureAtlas_Load(Word self, Word a1) { return call<s32>(0xAF0060, self, {a1}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, 0xBDCB30, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline FrontEndFrame* FrontEndFrame_GetOrCreate(Word self) { return callVia<FrontEndFrame*>(k3_004C1AC0, 0x4C1AC0, self); }
inline s32 function_4CEA30(Word self, Word a1) { return call<s32>(0x4CEA30, self, {a1}); }
inline s32 function_4CEAD0(Word a1, Word a2) { return callVia<s32>(k3_004CEAD0, 0x4CEAD0, 0, {a1, a2}); }
inline Object_18* function_4D0E10(Word a1, Word a2, Word a3) { return callVia<Object_18*>(k3_004D0E10, 0x4D0E10, 0, {a1, a2, a3}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 FrontEndFrame_SelectLayoutSet(Word self, Word a1, Word a2) { return call<s32>(0x518250, self, {a1, a2}); }
inline bool Game_IsSignInStateValid() { return callVia<bool>(k3_0067C8F0, 0x67C8F0, 0); }
inline s32 Game_RebindPrimaryInput() { return call<s32>(0x67C970, 0); }
inline Object_8* AttractScreen_Construct(Word self) { return callVia<Object_8*>(k3_00689D90, 0x689D90, self); }
inline Object_10* TitleScreen_Construct(Word self) { return call<Object_10*>(0x68D760, self); }
inline s32 TitleScreen_Skip() { return call<s32>(0x68D8A0, 0); }
inline s32 NarrativeList_PushFrontUnlessSame(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007349C0, 0x7349C0, self, {a1, a2, a3}); }
inline s32 PlayerProfile_ResetToDefaults(Word self) { return callVia<s32>(k3_007FDB20, 0x7FDB20, self); }
inline PropTreeLibrary* PropertyTreeLibrary_ConstructAtStorage(Word self) { return callVia<PropTreeLibrary*>(k3_008F5670, 0x8F5670, self); }
inline s32 PropTreeLibrary_LoadFolder(Word self, Word a1) { return call<s32>(0x8F7100, self, {a1}); }
inline s32 MissionPlayerRecords_Reset(Word self) { return callVia<s32>(k3_00916980, 0x916980, self); }
}
}
