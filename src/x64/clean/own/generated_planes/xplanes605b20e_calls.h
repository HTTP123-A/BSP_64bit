// xplanes605b20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes605b20e_types.h"

namespace game::xplanes605b20e {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_HudPlaneScreen = game::exe::var::rdata::rdata_CF4544;   // table of functions
constexpr u32 kTable_PlaneCockpitCamera = game::exe::var::rdata::rdata_CF4410;   // table of functions
constexpr u32 kTable_PlaneCockpitCamera_ = game::exe::var::rdata::rdata_CF43F4;   // table of functions
constexpr u32 kTable_PlaneCockpitCamera__ = game::exe::var::rdata::rdata_CF43EC;   // table of functions
constexpr u32 kTable_PlaneCockpitCamera___ = game::exe::var::rdata::rdata_CF43D4;   // table of functions
constexpr u32 kText_PlaneRumble = game::exe::var::text::PlaneRumble;   // "PlaneRumble"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline Object_21* GuiWidget_GetLocalPosition(Word self) { return callVia<Object_21*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline PlaneChaseCamera* operator_new(Word a1) { return call<PlaneChaseCamera*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CameraMover_DestructBase(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::camera::BSP_CameraMover_DestructBase, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Camera_SetAngles(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042AA00, game::exe::fn::camera::BSP_Camera_SetAngles, self, {a1, a2, a3}); }
inline s32 PlaneChaseCamera_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042AAF0, game::exe::fn::planes::BSP_PlaneChaseCamera_SetTarget, self, {a1}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline Vec3* Camera_GetEyeOffset(Word self, Word a1) { return callVia<Vec3*>(k3_0042CD00, game::exe::fn::camera::BSP_Camera_GetEyeOffset, self, {a1}); }
inline s32 PlaneCockpitCamera_SetPlane(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042E030, game::exe::fn::planes::BSP_PlaneCockpitCamera_SetPlane, self, {a1, a2, a3}); }
inline Object_14* GameTuning_GetSingleton(Word self) { return callVia<Object_14*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 CameraMover_ConstructBase(Word self) { return callVia<s32>(k3_00432750, game::exe::fn::camera::BSP_CameraMover_ConstructBase, self); }
inline s32 Game_SetCameraNearPlane(Word self, Word a1) { return callVia<s32>(k3_004B4940, game::exe::fn::planes::BSP_Game_SetCameraNearPlane, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 Game_SetViewFov(Word self, Word a1, Word a2) { return callVia<s32>(k3_004DC940, game::exe::fn::session::setUnitView, self, {a1, a2}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline BSP* PlaneChaseCamera_Construct(Word self) { return callVia<BSP*>(k3_00605130, game::exe::fn::planes::BSP_PlaneChaseCamera_Construct, self); }
inline PlaneCockpitCamera* PlaneCockpitCamera_Construct(Word self) { return callVia<PlaneCockpitCamera*>(k3_006065D0, game::exe::fn::planes::BSP_PlaneCockpitCamera_Construct, self); }
inline s32 PlaneCockpitCamera_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_00606880, game::exe::fn::planes::BSP_PlaneCockpitCamera_ScalarDeletingDtor, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Ref<Object_17>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_17>*>(k3_00871BA0, game::exe::fn::other::BSP_EffectHandle_AcquireByName, self, edx_, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
}
