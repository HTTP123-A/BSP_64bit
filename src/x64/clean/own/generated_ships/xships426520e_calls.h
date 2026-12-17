// xships426520e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships426520e_types.h"

namespace game::xships426520e {
inline Ref<Ref<Object_8>>& g_109EA00 = global<Ref<Ref<Object_8>>>(game::exe::var::data::data_109EA00);
inline s32& g_109EA04 = global<s32>(game::exe::var::data::data_109EA04);
namespace exe {
inline Object_7* operator_new(Word a1) { return call<Object_7*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DYN_ConvexHull_BuildVertexAdjacency(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00C389C0, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0, self, {a1, a2, a3, a4}); }
inline Object_5* DYN_ConvexHull_NormalizeVector(Word esi_, Word edi_) { return callWith<Object_5*>(game::exe::fn::ships::DYN_ConvexHull_NormalizeVector_00C482B0, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline s32 DYN_ConvexHull_BuildTriangles(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00C5CAE0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0, 0, {a1, a2, a3}); }
inline s32 DYN_ConvexHull_GenerateTriangles(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ships::DYN_ConvexHull_GenerateTriangles_00C5DAE0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 DYN_ConvexHull_BuildInternal(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00C5DDD0, game::exe::fn::ships::DYN_ConvexHull_BuildInternal_00C5DDD0, 0, {a1, a2, a3}); }
inline float Math_SqrtFloat(Word a1) { return callFloatVia(k3_004011D0, game::exe::fn::other::BSP_Math_SqrtFloat, 0, {a1}); }
inline s32 Mit_PoolAllocator_36_128_Free(Word eax_) { return callWith<s32>(game::exe::fn::other::Mit_PoolAllocator_36_128_Free_00407960, {{&Cpu::eax, eax_}}, {}); }
inline s32 DYN_ConvexHull_StableSupportVertex(Word esi_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::render::DYN_ConvexHull_StableSupportVertex_0040C790, {{&Cpu::esi, esi_}}, {a1, a2, a3}); }
}
}
