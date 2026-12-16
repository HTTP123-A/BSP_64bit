// xcamera_and_input793730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input793730e_types.h"

namespace game::xcamera_and_input793730e {
constexpr u32 kTable_CameraRef = 0xD04660;   // table of functions
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
namespace exe {
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegisters<Vec3*>(0x419510, self, edx_); }
inline float Geometry_AsinClamped(Word a1) { return callFloat(0x42CF10, 0, {a1}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x42D2E0, self, edx_, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline Vector3f* Vector3f_ScaleToLength(Word self, Word edx_, Word a1) { return callRegistersVia<Vector3f*>(k3_00793730, 0x793730, self, edx_, {a1}); }
inline Vector2f* Vector2f_ScaleToLength(Word self, Word edx_, Word a1) { return callRegistersVia<Vector2f*>(k3_00793800, 0x793800, self, edx_, {a1}); }
inline s32 CameraPosition_AimAtTargetOffset(Word self, Word a1, Word a2) { return callVia<s32>(k3_00794130, 0x794130, self, {a1, a2}); }
inline s32 CameraPosition_AimDeltaToTarget(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00794910, 0x794910, self, {a1, a2, a3}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
}
}
