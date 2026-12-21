// xcontainers42dfd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcontainers42dfd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42dfd0 {
namespace {
// 659070
s32 LoadoutIterator_ValueAddress(Object_9* self) {
    return self->field_4 + 8;
}

// 65B160
Object_46* STL_Tree_Find_65B160(Object_45* self, Object_46* out, u16* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= u16(key2)) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_21 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_47 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_47 local2{};
    Object_47* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    out->field_0.address = object->field_0.address;
    out->field_4.address = addressOf(child_44);
    return out;
}

// 65CD40
Object_18* STL_Tree_Find_65CD40(Object_17* self, Object_18* object, u16* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= u16(to2)) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_19 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_19 local2{};
    Object_19* object2{};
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

// 665150
void STL_List_PushBack(Length_error_std* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* result = exe::function_659BE0(child_4, child_4->field_4, arg1);
    exe::function_662FB0(self, 1);
    child_4->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
}

// 6654C0
void STL_List_ClearNested(Object_49* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        Object_51* child_03{};
        for (;;) {
            auto* child_10 = child_0->field_10.get();
            auto* child_02 = child_10->field_0.get();
            auto* child_04 = child_0->field_0.get();
            child_10->field_0.address = addressOf(child_10);
            auto* child_102 = child_0->field_10.get();
            child_102->field_4.address = addressOf(child_102);
            child_0->field_14 = 0;
            if (child_02 != child_0->field_10.get()) {
                for (;;) {
                    child_03 = child_02->field_0.get();
                    exe::free(child_02);
                    if (child_03 == child_0->field_10.get()) break;
                    child_02 = child_03;
                }
            }
            exe::free(child_0->field_10);
            child_0->field_10.address = 0;
            exe::free(child_0);
            if (child_04 == self->field_4.get()) break;
            child_0 = child_04;
        }
    }
}

// 668480
s32 STL_Tree_Construct(s32 value) {
    Object_52* object = pointer<Object_52>(value + 4);
    auto* result = exe::function_659B40();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return value;
}

// 66FC30
void* STL_Map_U16Map_Subscript(Object_54* self, u16* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= u16(to2)) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_21 == 0);
    }
    u32 local[2]{};
    Object_55 local2{};
    Object_56 local3{};
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        auto* result = exe::function_659B40();
        local3.field_4.address = addressOf(result);
        result->field_15 = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        local3.field_C = *to;
        local3.field_10 = local2.field_8;
        exe::function_665040(advance(&local3, 20), &local3);
        auto* result2 = exe::function_66E770(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_18 = local3.field_18.get();
        exe::function_6641B0(advance(&local3, 20), &local2, advance(&local3, 20), child_18->field_0, advance(&local3, 20), child_18);
        exe::free(local3.field_18);
        auto* child_46 = local3.field_4.get();
        local3.field_18.address = 0;
        local3.field_1C = 0;
        exe::function_6641B0(&local3, &local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    return &child_4->field_10;
}

// 687FA0
// to polish: 3 places without a name
void DwordRange_CopyBackward(Object_1* object, Object_1* object2, Object_1* object3) {
    if (object != object2) {
        Object_2* object4 = pointer<Object_2>(s32(addressOf(object3) - addressOf(object2)));
        for (;;) {
            auto* object5 = advance(object2, -4);
            at<s32>(object4, s32(addressOf(object5))) = at<s32>(object2, -4);
            if (object5 == object) break;
            object2 = object5;
        }
    }
}

// 688470
// to polish: 3 places without a name
void STL_Vector_InsertN(Object_3* self, u32, Object_1* object, u32 arg3, Object_4* object2) {
    Object_5 local{};
    local.field_0.address = addressOf(object2);
    local.field_0.address = local.field_0->field_0.address;
    auto* child_4 = self->field_4.get();
    const u32 value = child_4 ? u32(self->field_C - s32(addressOf(child_4)) >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 2 : 0;
    if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_688310();
    const s32 value3 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        auto* child_8 = self->field_8.get();
        if (u32(s32(addressOf(child_8) - addressOf(object)) >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            Object_1* object3 = pointer<Object_1>(s32(addressOf(child_8)) - value4);
            self->field_8.address = addressOf(exe::function_688190(self, object3, child_8, child_8));
            exe::function_687FA0(object, object3, child_8);
            exe::function_687D80(object, advance(object, value4), &local);
            return;
        }
        const s32 value5 = arg3 * 4;
        exe::function_688190(self, object, child_8, advance(object, value5));
        auto* child_82 = self->field_8.get();
        exe::function_6880A0(self, child_82, s32(arg3) - (s32(addressOf(child_82) - addressOf(object)) >> 2), &local);
        self->field_8.address = addressOf(advance(self->field_8.get(), value5));
        exe::function_687D80(object, s32(self->field_8.address) - value5, &local);
        return;
    }
    const s32 value6 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(4)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
    const s32 value7 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 2 : 0;
    if (addressOf(bad_alloc_std) < u32(value7 + s32(arg3))) {
        const s32 value8 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 2 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value8 + s32(arg3));
    }
    auto* result = exe::function_6876D0(bad_alloc_std);
    auto* result2 = exe::function_6880A0(self, exe::function_687BD0(self->field_4, object, result, self, arg3, 0), arg3, &local);
    auto* child_83 = self->field_8.get();
    part<u8>(local.field_0, 0) = 0;
    exe::function_687BD0(object, child_83, result2, self, arg3, local.field_0);
    auto* child_42 = self->field_4.get();
    const s32 value9 = child_42 ? s32(self->field_8.address - addressOf(child_42)) >> 2 : 0;
    const s32 value10 = s32(arg3) + value9;
    if (child_42) exe::free(child_42);
    self->field_C = addressOf(result + s32(addressOf(bad_alloc_std)));
    self->field_8.address = addressOf(result + value10);
    self->field_4.address = addressOf(result);
}

// 6C48F0
void DwordList_RemoveValue(Object_59* self, s32* value) {
    auto* child_4 = self->field_4.get();
    const s32 value2 = *value;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        if (child_0 == child_4) return;
        if (child_0->field_8 == value2) {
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
            child_0 = child_0->field_0.get();
        }
    }
}

