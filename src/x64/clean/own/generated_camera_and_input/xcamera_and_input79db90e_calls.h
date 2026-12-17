// xcamera_and_input79db90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input79db90e_types.h"

namespace game::xcamera_and_input79db90e {
constexpr u32 kTable_CameraModifier = game::exe::var::rdata::rdata_D04414;   // table of functions
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_GameCameraModifier = game::exe::var::rdata::rdata_D04CC0;   // table of functions
constexpr u32 kTable_GoAroundModifier = game::exe::var::rdata::rdata_D04C8C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_MaxHorzAngle = game::exe::var::text::MaxHorzAngle;   // "MaxHorzAngle"
constexpr u32 kText_MaxVertAngle = game::exe::var::text::MaxVertAngle;   // "MaxVertAngle"
constexpr u32 kText_MinHorzAngle = game::exe::var::text::MinHorzAngle;   // "MinHorzAngle"
constexpr u32 kText_MinVertAngle = game::exe::var::text::MinVertAngle;   // "MinVertAngle"
constexpr u32 kText_mov_cam_pos = game::exe::var::text::mov_cam_pos;   // "; mov.cam.pos.: ["
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D04D14;   // "]\n				"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D04CF8;   // ""] = "
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_D04CF4;   // "[""
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline Object_19* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 MovCam_ShowDumpMessage(Word self, Word a1) { return callVia<s32>(k3_005CBA50, game::exe::fn::other::BSP_MovCam_ShowDumpMessage, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_VehicleCameraArray_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 VehicleCameraArray_At(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_VehicleCameraArray_At, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return callVia<s32>(k3_00605070, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, self); }
inline String* NativeString_ConcatFloat(Word self, Word a1, Word a2) { return callVia<String*>(k3_006AF2B0, game::exe::fn::other::BSP_NativeString_ConcatFloat, self, {a1, a2}); }
inline bool MovCam_AngleWindowContains(Word self, Word a1, Word a2) { return callVia<bool>(k3_0078E2B0, game::exe::fn::other::BSP_MovCam_AngleWindowContains, self, {a1, a2}); }
inline s32 Camera_DirectionAngleDelta(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00794750, game::exe::fn::camera::directionAngleDelta, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_14* function_796930(Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_00796930, game::exe::fn::camera_and_input::fn_796930, 0, {a1, a2, a3}); }
inline s32 MovieCameraLog_Append(Word a1, Word a2) { return callVia<s32>(k3_007996C0, game::exe::fn::camera::BSP_MovieCameraLog_Append, 0, {a1, a2}); }
inline s32 STL_EntityObserverVector_Tidy(Word self) { return callVia<s32>(k3_0079D2D0, game::exe::fn::other::STL_EntityObserverVector_Tidy_0079d2d0, self); }
inline s32 function_79DE40(Word self, Word a1) { return callVia<s32>(k3_0079DE40, game::exe::fn::other::fn_79DE40, self, {a1}); }
inline Object_35* function_79EC60(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_35*>(k3_0079EC60, game::exe::fn::other::fn_79EC60, self, {a1, a2, a3, a4}); }
inline Object_15* MovCam_GetVehicleCameraPose(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_15*>(k3_0079F710, game::exe::fn::camera::BSP_MovCam_GetVehicleCameraPose, self, {a1, a2, a3, a4}); }
inline s32 ModifierCurve_PushBack(Word self, Word a1) { return callVia<s32>(k3_007A0A30, game::exe::fn::other::BSP_ModifierCurve_PushBack, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
