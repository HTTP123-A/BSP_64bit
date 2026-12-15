// xsceneadc4d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsceneadc4d0_types.h"

namespace game::xsceneadc4d0 {
constexpr u32 kTable_TerrainBlockU16 = 0xD5D2DC;   // table of functions
constexpr u32 kTable_TerrainU8Block = 0xD5D424;   // table of functions
constexpr u32 kText_U8 = 0xD5D6AC;   // "U8"
namespace exe {
inline s32 TerrainBlock_DestructGrid(Word self) { return call<s32>(0xAEDA80, self); }
inline s32 StreamWriter_WriteFloatAndDebit(Word self, Word a1, Word a2) { return call<s32>(0xBF0360, self, {a1, a2}); }
inline s32 StreamWriter_WriteBytesAndDebit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBF03B0, self, {a1, a2, a3}); }
inline s32 StreamWriter_EndChunk(Word self, Word a1) { return call<s32>(0xBF0780, self, {a1}); }
inline s32 StreamWriter_BeginChunk(Word self, Word a1) { return call<s32>(0xBF08A0, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4F9B30, self, edx_, {a1}); }
}
}
