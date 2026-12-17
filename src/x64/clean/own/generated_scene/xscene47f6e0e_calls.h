// xscene47f6e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene47f6e0e_types.h"

namespace game::xscene47f6e0e {
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 STL_Vector_Size(Word self) { return callVia<s32>(k3_0043EC30, game::exe::fn::other::STL_Vector_Size_0043ec30, self); }
inline Vec3* function_7AD030(Word self, Word a1) { return callVia<Vec3*>(k3_007AD030, game::exe::fn::shared::fn_7AD030, self, {a1}); }
inline s32 Point3PtrArray_EraseAt(Word self, Word a1) { return callVia<s32>(k3_007B1B40, game::exe::fn::other::BSP_Point3PtrArray_EraseAt, self, {a1}); }
inline s32 Point3PtrArray_InsertAt(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B2850, game::exe::fn::other::BSP_Point3PtrArray_InsertAt, self, {a1, a2}); }
inline s32 Point3PtrArray_AddPoint(Word self, Word a1) { return callVia<s32>(k3_007B34B0, game::exe::fn::other::BSP_Point3PtrArray_AddPoint, self, {a1}); }
}
}
