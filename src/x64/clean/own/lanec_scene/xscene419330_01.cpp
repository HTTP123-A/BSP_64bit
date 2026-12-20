// xscene419330_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene419330_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene419330 {
namespace {
// 419330
// to polish: 6 places without a name
s32 STL_Vector12_MoveForward(Object_36* object, Object_36* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 12;
    const s32 value2 = arg3 + value * 12;
    if (object != object2) {
        Object_37* object3 = pointer<Object_37>(arg3 + 8);
        const s32 value3 = s32(addressOf(object)) - arg3;
        for (;;) {
            auto* object4 = advance(object, 12);
            at<float>(object3, -8) = object->field_0;
            object3 = advance(object3, 12);
            at<float>(object3, -16) = at<float>(object4, -8);
            at<float>(object3, -12) = at<float>(object3, value3 + -12);
            if (object4 == object2) break;
            object = object4;
        }
    }
    return value2;
}

// 456D10
void NativeStringAt4_DestroyStorage(s32 value) {
    as<String>(pointer<void>(value + 4))->destroy();
}

// 468DB0
Object_4* STL_inst(Object_3* self, Object_4* object, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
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
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_5 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_5 local2{};
    Object_5* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 469A20
// to polish: 2 places without a name
String* STL_PairNativeStringPtr_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    at<s32>(self, 8) = at<s32>(string, 8);
    return self;
}

// 469FC0
String* STL_PairNativeStringPtr_Construct(String* self, s32 extra, s32 arg1, char* to) {
    String& string = argumentObject<String>(1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    self->length = 0;
    self->characters.address = 0;
    if (self != &string) {
        exe::NativeString_Resize(self, length2, 1);
        if (length2 != 0) std::memcpy(self->characters.get(), characters, u32(self->length));
    }
    at<s32>(self, 8) = extra;
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// 4C2220
Object_7* function_4C2220(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_7>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 4C82B0
Object_48* STL_CheckedVector12_Erase(Object_47* self, Object_48* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (arg3 != arg5) self->field_8 = exe::STL_Vector12_MoveForward(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 4D1510
void STL_CheckedVector12_Resize(Object_51* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Object_52& local = argumentObject<Object_52>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 12;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 12;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        if (u32(value_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
        exe::STL_CheckedVector12_InsertFill(self, self, value_8, s32(arg1) - value3, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        const u32 value5 = (value_82 - value_4) / 12;
        if (arg1 < value5) {
            if (u32(value_4) > u32(value_82)) call(::game::exe::fn::crt::invalidParameter, 0);
            const s32 value_42 = self->field_4;
            if (u32(value_42) > at<u32>(self, 8)) call(::game::exe::fn::crt::invalidParameter, 0);
            const s32 value6 = value_42 + s32(arg1 * 12);
            local.field_4 = value_42;
            if (u32(value6) > at<u32>(self, 8) || u32(value6) < at<u32>(self, 4)) call(::game::exe::fn::crt::invalidParameter, 0);
            exe::STL_CheckedVector12_Erase(self, &local, self, value6, self, value_82);
        }
    }
}

// 701CA0
s32 function_701CA0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 28u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 28)));
}

// 77BEA0
void STL_List_Remove(Object_49* self, s32* value) {
    auto* child_4 = self->field_4.get();
    const s32 value2 = *value;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        if (!addressOf(self) || addressOf(self) != addressOf(self)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == child_4) return;
        if (!addressOf(self)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (addressOf(child_0) == at<u32>(u32(addressOf(self)), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0->field_8 == value2) {
            if (child_0 == self->field_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            auto* child_02 = child_0->field_0.get();
            if (child_0 != self->field_4.get()) {
                (*child_0->field_4.get()).address = addressOf(child_02);
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free(child_0);
                --self->field_8;
            }
            child_0 = child_02;
        }
        else {
            if (child_0 == self->field_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            child_0 = child_0->field_0.get();
        }
    }
}

// 8776B0
Object_8* STL_UnitPartPointerVector_CopyConstructRange(s32* self, s32* to, Object_8* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) object->field_0 = *self;
        object = advance(object, 4);
    }
    return object;
}

// 878190
void STL_UnitPartPointerVector_FillConstructLoop(Object_35* self, s32 i, s32* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) self->field_0 = *to;
        self = advance(self, 4);
    }
}

// 8786C0
// to polish: 3 places without a name
void STL_UnitPartPointerVector_CopyBackward(Object_9* object, Object_9* object2, s32 arg3) {
    if (object != object2) {
        Object_10* object3 = pointer<Object_10>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -4);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -4);
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 8792C0
Object_12* STL_UnitPartPointerVector_EraseRange(Object_11* self, Object_12* object, s32 arg2, s32* to, s32 arg4, s32* to2) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (to != to2) {
        auto* child_8 = self->field_8.get();
        auto* p = advance(to, s32((addressOf(child_8) - addressOf(to2)) & ~3u));
        Object_13* object2 = pointer<Object_13>(s32(addressOf(to) - addressOf(to2)));
        for (; to2 != child_8; to2 = advance(to2, 4)) at<s32>(object2, s32(addressOf(to2))) = *to2;
        self->field_8.address = addressOf(p);
    }
    object->field_4.address = addressOf(to);
    object->field_0 = arg2;
    return object;
}

// 87A7E0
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

// 87AF40
void STL_UnitPartPointerVector_InsertCopies(Object_16* self, u32, s32 arg2, u32 arg3, Object_17* object) {
    Object_18 local{};
    local.field_0.address = addressOf(object);
    local.field_0.address = local.field_0->field_0.address;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (u32(s32(maxItems(4)) - value2) < arg3) exe::STL_xlen_throw();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::STL_UnitPartPointerVector_CopyConstructWrapper(self, value5, value_8, value_8);
            exe::STL_UnitPartPointerVector_CopyBackward(arg2, value5, value_8);
            exe::STL_UnitPartPointerVector_AssignRange(arg2, value4 + arg2, &local);
            return;
        }
        const s32 value6 = arg3 * 4;
        exe::STL_UnitPartPointerVector_CopyConstructWrapper(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::STL_UnitPartPointerVector_FillConstructCount(self, value_82, s32(arg3) - (value_82 - arg2 >> 2), &local);
        self->field_8 += value6;
        exe::STL_UnitPartPointerVector_AssignRange(arg2, self->field_8 - value6, &local);
        return;
    }
    const s32 value7 = value >> 1;
    u32 value8 = u32(s32(maxItems(4)) - value7) >= value ? u32(s32(value) + value7) : 0u;
    const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value8 < u32(value9 + s32(arg3))) {
        const s32 value10 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
        value8 = value10 + s32(arg3);
    }
    const s32 allocate2 = exe::STL_UnitPartPointerVector_Allocate(value8);
    const s32 fillConstructCount = exe::STL_UnitPartPointerVector_FillConstructCount(self, exe::STL_UnitPartPointerVector_CopyConstructRange(self->field_4, arg2, allocate2, self, arg3, 0), arg3, &local);
    const s32 value_83 = self->field_8;
    part<u8>(local.field_0, 0) = 0;
    exe::STL_UnitPartPointerVector_CopyConstructRange(arg2, value_83, fillConstructCount, self, arg3, local.field_0);
    const s32 value_42 = self->field_4;
    const s32 value11 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
    const s32 value12 = s32(arg3) + value11;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = allocate2 + s32(value8 * 4);
    self->field_8 = allocate2 + value12 * 4;
    self->field_4 = allocate2;
}

