// xshared574370_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xshared574370_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared574370 {
namespace {
// 574370
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_574370(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::network::BSP_MultiSessionBrowserScreen_Destruct, game::exe::fn::shared::fn_574370 + 0x8);  // MultiSessionBrowserScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at574388;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_574370 + 0x15);  // _free
at574388:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 57C540
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_57C540(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_LoadingScreen_Destruct, game::exe::fn::shared::fn_57C540 + 0x8);  // LoadingScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at57C558;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_57C540 + 0x15);  // _free
at57C558:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 57CF10
s32 LoadingScreen_CollectChildren(LoadingScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->page);
}

// 57D3A0
void function_57D3A0() {

}

// 57EFD0
Object_2* STL_Tree_Max_IsNil29D(Object_2* self) {
    auto* child_8 = self->field_8.get();
    if (child_8->field_29D != 0) return self;
    for (;;) {
        auto* child_82 = child_8->field_8.get();
        if (child_82->field_29D != 0) return child_8;
        child_8 = child_82;
    }
}

// 582ED0
Object_4* TMPL_Pod8_UninitCopy(Object_3* self, Object_3* object, Object_4* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 589690
Object_6* STL_NativeStringVector_Erase(Object_5* self, Object_6* object, s32 arg2, s32 arg3) {
    exe::STL_NativeStringRange_Assign(arg3 + 8, self->field_8, arg3);
    const s32 value_8 = self->field_8;
    exe::STL_NativeStringRange_Destroy(value_8 - 8, value_8, self, object);
    self->field_8 -= 8;
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 58B870
Object_7* STL_VectorPod8_CopyConstruct(Object_7* self, Object_8* src) {
    auto* child_4 = src->field_4.get();
    auto* bad_alloc_std = child_4 ? pointer<Bad_alloc_std>(s32(src->field_8.address - addressOf(child_4)) >> 3) : nullptr;
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x1FFFFFFF)) exe::function_58A080();
    auto* result = exe::function_57FC60(bad_alloc_std);
    self->field_4.address = addressOf(result);
    self->field_8.address = addressOf(result);
    self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std) * 8)));
    auto* child_8 = src->field_8.get();
    checked::checkIteratorRange(src->field_4.address, addressOf(child_8));
    auto* child_42 = src->field_4.get();
    checked::checkIteratorRange(addressOf(child_42), src->field_8.address);
    const s32 value = addressOf(child_42) & 0xFFFFFF00u;
    self->field_8.address = addressOf(exe::TMPL_Pod8_UninitCopy(child_42, child_8, self->field_4, self, value, value));
    return self;
}

// 590570
s32 MainMenuScreen_GetScreenId() {
    return 1;
}

// 590580
void MainMenuWidgetListener_NoOp10() {

}

// 590590
void MainMenuWidgetListener_NoOp14() {

}

// 5905A0
void MainMenuWidgetListener_NoOp18() {

}

// 5905B0
void MainMenuWidgetListener_NoOp1C() {

}

// 5905C0
void MainMenuWidgetListener_NoOp20() {

}

