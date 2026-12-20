// xai419960_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai419960_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai419960 {
namespace {
// 419960
Object_2* STL_Pod8Range_UninitializedCopy(Object_1* self, Object_1* last, Object_2* destination, u32, u32, u32) {
    for (; self != last; ++self) {
        if (destination) {
            destination->field_0 = self->field_0;
            destination->field_4 = self->field_4;
        }
        destination = advance(destination, 8);
    }
    return destination;
}

// 41C7E0
void STL_Pod8Range_UninitializedFillN(Object_3* self, s32 count, Object_4* value, u32, u32, u32) {
    for (; count != 0; --count) {
        if (self) {
            self->field_0 = value->field_0;
            self->field_4 = value->field_4;
        }
        self = advance(self, 8);
    }
}

// 41DAC0
// to polish: 4 places without a name
void STL_Pod8Range_CopyBackward(Object_5* object, Object_5* object2, s32 arg3) {
    if (object != object2) {
        Object_6* object3 = pointer<Object_6>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 41E200
void STL_List_Clear(Object_20* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::DYN_ConvexHull_Destroy(&child_0->field_8);
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 4203A0
void STL_xlen_throw() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 468C90
void STL_CheckedDwordVector_ClearEmbedded8(s32 value) {
    Object_9* object = pointer<Object_9>(value + 8);
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4, value_8);
    const s32 value_4 = object->field_4;
    checked::checkIteratorRange(value_4, object->field_8);
    u32 local[2]{};
    exe::STL_CheckedDwordVector_EraseRange(object, local, object, value_4, object, value_8);
}

// 4C2C80
s32 SceneRecordList_PushBack(SceneRecordList* self, s32 arg1) {
    auto* allocate2 = as<Object_11>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0.address = 0;
        allocate2->field_4.address = 0;
        allocate2->field_8 = 0;
    }
    allocate2->field_8 = arg1;
    allocate2->field_0.address = self->field_8.address;
    if (self->field_0 == 0) {
        self->field_4.address = addressOf(allocate2);
        self->field_8.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->field_0;
        return arg1;
    }
    self->field_8->field_4.address = addressOf(allocate2);
    self->field_8.address = addressOf(allocate2);
    allocate2->field_4.address = 0;
    ++self->field_0;
    return arg1;
}

// 522B70
Ref<Object_25>* TMPL_DList_EraseNode(Object_23* self, Object_24* object) {
    auto* child_0 = object->field_0.get();
    if (!child_0) {
        self->field_4.address = object->field_4.address;
    }
    else {
        child_0->field_4.address = object->field_4.address;
    }
    auto* child_02 = object->field_0.get();
    if (!object->field_4) {
        --self->field_0;
        self->field_8.address = addressOf(child_02);
        exe::free(object);
        return nullptr;
    }
    auto* child_4 = object->field_4.get();
    (*child_4).address = addressOf(child_02);
    --self->field_0;
    exe::free(object);
    return child_4;
}

// 6D6200
void function_6D6200() {

}

// 6F7B50
void function_6F7B50() {

}

// 7018C0
void function_7018C0() {

}

// 752120
void Metric_AddInt(Metric* self, s32 arg1, s32* to) {
    auto* result = exe::function_A51E50(8);
    if (!result) {
        result = nullptr;
    }
    else {
        result->field_0 = kTable_Metric;
        result->field_4 = *to;
    }
    Ref<Object_13> local{};
    local.address = addressOf(result);
    call(u32(self->field_8->field_4), &self->field_8, {arg1, &local});
}

// 752170
void Metric_AddBool(Metric* self, s32 arg1, u8* to) {
    auto* result = as<Object_15>(exe::function_A51E50(8));
    if (!result) {
        result = nullptr;
    }
    else {
        result->field_0 = kTable_Metric_;
        result->field_4 = *to;
    }
    Ref<Object_15> local{};
    local.address = addressOf(result);
    call(u32(self->field_8->field_4), &self->field_8, {arg1, &local});
}

// 752D50
SessionMessage* SessionMessage_METRICSSESSION_Construct(SessionMessage* self, s32 id, char* host) {
    String& string = argumentObject<String>(1);
    exe::SessionMessage_ConstructBase(self, 233);
    self->field_4 = 1;
    const s32 length2 = string.length;
    auto* string2 = &self->name;
    self->vtable = kText_u;
    string2->length = 0;
    string2->characters.address = 0;
    auto* characters = string.characters.get();
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), characters, u32(string2->length));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// 78BA70
void function_78BA70(Object_26* self, Object_26* object, u32, u32) {
    for (; self != object; ++self) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) exe::free(value_4);
        self->field_4 = 0;
        self->field_8 = 0;
        self->field_C = 0;
    }
}

// 888750
void function_888750() {

}

// 8DA160
void function_8DA160() {

}

// 920EC0
void function_920EC0() {

}

// 941310
void function_941310() {

}

// 96B4C0
Object_19* STL_WarningRosterList_AllocateCopyNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_19>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// A4B410
void XLiveHostQos_Cancel_Copy(XLiveHostQos* self) {
    if (u32(self->field_8C - 1) > 3u) return;
    const s32 value_88 = self->field_88;
    if (value_88 != 0) {
        exe::function_A4D45E(value_88);
        self->field_88 = 0;
    }
    self->field_78 = 0;
    self->field_8C = 0;
    self->field_90 = 1;
}

// A4D476
void function_A4D476() {
    call(imported(kImport_xlive_5003), 0);
}

