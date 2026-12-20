// xscene413330_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene413330_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene413330 {
namespace {
// 413330
s32 STL_allocate_48B(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 48u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 48)));
}

// 4C7DD0
void GamePayloadLists_ClearActualStorage(GamePayloadLists* self) {
    auto* object = &self->field_7138;
    s32 value = 4;
    Object_44* child_03{};
    Object_44* child_04{};
    for (;;) {
        auto* child_05 = object->field_0->field_0.get();
        for (;;) {
            child_04 = object->field_0.get();
            if (addressOf(object) - 4u != addressOf(object) - 4u) call(::game::exe::fn::crt::invalidParameter, 0);
            if (child_05 == child_04) break;
            if (child_05 == object->field_0.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            exe::free(child_05->field_8);
            if (child_05 == object->field_0.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            child_05 = child_05->field_0.get();
        }
        auto* child_0 = object->field_0.get();
        auto* child_02 = child_0->field_0.get();
        child_0->field_0.address = addressOf(child_0);
        auto* child_06 = object->field_0.get();
        child_06->field_4.address = addressOf(child_06);
        object->field_4 = 0;
        if (child_02 != object->field_0.get()) {
            for (;;) {
                child_03 = child_02->field_0.get();
                exe::free(child_02);
                if (child_03 == object->field_0.get()) break;
                child_02 = child_03;
            }
        }
        object = advance(object, 12);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 4F9D80
s32 Color_StaticGrey() {
    if (g_E18D74 & 1) return s32(game::exe::var::data::data_E18D64);
    global<u32>(game::exe::var::data::data_E18D74) |= 1;
    g_E18D64 = 0.25f;
    g_E18D68 = 0.25f;
    g_E18D6C = 0.25f;
    g_E18D70 = 1.0f;
    return s32(game::exe::var::data::data_E18D64);
}

// 6A20D0
// to polish: 2 places without a name
String* STL_StringBitVectorPair_Construct(String* self, String* string, Object_27* object) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    at<s32>(self, 8) = object->field_0;
    exe::function_557820(advance(self, 12), &object->field_4);
    return self;
}

// 6A4CA0
s32 STL_BitVectorMap_Index_N2C(Object_28* self, s32 arg1) {
    s32 n2CB = exe::STL_Tree_Lbound_StrKeyCI_N2CB(self, arg1);
    u32 local[2]{};
    Object_29 local2{};
    Object_30 local3{};
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (n2CB == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, n2CB + 12)) {
        local2.field_0 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
        local2.field_10 = 0;
        auto* insertHint = exe::STL_BitVectorMap_InsertHint(self, local, self, n2CB, exe::STL_StringBitVectorPair_Construct(&local3, arg1, &local2));
        self = insertHint->field_0.get();
        n2CB = insertHint->field_4;
        const s32 value_10 = local3.field_10;
        local3.field_8 = 0;
        if (value_10 != 0) exe::free(value_10);
        auto* sizedStoragePool_4 = local3.sizedStoragePool_4.get();
        local3.field_10 = 0;
        local3.field_14 = 0;
        local3.field_18 = 0;
        if (sizedStoragePool_4) {
            const s32 value = local3.field_0 + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value, 1);
        }
        const s32 value_8 = local2.field_8;
        local2.field_0 = 0;
        if (value_8 != 0) exe::free(value_8);
        local2.field_8 = 0;
        local2.field_C = 0;
        local2.field_10 = 0;
    }
    if (!addressOf(self)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (n2CB == at<u32>(u32(addressOf(self)), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    return n2CB + 20;
}

// 787790
Object_48* function_787790(s32* self, s32* to, Object_48* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) object->field_0 = *self;
        object = advance(object, 4);
    }
    return object;
}

// 787810
Object_49* function_787810(s32* self, s32* to, Object_49* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) object->field_0 = *self;
        object = advance(object, 4);
    }
    return object;
}

// 7B7FD0
s32 BotTask_MakeRocket(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskRocket>(allocate(1800u));
    if (!allocate2) return 0;
    return exe::BotTaskRocket_Construct(allocate2, self, extra);
}

// 7FFE00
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

