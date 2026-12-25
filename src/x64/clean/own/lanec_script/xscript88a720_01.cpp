// xscript88a720_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/script/dead_unit.h"
#include "xscript88a720_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript88a720 {
namespace {
// 88A720
// to polish: 4 places without a name
void scored_insertion_sort(Object_1* self, Object_1* object, u32) {
    if (self != object) {
        Object_1* object2{};
        Object_1* object3{};
        for (auto* object4 = as<Object_1>(&self->field_8); object4 != object; object4 = advance(object4, 8)) {
            const float x_4 = floatOf(object4->field_4);
            const s32 value_0 = object4->field_0;
            if (floatOf(self->field_4) > x_4) {
                if (self != object4) {
                    auto* object5 = object4;
                    for (;;) {
                        object3 = advance(object5, -8);
                        object3->field_8 = at<s32>(object5, -8);
                        object3->field_C = object3->field_4;
                        if (object3 == self) break;
                        object5 = object3;
                    }
                }
                self->field_0 = value_0;
                self->field_4 = bitsOf(x_4);
            }
            else {
                auto* object6 = object4;
                for (;;) {
                    object2 = advance(object6, -8);
                    if (!(at<float>(object6, -4) > x_4)) break;
                    object6->field_0 = object2->field_0;
                    object6->field_4 = object2->field_4;
                    object6 = object2;
                }
                object6->field_0 = value_0;
                object6->field_4 = bitsOf(x_4);
            }
        }
    }
}

// 88ABD0
// to polish: 4 places without a name
void scored_copy_backward(Object_2* object, Object_2* object2, s32 arg3) {
    if (object != object2) {
        Object_3* object3 = pointer<Object_3>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 88AC20
// to polish: 14 places without a name, long
void scored_unguarded_partition(Object_4* self, Object_1* first, Object_1* last) {
    const s32 value = s32(addressOf(last) - addressOf(first)) >> 3;
    auto* object = advance(first, (value - (value >> 31) >> 1) * 8);
    exe::scored_median(first, object, advance(last, -8));
    auto* object2 = as<Object_1>(&object->field_8);
    for (; first < object; object = advance(object, -8)) {
        const float x = at<float>(object, -4);
        const float x_4 = floatOf(object->field_4);
        if (x_4 > x || x > x_4) break;
    }
    bool leave = false;
    const s32 value2 = s32(addressOf(last) - addressOf(object2)) + 7;
    if (value2 + s32((value2 >> 31) & 7) >> 3 >= 4) {
        const float x_42 = floatOf(object->field_4);
        bool leave2 = false;
        for (;;) {
            const float x_43 = floatOf(object2->field_4);
            if (x_42 > x_43 || x_43 > x_42) {
                leave = true;
                break;
            }
            const float x_C = floatOf(object2->field_C);
            if (x_42 > x_C || x_C > x_42) {
                object2 = advance(object2, 8);
                leave = true;
                break;
            }
            const float x_14 = object2->field_14;
            if (x_42 > x_14 || x_14 > x_42) {
                object2 = advance(object2, 16);
                leave = true;
                break;
            }
            const float x_1C = object2->field_1C;
            if (x_42 > x_1C || x_1C > x_42) break;
            object2 = advance(object2, 32);
            if (s32(addressOf(object2)) >= s32(addressOf(advance(last, -24)))) {
                leave2 = true;
                break;
            }
        }
        if (!leave2 && !leave) {
            object2 = advance(object2, 24);
            leave = true;
        }
    }
    if (!leave && object2 < last) {
        const float x_44 = floatOf(object->field_4);
        do {
            const float x_45 = floatOf(object2->field_4);
            if (x_44 > x_45 || x_45 > x_44) break;
            object2 = advance(object2, 8);
        } while (object2 < last);
    }
    auto* object3 = object2;
    auto* object4 = object;
    auto* object5 = object;
    float x_46{};
    float x_1C2{};
    float x_47{};
    float x_48{};
    float x_142{};
    float x_49{};
    float x_C2{};
    float x_410{};
    s32 value_0{};
    s32 value_4{};
    float x_411{};
    float x_412{};
    s32 value_02{};
    float x_413{};
    float x_414{};
    s32 value_03{};
    s32 value_04{};
    s32 value_42{};
    s32 value3{};
    s32 value_43{};
    s32 value_44{};
    s32 value4{};
    s32 value_45{};
    s32 value_05{};
    for (;;) {
        bool leave3 = false;
        const s32 value5 = s32(addressOf(last) - addressOf(object2)) + 7;
        if (value5 + s32((value5 >> 31) & 7) >> 3 >= 4) {
            bool leave4 = false;
            for (;;) {
                x_412 = floatOf(object->field_4);
                x_414 = floatOf(object2->field_4);
                if (!(x_414 > x_412)) {
                    if (x_412 > x_414) {
                        leave3 = true;
                        break;
                    }
                    value_45 = object3->field_4;
                    value_05 = object3->field_0;
                    object3->field_0 = object2->field_0;
                    object3->field_4 = object2->field_4;
                    object2->field_0 = value_05;
                    object3 = advance(object3, 8);
                    object2->field_4 = value_45;
                }
                x_48 = floatOf(object->field_4);
                x_C2 = floatOf(object2->field_C);
                if (!(x_C2 > x_48)) {
                    if (x_48 > x_C2) {
                        object2 = advance(object2, 8);
                        leave3 = true;
                        break;
                    }
                    value_04 = object3->field_0;
                    value_44 = object3->field_4;
                    object3->field_0 = object2->field_8;
                    object3->field_4 = object2->field_C;
                    object2->field_C = value_44;
                    object3 = advance(object3, 8);
                    object2->field_8 = value_04;
                    object5 = object4;
                }
                x_47 = floatOf(object->field_4);
                x_142 = object2->field_14;
                if (!(x_142 > x_47)) {
                    if (x_47 > x_142) {
                        object2 = advance(object2, 16);
                        leave3 = true;
                        break;
                    }
                    value_02 = object3->field_0;
                    value_42 = object3->field_4;
                    object3->field_0 = object2->field_10;
                    object3->field_4 = bitsOf(object2->field_14);
                    object2->field_14 = floatOf(value_42);
                    object3 = advance(object3, 8);
                    object2->field_10 = value_02;
                    object5 = object4;
                }
                x_46 = floatOf(object->field_4);
                x_1C2 = object2->field_1C;
                if (!(x_1C2 > x_46)) {
                    if (x_46 > x_1C2) break;
                    value_0 = object3->field_0;
                    value_4 = object3->field_4;
                    object3->field_0 = object2->field_18;
                    object3->field_4 = bitsOf(object2->field_1C);
                    object2->field_1C = floatOf(value_4);
                    object3 = advance(object3, 8);
                    object2->field_18 = value_0;
                    object5 = object4;
                }
                object2 = advance(object2, 32);
                if (s32(addressOf(object2)) >= s32(addressOf(advance(last, -24)))) {
                    leave4 = true;
                    break;
                }
            }
            if (!leave3 && !leave4) {
                object2 = advance(object2, 24);
                leave3 = true;
            }
        }
        if (!leave3 && object2 < last) {
            do {
                x_49 = floatOf(object->field_4);
                x_410 = floatOf(object2->field_4);
                if (!(x_410 > x_49)) {
                    if (x_49 > x_410) break;
                    value_03 = object3->field_0;
                    value_43 = object3->field_4;
                    object3->field_0 = object2->field_0;
                    object3->field_4 = object2->field_4;
                    object2->field_4 = value_43;
                    object3 = advance(object3, 8);
                    object2->field_0 = value_03;
                    object5 = object4;
                }
                object2 = advance(object2, 8);
            } while (object2 < last);
        }
        bool yes = object5 != first;
        if (object5 > first) {
            auto* object6 = advance(object5, -8);
            do {
                x_411 = floatOf(object6->field_4);
                x_413 = floatOf(object->field_4);
                if (!(x_413 > x_411)) {
                    if (x_411 > x_413) break;
                    value3 = at<s32>(object, -4);
                    value4 = at<s32>(object, -8);
                    object = advance(object, -8);
                    object->field_0 = object6->field_0;
                    object->field_4 = object6->field_4;
                    object6->field_0 = value4;
                    object6->field_4 = value3;
                }
                object5 = advance(object5, -8);
                object6 = advance(object6, -8);
            } while (first < object5);
            yes = object5 != first;
            object4 = object5;
        }
        if (yes) {
            object4 = advance(object5, -8);
            if (object2 == last) {
                object = advance(object, -8);
                if (object4 != object) {
                    const s32 value_06 = object4->field_0;
                    const s32 value_46 = object4->field_4;
                    object4->field_0 = object->field_0;
                    object4->field_4 = object->field_4;
                    object->field_0 = value_06;
                    object->field_4 = value_46;
                }
                const s32 value_07 = object->field_0;
                const s32 value_47 = object->field_4;
                auto* object7 = advance(object3, -8);
                object->field_0 = at<s32>(object3, -8);
                object->field_4 = object7->field_4;
                object7->field_0 = value_07;
                object7->field_4 = value_47;
                object3 = object7;
                object5 = object4;
            }
            else {
                const s32 value_08 = object2->field_0;
                const s32 value_48 = object2->field_4;
                object2->field_0 = object4->field_0;
                object2->field_4 = object4->field_4;
                object4->field_0 = value_08;
                object4->field_4 = value_48;
                object2 = advance(object2, 8);
                object5 = object4;
            }
        }
        else {
            if (object2 == last) {
                self->field_0.address = addressOf(object);
                self->field_4.address = addressOf(object3);
                return;
            }
            if (object3 != object2) {
                const s32 value_09 = object->field_0;
                const s32 value_49 = object->field_4;
                object->field_0 = object3->field_0;
                object->field_4 = object3->field_4;
                object3->field_0 = value_09;
                object3->field_4 = value_49;
            }
            const s32 value_010 = object->field_0;
            const s32 value_410 = object->field_4;
            object->field_0 = object2->field_0;
            object->field_4 = object2->field_4;
            object2->field_0 = value_010;
            object3 = advance(object3, 8);
            object = advance(object, 8);
            auto* object8 = as<Object_1>(&object2->field_8);
            object2->field_4 = value_410;
            object2 = object8;
        }
    }
}

// 88B650
// to polish: 6 places without a name
void scored_sort_heap(Object_1* self, Object_1* last) {
    for (s32 i = s32(addressOf(last) - addressOf(self)); i >> 3 > 1; i -= 8) {
        const s32 value = at<s32>(self, i + -4);
        const s32 value2 = at<s32>(self, i + -8);
        at<s32>(self, i + -8) = self->field_0;
        at<s32>(self, i + -4) = self->field_4;
        exe::scored_adjust_heap(self, 0, i - 8 >> 3, value2, value);
    }
}

// 88BF20
s32 LuaBinding_Dump() {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Dump_failed));
    string.destroy();
    return 0;
}

// 890EF0
EntityPose* LuaBinding_GetShipSpeed(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_GetShipSpeed_failed));
    string.destroy();
    if (!(g_F87A8C & 1)) {
        global<u32>(game::exe::var::data::data_F87A8C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87A88 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    LuaObject luaObject{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    LuaObject luaObject2{};
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, fromLuaTable);
    exe::LuaObject_PushFloat(&luaObject, callVirtualFloat(fromLuaTable, 14));
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8C8AD0
// to polish: 3 places without a name
Object_11* STL_Tree_ConstructNode_NativeStringInt(Object_11* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 8C9D60
s32 STL_Tree_BuyNode_NativeStringInt(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_Tree_ConstructNode_NativeStringInt(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 8C9E10
void STL_Sort_IntroLoop8(Object_1* self, Object_1* last, s32 ideal) {
    s32 value = s32(addressOf(last) - addressOf(self)) >> 3;
    Object_4 local{};
    if (value <= 32) {
        if (value <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (ideal <= 0) {
                leave = true;
                break;
            }
            exe::scored_unguarded_partition(&local, self, last);
            auto* child_4 = local.field_4.get();
            const s32 value2 = ideal - (ideal >> 31) >> 1;
            auto* child_0 = local.field_0.get();
            ideal = value2 + (value2 - (value2 >> 31) >> 1);
            if (s32(s32(addressOf(child_0) - addressOf(self)) & 0xFFFFFFF8u) >= s32(s32(addressOf(last) - addressOf(child_4)) & 0xFFFFFFF8u)) {
                exe::STL_Sort_IntroLoop8(child_4, last, ideal);
                last = local.field_0.get();
            }
            else {
                exe::STL_Sort_IntroLoop8(self, child_0, ideal);
                self = child_4;
            }
            value = s32(addressOf(last) - addressOf(self)) >> 3;
        } while (value > 32);
        if (!leave) {
            if (value <= 1) return;
        }
        else {
            if (value > 32) {
                if (s32(s32(addressOf(last) - addressOf(self)) & 0xFFFFFFF8u) > 8) exe::scored_make_heap(self, last, 0, 0);
                exe::scored_sort_heap(self, last);
                return;
            }
            if (value <= 1) return;
        }
    }
    exe::scored_insertion_sort(self, last, 0);
}

// 8C9EE0
Object_13* STL_Tree_BuyNode_IntKey28(s32 arg1, s32 arg2, s32 arg3, Object_12* object, s32 arg5) {
    auto* allocate2 = as<Object_13>(allocate(40u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::named_pair_copy(&allocate2->field_10, &object->field_4);
    allocate2->field_24 = u8(arg5);
    allocate2->field_25 = 0;
    return allocate2;
}

// 8CCEB0
// to polish: 17 places without a name, block left with break
EntityPose* LuaBinding_SortByDistance(LuaBinding* self) {
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_luaMW_SortByDistance_failed));
    string.destroy();
    if (!(g_F88890 & 1)) {
        global<u32>(game::exe::var::data::data_F88890) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8888C = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { Object_14 part; u8 rest[16]; } local_{};
    Object_14& local = local_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &local.field_2C.owned);
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&local.field_2C.owned, &local.field_2C, 0));
    auto* destruct = exe::LuaObject_Destruct(&local.field_2C, fromLuaTable);
    if (::script::gone(fromLuaTable, "SortByDistance")) {
        auto* resultCount = exe::LuaObject_ResultCount(&local.field_2C.owned);
        exe::LuaObject_Destruct(&local.field_2C.owned, resultCount);
        exe::LuaStateOwner_Close(&luaStateOwner);
        return resultCount;
    }
    if (fromLuaTable->worldValid == 0) exe::EntityPose_RefreshWorld(fromLuaTable, destruct);
    local.field_20 = fromLuaTable->field_FC;
    local.field_24 = fromLuaTable->field_100;
    local.field_28 = fromLuaTable->field_104;
    local.entityPose_4.address = 0;
    local.field_8 = 0u;
    local.field_C = 0;
    local.luaObject_14.address = 0;
    local.luaObject_18.address = 0;
    local.field_1C = 0;
    LuaObject luaObject2{};
    exe::LuaObject_Construct(&luaObject2);
    LuaObject luaObject{};
    exe::LuaObject_Construct(&luaObject);
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_IterateFirst(exe::LuaObject_ArgumentAt(&local.field_2C.owned, &local.field_2C, 1), &luaObject2, &luaObject));
    exe::LuaObject_ArgumentAt(&local.field_2C.owned, &local.field_2C, 1);
    const bool isUnbound = exe::LuaObject_IsUnbound(&luaObject2);
    exe::LuaObject_Destruct(&local.field_2C, isUnbound);
    if (!isUnbound) {
        s32 value2 = 0;
        Object_16 local2{};
        LuaObject luaObject4{};
        bool isUnbound2{};
        do {
            exe::LuaObjectVector_PushBack(&local.field_10, &luaObject);
            float x{};
            if (!exe::LuaObject_IsVector3Table(&luaObject)) {
                auto* toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(&luaObject, &local.field_2C, kText_Ptr));
                auto* destruct2 = exe::LuaObject_Destruct(&local.field_2C, toUserdata);
                if (toUserdata && toUserdata->worldValid == 0) exe::EntityPose_RefreshWorld(toUserdata, destruct2);
                if (!toUserdata) x = 1e30f;                                    // memreview: a dead unit of the list goes to its end
                else {
                string.length = bitsOf(toUserdata->field_FC - local.field_20);
                at<float>(&string, 12) = toUserdata->field_100 - local.field_24;
                at<float>(&string, 8) = toUserdata->field_104 - local.field_28;
                const float length2 = floatOf(string.length);
                const float x2 = at<float>(&string, 12);
                const float x3 = at<float>(&string, 8);
                string.length = bitsOf(x2 * x2);
                const float length3 = floatOf(string.length);
                string.length = bitsOf(length2 * length2);
                const float x4 = length3 + floatOf(string.length);
                string.length = bitsOf(x3 * x3);
                x = x4 + floatOf(string.length);
                }
            }
            else {
                auto* vector3 = exe::LuaObject_ReadVector3(&luaObject4, &luaObject);
                at<float>(&string, 8) = vector3->x - local.field_20;
                at<float>(&string, 12) = vector3->y - local.field_24;
                string.length = bitsOf(vector3->z - local.field_28);
                const float x5 = at<float>(&string, 8);
                const float x6 = at<float>(&string, 12);
                const float length4 = floatOf(string.length);
                string.length = bitsOf(x6 * x6);
                const float length5 = floatOf(string.length);
                string.length = bitsOf(x5 * x5);
                const float x7 = length5 + floatOf(string.length);
                string.length = bitsOf(length4 * length4);
                x = x7 + floatOf(string.length);
            }
            at<float>(&string, 8) = x;
            local2.field_0 = value2;
            local2.field_4 = at<float>(&string, 8);
            exe::function_8CCA30(&local, &local2);
            ++value2;
            exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_IterateNext(exe::LuaObject_ArgumentAt(&local.field_2C.owned, &local.field_2C, 1), &luaObject2, &luaObject));
            exe::LuaObject_ArgumentAt(&local.field_2C.owned, &local.field_2C, 1);
            isUnbound2 = exe::LuaObject_IsUnbound(&luaObject2);
            exe::LuaObject_Destruct(&local.field_2C, isUnbound2);
        } while (!isUnbound2);
    }
    const u32 value_8 = local.field_8;
    auto* entityPose_4 = local.entityPose_4.get();
    checked::checkIteratorRange(addressOf(entityPose_4), value_8);
    if (addressOf(entityPose_4) > value_8) {
        entityPose_4 = local.entityPose_4.get();
        checked::checkIteratorRange(addressOf(entityPose_4), local.field_8);
    }
    exe::STL_Sort_IntroLoop8(entityPose_4, value_8, s32(value_8) - s32(addressOf(entityPose_4)) >> 3);
    LuaObject luaObject3{};
    exe::LuaObject_NewTable(&local.field_2C.owned, &luaObject3);
    u32 value3 = 0u;
    LuaObject* luaObject_14{};
    u32 value4{};
    for (;;) {
        auto* entityPose_42 = local.entityPose_4.get();
        if (!entityPose_42 || value3 >= u32(s32(local.field_8) - s32(addressOf(entityPose_42)) >> 3)) break;
        luaObject_14 = local.luaObject_14.get();
        value4 = at<s32>(entityPose_42, s32(value3 * 8));
        checked::checkIterator(luaObject_14 && value4 < u32(s32(local.luaObject_18.address - addressOf(luaObject_14)) / 20));
        ++value3;
        exe::LuaObject_SetObjectAtIndex(&luaObject3, value3, advance(luaObject_14, s32(value4 * 20)));
    }
    auto* resultCount = exe::LuaObject_ResultCount(&local.field_2C.owned);
    auto* destruct3 = exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject3, resultCount)));
    auto* luaObject_142 = local.luaObject_14.get();
    if (luaObject_142) {
        auto* luaObject_18 = local.luaObject_18.get();
        if (luaObject_142 != luaObject_18) {
            do {
                destruct3 = exe::LuaObject_Destruct(luaObject_142, destruct3);
                luaObject_142 = advance(luaObject_142, 20);
            } while (luaObject_142 != luaObject_18);
            luaObject_142 = local.luaObject_14.get();
        }
        exe::free(luaObject_142);
    }
    auto* entityPose_43 = local.entityPose_4.get();
    local.luaObject_14.address = 0;
    local.luaObject_18.address = 0;
    local.field_1C = 0;
    if (entityPose_43) entityPose_43 = pointer<EntityPose>(exe::free(entityPose_43));
    local.entityPose_4.address = 0;
    local.field_8 = 0u;
    local.field_C = 0;
    exe::LuaObject_Destruct(&local.field_2C.owned, entityPose_43);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8DA100
