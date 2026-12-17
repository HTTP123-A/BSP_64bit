#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hc389c0_types.h"

namespace game::hc389c0 {

namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DYN_ConvexHull_SupportVertex(Word edi_, Word a1) { return callWith<s32>(game::exe::fn::render::DYN_ConvexHull_SupportVertex_00C35BF0, {{&Cpu::edi, edi_}}, {a1}); }
inline s32 DYN_ConvexHull_AppendUniqueNeighbor(Word self, Word eax_, Word ebx_) { return callWith<s32>(game::exe::fn::ships::DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 DYN_EdgeHashMap_Find(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::other::DYN_EdgeHashMap_Find_00407A50, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 DYN_EdgeHashMap_FindOrInsert(Word ebx_, Word edi_) { return callWith<s32>(game::exe::fn::other::DYN_EdgeHashMap_FindOrInsert_00407AF0, {{&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 DYN_EdgeHashMap_Clear(Word a1) { return callVia<s32>(k3_00408340, game::exe::fn::other::DYN_EdgeHashMap_Clear_00408340, 0, {a1}); }
}
}
