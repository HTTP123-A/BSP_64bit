// xplanes60c7d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes60c7d0e_types.h"

namespace game::xplanes60c7d0e {
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen = game::exe::vtable::HudPlaneSpawnScreen;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen_ = game::exe::vtable::HudPlaneSpawnObserver;   // table of functions
constexpr u32 kText_GUI_plane_spawn = game::exe::var::text::GUI_plane_spawn;   // "GUI_plane_spawn"
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(game::exe::var::view);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline AirOps* Matrix_Copy4x4X87(Word self, Word a1) { return callVia<AirOps*>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline Object_18* GameTuning_GetSingleton(Word self) { return callVia<Object_18*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 HudScreenSlot40_Destruct(Word self) { return callVia<s32>(k3_0060C650, game::exe::fn::hud::BSP_HudScreenSlot40_Destruct, self); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return callVia<s32>(k3_00647300, game::exe::fn::unit::show, self, {a1}); }
inline s32 InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<s32>(game::exe::fn::inGameHudRoot::forceSelectUnit, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 HudWarningScreen_ShowWait(Word self) { return callVia<s32>(k3_00681E90, game::exe::fn::hud::BSP_HudWarningScreen_ShowWait, self); }
inline s32 HudWarningScreen_HideWait(Word self) { return callVia<s32>(k3_00681EC0, game::exe::fn::hud::BSP_HudWarningScreen_HideWait, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline AirOps* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<AirOps*>(k3_006BCD20, game::exe::fn::planes::airBaseOf, self, edx_); }
inline bool Plane_IsLocalInputEnabled(Word self) { return callVia<bool>(k3_007BB9A0, game::exe::fn::planes::BSP_Plane_IsLocalInputEnabled, self); }
}
}
