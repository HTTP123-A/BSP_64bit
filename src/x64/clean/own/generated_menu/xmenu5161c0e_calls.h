// xmenu5161c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5161c0e_types.h"

namespace game::xmenu5161c0e {
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_P_Q = 0xCEC398;   // "P}Q"
constexpr u32 kText__0_Q = 0xCEC39C;   // "0}Q"
constexpr u32 kText__99999 = 0xCEC170;   // "99999"
constexpr u32 kText_frame_flag_Icon = 0xCEC3F0;   // "frame_flag_Icon"
constexpr u32 kText_ingame_pilotai = 0xCEC744;   // "ingame.pilotai"
constexpr u32 kText_ingame_pilotplayer = 0xCEC754;   // "ingame.pilotplayer"
constexpr u32 kText_role_Text = 0xCEC768;   // "role_Text"
constexpr u32 kText_szarnyas_FrameBox = 0xCEC3C4;   // "szarnyas_FrameBox"
constexpr u32 kText_title_Text = 0xCEC3D8;   // "title_Text"
inline s32* const table_E08500 = &global<s32>(0xE08500);
inline s32* const table_E08604 = &global<s32>(0xE08604);
inline s32* const table_E0862C = &global<s32>(0xE0862C);
inline Ref<FrontEndFrame>& g_E08654 = global<Ref<FrontEndFrame>>(0xE08654);
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline s32& g_E18D80 = global<s32>(0xE18D80);
inline s32& g_E18D84 = global<s32>(0xE18D84);
inline s32& g_E18D88 = global<s32>(0xE18D88);
inline s32& g_E18D8C = global<s32>(0xE18D8C);
inline Ref<Object_8>& g_E198AC = global<Ref<Object_8>>(0xE198AC);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
namespace exe {
inline Object_13* STL_inst(Word self, Word a1) { return call<Object_13*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline Object_7* function_A9CA00(Word self) { return call<Object_7*>(0xA9CA00, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline Object_19* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<Object_19*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_30* GuiWidget_GetSize(Word self) { return call<Object_30*>(0xAA6740, self); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline Object_27* FrontEndFrame_GetOrCreate(Word self) { return callVia<Object_27*>(k3_004C1AC0, 0x4C1AC0, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline bool TacticalLibraryScreen_IsEntryUnlocked(Word self) { return call<bool>(0x4FC9D0, self); }
inline s32 TacticalLibraryScreen_FindRowById(Word self, Word a1) { return callVia<s32>(k3_004FCB30, 0x4FCB30, self, {a1}); }
inline s32 TacticalLibraryScreen_PlayEntryMovie(Word self, Word ebx_) { return callWith<s32>(0x4FF580, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEnd_ShowDifficultySelect(Word self) { return callVia<s32>(k3_004FF6F0, 0x4FF6F0, self); }
inline s32 TacticalLibraryScreen_SwitchView(Word self, Word ebx_) { return callWith<s32>(0x514C20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_OpenOrderOfBattleView(Word self) { return call<s32>(0x514FB0, self); }
inline s32 TacticalLibraryScreen_Back(Word self, Word ebx_) { return callWith<s32>(0x515E00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TacticalLibraryScreen_StepCarousel(Word self, Word ebx_, Word a1) { return callWith<s32>(0x516010, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 TacticalLibraryScreen_ApplyNoseArt(Word self) { return call<s32>(0x5161C0, self); }
inline s32 HudPilotScreen_PulseAttachedKind25(Word self) { return call<s32>(0x519020, self); }
inline s32 HudPilotScreen_UpdateBinocularView(Word a1) { return call<s32>(0x5191B0, 0, {a1}); }
inline s32 PlanePilotView_BuildPlayerCommand(Word self, Word a1) { return call<s32>(0x519520, self, {a1}); }
inline s32 HudWeaponGroupScreen_Update(Word self) { return call<s32>(0x5484F0, self); }
inline s32 HudMarkersScreen_SetViewCentre(Word self, Word a1, Word a2) { return call<s32>(0x637620, self, {a1, a2}); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return callVia<s32>(k3_00647300, 0x647300, self, {a1}); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, 0x683A40, self); }
inline bool Plane_IsLocalInputEnabled(Word self) { return call<bool>(0x7BB9A0, self); }
inline s32 Session_SendMessageE3(Word a1) { return callVia<s32>(k3_007F8690, 0x7F8690, 0, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
}
}
