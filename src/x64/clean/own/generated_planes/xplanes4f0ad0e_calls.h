// xplanes4f0ad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes4f0ad0e_types.h"

namespace game::xplanes4f0ad0e {
constexpr u32 kTable_AirfieldCamera = game::exe::var::rdata::rdata_CEC1F8;   // table of functions
constexpr u32 kTable_AirfieldCamera_ = game::exe::var::rdata::rdata_CEC1DC;   // table of functions
constexpr u32 kTable_AirfieldCamera__ = game::exe::var::rdata::rdata_CEC1D4;   // table of functions
constexpr u32 kTable_AirfieldCamera___ = game::exe::var::rdata::rdata_CEC1BC;   // table of functions
constexpr u32 kTable_PlaneChaseCamera = game::exe::var::rdata::rdata_CF421C;   // table of functions
constexpr u32 kTable_PlaneChaseCamera_ = game::exe::var::rdata::rdata_CF4214;   // table of functions
constexpr u32 kTable_PlaneChaseCamera__ = game::exe::var::rdata::rdata_CF41FC;   // table of functions
constexpr u32 kText_PR = game::exe::var::text::PR;   // "PR`"
constexpr u32 kText_PlanePilot = game::exe::var::text::PlanePilot;   // "PlanePilot"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
namespace exe {
inline PlaneSquadronTickableEntity* operator_new(Word a1) { return call<PlaneSquadronTickableEntity*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 CameraMover_ConstructBase(Word self) { return callVia<s32>(k3_00432750, game::exe::fn::camera::BSP_CameraMover_ConstructBase, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 Game_SetCameraNearPlane(Word self, Word a1) { return callVia<s32>(k3_004B4940, game::exe::fn::planes::BSP_Game_SetCameraNearPlane, self, {a1}); }
inline Object_14* InputManager_GetSingleton(Word self) { return callVia<Object_14*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 FrameJobPool_GetSingleton(Word self) { return callVia<s32>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
inline float InputManager_GetActionHoldTime(Word a1) { return callFloatVia(k3_004C5070, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, 0, {a1}); }
inline s32 SceneUnit_ApplyCommandProperty(Word self, Word edx_) { return callRegistersVia<s32>(k3_004E6B30, game::exe::fn::other::BSP_SceneUnit_ApplyCommandProperty, self, edx_); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004F03C0, game::exe::fn::models::BSP_SceneUnit_DeferHierarchyToProperties, self, edx_, {a1}); }
inline s32 HudPlaneScreen_GetPayloadFrame(Word self) { return callVia<s32>(k3_00604C80, game::exe::fn::weapons::BSP_HudPlaneScreen_GetPayloadFrame, self); }
inline bool InGameInterface_IsScreen8CShown(Word self) { return callVia<bool>(k3_0068A120, game::exe::fn::units::isScreen8C, self); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 Plane_SetPilotCommandBlock(Word self, Word a1) { return callVia<s32>(k3_007B8C90, game::exe::fn::planes::BSP_Plane_SetPilotCommandBlock, self, {a1}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, self); }
inline SceneUnit* PlaneSquadronTickableEntity_Construct(Word self, Word a1) { return callVia<SceneUnit*>(k3_007F2C60, game::exe::fn::planes::makeSquadron, self, {a1}); }
inline Object_5* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_5*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
