// xscene42aff0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene42aff0_types.h"

namespace game::xscene42aff0 {
constexpr u32 kText_Entity = game::exe::var::text::Entity;   // "Entity"
namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::ship::moveRamps, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 Matrix_BuildRotationZ(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::matrix::buildRotationZ, self, edx_); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(game::exe::fn::node::refreshWorld, self); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::ship::multiplied, self, {a1, a2}); }
}
}
