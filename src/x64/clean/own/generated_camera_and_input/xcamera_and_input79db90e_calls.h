// xcamera_and_input79db90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input79db90e_types.h"

namespace game::xcamera_and_input79db90e {
constexpr u32 kTable_CameraModifier = 0xD04414;   // table of functions
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kTable_GameCameraModifier = 0xD04CC0;   // table of functions
constexpr u32 kTable_GoAroundModifier = 0xD04C8C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_MaxHorzAngle = 0xCEB6F4;   // "MaxHorzAngle"
constexpr u32 kText_MaxVertAngle = 0xCEB6D4;   // "MaxVertAngle"
constexpr u32 kText_MinHorzAngle = 0xCEB704;   // "MinHorzAngle"
constexpr u32 kText_MinVertAngle = 0xCEB6E4;   // "MinVertAngle"
constexpr u32 kText_mov_cam_pos = 0xD04D00;   // "; mov.cam.pos.: ["
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
constexpr u32 kText_x = 0xD04D14;   // "]\n				"
constexpr u32 kText_x_ = 0xD04CF8;   // ""] = "
constexpr u32 kText_x__ = 0xD04CF4;   // "[""
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline Object_19* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Object_19*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 MovCam_ShowDumpMessage(Word self, Word a1) { return callVia<s32>(k3_005CBA50, 0x5CBA50, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(0x5CD640, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 VehicleCameraArray_At(Word self, Word ebx_, Word a1) { return callWith<s32>(0x5CD820, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return call<s32>(0x605070, self); }
inline String* NativeString_ConcatFloat(Word self, Word a1, Word a2) { return callVia<String*>(k3_006AF2B0, 0x6AF2B0, self, {a1, a2}); }
inline bool MovCam_AngleWindowContains(Word self, Word a1, Word a2) { return callVia<bool>(k3_0078E2B0, 0x78E2B0, self, {a1, a2}); }
inline s32 Camera_DirectionAngleDelta(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00794750, 0x794750, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_14* function_796930(Word a1, Word a2, Word a3) { return call<Object_14*>(0x796930, 0, {a1, a2, a3}); }
inline s32 MovieCameraLog_Append(Word a1, Word a2) { return call<s32>(0x7996C0, 0, {a1, a2}); }
inline s32 STL_EntityObserverVector_Tidy(Word self) { return call<s32>(0x79D2D0, self); }
inline s32 function_79DE40(Word self, Word a1) { return call<s32>(0x79DE40, self, {a1}); }
inline Object_35* function_79EC60(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_35*>(0x79EC60, self, {a1, a2, a3, a4}); }
inline Object_15* MovCam_GetVehicleCameraPose(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_15*>(k3_0079F710, 0x79F710, self, {a1, a2, a3, a4}); }
inline s32 ModifierCurve_PushBack(Word self, Word a1) { return call<s32>(0x7A0A30, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