void NavPoint_SEntityInit(NavPoint* self) {
    exe::Entity_InheritRaceAndActivateThunk(self);
    self->field_58 = 0;
}

// 8DA1A0
s32 function_8DA1A0(Object_18* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_8 - value_4;
    const s32 value2 = value / 28;
    return value2;
}

// 8DA7B0
s32 function_8DA7B0(Bad_alloc_std* self) {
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

// 8DADC0
s32 ObjectiveSessionMessage_AcceptsType(ObjectiveSessionMessage* self, s32 arg1) {
    if (arg1 != 54 && arg1 != self->field_10) return 0;
    return 1;
}

// 8DADE0
void root_message_write_type(ObjectiveSessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
}

// 8DAE00
void root_message_read_type(ObjectiveSessionMessage* self, s32 arg1) {
    exe::BitCursor_ReadUnsignedByte(arg1 + 4, &self->field_10, 8);
}

// 8DAE40
ObjectiveSessionMessage* CG_scalar_deleting_dtor(ObjectiveSessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 8DB650
Object_23* STL_List_BuyNode4(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_23>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 8DB990
ObjectiveEntry* ObjectiveEntry_SelectEntityOrPosKey_Provisional(ObjectiveEntry* self, Object_25* archiveReader) {
    Ref<Object_25> local2{};
    local2.address = addressOf(archiveReader);
    auto* local22 = local2.get();
    if (!callVirtual<bool>(local22, 5, {0, kText_entity})) {
        self->unit.address = 0;
        callVirtual(local22, 4, {0, kText_pos, 5, &self->place});
        return self;
    }
    struct { Object_25 part; u8 rest[4]; } local_{};
    Object_25& local = local_.part;
    local2.address = addressOf(&local);
    callVirtual(local22, 4, {0, kText_entity, 4, &local2});
    self->unit.address = local2.address;
    return self;
}

// 8DCA60
void SessionMessage58_Write(SessionMessage58* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_20, 12);
}

// 8DCAA0
void SessionMessage58_Read(SessionMessage58* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_20, 12);
}

// 8DCAE0
// to polish: 4 places without a name
s32 SessionMessage58_HandleAvailable(SessionMessage58* self) {
    if (g_E188A8->field_21A4 != 0) {
        const s32 value_20 = self->field_20;
        s32 value{};
        if (value_20 >= g_F89A10) {
            value = at<s32>(g_F89AA8, (value_20 - g_F89A60) * 16 + 12);
        }
        else {
            value = at<s32>(g_F89A54, (value_20 - g_F89A0C) * 16 + 12);
        }
        if (value != 0) return 1;
    }
    return 0;
}

// 8DCDA0
void SessionMessage60_Write(SessionMessage60* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_20, 3, 0, 1, 0x7f7fffff, 32);
}

