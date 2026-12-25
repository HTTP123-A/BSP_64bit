// xcontainers767b90_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers767b90_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout767b90 {
namespace {
// 76EA10
Object_9* ValueList_AllocateNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_9>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 77BB00
Object_24* STL_List_BuyNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_24>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 7841A0
Object_25* ScalarList_AllocateNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_25>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_76EA10), "lanec_shared_containers", "ValueList_AllocateNode", GAME_STDCALL(ValueList_AllocateNode)},
    {EXE_ROW(fn::other::STL_List_BuyNode_0077bb00), "lanec_shared_containers", "STL_List_BuyNode", GAME_STDCALL(STL_List_BuyNode)},
    {EXE_ROW(fn::network::fn_7841A0), "lanec_shared_containers", "ScalarList_AllocateNode", GAME_STDCALL(ScalarList_AllocateNode)},
};
extern "C" const x32::Fn k3a_0076EA10 = GAME_STDCALL(ValueList_AllocateNode); extern "C" void k3_0076EA10(x32::Cpu& c) { k3a_0076EA10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077BB00 = GAME_STDCALL(STL_List_BuyNode); extern "C" void k3_0077BB00(x32::Cpu& c) { k3a_0077BB00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007841A0 = GAME_STDCALL(ScalarList_AllocateNode); extern "C" void k3_007841A0(x32::Cpu& c) { k3a_007841A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
