// xsceneadc4d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneadc4d0_types.h"

namespace game::xsceneadc4d0 {
constexpr u32 kTable_TerrainBlockU16 = game::exe::var::rdata::rdata_D5D2DC;   // table of functions
constexpr u32 kTable_TerrainU8Block = game::exe::var::rdata::rdata_D5D424;   // table of functions
constexpr u32 kText_U8 = game::exe::var::rdata::rdata_D5D6AC;   // "U8"
namespace exe {
inline s32 TerrainBlock_DestructGrid(Word self) { return callVia<s32>(k3_00AEDA80, game::exe::fn::ocean::BSP_TerrainBlock_DestructGrid, self); }
inline s32 StreamWriter_WriteFloatAndDebit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BF0360, game::exe::fn::files::BSP_StreamWriter_WriteFloatAndDebit, self, {a1, a2}); }
inline s32 StreamWriter_WriteBytesAndDebit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF03B0, game::exe::fn::files::BSP_StreamWriter_WriteBytesAndDebit, self, {a1, a2, a3}); }
inline s32 StreamWriter_EndChunk(Word self, Word a1) { return callVia<s32>(k3_00BF0780, game::exe::fn::models::BSP_StreamWriter_EndChunk, self, {a1}); }
inline s32 StreamWriter_BeginChunk(Word self, Word a1) { return callVia<s32>(k3_00BF08A0, game::exe::fn::models::BSP_StreamWriter_BeginChunk, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
}
}