// 8DCDF0
void SessionMessage60_Read(SessionMessage60* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_20, 3, 0, 1, 0x7f7fffff, 32);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::scored_insertion_sort_0088a720), "lanec_script", "scored_insertion_sort", GAME_REGISTERS(scored_insertion_sort)},
    {EXE_ROW(fn::script::scored_copy_backward), "lanec_script", "scored_copy_backward", GAME_CDECL(scored_copy_backward)},
    {EXE_ROW(fn::other::scored_unguarded_partition_0088ac20), "lanec_script", "scored_unguarded_partition", GAME_REGISTERS(scored_unguarded_partition)},
    {EXE_ROW(fn::other::scored_sort_heap_0088b650), "lanec_script", "scored_sort_heap", GAME_REGISTERS(scored_sort_heap)},
    {EXE_ROW(fn::script::LuaBinding_Dump), "lanec_script", "LuaBinding_Dump", GAME_STDCALL(LuaBinding_Dump)},
    {EXE_ROW(fn::script::LuaBinding_GetShipSpeed), "lanec_script", "LuaBinding_GetShipSpeed", GAME_MEMBER(LuaBinding_GetShipSpeed)},
    {EXE_ROW(fn::other::STL_Tree_ConstructNode_NativeStringInt_008C8AD0), "lanec_script", "STL_Tree_ConstructNode_NativeStringInt", GAME_MEMBER(STL_Tree_ConstructNode_NativeStringInt)},
    {EXE_ROW(fn::script::STL_Tree_BuyNode_NativeStringInt), "lanec_script", "STL_Tree_BuyNode_NativeStringInt", GAME_STDCALL(STL_Tree_BuyNode_NativeStringInt)},
    {EXE_ROW(fn::other::STL_Sort_IntroLoop8_008C9E10), "lanec_script", "STL_Sort_IntroLoop8", GAME_REGISTERS(STL_Sort_IntroLoop8)},
    {EXE_ROW(fn::script::STL_Tree_BuyNode_IntKey28), "lanec_script", "STL_Tree_BuyNode_IntKey28", GAME_STDCALL(STL_Tree_BuyNode_IntKey28)},
    {EXE_ROW(fn::script::LuaBinding_SortByDistance), "lanec_script", "LuaBinding_SortByDistance", GAME_MEMBER(LuaBinding_SortByDistance)},
    {EXE_ROW(fn::script::NavPoint_SEntityInit), "lanec_script", "NavPoint_SEntityInit", GAME_MEMBER(NavPoint_SEntityInit)},
    {EXE_ROW(fn::network::fn_8DA1A0), "lanec_script", "function_8DA1A0", GAME_MEMBER(function_8DA1A0)},
    {EXE_ROW(fn::network::fn_8DA7B0), "lanec_script", "function_8DA7B0", GAME_MEMBER(function_8DA7B0)},
    {EXE_ROW(fn::script::ObjectiveSessionMessage_AcceptsType), "lanec_script", "ObjectiveSessionMessage_AcceptsType", GAME_MEMBER(ObjectiveSessionMessage_AcceptsType)},
    {EXE_ROW(fn::script::root_message_write_type), "lanec_script", "root_message_write_type", GAME_MEMBER(root_message_write_type)},
    {EXE_ROW(fn::script::root_message_read_type), "lanec_script", "root_message_read_type", GAME_MEMBER(root_message_read_type)},
    {EXE_ROW(fn::script::CG_scalar_deleting_dtor_8DAE40), "lanec_script", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::other::STL_List_BuyNode4_008DB650), "lanec_script", "STL_List_BuyNode4", GAME_STDCALL(STL_List_BuyNode4)},
    {EXE_ROW(fn::script::BSP_ObjectiveEntry_SelectEntityOrPosKey_Provisio), "lanec_script", "ObjectiveEntry_SelectEntityOrPosKey_Provisional", GAME_MEMBER(ObjectiveEntry_SelectEntityOrPosKey_Provisional)},
    {EXE_ROW(fn::script::SessionMessage58_Write), "lanec_script", "SessionMessage58_Write", GAME_MEMBER(SessionMessage58_Write)},
    {EXE_ROW(fn::script::SessionMessage58_Read), "lanec_script", "SessionMessage58_Read", GAME_MEMBER(SessionMessage58_Read)},
    {EXE_ROW(fn::script::SessionMessage58_HandleAvailable), "lanec_script", "SessionMessage58_HandleAvailable", GAME_MEMBER(SessionMessage58_HandleAvailable)},
    {EXE_ROW(fn::script::SessionMessage60_Write), "lanec_script", "SessionMessage60_Write", GAME_MEMBER(SessionMessage60_Write)},
    {EXE_ROW(fn::script::SessionMessage60_Read), "lanec_script", "SessionMessage60_Read", GAME_MEMBER(SessionMessage60_Read)},
};
extern "C" const x32::Fn k3a_008C8AD0 = GAME_MEMBER(STL_Tree_ConstructNode_NativeStringInt); extern "C" void k3_008C8AD0(x32::Cpu& c) { k3a_008C8AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088A720 = GAME_REGISTERS(scored_insertion_sort); extern "C" void k3_0088A720(x32::Cpu& c) { k3a_0088A720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088AC20 = GAME_REGISTERS(scored_unguarded_partition); extern "C" void k3_0088AC20(x32::Cpu& c) { k3a_0088AC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088B650 = GAME_REGISTERS(scored_sort_heap); extern "C" void k3_0088B650(x32::Cpu& c) { k3a_0088B650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008C9E10 = GAME_REGISTERS(STL_Sort_IntroLoop8); extern "C" void k3_008C9E10(x32::Cpu& c) { k3a_008C9E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DA1A0 = GAME_MEMBER(function_8DA1A0); extern "C" void k3_008DA1A0(x32::Cpu& c) { k3a_008DA1A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DA7B0 = GAME_MEMBER(function_8DA7B0); extern "C" void k3_008DA7B0(x32::Cpu& c) { k3a_008DA7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DB650 = GAME_STDCALL(STL_List_BuyNode4); extern "C" void k3_008DB650(x32::Cpu& c) { k3a_008DB650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DB990 = GAME_MEMBER(ObjectiveEntry_SelectEntityOrPosKey_Provisional); extern "C" void k3_008DB990(x32::Cpu& c) { k3a_008DB990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
