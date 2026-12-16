// xcamera_and_input7a6b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input7a6b90e_types.h"

namespace game::xcamera_and_input7a6b90e {
constexpr u32 kTable_MovCam = 0xD043D8;   // table of functions
constexpr u32 kText_parent = 0xD04E38;   // "parent"
constexpr u32 kText_pos = 0xCF8FA4;   // "pos"
constexpr u32 kText_rotRefEntity = 0xD04FB4;   // "rotRefEntity"
constexpr u32 kText_rotRefPosL = 0xD04F9C;   // "rotRefPosL"
constexpr u32 kText_rotRefPosW = 0xD04FA8;   // "rotRefPosW"
constexpr u32 kText_rotRefRotL = 0xD04F84;   // "rotRefRotL"
constexpr u32 kText_rotRefRotW = 0xD04F90;   // "rotRefRotW"
constexpr u32 kText_speed = 0xCE6748;   // "speed"
constexpr u32 kText_sustainAfter = 0xD04F64;   // "sustainAfter"
constexpr u32 kText_sustainBefore = 0xD04F74;   // "sustainBefore"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(0xE188A8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 MovCam_SetLinearSpeedLimit(Word self, Word a1) { return callVia<s32>(k3_005CB9F0, 0x5CB9F0, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(0x5CD640, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_33* VehicleCameraArray_At(Word self, Word ebx_, Word a1) { return callWith<Object_33*>(0x5CD820, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline Object_13* MovCam_GetPathPointPair(Word self, Word a1, Word a2) { return callVia<Object_13*>(k3_0078FC60, 0x78FC60, self, {a1, a2}); }
inline s32 Recon_OwnContactIndexOf(Word self, Word a1) { return callVia<s32>(k3_00793610, 0x793610, self, {a1}); }
inline s32 Recon_EnemyContactIndexOf(Word self, Word a1) { return callVia<s32>(k3_00793670, 0x793670, self, {a1}); }
inline s32 Recon_NeutralContactIndexOf(Word self, Word a1) { return callVia<s32>(k3_007936D0, 0x7936D0, self, {a1}); }
inline Object_8* CameraRef_ConstructPoint(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00793920, 0x793920, self, {a1, a2}); }
inline Object_9* CameraRef_ConstructRadius(Word self, Word a1, Word a2) { return callVia<Object_9*>(k3_007939B0, 0x7939B0, self, {a1, a2}); }
inline Vec3* CameraRef_Resolve(Word self, Word a1, Word a2) { return call<Vec3*>(0x793AC0, self, {a1, a2}); }
inline s32 MovCam_SetLookTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00797070, 0x797070, self, {a1, a2}); }
inline s32 MovCam_ClearPathRecords(Word self) { return callVia<s32>(k3_0079C830, 0x79C830, self); }
inline s32 function_79EB10(Word self, Word a1, Word a2) { return call<s32>(0x79EB10, self, {a1, a2}); }
inline s32 MovCam_GetVehicleCameraPose(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0079F710, 0x79F710, self, {a1, a2, a3, a4}); }
inline s32 MovCam_EnterMode(Word self, Word a1) { return call<s32>(0x7A5110, self, {a1}); }
inline s32 MovCam_BeginPathWalk(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007A5A00, 0x7A5A00, self, {a1, a2, a3, a4, a5}); }
inline s32 MovCam_EnterVehicleCamera(Word self, Word a1) { return call<s32>(0x7A6710, self, {a1}); }
inline s32 MovCam_SetTarget(Word self, Word a1) { return callVia<s32>(k3_007A6910, 0x7A6910, self, {a1}); }
inline Object_12* PathObject_GetEntity(Word self) { return call<Object_12*>(0x7ACA30, self); }
inline Object_11* function_7AD070(Word self, Word a1) { return call<Object_11*>(0x7AD070, self, {a1}); }
inline Vec3* ScenePath_PointToWorldCached(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_007AF740, 0x7AF740, self, {a1, a2}); }
inline Vec3* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00888760, 0x888760, self, edx_); }
inline s32 ObjectHandle_FromLuaTable(Word self) { return callVia<s32>(k3_00888AA0, 0x888AA0, self); }
}
}
