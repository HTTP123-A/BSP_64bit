// xscene925c90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene925c90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene925c90e {
namespace {
// 925C90
void ObserverEndpoint_NotifySlot08IfAny(ObserverEndpoint* self) {
    auto* get = exe::ObserverLockOwner_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    const bool yes = self->field_8 != 0;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    if (yes) exe::ObserverEndpoint_NotifySlot08(self);
}

// 926420
BSP* EntityFullPathName(BSP* self, Object_5* object) {
    exe::NativeString_Assign(self, callVirtual<s32>(object, 4));
    auto* child_3C = object->field_3C.get();
    String string{};
    String string2{};
    String string3{};
    String string4{};
    while (child_3C) {
        string.construct(pointer<char>(game::exe::var::rdata::rdata_CE7894));
        const s32 result = callVirtual<s32>(child_3C, 4);
        string2.construct(pointer<char>(result));
        auto* characters = string2.characters.get();
        auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(&string2, &string4, &string), &string3, self);
        as<String>(self)->assign(*concat);
        string3.destroy();
        string4.destroy();
        if (characters) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
        string.destroy();
        child_3C = child_3C->field_3C.get();
    }
    return self;
}

// 926700
// to polish: block left with break
void DeferredEntityEventQueue_Drain() {
    if (g_F899C8 != 0) {
        auto* object_9 = g_F899C4.get();
        Object_9* child_4{};
        do {
            auto* child_42 = object_9->field_4.get();
            if (child_42 == object_9) {
                ::game::checked::checkIterator(child_42 != object_9);
                object_9 = g_F899C4.get();
                if (child_42 == object_9) {
                    ::game::checked::checkIterator(child_42 != object_9);
                    object_9 = g_F899C4.get();
                }
            }
            auto* unit2 = child_42->field_8.unit.get();
            auto* hitRecord = &child_42->field_8;
            if (unit2 && unit2->isRemoved == 0 && unit2->field_5F == 0) {
                exe::Entity_DispatchQueuedHit(unit2, hitRecord, &hitRecord->field_54);
                object_9 = g_F899C4.get();
            }
            do {
                child_4 = object_9->field_4.get();
                if (child_4 == object_9) {
                    ::game::checked::checkIterator(child_4 != object_9);
                    object_9 = g_F899C4.get();
                    if (child_4 == object_9) {
                        ::game::checked::checkIterator(child_4 != object_9);
                        object_9 = g_F899C4.get();
                        if (child_4 == object_9) break;
                    }
                }
                child_4->field_4->field_0.address = child_4->field_0.address;
                child_4->field_0->field_4.address = child_4->field_4.address;
                exe::HitRecord_Destroy(&child_4->field_8);
                exe::free(child_4);
                object_9 = g_F899C4.get();
                --g_F899C8;
            } while (false);
        } while (g_F899C8 != 0);
    }
    g_E18684 = 0;
}

