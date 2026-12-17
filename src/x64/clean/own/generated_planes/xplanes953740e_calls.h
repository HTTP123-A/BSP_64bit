// xplanes953740e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes953740e_types.h"

namespace game::xplanes953740e {
constexpr u32 kTable_VehicleClass = game::exe::var::rdata::rdata_D1A5EC;   // table of functions
constexpr u32 kTable_VehicleClass_ = game::exe::var::rdata::rdata_D1A5E8;   // table of functions
constexpr u32 kTable_VehicleClass__ = game::exe::var::rdata::rdata_CFF7CC;   // table of functions
constexpr u32 kTable_VehicleClass___ = game::exe::var::rdata::rdata_CFF7C8;   // table of functions
constexpr u32 kTable_VehicleClass____ = game::exe::var::rdata::rdata_D1A9A0;   // table of functions
constexpr u32 kTable_VehicleClass_____ = game::exe::var::rdata::rdata_D1A99C;   // table of functions
constexpr u32 kText_MAirfield = game::exe::var::text::MAirfield;   // "MAirfield"
constexpr u32 kText_MLargeReconPlane = game::exe::var::text::MLargeReconPlane;   // "MLargeReconPlane"
constexpr u32 kText_planeID = game::exe::var::text::planeID;   // "planeID"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, game::exe::fn::mountArray::resize, self, {a1}); }
inline s32 IntrusiveList_ClearNodes(Word self) { return callVia<s32>(k3_00745200, game::exe::fn::other::BSP_IntrusiveList_ClearNodes_00745200, self); }
inline s32 RefMemberSet_Release(Word self) { return callVia<s32>(k3_00746A00, game::exe::fn::other::BSP_RefMemberSet_Release_00746a00, self); }
inline s32 function_7480A0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007480A0, game::exe::fn::planes::fn_7480A0, self, edx_, {a1, a2}); }
inline s32 VehicleClass_ConstructBase(Word self) { return callVia<s32>(k3_00749050, game::exe::fn::other::BSP_VehicleClass_ConstructBase, self); }
inline s32 plane_class_construct_base(Word self) { return callVia<s32>(k3_007D1E50, game::exe::fn::planeClass::construct, self); }
inline s32 DamageableClass_Destruct(Word self) { return callVia<s32>(k3_0087C700, game::exe::fn::other::BSP_DamageableClass_Destruct, self); }
inline s32 Vector3f_RotateAboutPoint(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00952340, game::exe::fn::other::BSP_Vector3f_RotateAboutPoint, self, edx_, {a1, a2, a3}); }
inline s32 function_955180(Word self) { return callVia<s32>(k3_00955180, game::exe::fn::planes::fn_955180, self); }
inline s32 list_clear_free_values(Word self) { return callVia<s32>(k3_00955D60, game::exe::fn::other::list_clear_free_values_00955d60, self); }
inline s32 VehicleClassModelData_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::models::BSP_VehicleClassModelData_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