// A4D488
s32 function_A4D488(s32 peer) {
    return call<s32>(imported(kImport_xlive_56), 0, {peer});
}

// A4D5EA
s32 XOnlineCleanup() {
    return call<s32>(imported(kImport_xlive_5311), 0);
}

// A4D5F6
s32 XNetQosListen(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return call<s32>(imported(kImport_xlive_69), 0, {arg1, arg2, arg3, arg4, arg5});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::STL_Pod8Range_UninitializedCopy), "lanec_ai", "STL_Pod8Range_UninitializedCopy", GAME_REGISTERS(STL_Pod8Range_UninitializedCopy)},
    {EXE_ROW(fn::ai::STL_Pod8Range_UninitializedFillN), "lanec_ai", "STL_Pod8Range_UninitializedFillN", GAME_REGISTERS(STL_Pod8Range_UninitializedFillN)},
    {EXE_ROW(fn::ai::STL_Pod8Range_CopyBackward), "lanec_ai", "STL_Pod8Range_CopyBackward", GAME_CDECL(STL_Pod8Range_CopyBackward)},
    {EXE_ROW(fn::other::STL_List_Clear_0041E200), "lanec_ai", "STL_List_Clear", GAME_MEMBER(STL_List_Clear)},
    {EXE_ROW(fn::ai::STL_xlen_throw), "lanec_ai", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::other::STL_CheckedDwordVector_ClearEmbedded8_00468C90), "lanec_ai", "STL_CheckedDwordVector_ClearEmbedded8", GAME_MEMBER(STL_CheckedDwordVector_ClearEmbedded8)},
    {EXE_ROW(fn::ai::SceneRecordList_PushBack), "lanec_ai", "SceneRecordList_PushBack", GAME_MEMBER(SceneRecordList_PushBack)},
    {EXE_ROW(fn::other::TMPL_DList_EraseNode_00522b70), "lanec_ai", "TMPL_DList_EraseNode", GAME_MEMBER(TMPL_DList_EraseNode)},
    {EXE_ROW(fn::ai::function_6D6200), "lanec_ai", "function_6D6200", GAME_STDCALL(function_6D6200)},
    {EXE_ROW(fn::ai::function_6F7B50), "lanec_ai", "function_6F7B50", GAME_STDCALL(function_6F7B50)},
    {EXE_ROW(fn::ai::function_7018C0), "lanec_ai", "function_7018C0", GAME_STDCALL(function_7018C0)},
    {EXE_ROW(fn::ai::Metric_AddInt), "lanec_ai", "Metric_AddInt", GAME_MEMBER(Metric_AddInt)},
    {EXE_ROW(fn::ai::Metric_AddBool), "lanec_ai", "Metric_AddBool", GAME_MEMBER(Metric_AddBool)},
    {EXE_ROW(fn::ai::SessionMessage_METRICSSESSION_Construct), "lanec_ai", "SessionMessage_METRICSSESSION_Construct", GAME_MEMBER(SessionMessage_METRICSSESSION_Construct)},
    {EXE_ROW(fn::network::fn_78BA70), "lanec_ai", "function_78BA70", GAME_REGISTERS(function_78BA70)},
    {EXE_ROW(fn::script::fn_888750), "lanec_ai", "function_888750", GAME_STDCALL(function_888750)},
    {EXE_ROW(fn::ai::function_8DA160), "lanec_ai", "function_8DA160", GAME_STDCALL(function_8DA160)},
    {EXE_ROW(fn::ai::function_920EC0), "lanec_ai", "function_920EC0", GAME_STDCALL(function_920EC0)},
    {EXE_ROW(fn::ai::function_941310), "lanec_ai", "function_941310", GAME_STDCALL(function_941310)},
    {EXE_ROW(fn::ai::STL_WarningRosterList_AllocateCopyNode), "lanec_ai", "STL_WarningRosterList_AllocateCopyNode", GAME_STDCALL(STL_WarningRosterList_AllocateCopyNode)},
    {EXE_ROW(fn::network::BSP_XLiveHostQos_Cancel_Copy), "lanec_ai", "XLiveHostQos_Cancel_Copy", GAME_MEMBER(XLiveHostQos_Cancel_Copy)},
    {EXE_ROW(fn::shared::fn_A4D476), "lanec_ai", "function_A4D476", GAME_STDCALL(function_A4D476)},
    {EXE_ROW(fn::network::fn_A4D488), "lanec_ai", "function_A4D488", GAME_STDCALL(function_A4D488)},
    {EXE_ROW(fn::other::XOnlineCleanup), "lanec_ai", "XOnlineCleanup", GAME_STDCALL(XOnlineCleanup)},
    {EXE_ROW(fn::other::XNetQosListen), "lanec_ai", "XNetQosListen", GAME_STDCALL(XNetQosListen)},
};
extern "C" const x32::Fn k3a_0041E200 = GAME_MEMBER(STL_List_Clear); extern "C" void k3_0041E200(x32::Cpu& c) { k3a_0041E200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00522B70 = GAME_MEMBER(TMPL_DList_EraseNode); extern "C" void k3_00522B70(x32::Cpu& c) { k3a_00522B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078BA70 = GAME_REGISTERS(function_78BA70); extern "C" void k3_0078BA70(x32::Cpu& c) { k3a_0078BA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00888750 = GAME_STDCALL(function_888750); extern "C" void k3_00888750(x32::Cpu& c) { k3a_00888750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4B410 = GAME_MEMBER(XLiveHostQos_Cancel_Copy); extern "C" void k3_00A4B410(x32::Cpu& c) { k3a_00A4B410(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
