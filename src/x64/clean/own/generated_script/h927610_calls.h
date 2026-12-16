#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h927610_types.h"

namespace game::h927610 {
inline Ref<Object_4>& g_F899D0 = global<Ref<Object_4>>(0xF899D0);
inline s32& g_F899D4 = global<s32>(0xF899D4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_3* STL_list_BuySentinelNode() { return call<Object_3*>(0x924A50, 0); }
inline s32 STL_PodList_Destruct(Word self) { return call<s32>(0x924A70, self); }
inline Object_5* STL_list_BuyNodeEntityPtr(Word a1, Word a2, Word a3) { return call<Object_5*>(0x924B10, 0, {a1, a2, a3}); }
inline s32 SEntity_InitAll(Word self, Word ebx_) { return callWith<s32>(0x925F20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return call<s32>(0x9267F0, self, {a1}); }
inline s32 StlListAssignRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00926B80, 0x926B80, self, {a1, a2, a3, a4, a5}); }
}
}
