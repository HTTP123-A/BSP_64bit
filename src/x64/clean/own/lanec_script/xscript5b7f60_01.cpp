// xscript5b7f60_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript5b7f60_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript5b7f60 {
namespace {
// 5B7F60
ObserverSlot* ObserverSlot_Set(ObserverSlot* self, Observer* observer) {
    auto* observer_14 = self->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, self);
    }
    return self;
}

// 5CF0F0
// to polish: 6 places without a name
void STL_ChatOverlayList_DestroyNodeValue(Object_13* self) {
    as<String>(advance(self, 12))->destroy();
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(self, 4) * 2 + 2);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_8, sizedStoragePool, 1);
    }
}

// 696890
s32 STL_allocator_allocate(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 6978D0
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

// 698010
void STL_FillObjects(s32 i, s32 arg2, s32 arg3) {
    for (; i != arg2; i += 16) exe::STL_Vector_Assign(i, arg3);
}

// 6980E0
Object_22* STL_UninitCopy_WordVector16(Object_21* self, Object_21* object, Object_22* object2, u32, u32, u32) {
    Object_23 local{};
    local.field_1C.address = addressOf(object);
    local.field_18.address = addressOf(object2);
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    for (; self != local.field_1C.get(); ++self) {
        local.field_14.address = addressOf(object2);
        local.field_10.address = addressOf(object2);
        if (object2) exe::STL_CheckedWordVector_CopyConstruct(object2, &local);
        const s32 value_4 = object2->field_4;
        object2->field_4 = self->field_4;
        self->field_4 = value_4;
        const s32 value_8 = object2->field_8;
        object2->field_8 = self->field_8;
        self->field_8 = value_8;
        const s32 value_C = object2->field_C;
        object2->field_C = self->field_C;
        object2 = advance(object2, 16);
        self->field_C = value_C;
    }
    const s32 value_42 = local.field_4;
    if (value_42 != 0) exe::free(value_42);
    return object2;
}

// 6981C0
// to polish: 4 places without a name
void STL_SwapBackward_WordVector16(Object_24* object, Object_24* object2, Object_25* object3) {
    if (object != object2) {
        for (;;) {
            const s32 value = at<s32>(object3, -12);
            auto* object4 = advance(object2, -16);
            --object3;
            object3->field_4 = at<s32>(object2, -12);
            object4->field_4 = value;
            const s32 value_8 = object3->field_8;
            object3->field_8 = object4->field_8;
            object4->field_8 = value_8;
            const s32 value_C = object3->field_C;
            object3->field_C = object4->field_C;
            object4->field_C = value_C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 698310
s32 STL_TagDispatch_698310(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN_WordVector16(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 698380
void STL_TagDispatch_698380(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_SwapBackward_WordVector16(arg1, arg2, arg3);
}

// 698400
void STL_Vector_InsertN_WordVector16(Object_26* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    Object_27 local{};
    local.field_14.address = addressOf(self);
    exe::STL_CheckedWordVector_CopyConstruct(&local, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::STL_xlen_throw();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::STL_TagDispatch(self, value5, value_8, value_8);
                exe::STL_TagDispatch_698380(arg2, value5, local.field_10);
                exe::STL_FillObjects(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::STL_TagDispatch(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::STL_TagDispatch_698310(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::STL_FillObjects(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            u32 value8 = u32(s32(maxItems(16)) - value7) >= value ? u32(s32(value) + value7) : 0u;
            const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
            if (value8 < u32(value9 + s32(arg3))) {
                const s32 value10 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
                value8 = value10 + s32(arg3);
            }
            const s32 allocate2 = exe::STL_allocator_allocate(value8);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10, 0) = 0;
            const s32 tagDispatch = exe::STL_TagDispatch_698310(self, exe::STL_UninitCopy_WordVector16(value_42, arg2, allocate2, self, allocate2, local.field_10), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10, 0) = 0;
            exe::STL_UninitCopy_WordVector16(arg2, value_83, tagDispatch, self, tagDispatch, local.field_10);
            const s32 value_43 = self->field_4;
            const s32 value11 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value12 = s32(arg3) + value11;
            if (value_43 != 0) {
                exe::STL_inst(value_43, self->field_8, self, tagDispatch);
                exe::free(self->field_4);
            }
            self->field_C = s32(value8 * 16) + allocate2;
            self->field_8 = value12 * 16 + allocate2;
            self->field_4 = allocate2;
        }
    }
    const s32 value_44 = local.field_4;
    if (value_44 != 0) exe::free(value_44);
}

// 6A1460
void STL_Tree_MapIndex_IntKey_N18B(Object_6* self, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_7 part; u8 rest[4]; } local_{};
    Object_7& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0;
        auto* n18B = exe::STL_Tree_InsertHint_IntKey_N18B(self, &local.field_8, self, child_4, &local);
        self = n18B->field_0.get();
        child_4 = n18B->field_4.get();
    }
}

// 6A6EE0
void STL_StringVectorGroupRange_Destroy(Object_49* self, Object_49* object, u32, u32) {
    for (auto* object2 = self; object2 != object; ++object2) {
        const s32 value_4 = object2->field_4;
        if (value_4 != 0) {
            exe::STL_StringVectorRange_Destroy(value_4, object2->field_8, object2, self);
            exe::free(object2->field_4);
        }
        object2->field_4 = 0;
        object2->field_8 = 0;
        object2->field_C = 0;
    }
}

// 6DE3D0
void MarkerManager_BindUnitMarkerStub(u32, u32) {

}

// 7FA880
void STL_ProfileTransientTree_EraseSubtree(s32 value, Object_50* object) {
    if (object->field_29 == 0) {
        for (;;) {
            exe::STL_ProfileTransientTree_EraseSubtree(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::STL_ProfileTransientPair_DestroyStrings(&object->field_C);
            exe::free(object);
            if (child_0->field_29 != 0) break;
            object = child_0;
        }
    }
}

// 82BAC0
void function_82BAC0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_82B0E0(arg1, arg2, arg3);
}

// 82D910
void STL_Vector_InsertN(Object_1* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { Object_2 part; u8 rest[4]; } local_{};
    Object_2& local = local_.part;
    local.field_14.address = addressOf(self);
    exe::NativeStringPair_CopyConstruct(&local, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_82B9E0();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_82CE40(self, value5, value_8, value_8);
                exe::function_82BAC0(arg2, value5, local.field_10);
                exe::function_82B380(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_82CE40(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_82C6A0(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::function_82B380(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_8288D0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10, 0) = 0;
            const s32 result2 = exe::function_82C6A0(self, exe::function_82B720(value_42, arg2, result, self, result, local.field_10), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10, 0) = 0;
            exe::function_82B720(arg2, value_83, result2, self, result2, local.field_10);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::function_82C6E0(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->field_8 = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    exe::NativeStringPair_Destruct(&local);
}

// 82E700
TrafficRecord* STL_CopyTrafficRecords(Object_10* object, Object_10* object2, TrafficRecord* trafficRecord) {
    for (; object != object2; ++object) {
        exe::TrafficRecord_Assign(trafficRecord, object);
        trafficRecord->field_4C = object->field_4C;
        trafficRecord = advance(trafficRecord, 80);
    }
    return trafficRecord;
}

// 82EAB0
s32 STL_UncheckedCopyTrafficRecords(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyTrafficRecords(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 80;
    return value * 80 + arg3;
}

// 96B510
Object_31* function_96B510(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_31>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// A4D46A
s32 function_A4D46A(s32 arg1) {
    return call<s32>(imported(kImport_xlive_5007), 0, {arg1});
}

// A6FE70
Object_29* luaS_newudata(Object_28* self, s32 extra, s32 arg1) {
    if (u32(extra) > u32(-27)) exe::luaM_toobig(self);
    auto* result = exe::luaM_realloc(self, 0, extra + 24);
    const u32 value_14 = self->field_10->field_14;
    result->field_10 = extra;
    result->field_5 = u8(value_14 & 3);
    result->field_4 = 7;
    result->field_8 = 0;
    result->field_C = arg1;
    result->field_0.address = (*self->field_10->field_70.get()).address;
    (*self->field_10->field_70.get()).address = addressOf(result);
    return result;
}

// A8FDC0
s32 ShadowTarget_GetField1C(ShadowTarget* self) {
    return self->field_1C;
}

// BDEE60
// to polish: 4 places without a name
VfsMountRecord* VfsMountRecord_CopyForNode(VfsMountRecord* self, s32* to) {
    auto* string = &self->field_4;
    auto* string2 = as<String>(to + 1);
    self->field_0 = *to;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    at<s32>(string, 8) = at<s32>(string2, 8);
    at<u8>(string, 12) = at<u8>(string2, 12);
    return self;
}

// BEA9E0
bool PcStorage_StateIsZeroOrOne(PcStorage* self) {
    const s32 value_8 = self->field_8;
    if (value_8 != 0 && value_8 != 1) return false;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::ObserverSlot_Set), "lanec_script", "ObserverSlot_Set", GAME_MEMBER(ObserverSlot_Set)},
    {EXE_ROW(fn::other::STL_ChatOverlayList_DestroyNodeValue), "lanec_script", "STL_ChatOverlayList_DestroyNodeValue", GAME_MEMBER(STL_ChatOverlayList_DestroyNodeValue)},
    {EXE_ROW(fn::other::STL_allocator_allocate_00696890), "lanec_script", "STL_allocator_allocate", GAME_MEMBER(STL_allocator_allocate)},
    {EXE_ROW(fn::other::STL_xlen_throw_006978d0), "lanec_script", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::other::STL_FillObjects_00698010), "lanec_script", "STL_FillObjects", GAME_CDECL(STL_FillObjects)},
    {EXE_ROW(fn::app::STL_UninitCopy_WordVector16_006980e0), "lanec_script", "STL_UninitCopy_WordVector16", GAME_REGISTERS(STL_UninitCopy_WordVector16)},
    {EXE_ROW(fn::other::STL_SwapBackward_WordVector16_006981c0), "lanec_script", "STL_SwapBackward_WordVector16", GAME_CDECL(STL_SwapBackward_WordVector16)},
    {EXE_ROW(fn::other::STL_TagDispatch_00698310), "lanec_script", "STL_TagDispatch_698310", GAME_MEMBER(STL_TagDispatch_698310)},
    {EXE_ROW(fn::other::STL_TagDispatch_00698380), "lanec_script", "STL_TagDispatch_698380", GAME_CDECL(STL_TagDispatch_698380)},
    {EXE_ROW(fn::script::STL_Vector_InsertN_WordVector16), "lanec_script", "STL_Vector_InsertN_WordVector16", GAME_MEMBER(STL_Vector_InsertN_WordVector16)},
    {EXE_ROW(fn::script::STL_Tree_MapIndex_IntKey_N18B), "lanec_script", "STL_Tree_MapIndex_IntKey_N18B", GAME_MEMBER(STL_Tree_MapIndex_IntKey_N18B)},
    {EXE_ROW(fn::other::STL_StringVectorGroupRange_Destroy_006A6EE0), "lanec_script", "STL_StringVectorGroupRange_Destroy", GAME_REGISTERS(STL_StringVectorGroupRange_Destroy)},
    {EXE_ROW(fn::mission::markerBindUnit), "lanec_script", "MarkerManager_BindUnitMarkerStub", GAME_STDCALL(MarkerManager_BindUnitMarkerStub)},
    {EXE_ROW(fn::other::STL_ProfileTransientTree_EraseSubtree), "lanec_script", "STL_ProfileTransientTree_EraseSubtree", GAME_MEMBER(STL_ProfileTransientTree_EraseSubtree)},
    {EXE_ROW(fn::script::fn_82BAC0), "lanec_script", "function_82BAC0", GAME_CDECL(function_82BAC0)},
    {EXE_ROW(fn::script::STL_Vector_InsertN), "lanec_script", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::other::STL_CopyTrafficRecords_0082E700), "lanec_script", "STL_CopyTrafficRecords", GAME_CDECL(STL_CopyTrafficRecords)},
    {EXE_ROW(fn::other::STL_UncheckedCopyTrafficRecords_0082EAB0), "lanec_script", "STL_UncheckedCopyTrafficRecords", GAME_CDECL(STL_UncheckedCopyTrafficRecords)},
    {EXE_ROW(fn::mission::fn_96B510), "lanec_script", "function_96B510", GAME_STDCALL(function_96B510)},
    {EXE_ROW(fn::menu::revertVideoCall), "lanec_script", "function_A4D46A", GAME_STDCALL(function_A4D46A)},
    {EXE_ROW(fn::script::luaS_newudata), "lanec_script", "luaS_newudata", GAME_REGISTERS(luaS_newudata)},
    {EXE_ROW(fn::render::BSP_ShadowTarget_GetField1C), "lanec_script", "ShadowTarget_GetField1C", GAME_MEMBER(ShadowTarget_GetField1C)},
    {EXE_ROW(fn::script::VfsMountRecord_CopyForNode), "lanec_script", "VfsMountRecord_CopyForNode", GAME_MEMBER(VfsMountRecord_CopyForNode)},
    {EXE_ROW(fn::script::PcStorage_StateIsZeroOrOne), "lanec_script", "PcStorage_StateIsZeroOrOne", GAME_MEMBER(PcStorage_StateIsZeroOrOne)},
};
extern "C" const x32::Fn k3a_005CF0F0 = GAME_MEMBER(STL_ChatOverlayList_DestroyNodeValue); extern "C" void k3_005CF0F0(x32::Cpu& c) { k3a_005CF0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00696890 = GAME_MEMBER(STL_allocator_allocate); extern "C" void k3_00696890(x32::Cpu& c) { k3a_00696890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006978D0 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_006978D0(x32::Cpu& c) { k3a_006978D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00698010 = GAME_CDECL(STL_FillObjects); extern "C" void k3_00698010(x32::Cpu& c) { k3a_00698010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006980E0 = GAME_REGISTERS(STL_UninitCopy_WordVector16); extern "C" void k3_006980E0(x32::Cpu& c) { k3a_006980E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006981C0 = GAME_CDECL(STL_SwapBackward_WordVector16); extern "C" void k3_006981C0(x32::Cpu& c) { k3a_006981C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00698310 = GAME_MEMBER(STL_TagDispatch_698310); extern "C" void k3_00698310(x32::Cpu& c) { k3a_00698310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00698380 = GAME_CDECL(STL_TagDispatch_698380); extern "C" void k3_00698380(x32::Cpu& c) { k3a_00698380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A6EE0 = GAME_REGISTERS(STL_StringVectorGroupRange_Destroy); extern "C" void k3_006A6EE0(x32::Cpu& c) { k3a_006A6EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FA880 = GAME_MEMBER(STL_ProfileTransientTree_EraseSubtree); extern "C" void k3_007FA880(x32::Cpu& c) { k3a_007FA880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082BAC0 = GAME_CDECL(function_82BAC0); extern "C" void k3_0082BAC0(x32::Cpu& c) { k3a_0082BAC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E700 = GAME_CDECL(STL_CopyTrafficRecords); extern "C" void k3_0082E700(x32::Cpu& c) { k3a_0082E700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082EAB0 = GAME_CDECL(STL_UncheckedCopyTrafficRecords); extern "C" void k3_0082EAB0(x32::Cpu& c) { k3a_0082EAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096B510 = GAME_STDCALL(function_96B510); extern "C" void k3_0096B510(x32::Cpu& c) { k3a_0096B510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8FDC0 = GAME_MEMBER(ShadowTarget_GetField1C); extern "C" void k3_00A8FDC0(x32::Cpu& c) { k3a_00A8FDC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
