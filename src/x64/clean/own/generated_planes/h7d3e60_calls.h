#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7d3e60_types.h"

namespace game::h7d3e60 {
constexpr u32 kText_cockpitview = game::exe::var::text::cockpitview;   // "cockpitview"
constexpr u32 kText_collipos = game::exe::var::text::collipos;   // "collipos"
constexpr u32 kText_contrail = game::exe::var::text::contrail;   // "contrail"
constexpr u32 kText_enginefire = game::exe::var::text::enginefire;   // "enginefire"
constexpr u32 kText_groundpoint = game::exe::var::text::groundpoint;   // "groundpoint"
constexpr u32 kText_jet = game::exe::var::text::jet;   // "jet"
constexpr u32 kText_shell = game::exe::var::text::shell;   // "shell"
constexpr u32 kText_sight = game::exe::var::text::sight;   // "sight"
constexpr u32 kText_wave = game::exe::var::text::wave;   // "wave"
constexpr u32 kText_wingtip = game::exe::var::text::wingtip;   // "wingtip"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return callVia<s32>(k3_004215D0, game::exe::fn::effect::appendMuzzle, self, {a1}); }
inline Vec3* STL_inst(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00484270, game::exe::fn::other::STL_inst_00484270, self, {a1, a2}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline u8 GameResource_ContainsNamedPointGroup(Word self, Word a1, Word a2) { return callVia<u8>(k3_00717F20, game::exe::fn::files::BSP_GameResource_ContainsNamedPointGroup, self, {a1, a2}); }
inline Object_8* GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00718000, game::exe::fn::files::BSP_GameResource_FindLastNamedPointGroup, self, {a1, a2}); }
inline s32 GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00718870, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, self, {a1, a2}); }
inline s32 function_725B40(Word self, Word a1) { return callVia<s32>(k3_00725B40, game::exe::fn::scene::fn_725B40, self, {a1}); }
inline s32 PodArray64_Reserve(Word self, Word a1) { return callVia<s32>(k3_007BD600, game::exe::fn::other::BSP_PodArray64_Reserve, self, {a1}); }
inline s32 PlaneBowWaveVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_007D1D30, game::exe::fn::planes::BSP_PlaneBowWaveVector_PushBack, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 VehicleClass_BindModelData(Word self) { return callVia<s32>(k3_0095F500, game::exe::fn::models::BSP_VehicleClass_BindModelData, self); }
}
}