// 8FEFD0
GunBot* GunBot_ConstructBallisticClass(GunBot* self) {
    exe::GunBot_ConstructBase(self, g_E1999C);
    self->field_0 = kTable_GunBot;
    self->field_1C = kTable_GunBot_;
    self->field_64 = 0.0f;
    self->field_68 = 0;
    return self;
}

// 926C80
void MissionEntity_Destroy(AnimEntity* self, AnimEntity* animEntity) {
    Object_39 local{};
    local.animEntity_0.address = addressOf(animEntity);
    auto* get = exe::PendingEntityLock_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    if (self->field_60 == 0) {
        self->field_60 = 1;
        if (self->field_70 == 0) {
            auto* child_3C = self->field_3C.get();
            if (child_3C && child_3C->field_60 != 0) {
                self->field_70 = child_3C->field_70;
            }
            else {
                self->field_70 = 1;
            }
        }
        if (part<u8>(local.animEntity_0, 0) != 0) {
            auto* child_48 = self->field_48.get();
            while (child_48) {
                if (callVirtual<bool>(child_48, 30, {self})) {
                    if (self->field_70 == 0) child_48->field_70 = 0;
                    callVirtual(child_48, 28, {1});
                }
                child_48 = child_48->field_44.get();
            }
        }
        auto* object_44 = g_F899AC.get();
        auto* child_42 = object_44->field_4.get();
        local.animEntity_0.address = addressOf(self);
        auto* buyNodeEntityPtr = exe::STL_list_BuyNodeEntityPtr(object_44, child_42, &local);
        exe::STL_xlen_throw_9267F0(game::exe::var::data::data_F899A8, 1);
        object_44->field_4.address = addressOf(buyNodeEntityPtr);
        (*buyNodeEntityPtr->field_4.get()).address = addressOf(buyNodeEntityPtr);
    }
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 9D8CE0
// to polish: block left with break
void ShipAi_PredictTrackCrossing(ShipAi* self, s32 value_88, Object_20* object2) {
    Math math{};
    Math math2{};
    Math math3{};
    Math math4{};
    Math math5{};
    Math math6{};
    Geometry geometry{};
    Geometry geometry2{};
    if (object2 && value_88 != 0) {
        const s32 value_882 = object2->field_88;
        if (value_88 != value_882 && value_882 != 0) {
            auto* child_14 = object2->field_14.get();
            if (child_14->field_5D == 0) {
                auto* deadline158 = self->deadline158.get();
                const s32 value = deadline158->field_B40 * 84;
                auto* object3 = as<Object_26>(advance(deadline158, value + 2712));
                auto* object4 = as<Object_24>(advance(child_14, child_14->field_B40 * 84 + 2712));
                auto* headingToDirection = exe::Geometry_HeadingToDirection(&geometry2, at<s32>(deadline158, value + 2780));
                const double value_4 = headingToDirection->field_4;
                const double value_0 = headingToDirection->field_0;
                const double value_44 = object4->field_44;
                math3.field_0 = float(value_0);
                math3.field_4 = float(value_4);
                math5.field_0 = self->value164;
                math5.field_4 = self->classReference168;
                math4.field_0 = object3->field_40;
                const double value_48 = object3->field_48;
                part<float>(geometry2.field_0, 4) = float(-0.0 - value_0);
                geometry.field_8 = float(value_48);
                auto* headingToDirection2 = exe::Geometry_HeadingToDirection(&geometry, value_44);
                math3.field_8 = object2->field_20;
                const double value_02 = headingToDirection2->field_0;
                math3.field_C = object2->field_24;
                const double value_8 = math3.field_8;
                const double value_42 = headingToDirection2->field_4;
                const double value_03 = math5.field_0;
                math6.field_0 = object4->field_40;
                part<float>(geometry.field_0, 0) = object4->field_48;
                math2.field_0 = float(value_8 - value_03);
                const double value_C = math3.field_C;
                const double value_43 = math5.field_4;
                math2.field_4 = float(value_C - value_43);
                const double value2 = float(double(math2.field_4) * part<float>(geometry2.field_0, 4) + double(math2.field_0) * math3.field_4);
                math.field_0 = float(value2);
                math3.field_8 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                math2.field_0 = float(value_8 + value_02);
                math2.field_4 = float(value_C + value_42);
                math.field_0 = float(math2.field_0 - value_03);
                math.field_4 = float(math2.field_4 - value_43);
                math.field_0 = float(double(math.field_4) * part<float>(geometry2.field_0, 4) + double(math.field_0) * math3.field_4);
                math.field_0 = float(value2 - math.field_0);
                const double value_04 = math.field_0;
                math.field_0 = float(value_04);
                math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                if (!(math.field_0 > 0.0010000000474974513)) {
                    self->field_88 = value_88;
                    self->field_75 = 1;
                    return;
                }
                s32 value3{};
                do {
                    auto* child_142 = object2->field_14.get();
                    auto* p = &child_142->field_9C8;
                    const double value4 = float(value2 / value_04);
                    math.field_0 = float(value4 * value_02);
                    math.field_4 = float(value4 * value_42);
                    math2.field_0 = float(math.field_0 + value_8);
                    math2.field_4 = float(math.field_4 + value_C);
                    const double value_05 = math2.field_0;
                    math.field_0 = float(value_05 - math5.field_0);
                    math.field_4 = float(double(math2.field_4) - math5.field_4);
                    const double value_06 = math.field_0;
                    math.field_0 = float(400.0);
                    double value5 = float(double(math.field_4) * math3.field_4 + value_06 * math3.field_0);
                    math5.field_0 = float(value_05 - value_8);
                    math5.field_4 = float(math2.field_4 - value_C);
                    const double value6 = float(value_02 * math5.field_0 + value_42 * math5.field_4);
                    math2.field_0 = float(*p * 2.5);
                    const double minFloatByRef = exe::Math_MinFloatByRef(&math2, &math);
                    auto* deadline1582 = self->deadline158.get();
                    math5.field_0 = float(minFloatByRef);
                    math.field_0 = deadline1582->field_9C8;
                    math2.field_0 = float(400.0);
                    math3.field_0 = float(math.field_0 * 2.5);
                    math3.field_0 = exe::Math_MinFloatByRef(&math3, &math2);
                    const double value_82 = math3.field_8;
                    math3.field_8 = float(child_142->field_9CC * 4.0);
                    if (!(math3.field_8 > value_82)) {
                        geometry2.field_0 = value5;
                        const double minFloatByRef2 = exe::Math_MinFloatByRef(&math5, &math4);
                        if (!(minFloatByRef2 > geometry2.field_0)) {
                            value3 = 0;
                            break;
                        }
                        geometry2.field_0 = value6;
                        const double minFloatByRef3 = exe::Math_MinFloatByRef(&math3, &math6);
                        if (!(minFloatByRef3 > geometry2.field_0)) {
                            value3 = 0;
                            break;
                        }
                    }
                    math6.field_0 = float(100.0);
                    math5.field_0 = float(math.field_0 / 1.7999999523162842);
                    const double maxFloatByRef = exe::Math_MaxFloatByRef(&math6, p);
                    if (maxFloatByRef + value6 > part<float>(geometry.field_0, 0)) {
                        value3 = 1;
                    }
                    else {
                        const double value_07 = math5.field_0;
                        if (value5 > 0.0) {
                            if (value_07 + value5 > geometry.field_8) {
                                value3 = 1;
                                break;
                            }
                        }
                        else if (!(value6 > 0.0)) {
                            value3 = 0;
                            break;
                        }
                        if (self->valueA18 == 2) value5 = float(value5 - value_07 * 0.5);
                        value3 = !(value6 > value5) ? 1 : 2;
                    }
                } while (false);
                if (value3 != self->valueA18) self->valueA18 = value3;
                if (self->valueA18 != 2) {
                    self->field_88 = value_88;
                    self->field_75 = 1;
                    return;
                }
                value_88 = object2->field_88;
                self->field_88 = value_88;
                self->field_75 = 1;
                return;
            }
        }
    }
    self->valueA18 = 0;
    self->field_88 = value_88;
    self->field_75 = 1;
}

// AE4DD0
// to polish: 3 places without a name
bool TMPL_PointerArray_EraseValueSwapLast(Object_28* self, s32* value) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value2 = addressOf(advance(child_0, value_4 * 4));
    s32 value3{};
    if (addressOf(child_0) >= value2) {
        value3 = -1;
    }
    else {
        const s32 value4 = *value;
        auto* object = child_0;
        while (object->items_0[0] != value4) {
            object = advance(object, 4);
            if (addressOf(object) >= value2) return false;
        }
        value3 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value3 != -1) {
            if (value3 != value_4 - 1) at<s32>(child_0, value3 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value3 != -1;
}

// B4CBF0
s32 PostEffect_GetMaterial(PostEffect* self) {
    return self->field_14;
}

// B4CC00
s32 PostEffect_GetCount(PostEffect* self) {
    return self->field_20;
}

// B4E3D0
void PostEffect_SetFrameTarget(PostEffect* self, Object_34* object) {
    auto* child_8 = self->field_8.get();
    if (child_8 != object) {
        self->field_8.address = addressOf(object);
        hold(object);
        if (child_8 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_8->field_4}) == 0) callVirtual(child_8, 0);
    }
}

