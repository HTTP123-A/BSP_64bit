// xcamera_and_input7a6b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input7a6b90e_types.h"

namespace game::xcamera_and_input7a6b90e {
constexpr u32 kTable_MovCam = game::exe::var::rdata::movCamReceivePathPointsVtable;   // table of functions
constexpr u32 kText_parent = game::exe::var::text::parent;   // "parent"
constexpr u32 kText_pos = game::exe::var::text::pos;   // "pos"
constexpr u32 kText_rotRefEntity = game::exe::var::text::rotRefEntity;   // "rotRefEntity"
constexpr u32 kText_rotRefPosL = game::exe::var::text::rotRefPosL;   // "rotRefPosL"
constexpr u32 kText_rotRefPosW = game::exe::var::text::rotRefPosW;   // "rotRefPosW"
constexpr u32 kText_rotRefRotL = game::exe::var::text::rotRefRotL;   // "rotRefRotL"
constexpr u32 kText_rotRefRotW = game::exe::var::text::rotRefRotW;   // "rotRefRotW"
constexpr u32 kText_speed = game::exe::var::text::speed;   // "speed"
constexpr u32 kText_sustainAfter = game::exe::var::text::sustainAfter;   // "sustainAfter"
constexpr u32 kText_sustainBefore = game::exe::var::text::sustainBefore;   // "sustainBefore"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 MovCam_SetLinearSpeedLimit(Word self, Word a1) { return callVia<s32>(k3_005CB9F0, game::exe::fn::other::BSP_MovCam_SetLinearSpeedLimit, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_VehicleCameraArray_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_33* VehicleCameraArray_At(Word self, Word ebx_, Word a1) { return callWith<Object_33*>(game::exe::fn::camera::BSP_VehicleCameraArray_At, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline Object_13* MovCam_GetPathPointPair(Word self, Word a1, Word a2) { return callVia<Object_13*>(k3_0078FC60, game::exe::fn::other::BSP_MovCam_GetPathPointPair, self, {a1, a2}); }
inline s32 Recon_OwnContactIndexOf(Word self, Word a1) { return callVia<s32>(k3_00793610, game::exe::fn::other::BSP_Recon_OwnContactIndexOf, self, {a1}); }
inline s32 Recon_EnemyContactIndexOf(Word self, Word a1) { return callVia<s32>(k3_00793670, game::exe::fn::other::BSP_Recon_EnemyContactIndexOf, self, {a1}); }
inline s32 Recon_NeutralContactIndexOf(Word self, Word a1) { return callVia<s32>(k3_007936D0, game::exe::fn::other::BSP_Recon_NeutralContactIndexOf, self, {a1}); }
inline Object_8* CameraRef_ConstructPoint(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00793920, game::exe::fn::camera::BSP_CameraRef_ConstructPoint, self, {a1, a2}); }
inline Object_9* CameraRef_ConstructRadius(Word self, Word a1, Word a2) { return callVia<Object_9*>(k3_007939B0, game::exe::fn::camera::BSP_CameraRef_ConstructRadius, self, {a1, a2}); }
inline Vec3* CameraRef_Resolve(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00793AC0, game::exe::fn::camera::BSP_CameraRef_Resolve, self, {a1, a2}); }
inline s32 MovCam_SetLookTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00797070, game::exe::fn::ai::BSP_MovCam_SetLookTarget, self, {a1, a2}); }
inline s32 MovCam_ClearPathRecords(Word self) { return callVia<s32>(k3_0079C830, game::exe::fn::other::BSP_MovCam_ClearPathRecords, self); }
inline s32 function_79EB10(Word self, Word a1, Word a2) { return callVia<s32>(k3_0079EB10, game::exe::fn::other::fn_79EB10, self, {a1, a2}); }
inline s32 MovCam_GetVehicleCameraPose(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0079F710, game::exe::fn::camera::BSP_MovCam_GetVehicleCameraPose, self, {a1, a2, a3, a4}); }
inline s32 MovCam_EnterMode(Word self, Word a1) { return callVia<s32>(k3_007A5110, game::exe::fn::other::BSP_MovCam_EnterMode, self, {a1}); }
inline s32 MovCam_BeginPathWalk(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007A5A00, game::exe::fn::other::BSP_MovCam_BeginPathWalk, self, {a1, a2, a3, a4, a5}); }
inline s32 MovCam_EnterVehicleCamera(Word self, Word a1) { return callVia<s32>(k3_007A6710, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera, self, {a1}); }
inline s32 MovCam_SetTarget(Word self, Word a1) { return callVia<s32>(k3_007A6910, game::exe::fn::ai::BSP_MovCam_SetTarget, self, {a1}); }
inline Object_12* PathObject_GetEntity(Word self) { return callVia<Object_12*>(k3_007ACA30, game::exe::fn::other::BSP_PathObject_GetEntity, self); }
inline Object_11* function_7AD070(Word self, Word a1) { return callVia<Object_11*>(k3_007AD070, game::exe::fn::camera_and_input::fn_7AD070, self, {a1}); }
inline Vec3* ScenePath_PointToWorldCached(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_007AF740, game::exe::fn::other::BSP_ScenePath_PointToWorldCached, self, {a1, a2}); }
inline Vec3* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline s32 ObjectHandle_FromLuaTable(Word self) { return callVia<s32>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
}
}
