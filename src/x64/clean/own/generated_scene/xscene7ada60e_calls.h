// xscene7ada60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7ada60e_types.h"

namespace game::xscene7ada60e {
constexpr u32 kText_pathBaseEntity = 0xD05308;   // "_pathBaseEntity"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline Object_18* Vector4f_Transform(Word self, Word a1, Word a2) { return call<Object_18*>(0xB62D10, self, {a1, a2}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_415870(Word self) { return callVia<s32>(k3_00415870, 0x415870, self); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline float Geometry_PointLineDistance(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_0046F440, 0x46F440, self, edx_, {a1}); }
inline float Geometry_ClosestPointsBetweenLines(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloatRegisters(0x46F940, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline bool Geometry_PointProjectsOntoSegment(Word self, Word edx_, Word a1) { return callRegisters<bool>(0x470150, self, edx_, {a1}); }
inline s32 Point3PtrArray_NearestPointIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_007AED10, 0x7AED10, self, {a1, a2}); }
inline s32 Point3PtrArray_SaveToArchive(Word self, Word a1) { return call<s32>(0x7AF090, self, {a1}); }
inline s32 GameEntity_SaveThinkTimingRoles(Word self, Word a1) { return callVia<s32>(k3_00928450, 0x928450, self, {a1}); }
}
}
