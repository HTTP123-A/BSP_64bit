#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7d3e60_types.h"

namespace game::h7d3e60 {
constexpr u32 kText_cockpitview = 0xD0657C;   // "cockpitview"
constexpr u32 kText_collipos = 0xD06534;   // "collipos"
constexpr u32 kText_contrail = 0xD06540;   // "contrail"
constexpr u32 kText_enginefire = 0xD05A04;   // "enginefire"
constexpr u32 kText_groundpoint = 0xD06568;   // "groundpoint"
constexpr u32 kText_jet = 0xD06554;   // "jet"
constexpr u32 kText_shell = 0xD06558;   // "shell"
constexpr u32 kText_sight = 0xD06574;   // "sight"
constexpr u32 kText_wave = 0xD06560;   // "wave"
constexpr u32 kText_wingtip = 0xD0654C;   // "wingtip"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline Vec3* STL_inst(Word self, Word a1, Word a2) { return call<Vec3*>(0x484270, self, {a1, a2}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4F9B30, self, edx_, {a1}); }
inline u8 GameResource_ContainsNamedPointGroup(Word self, Word a1, Word a2) { return callVia<u8>(k3_00717F20, 0x717F20, self, {a1, a2}); }
inline Object_8* GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return call<Object_8*>(0x718000, self, {a1, a2}); }
inline s32 GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00718870, 0x718870, self, {a1, a2}); }
inline s32 function_725B40(Word self, Word a1) { return callVia<s32>(k3_00725B40, 0x725B40, self, {a1}); }
inline s32 PodArray64_Reserve(Word self, Word a1) { return callVia<s32>(k3_007BD600, 0x7BD600, self, {a1}); }
inline s32 PlaneBowWaveVector_PushBack(Word self, Word a1) { return call<s32>(0x7D1D30, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 VehicleClass_BindModelData(Word self) { return call<s32>(0x95F500, self); }
}
}
