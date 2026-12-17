#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h864880_types.h"

namespace game::h864880 {
constexpr u32 kTable_GunneryTargetRecord = game::exe::vtable::AimErrorTable;   // table of functions
inline Ref<Object_7>& g_E19994 = global<Ref<Object_7>>(game::exe::var::skills::aimErrors);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline Object_9* GlobalConfig_GetSingleton(Word self) { return callVia<Object_9*>(k3_00432650, game::exe::fn::score::settings, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Vector3f_RotateAboutAxis(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0085C3F0, game::exe::fn::turningGun::turnVector, self, edx_, {a1, a2}); }
}
}
