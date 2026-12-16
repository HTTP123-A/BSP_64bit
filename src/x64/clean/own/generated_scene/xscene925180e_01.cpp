// xscene925180e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene925180e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene925180e {
namespace {
// 925180
Object_4* EntityRegistryFindByName(BSP* self, Object_3* object) {
    Object_4* table = pointer<Object_4>(self->order.field_0->table);
    if (!table) return nullptr;
    u8* p{};
    for (;;) {
        auto* result = callVirtual<u8*>(table, 4);
        const s32 value_4 = object->field_4;
        if (value_4 == 0) {
            if (!result) break;
            auto* p2 = result + 1;
            for (;;) {
                p = result + 1;
                if (*result == 0) break;
                result = p;
            }
            if (p == p2) break;
        }
        else if (!result) {
            if (object->field_0.get() == result) break;
        }
        else if (exe::stricmp(value_4, result) == 0) break;
        table = table->field_38.get();
        if (!table) return nullptr;
    }
    return table;
}

// 9251F0
Object_7* SceneNode_FindByQualifiedName(SceneNode* self, Object_7* object, s32 arg2) {
    auto* result = callVirtual<Object_7*>(object, 4);
    if (!result) return result;
    if (exe::CString_CompareInsensitive(callVirtual<CString*>(object, 4), arg2) == 0) return object;
    if (object->field_50 != 0) {
        const s32 strchr = exe::strchr(arg2, 92);
        if (strchr != 0) {
            auto* result2 = callVirtual<u8*>(object, 4);
            const s32 value = addressOf(result2 + 1);
            u8* p{};
            for (;;) {
                p = result2 + 1;
                if (*result2 == 0) break;
                result2 = p;
            }
            const s32 value2 = strchr - arg2;
            if (s32(addressOf(p)) - value == value2 && exe::function_BFAE6B(arg2, callVirtual<s32>(object, 4), value2) == 0 && object->field_50 > 0) {
                const s32 value3 = strchr + 1;
                auto* sceneNodeList = &object->field_48;
                s32 value4 = 0;
                do {
                    auto* byQualifiedName = exe::SceneNode_FindByQualifiedName(self, exe::SceneNodeList_ChildAt(sceneNodeList, value4), value3);
                    if (byQualifiedName) return byQualifiedName;
                    ++value4;
                } while (value4 < object->field_50);
            }
        }
    }
    return nullptr;
}

// 9253A0
void ThinkRecordPlacementCopy(BSP* self, Object_10* object) {
    if (self) {
        exe::ThinkRecordCopyConstruct(self, object);
        self->field_54 = object->field_54;
        self->field_58 = object->field_58;
        self->field_5C = object->field_5C;
    }
}

// 925430
WeakOwnerMutex* WeakOwnerMutex_Delete(WeakOwnerMutex* self, u32 arg1) {
    self->lifetime = kTable_WeakOwnerMutex;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_109CE90 = 0;
    self->lifetime = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 925470
WeakOwner* WeakHandle_Delete(WeakOwner* self, u32 arg1) {
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::WeakHandlePool_ReturnSlot(game::exe::var::data::data_109CE94, self);
    return self;
}

// 925490
WeakOwner* WeakOwner_Construct(WeakOwner* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_0 = kTable_WeakOwner;
    auto* mutex = exe::WeakOwner_GetMutex(self);
    auto* child_4 = mutex->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    auto* allocateSlot = exe::WeakHandlePool_AllocateSlot(game::exe::var::data::data_109CE94);
    if (!allocateSlot) {
        allocateSlot = nullptr;
    }
    else {
        allocateSlot->field_0 = kTable_LogicalTextureBase;
        allocateSlot->field_4 = 1;
        allocateSlot->field_0 = kTable_WeakOwner_;
    }
    self->field_8.address = addressOf(allocateSlot);
    allocateSlot->weakOwner_8.address = addressOf(self);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    return self;
}

// 925660
EntityRegistry* EntityRegistry_DeletePendingInitLock(EntityRegistry* self, u32 arg1) {
    self->field_0 = kTable_EntityRegistry;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F899E4 = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 925740
BSP* CG_scalar_deleting_dtor_925740(BSP* self, u32 arg1) {
    self->model = kTable_BSP;
    exe::CriticalSection_DestroyOwned(&self->order);
    g_F899EC = 0;
    self->model = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 925A00
void MissionEntity_CancelPendingDestroy(MissionEntity* self) {
    auto* get = exe::PendingEntityLock_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    auto* child_3C = self->field_3C.get();
    if (!child_3C || (child_3C->field_5C != 0 && child_3C->field_5D == 0 && child_3C->field_60 == 0 && child_3C->field_5E == 0)) {
        Ref<MissionEntity> local{};
        if (self->field_5F != 0) {
            local.address = addressOf(self);
            exe::function_781260(game::exe::var::data::data_F899B4, &local);
            self->field_5F = 0;
        }
        self->field_5E = 0;
        if (self->field_60 != 0) {
            local.address = addressOf(self);
            exe::function_781260(game::exe::var::data::data_F899A8, &local);
            self->field_60 = 0;
        }
        self->field_5D = 0;
    }
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 925A90
Object_7* EntityRegistry_FindEntityByName(EntityRegistry* self, s32 arg1) {
    auto* child_8 = self->field_8.get();
    for (s32 i = 0; i < child_8->field_8; ++i) {
        Object_7* child_0{};
        if (i >= 0 && child_8->field_8 > i) {
            child_0 = child_8->field_0.get();
            if (child_0) {
                s32 value = i;
                while (value != 0) {
                    child_0 = child_0->field_44.get();
                    --value;
                    if (!child_0) break;
                }
            }
        }
        else {
            child_0 = nullptr;
        }
        auto* byQualifiedName = exe::SceneNode_FindByQualifiedName(self, child_0, arg1);
        if (byQualifiedName) return byQualifiedName;
        child_8 = self->field_8.get();
    }
    return nullptr;
}

// 925BD0
void HitRecordListClear(BSP* self) {
    auto* child_0 = self->order.field_0.get();
    Object_4* table = pointer<Object_4>(child_0->table);
    child_0->table = addressOf(child_0);
    auto* child_02 = self->order.field_0.get();
    child_02->field_4.address = addressOf(child_02);
    self->field_8 = 0;
    if (table != self->order.field_0.get()) {
        for (;;) {
            Object_4* table2 = pointer<Object_4>(table->table);
            exe::HitRecord_Destroy(&table->field_8);
            exe::free(table);
            if (table2 == self->order.field_0.get()) break;
            table = table2;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_EntityRegistryFindByName), "auto_scene", "EntityRegistryFindByName", GAME_MEMBER(EntityRegistryFindByName)},
    {EXE_ROW(fn::other::BSP_SceneNode_FindByQualifiedName), "auto_scene", "SceneNode_FindByQualifiedName", GAME_MEMBER(SceneNode_FindByQualifiedName)},
    {EXE_ROW(fn::other::BSP_ThinkRecordPlacementCopy), "auto_scene", "ThinkRecordPlacementCopy", GAME_REGISTERS(ThinkRecordPlacementCopy)},
    {EXE_ROW(fn::scene::WeakOwnerMutex_Delete), "auto_scene", "WeakOwnerMutex_Delete", GAME_MEMBER(WeakOwnerMutex_Delete)},
    {EXE_ROW(fn::scene::WeakHandle_Delete), "auto_scene", "WeakHandle_Delete", GAME_MEMBER(WeakHandle_Delete)},
    {EXE_ROW(fn::render::startLinked), "auto_scene", "WeakOwner_Construct", GAME_MEMBER(WeakOwner_Construct)},
    {EXE_ROW(fn::scene::EntityRegistry_DeletePendingInitLock), "auto_scene", "EntityRegistry_DeletePendingInitLock", GAME_MEMBER(EntityRegistry_DeletePendingInitLock)},
    {EXE_ROW(fn::scene::CG_scalar_deleting_dtor_925740), "auto_scene", "CG_scalar_deleting_dtor_925740", GAME_MEMBER(CG_scalar_deleting_dtor_925740)},
    {EXE_ROW(fn::gun::cancelRemoval), "auto_scene", "MissionEntity_CancelPendingDestroy", GAME_MEMBER(MissionEntity_CancelPendingDestroy)},
    {EXE_ROW(fn::other::BSP_EntityRegistry_FindEntityByName), "auto_scene", "EntityRegistry_FindEntityByName", GAME_MEMBER(EntityRegistry_FindEntityByName)},
    {EXE_ROW(fn::other::BSP_HitRecordListClear), "auto_scene", "HitRecordListClear", GAME_MEMBER(HitRecordListClear)},
};
extern "C" const x32::Fn k3a_00925180 = GAME_MEMBER(EntityRegistryFindByName); extern "C" void k3_00925180(x32::Cpu& c) { k3a_00925180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009251F0 = GAME_MEMBER(SceneNode_FindByQualifiedName); extern "C" void k3_009251F0(x32::Cpu& c) { k3a_009251F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009253A0 = GAME_REGISTERS(ThinkRecordPlacementCopy); extern "C" void k3_009253A0(x32::Cpu& c) { k3a_009253A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00925490 = GAME_MEMBER(WeakOwner_Construct); extern "C" void k3_00925490(x32::Cpu& c) { k3a_00925490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00925A90 = GAME_MEMBER(EntityRegistry_FindEntityByName); extern "C" void k3_00925A90(x32::Cpu& c) { k3a_00925A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00925BD0 = GAME_MEMBER(HitRecordListClear); extern "C" void k3_00925BD0(x32::Cpu& c) { k3a_00925BD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
