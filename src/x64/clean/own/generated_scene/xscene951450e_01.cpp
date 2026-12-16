// xscene951450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene951450e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene951450e {
namespace {
// 951450
void traffic_record_vector_destroy(TrafficRecordVector* self) {
    exe::TrafficRecordVector_Clear(self);
    const s32 value_4 = self->field_4;
    if (value_4 != 0) exe::free(value_4);
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 9514B0
void SceneFile_ReadTrafficBlock(SceneFile* self, SceneTokenizer* sceneTokenizer) {
    exe::TrafficRecordVector_Clear(self);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, kText_traffic);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, s32(game::exe::var::rdata::rdata_CE4D38));
    s32 value = 1;
    for (;;) {
        if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(sceneTokenizer), kText_item) == 0) {
            exe::SceneFile_ReadTrafficItem(self, self, sceneTokenizer);
        }
        else {
            if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(sceneTokenizer), s32(game::exe::var::rdata::rdata_CE4D38)) == 0) {
                ++value;
            }
            else if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(sceneTokenizer), s32(game::exe::var::rdata::rdata_CE4CD4)) == 0) --value;
            exe::SceneTokenizer_ConsumeToken(sceneTokenizer);
        }
        if (value <= 0) {
            exe::TrafficManager_BuildRuntime(g_E188A8->trafficManager_21D0);
            return;
        }
    }
}

// 951560
// to polish: 6 places without a name
void EntityIdTable_Reset(EntityIdTable* self) {
    part<u16>(self->slots->items_0, 8) = 0;
    part<s32>(self->slots->items_0, 12) = 0;
    auto* object = &self->bank1Base00f89a60;
    if (self->bank0Records00f89a54 > 1) {
        auto* slots = self->slots.get();
        s32 value = 16;
        s32 value2 = 1;
        do {
            at<s32>(slots, value) = addressOf(object);
            at<u16>(self->slots, value + 8) = u16(part<u16>(self->bank0Base00f89a0c, 0) + u16(value2));
            at<s32>(self->slots, value + 12) = 0;
            slots = self->slots.get();
            object = as<Object_7>(&slots->items_0[value]);
            ++value2;
            value += 16;
        } while (value2 < self->bank0Records00f89a54);
    }
    s32 value3 = self->bank0Records00f89a54 - 1;
    auto* object2 = &self->field_1C;
    if (value3 >= 1) {
        auto* slots2 = self->slots.get();
        s32 value4 = value3 * 16;
        auto* object3 = object2;
        for (;;) {
            at<s32>(slots2, value4 + 4) = addressOf(object3);
            slots2 = self->slots.get();
            object3 = as<Object_7>(&slots2->items_0[value4]);
            value4 -= 16;
            const s32 value5 = value3 - 1;
            if (value3 == 1) break;
            value3 = value5;
        }
    }
    auto* slots3 = self->slots.get();
    self->bank1Base00f89a60.field_4.address = addressOf(&slots3->field_10);
    object2->field_0.address = addressOf(advance(slots3, self->bank0Records00f89a54 * 16 + -16));
    auto* p = &self->liveList;
    auto* p2 = &self->field_3C;
    self->bank1Base00f89a60.field_0.address = 0;
    self->field_1C.field_4.address = 0;
    *p = 0;
    self->field_40 = 0;
    self->field_30.address = addressOf(p2);
    (*p2).address = addressOf(p);
}

// 951660
EntityIdTable* EntityIdTable_Construct(EntityIdTable* self, s32 arg1, s32 arg2) {
    self->bank0Base00f89a0c = arg1;
    self->freeCount = arg2 - 1;
    self->bank0Records00f89a54 = arg2;
    self->split00f89a10 = kTable_EntityIdTable;
    self->slots.address = addressOf(exe::operator_new((highProductUnsigned(u32(arg2), 16u) != 0u ? -1 : 0) | arg2 * 16));
    exe::EntityIdTable_Reset(self);
    return self;
}

// 9516B0
void EntityRegistry_DestroyIdTableSlotsPlain(EntityRegistry* self) {
    self->field_0 = kTable_EntityIdTable;
    exe::free_BF6989(self->field_4C);
}

// 9516D0
void EntityIdTable_Release(EntityIdTable* self, s32 id) {
    auto* object = as<Object_7>(advance(self->slots.get(), (u16(id) - self->bank0Base00f89a0c) * 16));
    object->field_C = 0;
    object->field_0->field_4.address = object->field_4.address;
    object->field_4->field_0.address = object->field_0.address;
    auto* object2 = &self->field_1C;
    object->field_4.address = addressOf(object2);
    auto* child_0 = object2->field_0.get();
    object->field_0.address = addressOf(child_0);
    child_0->field_4.address = addressOf(object);
    object->field_4->field_0.address = addressOf(object);
    ++self->freeCount;
}

// 951720
// to polish: 5 places without a name
void EntityIdTable_RebuildFreeList(EntityIdTable* self) {
    s32 i = self->bank0Records00f89a54 - 1;
    s32 value = i * 16;
    for (; i >= 1; --i) {
        auto* slots = self->slots.get();
        if (at<s32>(slots, value + 12) == 0) {
            const s32 value2 = (u16(i) - self->bank0Base00f89a0c) * 16;
            Object_7* object = pointer<Object_7>(at<s32>(slots, value2));
            Object_7* object2 = pointer<Object_7>(at<s32>(slots, value2 + 4));
            auto* object3 = as<Object_7>(&slots->items_0[value2]);
            object3->field_C = 0;
            object->field_4.address = addressOf(object2);
            object3->field_4->field_0.address = object3->field_0.address;
            auto* object4 = &self->field_1C;
            object3->field_4.address = addressOf(object4);
            auto* child_0 = object4->field_0.get();
            object3->field_0.address = addressOf(child_0);
            child_0->field_4.address = addressOf(object3);
            object3->field_4->field_0.address = addressOf(object3);
            ++self->freeCount;
        }
        value -= 16;
    }
}