// 590C40
Object_11* STL_Tree_Buynode_TreeValue_590C40(s32 arg1, s32 arg2, s32 arg3, Object_10* object, s32 arg5) {
    auto* allocate2 = as<Object_11>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_58D4B0(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// 5914B0
void STL_MissionNestedCounterTree_EraseSubtree_5914B0(s32 value, Object_12* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::STL_MissionNestedCounterTree_EraseSubtree(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::STL_MissionScalarTree_EraseRange(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 591800
void STL_MissionNestedCounterTree_EraseSubtree_591800(s32 value, Object_14* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::STL_MissionNestedCounterTree_EraseSubtree_591800(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::STL_MissionScalarTree_EraseRange(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 592180
Object_17* STL_Tree_Buynode_TreeValue_592180(s32 arg1, s32 arg2, s32 arg3, Object_16* object, s32 arg5) {
    auto* allocate2 = as<Object_17>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_591D90(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// 592560
Object_19* STL_Tree_Buynode_TreeValue_592560(s32 arg1, s32 arg2, s32 arg3, Object_18* object, s32 arg5) {
    auto* allocate2 = as<Object_19>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_591E20(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// 592A20
void STL_MissionDamageCounterTree_EraseSubtree(s32 value, Object_20* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::STL_MissionDamageCounterTree_EraseSubtree(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::STL_MissionNestedCounterTree_EraseRange(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 592EA0
void STL_MissionKillCounterTree_EraseSubtree(s32 value, Object_22* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::STL_MissionKillCounterTree_EraseSubtree(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::STL_MissionNestedCounterTree_EraseRange_591C00(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 59AE20
s32 function_59AE20(Object_24* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 59AE40
s32 function_59AE40(Object_25* self, s32 arg1) {
    checked::checkIndex<4>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 4);
}

// 5A03C0
s32 function_5A03C0(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + arg3;
    if (value > 0) exe::memmove_s(arg3, value2, arg1, value2);
    return value3;
}

// 5A15D0
void function_5A15D0(Object_26* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    u32 local[2]{};
    exe::function_5A0AC0(self, local, self, value_4, self, value_8);
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_574370), "lanec_shared", "sub_574370", enter_574370},
    {s32(game::exe::fn::shared::fn_57C540), "lanec_shared", "sub_57C540", enter_57C540},
    {EXE_ROW(fn::shared::LoadingScreen_CollectChildren), "lanec_shared", "LoadingScreen_CollectChildren", GAME_MEMBER(LoadingScreen_CollectChildren)},
    {EXE_ROW(fn::shared::function_57D3A0), "lanec_shared", "function_57D3A0", GAME_STDCALL(function_57D3A0)},
    {EXE_ROW(fn::other::STL_Tree_Max_IsNil29D_0057efd0), "lanec_shared", "STL_Tree_Max_IsNil29D", GAME_MEMBER(STL_Tree_Max_IsNil29D)},
    {EXE_ROW(fn::app::TMPL_Pod8_UninitCopy_00582ed0), "lanec_shared", "TMPL_Pod8_UninitCopy", GAME_REGISTERS(TMPL_Pod8_UninitCopy)},
    {EXE_ROW(fn::shared::STL_NativeStringVector_Erase), "lanec_shared", "STL_NativeStringVector_Erase", GAME_MEMBER(STL_NativeStringVector_Erase)},
    {EXE_ROW(fn::shared::STL_VectorPod8_CopyConstruct), "lanec_shared", "STL_VectorPod8_CopyConstruct", GAME_MEMBER(STL_VectorPod8_CopyConstruct)},
    {EXE_ROW(fn::shared::MainMenuScreen_GetScreenId), "lanec_shared", "MainMenuScreen_GetScreenId", GAME_STDCALL(MainMenuScreen_GetScreenId)},
    {EXE_ROW(fn::shared::MainMenuWidgetListener_NoOp10), "lanec_shared", "MainMenuWidgetListener_NoOp10", GAME_STDCALL(MainMenuWidgetListener_NoOp10)},
    {EXE_ROW(fn::shared::MainMenuWidgetListener_NoOp14), "lanec_shared", "MainMenuWidgetListener_NoOp14", GAME_STDCALL(MainMenuWidgetListener_NoOp14)},
    {EXE_ROW(fn::shared::MainMenuWidgetListener_NoOp18), "lanec_shared", "MainMenuWidgetListener_NoOp18", GAME_STDCALL(MainMenuWidgetListener_NoOp18)},
    {EXE_ROW(fn::shared::MainMenuWidgetListener_NoOp1C), "lanec_shared", "MainMenuWidgetListener_NoOp1C", GAME_STDCALL(MainMenuWidgetListener_NoOp1C)},
    {EXE_ROW(fn::shared::MainMenuWidgetListener_NoOp20), "lanec_shared", "MainMenuWidgetListener_NoOp20", GAME_STDCALL(MainMenuWidgetListener_NoOp20)},
    {EXE_ROW(fn::shared::STL_Tree_Buynode_TreeValue_590C40), "lanec_shared", "STL_Tree_Buynode_TreeValue_590C40", GAME_STDCALL(STL_Tree_Buynode_TreeValue_590C40)},
    {EXE_ROW(fn::script::STL_MissionNestedCounterTree_EraseSubtree_005914), "lanec_shared", "STL_MissionNestedCounterTree_EraseSubtree_5914B0", GAME_MEMBER(STL_MissionNestedCounterTree_EraseSubtree_5914B0)},
    {EXE_ROW(fn::script::STL_MissionNestedCounterTree_EraseSubtree_005918), "lanec_shared", "STL_MissionNestedCounterTree_EraseSubtree_591800", GAME_MEMBER(STL_MissionNestedCounterTree_EraseSubtree_591800)},
    {EXE_ROW(fn::shared::STL_Tree_Buynode_TreeValue_592180), "lanec_shared", "STL_Tree_Buynode_TreeValue_592180", GAME_STDCALL(STL_Tree_Buynode_TreeValue_592180)},
    {EXE_ROW(fn::shared::STL_Tree_Buynode_TreeValue_592560), "lanec_shared", "STL_Tree_Buynode_TreeValue_592560", GAME_STDCALL(STL_Tree_Buynode_TreeValue_592560)},
    {EXE_ROW(fn::script::STL_MissionDamageCounterTree_EraseSubtree), "lanec_shared", "STL_MissionDamageCounterTree_EraseSubtree", GAME_MEMBER(STL_MissionDamageCounterTree_EraseSubtree)},
    {EXE_ROW(fn::script::STL_MissionKillCounterTree_EraseSubtree), "lanec_shared", "STL_MissionKillCounterTree_EraseSubtree", GAME_MEMBER(STL_MissionKillCounterTree_EraseSubtree)},
    {EXE_ROW(fn::menu::fn_59AE20), "lanec_shared", "function_59AE20", GAME_MEMBER(function_59AE20)},
    {EXE_ROW(fn::menu::fn_59AE40), "lanec_shared", "function_59AE40", GAME_MEMBER(function_59AE40)},
    {EXE_ROW(fn::menu::fn_5A03C0), "lanec_shared", "function_5A03C0", GAME_CDECL(function_5A03C0)},
    {EXE_ROW(fn::menu::fn_5A15D0), "lanec_shared", "function_5A15D0", GAME_MEMBER(function_5A15D0)},
};
extern "C" const x32::Fn k3a_0057EFD0 = GAME_MEMBER(STL_Tree_Max_IsNil29D); extern "C" void k3_0057EFD0(x32::Cpu& c) { k3a_0057EFD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00582ED0 = GAME_REGISTERS(TMPL_Pod8_UninitCopy); extern "C" void k3_00582ED0(x32::Cpu& c) { k3a_00582ED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005914B0 = GAME_MEMBER(STL_MissionNestedCounterTree_EraseSubtree_5914B0); extern "C" void k3_005914B0(x32::Cpu& c) { k3a_005914B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00591800 = GAME_MEMBER(STL_MissionNestedCounterTree_EraseSubtree_591800); extern "C" void k3_00591800(x32::Cpu& c) { k3a_00591800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00592A20 = GAME_MEMBER(STL_MissionDamageCounterTree_EraseSubtree); extern "C" void k3_00592A20(x32::Cpu& c) { k3a_00592A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00592EA0 = GAME_MEMBER(STL_MissionKillCounterTree_EraseSubtree); extern "C" void k3_00592EA0(x32::Cpu& c) { k3a_00592EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0059AE20 = GAME_MEMBER(function_59AE20); extern "C" void k3_0059AE20(x32::Cpu& c) { k3a_0059AE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0059AE40 = GAME_MEMBER(function_59AE40); extern "C" void k3_0059AE40(x32::Cpu& c) { k3a_0059AE40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A03C0 = GAME_CDECL(function_5A03C0); extern "C" void k3_005A03C0(x32::Cpu& c) { k3a_005A03C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A15D0 = GAME_MEMBER(function_5A15D0); extern "C" void k3_005A15D0(x32::Cpu& c) { k3a_005A15D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
