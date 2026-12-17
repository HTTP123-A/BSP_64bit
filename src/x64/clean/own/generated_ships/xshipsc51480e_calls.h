// xshipsc51480e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshipsc51480e_types.h"

namespace game::xshipsc51480e {
inline Ref<Ref<Object_4>>& g_109EA00 = global<Ref<Ref<Object_4>>>(game::exe::var::data::data_109EA00);
inline s32& g_109EA04 = global<s32>(game::exe::var::data::data_109EA04);
namespace exe {
inline s32* DYN_ConvexHull_FindNeighborSlot(Word a1, Word a2, Word a3) { return callVia<s32*>(k3_00C36730, game::exe::fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730, 0, {a1, a2, a3}); }
inline s32 DYN_ConvexHull_SpliceBackToBack(Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::ships::DYN_ConvexHull_SpliceBackToBack_00C38F90, {{&Cpu::ebx, ebx_}}, {a1}); }
inline s32 DYN_ConvexHull_NormalizeVector(Word esi_, Word edi_) { return callWith<s32>(game::exe::fn::ships::DYN_ConvexHull_NormalizeVector_00C482B0, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline float Math_SqrtFloat(Word a1) { return callFloatVia(k3_004011D0, game::exe::fn::other::BSP_Math_SqrtFloat, 0, {a1}); }
inline Object_3* DYN_ConvexHull_AppendTriangle(Word self, Word edx_, Word eax_, Word edi_) { return callWith<Object_3*>(game::exe::fn::ships::DYN_ConvexHull_AppendTriangle_004060E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline s32 Mit_PoolAllocator_36_128_Allocate() { return callVia<s32>(k3_004077F0, game::exe::fn::other::Mit_PoolAllocator_36_128_Allocate_004077F0, 0); }
inline s32 Mit_PoolAllocator_36_128_Free(Word eax_) { return callWith<s32>(game::exe::fn::other::Mit_PoolAllocator_36_128_Free_00407960, {{&Cpu::eax, eax_}}, {}); }
}
}
