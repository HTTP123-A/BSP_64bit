// xcamera_and_input7900b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input7900b0e_types.h"

namespace game::xcamera_and_input7900b0e {
constexpr u32 kTable_MovCam = 0xD043D8;   // table of functions
constexpr u32 kText_moveSpeed = 0xD04610;   // "moveSpeed"
constexpr u32 kText_rotSpeed = 0xD04604;   // "rotSpeed"
constexpr u32 kText_turnHInput = 0xD0464C;   // "turnHInput"
constexpr u32 kText_turnVInput = 0xD04640;   // "turnVInput"
constexpr u32 kText_walkHInput = 0xD04634;   // "walkHInput"
constexpr u32 kText_walkVInput = 0xD04628;   // "walkVInput"
constexpr u32 kText_zoom = 0xD045FC;   // "zoom"
constexpr u32 kText_zoomInput = 0xD0461C;   // "zoomInput"
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 MovCam_SetLinearSpeedLimit(Word self, Word a1) { return callVia<s32>(k3_005CB9F0, 0x5CB9F0, self, {a1}); }
inline s32 MovCam_SetAngularSpeedLimit(Word self, Word a1) { return callVia<s32>(k3_005CBA20, 0x5CBA20, self, {a1}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return call<s32>(0x605070, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 MovCam_SetZoom(Word self, Word a1) { return callVia<s32>(k3_0078E480, 0x78E480, self, {a1}); }
inline Object_10* function_78E9E0(Word self, Word a1) { return callVia<Object_10*>(k3_0078E9E0, 0x78E9E0, self, {a1}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(0x903860, self, {a1, a2}); }
}
}
