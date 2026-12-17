// xcamera_and_input7900b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input7900b0e_types.h"

namespace game::xcamera_and_input7900b0e {
constexpr u32 kTable_MovCam = game::exe::var::rdata::movCamReceivePathPointsVtable;   // table of functions
constexpr u32 kText_moveSpeed = game::exe::var::text::moveSpeed;   // "moveSpeed"
constexpr u32 kText_rotSpeed = game::exe::var::text::rotSpeed;   // "rotSpeed"
constexpr u32 kText_turnHInput = game::exe::var::text::turnHInput;   // "turnHInput"
constexpr u32 kText_turnVInput = game::exe::var::text::turnVInput;   // "turnVInput"
constexpr u32 kText_walkHInput = game::exe::var::text::walkHInput;   // "walkHInput"
constexpr u32 kText_walkVInput = game::exe::var::text::walkVInput;   // "walkVInput"
constexpr u32 kText_zoom = game::exe::var::text::zoom;   // "zoom"
constexpr u32 kText_zoomInput = game::exe::var::text::zoomInput;   // "zoomInput"
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 MovCam_SetLinearSpeedLimit(Word self, Word a1) { return callVia<s32>(k3_005CB9F0, game::exe::fn::other::BSP_MovCam_SetLinearSpeedLimit, self, {a1}); }
inline s32 MovCam_SetAngularSpeedLimit(Word self, Word a1) { return callVia<s32>(k3_005CBA20, game::exe::fn::other::BSP_MovCam_SetAngularSpeedLimit, self, {a1}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return callVia<s32>(k3_00605070, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 MovCam_SetZoom(Word self, Word a1) { return callVia<s32>(k3_0078E480, game::exe::fn::movCam::setZoom, self, {a1}); }
inline Object_10* function_78E9E0(Word self, Word a1) { return callVia<Object_10*>(k3_0078E9E0, game::exe::fn::camera_and_input::fn_78E9E0, self, {a1}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
}
}
