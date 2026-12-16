// xships519340e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships519340e_types.h"

namespace game::xships519340e {
constexpr u32 kText_GUI_cross_gunstate = 0xCEDDE0;   // "GUI_cross_gunstate"
constexpr u32 kText_GUI_cross_ship = 0xCEDDD0;   // "GUI_cross_ship"
inline float& g_E08CAC = global<float>(0xE08CAC);
inline Ref<Object_8>& g_E188D8 = global<Ref<Object_8>>(0xE188D8);
inline float& g_E197E8 = global<float>(0xE197E8);
inline float& g_E197F0 = global<float>(0xE197F0);
inline float& g_E197F4 = global<float>(0xE197F4);
inline float& g_E197F8 = global<float>(0xE197F8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 HudObserverSet_Construct(Word self, Word a1, Word a2) { return call<s32>(0x43DF90, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 HudWeaponGroupScreen_HideSlotWidgets(Word self) { return call<s32>(0x5452F0, self); }
inline s32 HudWeaponGroupScreen_Suspend(Word self) { return call<s32>(0x545360, self); }
inline s32 HudShipScreen45_ApplyUnit(Word self) { return call<s32>(0x64AE20, self); }
inline s32 InGameInterface_LeaveUnitRequestLevel(Word self) { return callVia<s32>(k3_0068AB30, 0x68AB30, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, 0x68AB80, self, {a1, a2}); }
inline s32 WarningManager_DispatchRepairChannel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00983C10, 0x983C10, self, {a1, a2}); }
}
}
