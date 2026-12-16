// xplanes4f0ad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes4f0ad0e_types.h"

namespace game::xplanes4f0ad0e {
constexpr u32 kTable_AirfieldCamera = 0xCEC1F8;   // table of functions
constexpr u32 kTable_AirfieldCamera_ = 0xCEC1DC;   // table of functions
constexpr u32 kTable_AirfieldCamera__ = 0xCEC1D4;   // table of functions
constexpr u32 kTable_AirfieldCamera___ = 0xCEC1BC;   // table of functions
constexpr u32 kTable_PlaneChaseCamera = 0xCF421C;   // table of functions
constexpr u32 kTable_PlaneChaseCamera_ = 0xCF4214;   // table of functions
constexpr u32 kTable_PlaneChaseCamera__ = 0xCF41FC;   // table of functions
constexpr u32 kText_PR = 0xCF4238;   // "PR`"
constexpr u32 kText_PlanePilot = 0xCF436C;   // "PlanePilot"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
namespace exe {
inline PlaneSquadronTickableEntity* operator_new(Word a1) { return call<PlaneSquadronTickableEntity*>(0xBF55BE, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 CameraMover_ConstructBase(Word self) { return call<s32>(0x432750, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Game_SetCameraNearPlane(Word self, Word a1) { return callVia<s32>(k3_004B4940, 0x4B4940, self, {a1}); }
inline Object_14* InputManager_GetSingleton(Word self) { return call<Object_14*>(0x4BEC00, self); }
inline s32 FrameJobPool_GetSingleton(Word self) { return call<s32>(0x4C1130, self); }
inline float InputManager_GetActionHoldTime(Word a1) { return callFloatVia(k3_004C5070, 0x4C5070, 0, {a1}); }
inline s32 SceneUnit_ApplyCommandProperty(Word self, Word edx_) { return callRegistersVia<s32>(k3_004E6B30, 0x4E6B30, self, edx_); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4F03C0, self, edx_, {a1}); }
inline s32 HudPlaneScreen_GetPayloadFrame(Word self) { return callVia<s32>(k3_00604C80, 0x604C80, self); }
inline bool InGameInterface_IsScreen8CShown(Word self) { return call<bool>(0x68A120, self); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline s32 Plane_SetPilotCommandBlock(Word self, Word a1) { return callVia<s32>(k3_007B8C90, 0x7B8C90, self, {a1}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, 0x7C4810, self); }
inline SceneUnit* PlaneSquadronTickableEntity_Construct(Word self, Word a1) { return callVia<SceneUnit*>(k3_007F2C60, 0x7F2C60, self, {a1}); }
inline Object_5* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_5*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
