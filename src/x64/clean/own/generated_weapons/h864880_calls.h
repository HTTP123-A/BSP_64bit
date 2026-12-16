#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h864880_types.h"

namespace game::h864880 {
constexpr u32 kTable_GunneryTargetRecord = 0xD0D2FC;   // table of functions
inline Ref<Object_7>& g_E19994 = global<Ref<Object_7>>(0xE19994);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline Object_9* GlobalConfig_GetSingleton(Word self) { return call<Object_9*>(0x432650, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Vector3f_RotateAboutAxis(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0085C3F0, 0x85C3F0, self, edx_, {a1, a2}); }
}
}