// 951790
EntityIdTable* CG_scalar_deleting_dtor(EntityIdTable* self, u32 flags) {
    self->split00f89a10 = kTable_EntityIdTable;
    exe::free_BF6989(self->slots);
    if (flags & 1) exe::free(self);
    return self;
}

// 951E30
VehicleClass* VehicleClass_ConstructCommandBuilding(VehicleClass* self) {
    exe::VehicleClass_ConstructLandFort(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    return self;
}

// 955FA0
Object_11* function_955FA0(Object_11* self, s32 i, s32 arg1, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) std::memcpy(self, pointer<void>(arg1), 68u);
        self = advance(self, 68);
    }
    return self;
}

// 9598D0
void VehicleClass_ActivateModelResourceAndEntries(VehicleClassCFF790* self, s32 arg1) {
    if (self->field_44 == 0) {
        exe::DamageableClass_ActivateModelResource(self, arg1);
        auto* refCountedPointerArray = &self->field_94;
        for (s32 i = 0; i < self->field_94.field_4; ++i) {
            if (i >= refCountedPointerArray->field_4) exe::RefCountedPointerArray_Resize(refCountedPointerArray, i + 1);
            if (refCountedPointerArray->field_0.get()[i]) {
                if (i >= refCountedPointerArray->field_4) exe::RefCountedPointerArray_Resize(refCountedPointerArray, i + 1);
                exe::GunPlatform_ActivateDeviceClassesAndPruneArcs(refCountedPointerArray->field_0.get()[i]);
            }
        }
    }
}

// 95B860
void function_95B860(s32 value, Object_14* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::function_95B860(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::STL_StringArrayPair_Destruct(&object->field_C, value);
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::traffic_record_vector_destroy_00951450), "auto_scene", "traffic_record_vector_destroy", GAME_MEMBER(traffic_record_vector_destroy)},
    {EXE_ROW(fn::scene::SceneFile_ReadTrafficBlock), "auto_scene", "SceneFile_ReadTrafficBlock", GAME_MEMBER(SceneFile_ReadTrafficBlock)},
    {EXE_ROW(fn::other::BSP_EntityIdTable_Reset), "auto_scene", "EntityIdTable_Reset", GAME_MEMBER(EntityIdTable_Reset)},
    {EXE_ROW(fn::other::BSP_EntityIdTable_Construct), "auto_scene", "EntityIdTable_Construct", GAME_MEMBER(EntityIdTable_Construct)},
    {EXE_ROW(fn::scene::EntityRegistry_DestroyIdTableSlotsPlain), "auto_scene", "EntityRegistry_DestroyIdTableSlotsPlain", GAME_MEMBER(EntityRegistry_DestroyIdTableSlotsPlain)},
    {EXE_ROW(fn::other::BSP_EntityIdTable_Release), "auto_scene", "EntityIdTable_Release", GAME_MEMBER(EntityIdTable_Release)},
    {EXE_ROW(fn::scene::EntityIdTable_RebuildFreeList), "auto_scene", "EntityIdTable_RebuildFreeList", GAME_MEMBER(EntityIdTable_RebuildFreeList)},
    {EXE_ROW(fn::scene::CG_scalar_deleting_dtor_951790), "auto_scene", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::other::BSP_VehicleClass_ConstructCommandBuilding), "auto_scene", "VehicleClass_ConstructCommandBuilding", GAME_MEMBER(VehicleClass_ConstructCommandBuilding)},
    {EXE_ROW(fn::scene::fn_955FA0), "auto_scene", "function_955FA0", GAME_REGISTERS(function_955FA0)},
    {EXE_ROW(fn::models::BSP_VehicleClass_ActivateModelResourceAndEntries), "auto_scene", "VehicleClass_ActivateModelResourceAndEntries", GAME_MEMBER(VehicleClass_ActivateModelResourceAndEntries)},
    {EXE_ROW(fn::scene::fn_95B860), "auto_scene", "function_95B860", GAME_MEMBER(function_95B860)},
};
extern "C" const x32::Fn k3a_00951450 = GAME_MEMBER(traffic_record_vector_destroy); extern "C" void k3_00951450(x32::Cpu& c) { k3a_00951450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00951660 = GAME_MEMBER(EntityIdTable_Construct); extern "C" void k3_00951660(x32::Cpu& c) { k3a_00951660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00951E30 = GAME_MEMBER(VehicleClass_ConstructCommandBuilding); extern "C" void k3_00951E30(x32::Cpu& c) { k3a_00951E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009598D0 = GAME_MEMBER(VehicleClass_ActivateModelResourceAndEntries); extern "C" void k3_009598D0(x32::Cpu& c) { k3a_009598D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095B860 = GAME_MEMBER(function_95B860); extern "C" void k3_0095B860(x32::Cpu& c) { k3a_0095B860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00951560 = GAME_MEMBER(EntityIdTable_Reset); extern "C" void k3_00951560(x32::Cpu& c) { k3a_00951560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009516D0 = GAME_MEMBER(EntityIdTable_Release); extern "C" void k3_009516D0(x32::Cpu& c) { k3a_009516D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00955FA0 = GAME_REGISTERS(function_955FA0); extern "C" void k3_00955FA0(x32::Cpu& c) { k3a_00955FA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