// 744C40
s32 EffectVector_ElementAddress(Object_61* self, s32 arg1) {
    checked::checkIndex<48>(self, u32(arg1));
    return s32(u32(self->field_4) + u32(arg1) * 48);
}

// 943C00
Object_7* SpawnList_LinkNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_7>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 9658B0
s32 DwordVector_ElementAddress(Object_8* self, s32 index) {
    checked::checkIndexShift<2>(self, u32(index));
    return s32(u32(self->field_4) + u32(index) * 4);
}

// A9AF60
Object_13* ListIterator_Previous(Object_13* self) {
    auto* child_4 = self->field_4->field_4.get();
    self->field_4.address = addressOf(child_4);
    return self;
}

// A9B430
Object_15* ListIterator_Next(Object_15* self) {
    self->field_4.address = self->field_4->field_0.address;
    return self;
}

// BD3CA0
Object_42* Pod8Vector_EraseRange(Object_41* self, Object_42* object, s32 arg2, Object_43* object2, s32 arg4, Object_43* object3) {
    if (object2 != object3) {
        auto* child_8 = self->field_8.get();
        auto* object4 = object2 + (s32(addressOf(child_8) - addressOf(object3)) >> 3);
        Object_44* object5 = pointer<Object_44>(s32(addressOf(object2) - addressOf(object3)));
        for (; object3 != child_8; ++object3) {
            at<s32>(object5, s32(addressOf(object3))) = object3->field_0;
            at<s32>(object5, s32(addressOf(object3)) + 4) = object3->field_4;
        }
        self->field_8.address = addressOf(object4);
    }
    object->field_4.address = addressOf(object2);
    object->field_0 = arg2;
    return object;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_659070), "lanec_shared_containers", "LoadoutIterator_ValueAddress", GAME_MEMBER(LoadoutIterator_ValueAddress)},
    {EXE_ROW(fn::other::STL_Tree_Find_0065B160), "lanec_shared_containers", "STL_Tree_Find_65B160", GAME_MEMBER(STL_Tree_Find_65B160)},
    {EXE_ROW(fn::other::STL_Tree_Find_0065CD40), "lanec_shared_containers", "STL_Tree_Find_65CD40", GAME_MEMBER(STL_Tree_Find_65CD40)},
    {EXE_ROW(fn::other::STL_List_PushBack_00665150), "lanec_shared_containers", "STL_List_PushBack", GAME_MEMBER(STL_List_PushBack)},
    {EXE_ROW(fn::other::STL_List_ClearNested_006654C0), "lanec_shared_containers", "STL_List_ClearNested", GAME_MEMBER(STL_List_ClearNested)},
    {EXE_ROW(fn::other::STL_Tree_Construct_00668480), "lanec_shared_containers", "STL_Tree_Construct", GAME_MEMBER(STL_Tree_Construct)},
    {EXE_ROW(fn::script::STL_Map_U16Map_Subscript_0066fc30), "lanec_shared_containers", "STL_Map_U16Map_Subscript", GAME_MEMBER(STL_Map_U16Map_Subscript)},
    {EXE_ROW(fn::network::fn_687FA0), "lanec_shared_containers", "DwordRange_CopyBackward", GAME_CDECL(DwordRange_CopyBackward)},
    {EXE_ROW(fn::network::STL_Vector_InsertN), "lanec_shared_containers", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::planes::removeFromQueue), "lanec_shared_containers", "DwordList_RemoveValue", GAME_MEMBER(DwordList_RemoveValue)},
    {EXE_ROW(fn::effects::fn_744C40), "lanec_shared_containers", "EffectVector_ElementAddress", GAME_MEMBER(EffectVector_ElementAddress)},
    {EXE_ROW(fn::other::BSP_SpawnList_LinkNode), "lanec_shared_containers", "SpawnList_LinkNode", GAME_STDCALL(SpawnList_LinkNode)},
    {EXE_ROW(fn::script::fn_9658B0), "lanec_shared_containers", "DwordVector_ElementAddress", GAME_MEMBER(DwordVector_ElementAddress)},
    {EXE_ROW(fn::network::function_A9AF60), "lanec_shared_containers", "ListIterator_Previous", GAME_MEMBER(ListIterator_Previous)},
    {EXE_ROW(fn::network::function_A9B430), "lanec_shared_containers", "ListIterator_Next", GAME_MEMBER(ListIterator_Next)},
    {EXE_ROW(fn::network::function_BD3CA0), "lanec_shared_containers", "Pod8Vector_EraseRange", GAME_MEMBER(Pod8Vector_EraseRange)},
};
extern "C" const x32::Fn k3a_00659070 = GAME_MEMBER(LoadoutIterator_ValueAddress); extern "C" void k3_00659070(x32::Cpu& c) { k3a_00659070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065B160 = GAME_MEMBER(STL_Tree_Find_65B160); extern "C" void k3_0065B160(x32::Cpu& c) { k3a_0065B160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065CD40 = GAME_MEMBER(STL_Tree_Find_65CD40); extern "C" void k3_0065CD40(x32::Cpu& c) { k3a_0065CD40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00665150 = GAME_MEMBER(STL_List_PushBack); extern "C" void k3_00665150(x32::Cpu& c) { k3a_00665150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006654C0 = GAME_MEMBER(STL_List_ClearNested); extern "C" void k3_006654C0(x32::Cpu& c) { k3a_006654C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00668480 = GAME_MEMBER(STL_Tree_Construct); extern "C" void k3_00668480(x32::Cpu& c) { k3a_00668480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0066FC30 = GAME_MEMBER(STL_Map_U16Map_Subscript); extern "C" void k3_0066FC30(x32::Cpu& c) { k3a_0066FC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00687FA0 = GAME_CDECL(DwordRange_CopyBackward); extern "C" void k3_00687FA0(x32::Cpu& c) { k3a_00687FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00744C40 = GAME_MEMBER(EffectVector_ElementAddress); extern "C" void k3_00744C40(x32::Cpu& c) { k3a_00744C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00943C00 = GAME_STDCALL(SpawnList_LinkNode); extern "C" void k3_00943C00(x32::Cpu& c) { k3a_00943C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009658B0 = GAME_MEMBER(DwordVector_ElementAddress); extern "C" void k3_009658B0(x32::Cpu& c) { k3a_009658B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
