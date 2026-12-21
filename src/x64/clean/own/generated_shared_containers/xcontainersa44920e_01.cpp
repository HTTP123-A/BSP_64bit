// xcontainersa44920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainersa44920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayouta44920e {
namespace {
// A44920
void StatRecord_Swap(XLiveStatRecord* self, XLiveStatRecord* xLiveStatRecord) {
    XLiveStatRecord xLiveStatRecord2{};
    exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord2, self);
    exe::XLiveStatRecord_Assign(self, xLiveStatRecord);
    exe::XLiveStatRecord_Assign(xLiveStatRecord, &xLiveStatRecord2);
    xLiveStatRecord2.field_8.destroy();
}

// A44B60
void StringRecord_CopyConstruct(Object_3* self, Object_5* object) {
    if (!self) return;
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    auto* legacySboString = &self->field_8;
    legacySboString->field_18 = 15;
    legacySboString->field_14 = 0;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, &object->field_8, 0, -1);
}

// A44E20
void StatRecordHeap_Pop(XLiveStatRecord* self, s32 extra, XLiveStatRecord* xLiveStatRecord, s32 arg2, s32 arg3, s32 arg4, char* to, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22) {
    XLiveStatRecord& xLiveStatRecord3 = argumentObject<XLiveStatRecord>(2);
    exe::XLiveStatRecord_Assign(xLiveStatRecord, self);
    OnGameStack<XLiveStatRecord, 80> xLiveStatRecord2_;
    XLiveStatRecord& xLiveStatRecord2 = *xLiveStatRecord2_.get();
    exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord2, &xLiveStatRecord3);
    const s32 value = (extra - s32(addressOf(self))) / 80;
    const s32 value2 = value;
    exe::function_A44C20_placed(self, 0, value2, &xLiveStatRecord2);
    xLiveStatRecord3.field_8.destroy();
}

// A45510
void StringRecordList_Clear(Object_11* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_0->field_28 >= 16u) exe::free(child_0->field_14);
            child_0->field_28 = 15u;
            child_0->field_24 = 0;
            part<u8>(child_0->field_14, 0) = 0;
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// A45620
Object_14* StringRecordList_EraseNode(Object_13* self, Object_14* object, s32 arg2, Object_15* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        if (object2->field_28 >= 16u) exe::free(object2->field_14);
        object2->field_28 = 15u;
        object2->field_24 = 0;
        part<u8>(object2->field_14, 0) = 0;
        exe::free(object2);
        --self->field_8;
    }
    object->field_0 = arg2;
    object->field_4.address = addressOf(child_0);
    return object;
}

// A456D0
Object_17* StringRecordList_AllocateNode(s32 arg1, s32 arg2, Object_5* object) {
    auto* allocate2 = as<Object_17>(allocate(48u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::function_A44B60(&allocate2->field_8, object);
    return allocate2;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_A44920), "auto_shared_containers", "StatRecord_Swap", GAME_REGISTERS(StatRecord_Swap)},
    {EXE_ROW(fn::network::fn_A44B60), "auto_shared_containers", "StringRecord_CopyConstruct", GAME_REGISTERS(StringRecord_CopyConstruct)},
    {EXE_ROW(fn::network::fn_A44E20), "auto_shared_containers", "StatRecordHeap_Pop", GAME_REGISTERS(StatRecordHeap_Pop)},
    {EXE_ROW(fn::network::fn_A45510), "auto_shared_containers", "StringRecordList_Clear", GAME_MEMBER(StringRecordList_Clear)},
    {EXE_ROW(fn::network::fn_A45620), "auto_shared_containers", "StringRecordList_EraseNode", GAME_MEMBER(StringRecordList_EraseNode)},
    {EXE_ROW(fn::network::fn_A456D0), "auto_shared_containers", "StringRecordList_AllocateNode", GAME_STDCALL(StringRecordList_AllocateNode)},
};
extern "C" const x32::Fn k3a_00A44920 = GAME_REGISTERS(StatRecord_Swap); extern "C" void k3_00A44920(x32::Cpu& c) { k3a_00A44920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A44B60 = GAME_REGISTERS(StringRecord_CopyConstruct); extern "C" void k3_00A44B60(x32::Cpu& c) { k3a_00A44B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45510 = GAME_MEMBER(StringRecordList_Clear); extern "C" void k3_00A45510(x32::Cpu& c) { k3a_00A45510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45620 = GAME_MEMBER(StringRecordList_EraseNode); extern "C" void k3_00A45620(x32::Cpu& c) { k3a_00A45620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A456D0 = GAME_STDCALL(StringRecordList_AllocateNode); extern "C" void k3_00A456D0(x32::Cpu& c) { k3a_00A456D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
