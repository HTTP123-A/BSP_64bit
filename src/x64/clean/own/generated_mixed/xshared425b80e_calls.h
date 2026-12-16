// xshared425b80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared425b80e_types.h"

namespace game::xshared425b80e {
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_F878E4 = global<s32>(0xF878E4);
namespace exe {
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(0xB646E0, self, edx_); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeStringVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00426520, 0x426520, self, {a1}); }
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, 0x428BB0, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, 0x428F50, self, {a1, a2}); }
inline s32 CameraMover_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x42C3A0, self, {a1}); }
}
}
