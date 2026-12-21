// xcontainersa45d90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainersa45d90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayouta45d90e {
namespace {
// A45F70
Object_14* StringPairList_AllocateNode(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_14>(allocate(72u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* legacySboStringPair = &allocate2->field_8;
    if (legacySboStringPair) exe::LegacySboStringPair_Construct(legacySboStringPair, arg3);
    return allocate2;
}

// A46010
void StringRecordList_InsertN(Length_error_std* self, u32, Object_17* object, s32 arg3, s32 arg4) {
    for (;;) {
        if (arg3 == 0) return;
        auto* result = exe::function_A456D0(object, object->field_4, arg4);
        exe::function_A45150(self, 1);
        object->field_4.address = addressOf(result);
        --arg3;
        (*result->field_4.get()).address = addressOf(result);
    }
}

// A460E0
s32 StatRecordHeap_Sort(s32 value, s32 extra) {
    const s32 value2 = (extra - value) / 80;
    const s32 value3 = value2;
    if (value3 <= 1) return value3;
    s32 value4 = extra - 80;
    const s32 value5 = 80 - value;
    OnGameStack<XLiveStatRecord, 84> xLiveStatRecord_;
    XLiveStatRecord& xLiveStatRecord = *xLiveStatRecord_.get();
    for (;;) {
        xLiveStatRecord.field_50 = 0;
        exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord, value4);
        exe::function_A44E20_placed(value, value4, value4, &xLiveStatRecord);
        value4 -= 80;
        const s32 value6 = (value5 + value4) / 80;
        const s32 value7 = value6;
        if (value7 <= 1) return value7;
    }
}

// A46760
void StringRecordList_PrependN(Length_error_std* self, s32 arg1, s32 arg2) {
    exe::function_A46010(self, self, self->field_4->field_0, arg1, arg2);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_A45F70), "auto_shared_containers", "StringPairList_AllocateNode", GAME_STDCALL(StringPairList_AllocateNode)},
    {EXE_ROW(fn::network::fn_A46010), "auto_shared_containers", "StringRecordList_InsertN", GAME_MEMBER(StringRecordList_InsertN)},
    {EXE_ROW(fn::network::fn_A460E0), "auto_shared_containers", "StatRecordHeap_Sort", GAME_REGISTERS(StatRecordHeap_Sort)},
    {EXE_ROW(fn::network::fn_A46760), "auto_shared_containers", "StringRecordList_PrependN", GAME_MEMBER(StringRecordList_PrependN)},
};
extern "C" const x32::Fn k3a_00A45F70 = GAME_STDCALL(StringPairList_AllocateNode); extern "C" void k3_00A45F70(x32::Cpu& c) { k3a_00A45F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46010 = GAME_MEMBER(StringRecordList_InsertN); extern "C" void k3_00A46010(x32::Cpu& c) { k3a_00A46010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A460E0 = GAME_REGISTERS(StatRecordHeap_Sort); extern "C" void k3_00A460E0(x32::Cpu& c) { k3a_00A460E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46760 = GAME_MEMBER(StringRecordList_PrependN); extern "C" void k3_00A46760(x32::Cpu& c) { k3a_00A46760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