// 8287B0
s32 function_8287B0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 80u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 80)));
}

// 82ED80
void STL_FillTrafficRecords(TrafficRecord* trafficRecord, TrafficRecord* trafficRecord2, Object_13* object) {
    for (; trafficRecord != trafficRecord2; trafficRecord = advance(trafficRecord, 80)) {
        exe::TrafficRecord_Assign(trafficRecord, object);
        trafficRecord->field_4C = object->field_4C;
    }
}

// 82F030
TrafficRecord* STL_UninitializedCopyTrafficRecords(Object_14* self, Object_14* object, TrafficRecord* trafficRecord, u32, u32, u32) {
    for (;;) {
        if (self == object) return trafficRecord;
        if (trafficRecord) {
            exe::TrafficRecord_Copy(trafficRecord, self);
            trafficRecord->field_4C = self->field_4C;
        }
        trafficRecord = advance(trafficRecord, 80);
        self = advance(self, 80);
    }
}

// 82F160
void STL_UninitializedFillNTrafficRecords(TrafficRecord* self, s32 extra, Object_14* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            exe::TrafficRecord_Copy(self, object);
            self->field_4C = object->field_4C;
        }
        --extra;
        self = advance(self, 80);
    }
}

// 82FA00
void STL_Vector_InsertN_82FA00(Object_15* self, u32, s32 arg2, u32 arg3, Object_14* object) {
    struct { TrafficRecord part; u8 rest[4]; } trafficRecord_{};
    TrafficRecord& trafficRecord = trafficRecord_.part;
    trafficRecord.field_54.address = addressOf(self);
    exe::TrafficRecord_Copy(&trafficRecord, object);
    trafficRecord.field_4C = object->field_4C;
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 80;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 80;
            value3 = value4;
        }
        if (u32(s32(maxItems(80)) - value3) < arg3) exe::function_82B890();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 80;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 80;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 80;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_82F870(self, value9, value_8, value_8);
                exe::function_82EEE0(arg2, value9, value_8);
                exe::STL_FillTrafficRecords(arg2, value8 + arg2, &trafficRecord);
            }
            else {
                const s32 value10 = arg3 * 80;
                exe::function_82F870(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 80;
                exe::function_82F440(self, value_82, s32(arg3) - value11, &trafficRecord);
                self->field_8 += value10;
                exe::STL_FillTrafficRecords(arg2, self->field_8 - value10, &trafficRecord);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(80)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 80;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_47BFF0(self) + s32(arg3));
            }
            const s32 result = exe::function_8287B0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            trafficRecord.field_50.field_0 = 0;
            const s32 result2 = exe::function_82F440(self, exe::STL_UninitializedCopyTrafficRecords(value_42, arg2, result, self, result, at<s32>(&trafficRecord.field_50, 0)), arg3, &trafficRecord);
            const s32 value_83 = self->field_8;
            trafficRecord.field_50.field_0 = 0;
            exe::STL_UninitializedCopyTrafficRecords(arg2, value_83, result2, self, result2, at<s32>(&trafficRecord.field_50, 0));
            const s32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->field_8 - value_43) / 80;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0) {
                exe::function_82F390(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 80 + result;
            self->field_8 = value17 * 80 + result;
            self->field_4 = result;
        }
    }
    exe::TrafficRecord_Destruct(&trafficRecord);
}

