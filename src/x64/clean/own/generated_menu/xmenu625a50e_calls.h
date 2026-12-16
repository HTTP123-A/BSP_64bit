// xmenu625a50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu625a50e_types.h"

namespace game::xmenu625a50e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_HudSceneInitScreen = 0xCF569C;   // table of functions
constexpr u32 kTable_HudSceneInitScreen_ = 0xCF5684;   // table of functions
constexpr u32 kTable_RewardsScreen = 0xCF50CC;   // table of functions
constexpr u32 kTable_RewardsScreen_ = 0xCF5098;   // table of functions
constexpr u32 kText_A_Text = 0xCF4F10;   // "A_Text"
constexpr u32 kText_B_Text = 0xCF5220;   // "B_Text"
constexpr u32 kText_FE_pc_init_enter = 0xCF5228;   // "FE_pc.init_enter"
constexpr u32 kText_FE_pc_init_start = 0xCF56EC;   // "FE_pc.init_start"
constexpr u32 kText_FE_scoring_rank_text = 0xCF51E4;   // "FE.scoring_rank_text"
constexpr u32 kText_FE_scoring_unlock_text = 0xCF5208;   // "FE.scoring_unlock_text"
constexpr u32 kText_Pgb = 0xCF50B8;   // "Pgb"
constexpr u32 kText_bg_Group = 0xCEF2D0;   // "bg_Group"
constexpr u32 kText_frameFlag_Icon = 0xCEF2B0;   // "frameFlag_Icon"
constexpr u32 kText_globals_continue = 0xCEB460;   // "globals.continue"
constexpr u32 kText_hint_Text = 0xCEF2F4;   // "hint_Text"
constexpr u32 kText_info_Text = 0xCED834;   // "info_Text"
constexpr u32 kText_ingame_init_waitothers = 0xCF56D4;   // "ingame.init_waitothers"
constexpr u32 kText_loadingLogo_FrameBox = 0xCEF298;   // "loadingLogo_FrameBox"
constexpr u32 kText_rank_Icon = 0xCEEE30;   // "rank_Icon"
constexpr u32 kText_rank_Text = 0xCEE964;   // "rank_Text"
constexpr u32 kText_title_Text = 0xCEC3D8;   // "title_Text"
constexpr u32 kText_unit_Icon = 0xCF51FC;   // "unit_Icon"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline u32& g_E0877C = global<u32>(0xE0877C);
inline s32& g_E08784 = global<s32>(0xE08784);
inline s32& g_E08788 = global<s32>(0xE08788);
inline u8& g_E08798 = global<u8>(0xE08798);
inline Ref<void>* const table_E08940 = &global<Ref<void>>(0xE08940);
inline s32* const table_E08E00 = &global<s32>(0xE08E00);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<FrontEndScreen>& g_E19698 = global<Ref<FrontEndScreen>>(0xE19698);
inline Ref<Object_30>& g_E198AC = global<Ref<Object_30>>(0xE198AC);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline Ref<Object_41>& g_F8A2FC = global<Ref<Object_41>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return call<s32>(0xA4D440, 0, {a1, a2, a3}); }
inline s32 function_A4D470(Word a1, Word a2, Word a3) { return call<s32>(0xA4D470, 0, {a1, a2, a3}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline Object_37* GuiWidget_GetSize(Word self) { return call<Object_37*>(0xAA6740, self); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<s32>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline u32 NativeString_Assign(Word self, Word a1) { return callVia<u32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return call<bool>(0x427190, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 IconAtlas_ApplyById(Word self, Word a1, Word a2) { return callVia<s32>(k3_004FB150, 0x4FB150, self, {a1, a2}); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return call<s32>(0x4FBD20, self); }
inline u8 SessionFilter_ReadRankSetting(Word self) { return callVia<u8>(k3_00574050, 0x574050, self); }
inline u64 function_61D710(Word self) { callVia<u32>(k3_0061D710, 0x61D710, self); return bothWords(); }
inline bool RewardsScreen_IsSelectedEntryFlagged(Word self) { return callVia<bool>(k3_0061D8B0, 0x61D8B0, self); }
inline s32 RewardsScreen_ReleaseSoundHandles(Word self) { return callVia<s32>(k3_0061EC00, 0x61EC00, self); }
inline s32 RewardsScoreRow_DestroyStrings(Word self) { return call<s32>(0x61F2C0, self); }
inline s32 ProfileBonusRecord_DestroyStrings(Word self) { return callVia<s32>(k3_0061F630, 0x61F630, self); }
inline s32 RewardsScreen_StepPage(Word self, Word a1) { return callVia<s32>(k3_00622E30, 0x622E30, self, {a1}); }
inline ProfileBonusRecord* STL_Copy_Record1C(Word a1, Word a2, Word a3) { return call<ProfileBonusRecord*>(0x623050, 0, {a1, a2, a3}); }
inline Object_6* function_6230B0(Word a1, Word a2, Word a3) { return callVia<Object_6*>(k3_006230B0, 0x6230B0, 0, {a1, a2, a3}); }
inline s32 function_6243C0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x6243C0, self, edx_, {a1, a2}); }
inline s32 function_625980(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00625980, 0x625980, self, {a1, a2, a3, a4, a5}); }
inline s32 function_625A00(Word self) { return callVia<s32>(k3_00625A00, 0x625A00, self); }
inline Object_8* function_625E40(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_8*>(k3_00625E40, 0x625E40, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x626040, self, {a1, a2, a3, a4}); }
inline s32 function_627820(Word self, Word a1) { return call<s32>(0x627820, self, {a1}); }
inline s32 function_6278D0(Word self, Word a1) { return call<s32>(0x6278D0, self, {a1}); }
inline s32 RewardsScreen_Continue(Word self) { return callVia<s32>(k3_0062B110, 0x62B110, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, 0x683610, self); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, 0x683A40, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline bool ScoreTable_IsBadgeEarned(Word a1, Word a2) { return call<bool>(0x90C000, 0, {a1, a2}); }
}
}
