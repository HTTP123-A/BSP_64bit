#pragma once
#include "hc389c0_types.h"

namespace game::hc389c0 {

namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 DYN_ConvexHull_SupportVertex(Word edi_, Word a1) { return callWith<s32>(0xC35BF0, {{&Cpu::edi, edi_}}, {a1}); }
inline s32 DYN_ConvexHull_AppendUniqueNeighbor(Word self, Word eax_, Word ebx_) { return callWith<s32>(0xC35DE0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 DYN_EdgeHashMap_Find(Word self, Word eax_, Word a1) { return callWith<s32>(0x407A50, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 DYN_EdgeHashMap_FindOrInsert(Word ebx_, Word edi_) { return callWith<s32>(0x407AF0, {{&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 DYN_EdgeHashMap_Clear(Word a1) { return call<s32>(0x408340, 0, {a1}); }
}
}