// 838380
Object_39* STL_UninitializedCopy8(Object_38* self, Object_38* object, Object_39* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 838FF0
// to polish: 4 places without a name
void STL_CopyBackward8(Object_40* object, Object_40* object2, s32 arg3) {
    if (object != object2) {
        Object_41* object3 = pointer<Object_41>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 839DF0
// to polish: 2 places without a name
Object_17* STL_UninitializedCopySettingsKeyedStrings(Object_16* self, Object_16* object, Object_17* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            auto* string = as<String>(advance(object2, 4));
            auto* string2 = as<String>(advance(self, 4));
            object2->field_0 = self->field_0;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
        }
        object2 = advance(object2, 20);
        self = advance(self, 20);
    }
}

// 83AE40
void STL_Vector_InsertN_83AE40(Object_21* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    SettingsRecord30 settingsRecord30{};
    settingsRecord30.field_34.address = addressOf(self);
    exe::SettingsRecord30_CopyConstruct(&settingsRecord30, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 48;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 48;
            value3 = value4;
        }
        if (u32(s32(maxItems(48)) - value3) < arg3) exe::function_420330();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 48;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 48;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 48;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_83AA90(self, value9, value_8, value_8);
                exe::function_839FA0(arg2, value9, value_8);
                exe::function_839CE0(arg2, value8 + arg2, &settingsRecord30);
            }
            else {
                const s32 value10 = arg3 * 48;
                exe::function_83AA90(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 48;
                exe::function_83A7E0(self, value_82, s32(arg3) - value11, &settingsRecord30);
                self->field_8 += value10;
                exe::function_839CE0(arg2, self->field_8 - value10, &settingsRecord30);
            }
        }
        else {
            const s32 value12 = value >> 1;
            u32 value13 = u32(s32(maxItems(48)) - value12) >= value ? u32(s32(value) + value12) : 0u;
            s32 value14{};
            if (value_4 == 0) {
                value14 = 0;
            }
            else {
                const s32 value15 = (self->field_8 - value_4) / 48;
                value14 = value15;
            }
            if (value13 < u32(value14 + s32(arg3))) value13 = exe::function_53D340(self) + s32(arg3);
            const s32 result = exe::STL_allocate_48B(value13);
            const s32 value_42 = self->field_4;
            settingsRecord30.field_30 = 0;
            const s32 result2 = exe::function_83A7E0(self, exe::function_839EE0(value_42, arg2, result, self, result, at<s32>(&settingsRecord30, 48)), arg3, &settingsRecord30);
            const s32 value_83 = self->field_8;
            settingsRecord30.field_30 = 0;
            exe::function_839EE0(arg2, value_83, result2, self, result2, at<s32>(&settingsRecord30, 48));
            const s32 value_43 = self->field_4;
            s32 value16{};
            if (value_43 == 0) {
                value16 = 0;
            }
            else {
                const s32 value17 = (self->field_8 - value_43) / 48;
                value16 = value17;
            }
            const s32 value18 = s32(arg3) + value16;
            if (value_43 != 0) {
                exe::function_422490(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = s32(value13 * 48) + result;
            self->field_8 = value18 * 48 + result;
            self->field_4 = result;
        }
    }
    exe::CountedRecord_Destruct(&settingsRecord30);
}

// 8FE420
Object_5* STL_robot_registry_lower_bound(Object_4* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    while (child_42->field_19 == 0) {
        if (!exe::compare_cstring_key_casefold(&child_42->field_C, arg1)) {
            auto* child_0 = child_42->field_0.get();
            child_4 = child_42;
            child_42 = child_0;
        }
        else {
            child_42 = child_42->field_8.get();
        }
    }
    return child_4;
}

// 900A30
Object_7* STL_robot_registry_find(Object_6* self, Object_7* object, void* to) {
    const s32 bound = exe::STL_robot_registry_lower_bound(self, to);
    Object_8 local{};
    local.field_4 = bound;
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_8 local2{};
    Object_8* object2{};
    if (bound != value_4 && !exe::compare_cstring_key_casefold(to, bound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->field_0.address = object2->field_0.address;
    object->field_4 = value_42;
    return object;
}

// 96C220
Object_24* function_96C220(Object_23* self, Object_24* object, s32 arg2, Object_25* object2) {
    if (!arg2) call(::game::exe::fn::crt::invalidParameter, 0);
    if (addressOf(object2) == at<u32>(u32(arg2), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// A4C760
bool MovieDecoder_ReturnFalse() {
    return false;
}

// A86540
// to polish: 6 places without a name
void SoundStreamControls_Reserve(SoundStreamControls* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    auto* new_ = exe::operator_new(capacity * 12);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_47>(advance(child_0, i * 12));
            at<s32>(object, i * 12) = at<s32>(child_0, i * 12);
            at<s32>(object, i * 12 + 4) = object2->field_4;
            at<s32>(object, i * 12 + 8) = object2->field_8;
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = capacity;
}

// A9AF90
Object_34* function_A9AF90(Object_33* self, Object_34* object, u32) {
    const s32 value_0 = self->field_0;
    auto* child_4 = self->field_4.get();
    object->field_0 = value_0;
    object->field_4.address = addressOf(child_4);
    if (value_0 == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* child_42 = self->field_4->field_4.get();
    self->field_4.address = addressOf(child_42);
    if (addressOf(child_42) == at<u32>(u32(self->field_0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    return object;
}

// B7E740
Object_2* ResourceParserMap_Find(ResourceParserMap* self, Object_2* object, s32 arg2) {
    const s32 lowerBound = exe::ResourceParserMap_LowerBound(self, arg2);
    Object_3 local{};
    local.field_4 = lowerBound;
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_4 = self->field_4;
    local.resourceParserMap_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.resourceParserMap_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->resourceParserMap_0.address = object2->resourceParserMap_0.address;
    object->field_4 = value_42;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_allocate_48B_00413330), "lanec_scene", "STL_allocate_48B", GAME_MEMBER(STL_allocate_48B)},
    {EXE_ROW(fn::scene::GamePayloadLists_ClearActualStorage), "lanec_scene", "GamePayloadLists_ClearActualStorage", GAME_MEMBER(GamePayloadLists_ClearActualStorage)},
    {EXE_ROW(fn::other::BSP_Color_StaticGrey), "lanec_scene", "Color_StaticGrey", GAME_STDCALL(Color_StaticGrey)},
    {EXE_ROW(fn::other::STL_StringBitVectorPair_Construct_006A20D0), "lanec_scene", "STL_StringBitVectorPair_Construct", GAME_MEMBER(STL_StringBitVectorPair_Construct)},
    {EXE_ROW(fn::other::STL_BitVectorMap_Index_N2C_006A4CA0), "lanec_scene", "STL_BitVectorMap_Index_N2C", GAME_MEMBER(STL_BitVectorMap_Index_N2C)},
    {EXE_ROW(fn::network::fn_787790), "lanec_scene", "function_787790", GAME_REGISTERS(function_787790)},
    {EXE_ROW(fn::network::fn_787810), "lanec_scene", "function_787810", GAME_REGISTERS(function_787810)},
    {EXE_ROW(fn::weapons::BSP_BotTask_MakeRocket), "lanec_scene", "BotTask_MakeRocket", GAME_REGISTERS(BotTask_MakeRocket)},
    {EXE_ROW(fn::scene::STL_xlen_throw), "lanec_scene", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::ships::fn_8287B0), "lanec_scene", "function_8287B0", GAME_MEMBER(function_8287B0)},
    {EXE_ROW(fn::other::STL_FillTrafficRecords_0082ED80), "lanec_scene", "STL_FillTrafficRecords", GAME_CDECL(STL_FillTrafficRecords)},
    {EXE_ROW(fn::app::STL_UninitializedCopyTrafficRecords_0082F030), "lanec_scene", "STL_UninitializedCopyTrafficRecords", GAME_REGISTERS(STL_UninitializedCopyTrafficRecords)},
    {EXE_ROW(fn::app::STL_UninitializedFillNTrafficRecords_0082F160), "lanec_scene", "STL_UninitializedFillNTrafficRecords", GAME_REGISTERS(STL_UninitializedFillNTrafficRecords)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0082FA00), "lanec_scene", "STL_Vector_InsertN_82FA00", GAME_MEMBER(STL_Vector_InsertN_82FA00)},
    {EXE_ROW(fn::scene::STL_UninitializedCopy8), "lanec_scene", "STL_UninitializedCopy8", GAME_REGISTERS(STL_UninitializedCopy8)},
    {EXE_ROW(fn::scene::STL_CopyBackward8), "lanec_scene", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {EXE_ROW(fn::app::STL_UninitializedCopySettingsKeyedStrings_00839D), "lanec_scene", "STL_UninitializedCopySettingsKeyedStrings", GAME_REGISTERS(STL_UninitializedCopySettingsKeyedStrings)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0083AE40), "lanec_scene", "STL_Vector_InsertN_83AE40", GAME_MEMBER(STL_Vector_InsertN_83AE40)},
    {EXE_ROW(fn::ai::STL_robot_registry_lower_bound_008fe420), "lanec_scene", "STL_robot_registry_lower_bound", GAME_MEMBER(STL_robot_registry_lower_bound)},
    {EXE_ROW(fn::ai::STL_robot_registry_find_00900a30), "lanec_scene", "STL_robot_registry_find", GAME_MEMBER(STL_robot_registry_find)},
    {EXE_ROW(fn::scene::function_96C220), "lanec_scene", "function_96C220", GAME_MEMBER(function_96C220)},
    {EXE_ROW(fn::other::BSP_MovieDecoder_ReturnFalse), "lanec_scene", "MovieDecoder_ReturnFalse", GAME_STDCALL(MovieDecoder_ReturnFalse)},
    {EXE_ROW(fn::files::BSP_SoundStreamControls_Reserve), "lanec_scene", "SoundStreamControls_Reserve", GAME_MEMBER(SoundStreamControls_Reserve)},
    {EXE_ROW(fn::menu::fn_A9AF90), "lanec_scene", "function_A9AF90", GAME_MEMBER(function_A9AF90)},
    {EXE_ROW(fn::scene::parserFind), "lanec_scene", "ResourceParserMap_Find", GAME_MEMBER(ResourceParserMap_Find)},
};
extern "C" const x32::Fn k3a_006A20D0 = GAME_MEMBER(STL_StringBitVectorPair_Construct); extern "C" void k3_006A20D0(x32::Cpu& c) { k3a_006A20D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00839DF0 = GAME_REGISTERS(STL_UninitializedCopySettingsKeyedStrings); extern "C" void k3_00839DF0(x32::Cpu& c) { k3a_00839DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00900A30 = GAME_MEMBER(STL_robot_registry_find); extern "C" void k3_00900A30(x32::Cpu& c) { k3a_00900A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00413330 = GAME_MEMBER(STL_allocate_48B); extern "C" void k3_00413330(x32::Cpu& c) { k3a_00413330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A4CA0 = GAME_MEMBER(STL_BitVectorMap_Index_N2C); extern "C" void k3_006A4CA0(x32::Cpu& c) { k3a_006A4CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00787790 = GAME_REGISTERS(function_787790); extern "C" void k3_00787790(x32::Cpu& c) { k3a_00787790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00787810 = GAME_REGISTERS(function_787810); extern "C" void k3_00787810(x32::Cpu& c) { k3a_00787810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008287B0 = GAME_MEMBER(function_8287B0); extern "C" void k3_008287B0(x32::Cpu& c) { k3a_008287B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082ED80 = GAME_CDECL(STL_FillTrafficRecords); extern "C" void k3_0082ED80(x32::Cpu& c) { k3a_0082ED80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082F030 = GAME_REGISTERS(STL_UninitializedCopyTrafficRecords); extern "C" void k3_0082F030(x32::Cpu& c) { k3a_0082F030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082F160 = GAME_REGISTERS(STL_UninitializedFillNTrafficRecords); extern "C" void k3_0082F160(x32::Cpu& c) { k3a_0082F160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082FA00 = GAME_MEMBER(STL_Vector_InsertN_82FA00); extern "C" void k3_0082FA00(x32::Cpu& c) { k3a_0082FA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0083AE40 = GAME_MEMBER(STL_Vector_InsertN_83AE40); extern "C" void k3_0083AE40(x32::Cpu& c) { k3a_0083AE40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FE420 = GAME_MEMBER(STL_robot_registry_lower_bound); extern "C" void k3_008FE420(x32::Cpu& c) { k3a_008FE420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C760 = GAME_STDCALL(MovieDecoder_ReturnFalse); extern "C" void k3_00A4C760(x32::Cpu& c) { k3a_00A4C760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A86540 = GAME_MEMBER(SoundStreamControls_Reserve); extern "C" void k3_00A86540(x32::Cpu& c) { k3a_00A86540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9AF90 = GAME_MEMBER(function_A9AF90); extern "C" void k3_00A9AF90(x32::Cpu& c) { k3a_00A9AF90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
