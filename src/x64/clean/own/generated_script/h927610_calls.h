#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h927610_types.h"

namespace game::h927610 {
inline Ref<Object_4>& g_F899D0 = global<Ref<Object_4>>(game::exe::var::data::data_F899D0);
inline s32& g_F899D4 = global<s32>(game::exe::var::data::data_F899D4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_3* STL_list_BuySentinelNode() { return callVia<Object_3*>(k3_00924A50, game::exe::fn::other::STL_list_BuySentinelNode_00924a50, 0); }
inline s32 STL_PodList_Destruct(Word self) { return callVia<s32>(k3_00924A70, game::exe::fn::stl::podListDestruct, self); }
inline Object_5* STL_list_BuyNodeEntityPtr(Word a1, Word a2, Word a3) { return callVia<Object_5*>(k3_00924B10, game::exe::fn::other::STL_list_BuyNodeEntityPtr_00924b10, 0, {a1, a2, a3}); }
inline s32 SEntity_InitAll(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sEntity::initAll, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return callVia<s32>(k3_009267F0, game::exe::fn::other::STL_xlen_throw_009267f0, self, {a1}); }
inline s32 StlListAssignRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00926B80, game::exe::fn::other::BSP_StlListAssignRange, self, {a1, a2, a3, a4, a5}); }
}
}
