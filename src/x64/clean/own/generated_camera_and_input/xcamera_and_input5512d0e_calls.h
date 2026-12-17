// xcamera_and_input5512d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input5512d0e_types.h"

namespace game::xcamera_and_input5512d0e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_550BF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00550BF0, game::exe::fn::other::fn_550BF0, self, edx_, {a1, a2, a3, a4}); }
inline s32 IdleCameraShotVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00550FC0, game::exe::fn::camera::BSP_IdleCameraShotVector_InsertN, self, {a1, a2, a3, a4}); }
inline Object_2* function_5512D0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_2*>(k3_005512D0, game::exe::fn::camera_and_input::fn_5512D0, self, {a1, a2, a3, a4}); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00553260, game::exe::fn::other::STL_allocator_allocate_00553260, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00556C20, game::exe::fn::other::STL_xlen_throw_00556c20, 0); }
inline s32 STL_InputDeviceRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0055B920, game::exe::fn::camera::STL_InputDeviceRecord_CopyConstruct_0055b920, self, {a1}); }
}
}
