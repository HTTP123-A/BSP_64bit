// xplanes953740e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes953740e_types.h"

namespace game::xplanes953740e {
constexpr u32 kTable_VehicleClass = 0xD1A5EC;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xD1A5E8;   // table of functions
constexpr u32 kTable_VehicleClass__ = 0xCFF7CC;   // table of functions
constexpr u32 kTable_VehicleClass___ = 0xCFF7C8;   // table of functions
constexpr u32 kTable_VehicleClass____ = 0xD1A9A0;   // table of functions
constexpr u32 kTable_VehicleClass_____ = 0xD1A99C;   // table of functions
constexpr u32 kText_MAirfield = 0xD1A9CC;   // "MAirfield"
constexpr u32 kText_MLargeReconPlane = 0xD1A618;   // "MLargeReconPlane"
constexpr u32 kText_planeID = 0xCF8770;   // "planeID"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4F9B30, self, edx_, {a1}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, 0x5471B0, self, {a1}); }
inline s32 IntrusiveList_ClearNodes(Word self) { return call<s32>(0x745200, self); }
inline s32 RefMemberSet_Release(Word self) { return callVia<s32>(k3_00746A00, 0x746A00, self); }
inline s32 function_7480A0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007480A0, 0x7480A0, self, edx_, {a1, a2}); }
inline s32 VehicleClass_ConstructBase(Word self) { return callVia<s32>(k3_00749050, 0x749050, self); }
inline s32 plane_class_construct_base(Word self) { return callVia<s32>(k3_007D1E50, 0x7D1E50, self); }
inline s32 DamageableClass_Destruct(Word self) { return call<s32>(0x87C700, self); }
inline s32 Vector3f_RotateAboutPoint(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x952340, self, edx_, {a1, a2, a3}); }
inline s32 function_955180(Word self) { return call<s32>(0x955180, self); }
inline s32 list_clear_free_values(Word self) { return callVia<s32>(k3_00955D60, 0x955D60, self); }
inline s32 VehicleClassModelData_Destruct(Word self, Word ebx_) { return callWith<s32>(0x95DB40, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