// B52040
// to polish: 6 places without a name
void TextureVector12_Reserve(TextureVector12* self, s32 requested) {
    if (requested < 1) requested = 1;
    if (self->field_8 >= requested) return;
    auto* new_ = exe::operator_new(requested * 12);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_33>(advance(child_0, i * 12));
            at<s32>(object, i * 12) = at<s32>(child_0, i * 12);
            at<s32>(object, i * 12 + 4) = object2->field_4;
            at<s32>(object, i * 12 + 8) = object2->field_8;
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = requested;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_Vector12_MoveForward_00419330), "lanec_scene", "STL_Vector12_MoveForward", GAME_CDECL(STL_Vector12_MoveForward)},
    {EXE_ROW(fn::scene::NativeStringAt4_DestroyStorage), "lanec_scene", "NativeStringAt4_DestroyStorage", GAME_MEMBER(NativeStringAt4_DestroyStorage)},
    {EXE_ROW(fn::other::STL_inst_00468db0), "lanec_scene", "STL_inst", GAME_MEMBER(STL_inst)},
    {EXE_ROW(fn::scene::STL_PairNativeStringPtr_CopyConstruct), "lanec_scene", "STL_PairNativeStringPtr_CopyConstruct", GAME_MEMBER(STL_PairNativeStringPtr_CopyConstruct)},
    {EXE_ROW(fn::scene::STL_PairNativeStringPtr_Construct), "lanec_scene", "STL_PairNativeStringPtr_Construct", GAME_REGISTERS(STL_PairNativeStringPtr_Construct)},
    {EXE_ROW(fn::shared::makeUnitNode), "lanec_scene", "function_4C2220", GAME_STDCALL(function_4C2220)},
    {EXE_ROW(fn::other::STL_CheckedVector12_Erase_004C82B0), "lanec_scene", "STL_CheckedVector12_Erase", GAME_MEMBER(STL_CheckedVector12_Erase)},
    {EXE_ROW(fn::other::STL_CheckedVector12_Resize_004D1510), "lanec_scene", "STL_CheckedVector12_Resize", GAME_MEMBER(STL_CheckedVector12_Resize)},
    {EXE_ROW(fn::mission::fn_701CA0), "lanec_scene", "function_701CA0", GAME_MEMBER(function_701CA0)},
    {EXE_ROW(fn::other::STL_List_Remove_0077bea0), "lanec_scene", "STL_List_Remove", GAME_MEMBER(STL_List_Remove)},
    {EXE_ROW(fn::other::STL_UnitPartPointerVector_CopyConstructRange), "lanec_scene", "STL_UnitPartPointerVector_CopyConstructRange", GAME_REGISTERS(STL_UnitPartPointerVector_CopyConstructRange)},
    {EXE_ROW(fn::scene::STL_UnitPartPointerVector_FillConstructLoop), "lanec_scene", "STL_UnitPartPointerVector_FillConstructLoop", GAME_REGISTERS(STL_UnitPartPointerVector_FillConstructLoop)},
    {EXE_ROW(fn::other::STL_UnitPartPointerVector_CopyBackward), "lanec_scene", "STL_UnitPartPointerVector_CopyBackward", GAME_CDECL(STL_UnitPartPointerVector_CopyBackward)},
    {EXE_ROW(fn::scene::STL_UnitPartPointerVector_EraseRange), "lanec_scene", "STL_UnitPartPointerVector_EraseRange", GAME_MEMBER(STL_UnitPartPointerVector_EraseRange)},
    {EXE_ROW(fn::other::STL_xlen_throw_0087a7e0), "lanec_scene", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::scene::STL_UnitPartPointerVector_InsertCopies), "lanec_scene", "STL_UnitPartPointerVector_InsertCopies", GAME_MEMBER(STL_UnitPartPointerVector_InsertCopies)},
    {EXE_ROW(fn::weapons::BSP_GunBot_ConstructBallisticClass), "lanec_scene", "GunBot_ConstructBallisticClass", GAME_MEMBER(GunBot_ConstructBallisticClass)},
    {EXE_ROW(fn::unitLife::removeUnit), "lanec_scene", "MissionEntity_Destroy", GAME_MEMBER(MissionEntity_Destroy)},
    {EXE_ROW(fn::ships::BSP_ShipAi_PredictTrackCrossing), "lanec_scene", "ShipAi_PredictTrackCrossing", GAME_MEMBER(ShipAi_PredictTrackCrossing)},
    {EXE_ROW(fn::other::TMPL_PointerArray_EraseValueSwapLast_00ae4dd0), "lanec_scene", "TMPL_PointerArray_EraseValueSwapLast", GAME_MEMBER(TMPL_PointerArray_EraseValueSwapLast)},
    {EXE_ROW(fn::render::BSP_PostEffect_GetMaterial), "lanec_scene", "PostEffect_GetMaterial", GAME_MEMBER(PostEffect_GetMaterial)},
    {EXE_ROW(fn::other::BSP_PostEffect_GetCount), "lanec_scene", "PostEffect_GetCount", GAME_MEMBER(PostEffect_GetCount)},
    {EXE_ROW(fn::ai::BSP_PostEffect_SetFrameTarget), "lanec_scene", "PostEffect_SetFrameTarget", GAME_MEMBER(PostEffect_SetFrameTarget)},
    {EXE_ROW(fn::render::BSP_TextureVector12_Reserve), "lanec_scene", "TextureVector12_Reserve", GAME_MEMBER(TextureVector12_Reserve)},
};
extern "C" const x32::Fn k3a_00419330 = GAME_CDECL(STL_Vector12_MoveForward); extern "C" void k3_00419330(x32::Cpu& c) { k3a_00419330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00468DB0 = GAME_MEMBER(STL_inst); extern "C" void k3_00468DB0(x32::Cpu& c) { k3a_00468DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C2220 = GAME_STDCALL(function_4C2220); extern "C" void k3_004C2220(x32::Cpu& c) { k3a_004C2220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C82B0 = GAME_MEMBER(STL_CheckedVector12_Erase); extern "C" void k3_004C82B0(x32::Cpu& c) { k3a_004C82B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D1510 = GAME_MEMBER(STL_CheckedVector12_Resize); extern "C" void k3_004D1510(x32::Cpu& c) { k3a_004D1510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00701CA0 = GAME_MEMBER(function_701CA0); extern "C" void k3_00701CA0(x32::Cpu& c) { k3a_00701CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077BEA0 = GAME_MEMBER(STL_List_Remove); extern "C" void k3_0077BEA0(x32::Cpu& c) { k3a_0077BEA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008776B0 = GAME_REGISTERS(STL_UnitPartPointerVector_CopyConstructRange); extern "C" void k3_008776B0(x32::Cpu& c) { k3a_008776B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008786C0 = GAME_CDECL(STL_UnitPartPointerVector_CopyBackward); extern "C" void k3_008786C0(x32::Cpu& c) { k3a_008786C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087A7E0 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_0087A7E0(x32::Cpu& c) { k3a_0087A7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE4DD0 = GAME_MEMBER(TMPL_PointerArray_EraseValueSwapLast); extern "C" void k3_00AE4DD0(x32::Cpu& c) { k3a_00AE4DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4CBF0 = GAME_MEMBER(PostEffect_GetMaterial); extern "C" void k3_00B4CBF0(x32::Cpu& c) { k3a_00B4CBF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4CC00 = GAME_MEMBER(PostEffect_GetCount); extern "C" void k3_00B4CC00(x32::Cpu& c) { k3a_00B4CC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4E3D0 = GAME_MEMBER(PostEffect_SetFrameTarget); extern "C" void k3_00B4E3D0(x32::Cpu& c) { k3a_00B4E3D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B52040 = GAME_MEMBER(TextureVector12_Reserve); extern "C" void k3_00B52040(x32::Cpu& c) { k3a_00B52040(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
