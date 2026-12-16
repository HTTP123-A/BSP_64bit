// xnetwork42dfd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork42dfd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork42dfd0 {
namespace {
// 42DFD0
void SubmarineCamera_CopyStateIfSameTarget(SubmarineCamera* self, Object_35* object) {
    self->field_404 = 1;
    if (self->field_3AC != object->field_3AC) return;
    exe::ShipCamera_CopyState(self, object);
    self->field_3F8 = object->field_3F8;
    self->field_3FC = object->field_3FC;
    self->field_400 = object->field_400;
    self->field_40C = object->field_40C;
    self->field_405 = 0;
}

// 5198F0
void BomberView_EnsureCamera(BomberView* self) {
    auto* shipCamera_28 = self->shipCamera_28.get();
    if (shipCamera_28 && (shipCamera_28->field_60 != 0 || shipCamera_28->field_5D != 0)) self->shipCamera_28.address = 0;
    if (!self->shipCamera_28) {
        auto* new_ = exe::operator_new(1012);
        std::memset(new_, 0, 1012u);
        if (!new_) {
            new_ = nullptr;
        }
        else {
            exe::ShipCamera_ConstructBase(new_);
            new_->base = kTable_BomberViewCamera;
            new_->field_10 = kTable_BomberViewCamera_;
            new_->field_24 = kTable_BomberViewCamera__;
            new_->field_170 = kTable_BomberViewCamera___;
        }
        self->shipCamera_28.address = addressOf(new_);
        Object_37 local{};
        local.field_0 = 1.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 1.0f;
        local.field_18 = 0.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 1.0f;
        local.field_2C = 0.0f;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 0.0f;
        local.field_3C = 1.0f;
        exe::EntityPlaceAndCommit(new_, 0, g_E188A8->world, &local);
        auto* shipCamera_282 = self->shipCamera_28.get();
        shipCamera_282->field_3EC = -1.553343f;
        shipCamera_282->field_3F0 = 1.553343f;
        exe::Observer_RegisterPair(self->shipCamera_28, &self->field_8);
    }
    auto* shipCamera_283 = self->shipCamera_28.get();
    if (g_E188A8->shipCamera_1ED4.get() != shipCamera_283 || self->field_1C != self->field_20) {
        exe::CameraMover_SetTarget(shipCamera_283, self->field_1C);
        auto* shipCamera_284 = self->shipCamera_28.get();
        if (shipCamera_284->field_3E8 == 0) {
            shipCamera_284->field_384 = 0.0f;
            shipCamera_284->field_388 = 0.0f;
            shipCamera_284->field_38C = 3e+01f;
            shipCamera_284->field_398 = 3e+01f;
            shipCamera_284->field_394 = 3e+01f;
            shipCamera_284->field_390 = 3e+01f;
        }
        exe::Game_SetCameraMover(g_E188A8, self->shipCamera_28);
        self->field_20 = self->field_1C;
    }
    exe::HudBinoculars_BindUnit(g_E198C4->hudBinoculars_4C, self->shipCamera_28);
    exe::HudBinoculars_Reset(g_E198C4->hudBinoculars_4C);
}

// 5BCA70
void function_5BCA70(u32) {

}

// 659070
s32 function_659070(Object_9* self) {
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

// 65EFA0
void HudSupportManagerScreen_SyncWeaponCursor(HudSupportManagerScreen* self) {
    auto* child_4 = self->field_414.field_4.get();
    auto* object = &self->field_414;
    Object_23 local{};
    local.field_0.address = self->selectedNode->field_8->field_174;
    Object_24 local2{};
    auto* find = exe::STL_Tree_Find(object, &local2, &local);
    if (find->field_4.get() == child_4) {
        auto* child_2E8 = self->field_2E8.get();
        auto* child_2E82 = (*child_2E8).get();
        self->field_2A0 = child_2E82->field_8;
        return;
    }
    auto* child_0 = object->field_4->field_0.get();
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    for (;;) {
        local2.field_4.address = object->field_4.address;
        if (child_0 == local2.field_4.get()) return;
        if (child_0->field_C == self->selectedNode->field_8->field_174) break;
        exe::function_57F5F0(&local);
        child_0 = local.field_4.get();
    }
    if (child_0->field_10 >= 3) {
        self->field_330 = child_0->field_10 - 3;
        self->field_32C = 3;
    }
    else {
        self->field_330 = 0;
        self->field_32C = child_0->field_10;
    }
    auto* child_02 = (*self->field_2E8.get()).get();
    local.field_0.address = 0;
    for (;;) {
        if (s32(local.field_0.address) >= child_0->field_10) {
            self->field_2A0 = child_02->field_8;
            return;
        }
        child_02 = child_02->field_0.get();
        local.field_0.address = addressOf(advance(local.field_0.get(), 1));
    }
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
void function_687FA0(Object_1* object, Object_1* object2, Object_1* object3) {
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
void function_6C48F0(Object_59* self, s32* value) {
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
s32 function_744C40(Object_61* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    return arg1 * 48 + self->field_4;
}

// 848D70
Object_63* Shipyard_CopyStockRecord(Shipyard* self, Object_63* object, s32 arg2) {
    Object_64* object2 = pointer<Object_64>(arg2 * 32 + self->field_774);
    object->field_0 = kTable_ShipyardStockRecord;
    object->field_4 = object2->field_4;
    object->field_8 = object2->field_8;
    exe::function_8484A0(&object->field_C, &object2->field_C);
    object->field_1C = object2->field_1C;
    return object;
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
s32 function_9658B0(Object_8* self, s32 index) {
    return self->field_4 + index * 4;
}

// A4D452
s32 function_A4D452(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_78), 0, {arg1, arg2, arg3});
}

// A4D458
s32 function_A4D458(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_71), 0, {arg1, arg2, arg3});
}

// A94AB0
Object_31* function_A94AB0(Object_30* self, Object_31* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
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
    auto* child_43 = self->field_4.get();
    Object_32 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_32 local2{};
    Object_32* object2{};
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

// A9AF60
Object_13* function_A9AF60(Object_13* self) {
    auto* child_4 = self->field_4->field_4.get();
    self->field_4.address = addressOf(child_4);
    return self;
}

// A9B430
Object_15* function_A9B430(Object_15* self) {
    self->field_4.address = self->field_4->field_0.address;
    return self;
}

// BD3CA0
Object_42* function_BD3CA0(Object_41* self, Object_42* object, s32 arg2, Object_43* object2, s32 arg4, Object_43* object3) {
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
    {EXE_ROW(fn::ships::BSP_SubmarineCamera_CopyStateIfSameTarget), "lanec_network", "SubmarineCamera_CopyStateIfSameTarget", GAME_MEMBER(SubmarineCamera_CopyStateIfSameTarget)},
    {EXE_ROW(fn::weaponGroups::bomberCamera), "lanec_network", "BomberView_EnsureCamera", GAME_MEMBER(BomberView_EnsureCamera)},
    {EXE_ROW(fn::network::function_5BCA70), "lanec_network", "function_5BCA70", GAME_STDCALL(function_5BCA70)},
    {EXE_ROW(fn::menu::fn_659070), "lanec_network", "function_659070", GAME_MEMBER(function_659070)},
    {EXE_ROW(fn::other::STL_Tree_Find_0065B160), "lanec_network", "STL_Tree_Find_65B160", GAME_MEMBER(STL_Tree_Find_65B160)},
    {EXE_ROW(fn::other::STL_Tree_Find_0065CD40), "lanec_network", "STL_Tree_Find_65CD40", GAME_MEMBER(STL_Tree_Find_65CD40)},
    {EXE_ROW(fn::network::HudSupportManagerScreen_SyncWeaponCursor), "lanec_network", "HudSupportManagerScreen_SyncWeaponCursor", GAME_MEMBER(HudSupportManagerScreen_SyncWeaponCursor)},
    {EXE_ROW(fn::other::STL_List_PushBack_00665150), "lanec_network", "STL_List_PushBack", GAME_MEMBER(STL_List_PushBack)},
    {EXE_ROW(fn::other::STL_List_ClearNested_006654C0), "lanec_network", "STL_List_ClearNested", GAME_MEMBER(STL_List_ClearNested)},
    {EXE_ROW(fn::other::STL_Tree_Construct_00668480), "lanec_network", "STL_Tree_Construct", GAME_MEMBER(STL_Tree_Construct)},
    {EXE_ROW(fn::script::STL_Map_U16Map_Subscript_0066fc30), "lanec_network", "STL_Map_U16Map_Subscript", GAME_MEMBER(STL_Map_U16Map_Subscript)},
    {EXE_ROW(fn::network::fn_687FA0), "lanec_network", "function_687FA0", GAME_CDECL(function_687FA0)},
    {EXE_ROW(fn::network::STL_Vector_InsertN), "lanec_network", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::planes::removeFromQueue), "lanec_network", "function_6C48F0", GAME_MEMBER(function_6C48F0)},
    {EXE_ROW(fn::effects::fn_744C40), "lanec_network", "function_744C40", GAME_MEMBER(function_744C40)},
    {EXE_ROW(fn::ships::BSP_Shipyard_CopyStockRecord), "lanec_network", "Shipyard_CopyStockRecord", GAME_MEMBER(Shipyard_CopyStockRecord)},
    {EXE_ROW(fn::other::BSP_SpawnList_LinkNode), "lanec_network", "SpawnList_LinkNode", GAME_STDCALL(SpawnList_LinkNode)},
    {EXE_ROW(fn::script::fn_9658B0), "lanec_network", "function_9658B0", GAME_MEMBER(function_9658B0)},
    {EXE_ROW(fn::network::fn_A4D452), "lanec_network", "function_A4D452", GAME_STDCALL(function_A4D452)},
    {EXE_ROW(fn::network::fn_A4D458), "lanec_network", "function_A4D458", GAME_STDCALL(function_A4D458)},
    {EXE_ROW(fn::camera_and_input::fn_A94AB0), "lanec_network", "function_A94AB0", GAME_MEMBER(function_A94AB0)},
    {EXE_ROW(fn::network::function_A9AF60), "lanec_network", "function_A9AF60", GAME_MEMBER(function_A9AF60)},
    {EXE_ROW(fn::network::function_A9B430), "lanec_network", "function_A9B430", GAME_MEMBER(function_A9B430)},
    {EXE_ROW(fn::network::function_BD3CA0), "lanec_network", "function_BD3CA0", GAME_MEMBER(function_BD3CA0)},
};
extern "C" const x32::Fn k3a_00659070 = GAME_MEMBER(function_659070); extern "C" void k3_00659070(x32::Cpu& c) { k3a_00659070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065B160 = GAME_MEMBER(STL_Tree_Find_65B160); extern "C" void k3_0065B160(x32::Cpu& c) { k3a_0065B160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065CD40 = GAME_MEMBER(STL_Tree_Find_65CD40); extern "C" void k3_0065CD40(x32::Cpu& c) { k3a_0065CD40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00665150 = GAME_MEMBER(STL_List_PushBack); extern "C" void k3_00665150(x32::Cpu& c) { k3a_00665150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006654C0 = GAME_MEMBER(STL_List_ClearNested); extern "C" void k3_006654C0(x32::Cpu& c) { k3a_006654C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00668480 = GAME_MEMBER(STL_Tree_Construct); extern "C" void k3_00668480(x32::Cpu& c) { k3a_00668480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0066FC30 = GAME_MEMBER(STL_Map_U16Map_Subscript); extern "C" void k3_0066FC30(x32::Cpu& c) { k3a_0066FC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00687FA0 = GAME_CDECL(function_687FA0); extern "C" void k3_00687FA0(x32::Cpu& c) { k3a_00687FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00744C40 = GAME_MEMBER(function_744C40); extern "C" void k3_00744C40(x32::Cpu& c) { k3a_00744C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00943C00 = GAME_STDCALL(SpawnList_LinkNode); extern "C" void k3_00943C00(x32::Cpu& c) { k3a_00943C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009658B0 = GAME_MEMBER(function_9658B0); extern "C" void k3_009658B0(x32::Cpu& c) { k3a_009658B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A94AB0 = GAME_MEMBER(function_A94AB0); extern "C" void k3_00A94AB0(x32::Cpu& c) { k3a_00A94AB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