// 926BE0
void SEntity_PushPending(SEntity* self) {
    auto* pendingInitLock = exe::EntityRegistry_GetPendingInitLock(self);
    auto* child_4 = pendingInitLock->field_4.get();
    Object_13 local{};
    local.field_4 = kTable_WarningManager;
    local.field_8.address = addressOf(child_4);
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    auto* object_16 = g_F899D0.get();
    auto* child_42 = object_16->field_4.get();
    local.sEntity_0.address = addressOf(self);
    auto* buyNodeEntityPtr = exe::STL_list_BuyNodeEntityPtr(object_16, child_42, &local);
    exe::STL_xlen_throw(game::exe::var::entityRegistry::object, 1);
    object_16->field_4.address = addressOf(buyNodeEntityPtr);
    (*buyNodeEntityPtr->field_4.get()).address = addressOf(buyNodeEntityPtr);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 926D90
void MissionEntity_Kill(MissionEntity* self, MissionEntity* missionEntity) {
    Ref<MissionEntity> local{};
    local.address = addressOf(missionEntity);
    auto* local2 = local.get();
    auto* missionEntity2 = local2 == pointer<MissionEntity>(0x7) ? pointer<MissionEntity>(0x2) : local2;
    auto* get = exe::PendingEntityLock_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    if (self->field_5F == 0) {
        self->field_5F = 1;
        if (self->field_60 == 0) {
            self->missionEntity_70.address = addressOf(missionEntity2);
            callVirtual(self, 28, {1});
        }
        if (local2 == pointer<MissionEntity>(0x7)) self->missionEntity_70.address = addressOf(missionEntity2);
        auto* missionEntity_48 = self->missionEntity_48.get();
        while (missionEntity_48) {
            exe::MissionEntity_Kill(missionEntity_48, local2);
            missionEntity_48 = missionEntity_48->missionEntity_44.get();
        }
        auto* object_21 = g_F899B8.get();
        auto* child_42 = object_21->field_4.get();
        local.address = addressOf(self);
        auto* buyNodeEntityPtr = as<Object_22>(exe::STL_list_BuyNodeEntityPtr(object_21, child_42, &local));
        exe::STL_xlen_throw(game::exe::var::data::data_F899B4, 1);
        object_21->field_4.address = addressOf(buyNodeEntityPtr);
        (*buyNodeEntityPtr->field_4.get()).address = addressOf(buyNodeEntityPtr);
    }
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 926E80
void DeferredEntityEventQueue_Push(DeferredEntityEventQueue* self, Vec3* to) {
    auto* get = exe::DeferredEntityEventLock_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    g_E18684 = 1;
    HitRecord hitRecord{};
    exe::HitRecord_Reset(&hitRecord);
    auto* object_9 = g_F899C4.get();
    auto* buyNodeHitRecord = exe::STL_list_BuyNodeHitRecord(object_9, object_9->field_4, &hitRecord);
    exe::function_926890(game::exe::var::data::data_F899C0, 1);
    object_9->field_4.address = addressOf(buyNodeHitRecord);
    buyNodeHitRecord->field_4->field_0.address = addressOf(buyNodeHitRecord);
    auto* object_92 = g_F899C4.get();
    auto* child_42 = object_92->field_4.get();
    if (child_42 == object_92) {
        ::game::checked::checkIterator(child_42 != object_92);
        ::game::checked::checkIterator(child_42 != g_F899C4.get());
    }
    auto* hitRecord2 = &child_42->field_8;
    exe::HitRecord_Assign(hitRecord2, self);
    hitRecord2->field_54 = to->x;
    hitRecord2->field_58 = to->y;
    hitRecord2->field_5C = to->z;
    auto* child_43 = self->field_4.get();
    if (child_43) callVirtual(child_43, 23, {41});
    exe::HitRecord_Destroy(&hitRecord);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 9277E0
void Entity_InheritRaceAndActivateThunk(Landscape* self) {
    exe::Entity_InheritRaceAndActivate(self);
}

// 928080
EntityRegistry* EntityRegistry_ConstructSceneLock(EntityRegistry* self) {
    self->field_0 = kTable_EntityRegistry;
    self->field_4.field_0 = exe::CriticalSection_Create();
    return self;
}

// 9281C0
// to polish: 2 places without a name
void Unit_SetRoleSlot_Provisional(Landscape* self, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        at<s32>(self, arg1 * 4 + 428) = arg2;
        return;
    }
    if (arg2 == 8) self->field_184 = 0;
    exe::MissionScoring_NotifyEntity(self);
    at<s32>(self, arg1 * 4 + 428) = arg2;
}

// 928450
void GameEntity_SaveThinkTimingRoles(Landscape* self, Object_31* archive) {
    exe::EntityWriteArchive(self, archive);
    callVirtual(archive, 1, {0, kText_gameEntity});
    const s32 value_1D8 = self->field_1D8;
    if (value_1D8 != 0) callVirtual(archive, 3, {0, kText_thinkFunction, 0, value_1D8});
    if (self->field_1DC != 0) callVirtual(archive, 3, {0, kText_timing, 2, self->field_1E0});
    callVirtual(archive, 1, {0, kText_roleAvailable});
    auto* object = &self->field_188;
    s32 value = 0;
    for (;;) {
        const s32 value_0 = object->field_0;
        if (value_0 != 9) callVirtual(archive, 3, {1, value, 1, value_0});
        ++value;
        object = advance(object, 4);
        if (value >= 9) {
            callVirtual(archive, 2);
            callVirtual(archive, 2);
            return;
        }
    }
}

// 9285F0
EntityRegistry* EntityRegistry_DeleteSceneLock(EntityRegistry* self, u32 arg1) {
    self->field_0 = kTable_EntityRegistry;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F899FC = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 928630
GameEntity* GameEntity_Construct(GameEntity* self, s32 arg1, s32 arg2) {
    exe::SceneNode_Construct(self);
    self->field_170 = kTable_VehicleClass;
    self->table = kTable_GameEntity;
    self->field_10 = kTable_GameEntity_;
    self->field_24 = kTable_GameEntity__;
    self->field_170 = kTable_GameEntity___;
    self->field_178 = 0;
    self->field_17C = 0;
    auto* sceneLock = exe::EntityRegistry_GetSceneLock(0);
    auto* child_4 = sceneLock->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    self->field_C4 = 1;
    auto* entityIdTable = u8(arg1) == 0 ? pointer<EntityIdTable>(game::exe::var::mission::otherEntityIds) : pointer<EntityIdTable>(game::exe::var::mission::entityIds);
    self->field_174 = u16(exe::EntityIdTable_Allocate(entityIdTable, arg2, self));
    self->field_184 = 0;
    self->field_180 = 9;
    callVirtual(self, 82, {511, 9});
    self->field_1AC = 8;
    self->field_1B0 = 8;
    self->field_1B4 = 8;
    self->field_1B8 = 8;
    self->field_1BC = 8;
    self->field_1C0 = 8;
    self->field_1C4 = 8;
    self->field_1C8 = 8;
    self->field_1CC = 8;
    self->field_1D0 = g_F876A4;
    exe::SEntity_PushPending(self);
    self->field_1D4 = 0;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ObserverEndpoint_NotifySlot08IfAny), "auto_scene", "ObserverEndpoint_NotifySlot08IfAny", GAME_MEMBER(ObserverEndpoint_NotifySlot08IfAny)},
    {EXE_ROW(fn::planes::pathOfUnit), "auto_scene", "EntityFullPathName", GAME_REGISTERS(EntityFullPathName)},
    {EXE_ROW(fn::other::BSP_DeferredEntityEventQueue_Drain), "auto_scene", "DeferredEntityEventQueue_Drain", GAME_STDCALL(DeferredEntityEventQueue_Drain)},
    {EXE_ROW(fn::other::BSP_SEntity_PushPending), "auto_scene", "SEntity_PushPending", GAME_MEMBER(SEntity_PushPending)},
    {EXE_ROW(fn::entity::remove), "auto_scene", "MissionEntity_Kill", GAME_MEMBER(MissionEntity_Kill)},
    {EXE_ROW(fn::entity::queueHit), "auto_scene", "DeferredEntityEventQueue_Push", GAME_REGISTERS(DeferredEntityEventQueue_Push)},
    {EXE_ROW(fn::units::activateEntity), "auto_scene", "Entity_InheritRaceAndActivateThunk", GAME_MEMBER(Entity_InheritRaceAndActivateThunk)},
    {EXE_ROW(fn::entityRegistry::constructSceneLock), "auto_scene", "EntityRegistry_ConstructSceneLock", GAME_MEMBER(EntityRegistry_ConstructSceneLock)},
    {EXE_ROW(fn::units::setRole), "auto_scene", "Unit_SetRoleSlot_Provisional", GAME_MEMBER(Unit_SetRoleSlot_Provisional)},
    {EXE_ROW(fn::other::BSP_GameEntity_SaveThinkTimingRoles), "auto_scene", "GameEntity_SaveThinkTimingRoles", GAME_MEMBER(GameEntity_SaveThinkTimingRoles)},
    {EXE_ROW(fn::scene::EntityRegistry_DeleteSceneLock), "auto_scene", "EntityRegistry_DeleteSceneLock", GAME_MEMBER(EntityRegistry_DeleteSceneLock)},
    {EXE_ROW(fn::units::constructEntity), "auto_scene", "GameEntity_Construct", GAME_MEMBER(GameEntity_Construct)},
};
extern "C" const x32::Fn k3a_00925C90 = GAME_MEMBER(ObserverEndpoint_NotifySlot08IfAny); extern "C" void k3_00925C90(x32::Cpu& c) { k3a_00925C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00926420 = GAME_REGISTERS(EntityFullPathName); extern "C" void k3_00926420(x32::Cpu& c) { k3a_00926420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00926700 = GAME_STDCALL(DeferredEntityEventQueue_Drain); extern "C" void k3_00926700(x32::Cpu& c) { k3a_00926700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00926BE0 = GAME_MEMBER(SEntity_PushPending); extern "C" void k3_00926BE0(x32::Cpu& c) { k3a_00926BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00926D90 = GAME_MEMBER(MissionEntity_Kill); extern "C" void k3_00926D90(x32::Cpu& c) { k3a_00926D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00926E80 = GAME_REGISTERS(DeferredEntityEventQueue_Push); extern "C" void k3_00926E80(x32::Cpu& c) { k3a_00926E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009277E0 = GAME_MEMBER(Entity_InheritRaceAndActivateThunk); extern "C" void k3_009277E0(x32::Cpu& c) { k3a_009277E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00928450 = GAME_MEMBER(GameEntity_SaveThinkTimingRoles); extern "C" void k3_00928450(x32::Cpu& c) { k3a_00928450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00928630 = GAME_MEMBER(GameEntity_Construct); extern "C" void k3_00928630(x32::Cpu& c) { k3a_00928630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
