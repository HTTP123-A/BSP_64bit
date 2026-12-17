// xmenu4fa150_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4fa150_types.h"

namespace game::xmenu4fa150 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline s32 AirfieldCamera_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_00517880, game::exe::fn::planes::BSP_AirfieldCamera_ScalarDeletingDtor, self, {a1}); }
inline s32 BomberViewCamera_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_00519500, game::exe::fn::weapons::BSP_BomberViewCamera_ScalarDeletingDtor, self, {a1}); }
}
}
