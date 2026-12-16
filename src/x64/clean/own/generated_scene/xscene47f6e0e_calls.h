// xscene47f6e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene47f6e0e_types.h"

namespace game::xscene47f6e0e {
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 STL_Vector_Size(Word self) { return call<s32>(0x43EC30, self); }
inline Vec3* function_7AD030(Word self, Word a1) { return call<Vec3*>(0x7AD030, self, {a1}); }
inline s32 Point3PtrArray_EraseAt(Word self, Word a1) { return callVia<s32>(k3_007B1B40, 0x7B1B40, self, {a1}); }
inline s32 Point3PtrArray_InsertAt(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B2850, 0x7B2850, self, {a1, a2}); }
inline s32 Point3PtrArray_AddPoint(Word self, Word a1) { return callVia<s32>(k3_007B34B0, 0x7B34B0, self, {a1}); }
}
}
