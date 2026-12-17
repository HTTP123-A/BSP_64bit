// xshared6e3dc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6e3dc0e_types.h"

namespace game::xshared6e3dc0e {
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_MDummyTarget = game::exe::var::text::MDummyTarget;   // "MDummyTarget"
constexpr u32 kText_MParatrooper = game::exe::var::text::MParatrooper;   // "MParatrooper"
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(game::exe::var::theGame);
inline s32& g_E199A8 = global<s32>(game::exe::var::data::data_E199A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline Object_9* BulletVisualClass_GetOrCreate(Word self) { return callVia<Object_9*>(k3_00473BC0, game::exe::fn::weapons::BSP_BulletVisualClass_GetOrCreate, self); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, game::exe::fn::mountArray::resize, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Bullet_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::weapons::BSP_Bullet_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 BombClass_DestructBody(Word self) { return callVia<s32>(k3_006EA2C0, game::exe::fn::weapons::BSP_BombClass_DestructBody, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
}
}
