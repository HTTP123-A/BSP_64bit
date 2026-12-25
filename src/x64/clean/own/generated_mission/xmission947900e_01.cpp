// xmission947900e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/ships/role_state.h"   // the spawn request of a unit lives in the owner of the role owner layer
#include "xmission947900e_calls.h"
#include "own/shared/limits.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission947900e {
namespace {
// 947900
s32 function_947900(Object_1* self, s32 arg1, u32 arg2, IntStringIntRecord* intStringIntRecord) {
    exe::record_uninit_fill_n(arg1, arg2, intStringIntRecord, self, intStringIntRecord, addressOf(self) & 0xFFFFFF00u);
    return s32(arg2 * 16) + arg1;
}

// 947A30
void SpawnRequest_RunCompletion(SpawnRequest* self) {
    auto* string = &self->field_84;
    if (self->field_84.length != 0) {
        if (*self->field_84.characters.get() == 91) {
            if (!exe::NativeString_EqualsCStringInsensitive(string, kText_supportmanager)) {
                exe::AiGroup_CreateFromScript(string, &self->field_CC);
            }
            else {
                Object_6 local{};
                exe::function_947810(&local, &self->field_CC);
                exe::SpawnRequest_OrderMembers(g_E198C4->spawnRequest_BC, local.field_0, local.field_4, local.field_8, local.field_C);
            }
        }
        else {
            auto* allocate2 = as<LuaVariantVector>(allocate(12u));
            if (!allocate2) {
                allocate2 = nullptr;
            }
            else {
                allocate2->data = 0;
                allocate2->size = 0;
                allocate2->capacity = 0;
            }
            u32 value = 0u;
            struct { MissionLua part; u8 rest[16]; } missionLua_{};
            MissionLua& missionLua = missionLua_.part;
            for (;;) {
                auto* child_4 = self->field_CC.field_4.get();
                if (!child_4 || value >= u32(s32(self->field_CC.field_8.address - addressOf(child_4)) >> 2)) break;
                checked::checkIndex<4>(&self->field_CC, value);
                exe::variant_construct_entity(&missionLua, *advance(self->field_CC.field_4, s32(value << 2)));
                exe::LuaVariantVector_PushBack(allocate2, &missionLua);
                exe::variant_destruct(&missionLua);
                ++value;
            }
            exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->scriptHost, 0, string, allocate2, 0, -1);
            if (allocate2) {
                exe::LuaVariantVector_Resize(allocate2, 0);
                exe::free(allocate2->data);
                exe::free_BF65AC(allocate2);
            }
        }
    }
}

// 947BC0
SessionMessage66* spawn_message_construct(SessionMessage66* self, s32 arg1, Object_14* object, s32 arg3, Object_15* object2, Object_16* object3, Object_17* object4, Object_18* object5) {
    exe::SessionMessage_ConstructBase(self, 66);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage66;
    self->field_24.field_4 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    auto* object6 = &self->field_34;
    object6->field_4.address = 0;
    object6->field_8 = 0;
    object6->field_C = 0;
    self->field_48.address = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_18 = arg1;
    const s32 value = !object2 ? 0 : object2->field_174;
    self->field_1C = arg3;
    self->field_20 = u16(value);
    const bool yes = object5 != nullptr;
    self->field_58 = 0;
    self->field_56 = yes;
    if (yes) self->field_54 = object5->field_174;
    const s32 value_4 = object3->field_4;
    if (value_4 != 0) {
        const s32 value2 = object3->field_8 - value_4 >> 2;
        if (value2 != 0) {
            exe::STL_CheckedDwordVector_Resize(object6, value2, 0);
            for (u32 i = 0u; i < exe::function_415450(object3); ++i) {
                const s32 value3 = i * 4;
                checked::checkIndex<4>(object3, i);
                s32* p = pointer<s32>(u32(object3->field_4) + (i << 2));
                checked::checkIndex<4>(object6, i);
                at<s32>(object6->field_4, value3) = *p;
            }
        }
    }
    const s32 value_42 = object->field_4;
    if (value_42 != 0) {
        const s32 value4 = object->field_8 - value_42 >> 2;
        if (value4 != 0) {
            exe::STL_CheckedDwordVector_Resize(&self->field_24, value4, 0);
            for (u32 j = 0u; j < exe::function_9413B0(object); ++j) {
                auto* object7 = &self->field_24;
                checked::checkIndex<4>(object, j);
                Ref<VehicleClass>* p2 = pointer<Ref<VehicleClass>>(u32(object->field_4) + (j << 2));
                checked::checkIndex<4>(object7, j);
                s32* p3 = pointer<s32>(u32(object7->field_4) + (j << 2));
                *p3 = exe::VehicleClass_GetRegistryId(*p2);
            }
        }
    }
    const s32 value_43 = object3->field_4;
    if (value_43 != 0 && object3->field_8 - value_43 >> 2 != 0) {
        const s32 value_44 = object4->field_4;
        const s32 value5 = value_44 != 0 ? object4->field_8 - value_44 >> 2 : 0;
        exe::STL_CheckedDwordVector_Resize(&self->field_44, value5, 0);
        for (u32 k = 0u; k < exe::function_415450(object4); ++k) {
            checked::checkIndex<4>(object4, k);
            s32* p4 = pointer<s32>(u32(object4->field_4) + (k << 2));
            checked::checkIndex<4>(&self->field_44, k);
            *advance(self->field_48, s32(k << 2)) = *p4;
        }
    }
    return self;
}

// 9483D0
void SpawnRequest_CreateMembers(SpawnRequest* self, s32 arg1) {
    const s32 value = 0;
    const s32 value2 = 0;
    struct { Object_21 part; u8 rest[8]; } local_{};
    Object_21& local = local_.part;
    for (s32 i = 0; u32(i) < exe::function_941350(self); ++i) {
        checked::checkIndex<12>(advance(self, 140), i);
        Vec3* p = pointer<Vec3>(u32(self->field_90) + u32(i) * 12);
        const float x = p->x;
        const float y = p->y;
        const float z = p->z;
        local.field_8.row = 1.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 0.0f;
        local.field_18 = 0.0f;
        local.field_1C = 1.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 0.0f;
        local.field_2C = 0.0f;
        local.field_30 = 1.0f;
        local.field_34 = 0.0f;
        local.field_38 = x;
        local.field_3C = y;
        local.field_40 = z;
        local.field_44 = 1.0f;
        exe::Matrix_Multiply4x4(&local.field_8, &local.field_50, arg1);
        checked::checkIndexShift<4>(self, i);
        Object_23* object = pointer<Object_23>(u32(self->classes) + (u32(i) << 4));
        auto* child_0 = object->field_0.get();
        local.sceneUnit_4.address = object->sceneUnit_C.address;
        PlaneSquadronTickableEntity* construct{};
        if (!callVirtual<bool>(child_0, 6, {6})) {
            auto* new_ = exe::operator_new(1044);
            std::memset(new_, 0, 1044u);
            local.planeSquadronTickableEntity_0.address = addressOf(new_);
            if (!new_) {
                construct = nullptr;
            }
            else {
                construct = exe::PlaneSquadronTickableEntity_Construct(new_, 0);
            }
            local.planeSquadronTickableEntity_0.address = addressOf(construct);
            if (exe::Game_GetEffectiveGameMode(g_E188A8) > 3) local.field_84 += 5e+01f;
        }
        else {
            construct = callVirtual<PlaneSquadronTickableEntity*>(child_0, 10, {0});
            local.planeSquadronTickableEntity_0.address = addressOf(construct);
        }
        auto* sceneUnit_4 = local.sceneUnit_4.get();
        ::units::roleOf(construct).spawnRequest = self->field_7C;
        exe::SceneUnit_DeferHierarchyToProperties(sceneUnit_4, 0, &local.field_50);
        s32 value_8 = object->field_8;
        if (value_8 == 0) value_8 = game::exe::var::data::data_F89B40;
        SizedStoragePool* sizedStoragePool{};
        if (value_8 == 0) {
            sizedStoragePool = nullptr;
        }
        else {
            sizedStoragePool = pointer<SizedStoragePool>(s32(std::strlen(as<char>(pointer<void>(value_8)))));
        }
        auto* sizedStoragePool_154 = construct->sizedStoragePool_154.get();
        if (sizedStoragePool != sizedStoragePool_154) {
            if (!sizedStoragePool) {
                const s32 value_158 = construct->field_158;
                if (value_158 != 0) {
                    auto* sizedStoragePool2 = advance(sizedStoragePool_154, 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_158, sizedStoragePool2, 1);
                }
                construct->field_158 = 0;
                construct->sizedStoragePool_154.address = 0;
            }
            else {
                const s32 allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_154), advance(sizedStoragePool, 1), 1);
                auto* sizedStoragePool_1542 = construct->sizedStoragePool_154.get();
                const s32 value_1582 = construct->field_158;
                if (value_1582 != 0) {
                    auto* sizedStoragePool3 = advance(sizedStoragePool_1542, 1);
                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool3);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value_1582, sizedStoragePool3, 1);
                }
                construct->field_158 = allocateBlock;
                construct->sizedStoragePool_154.address = addressOf(sizedStoragePool);
                sizedStoragePool->config[allocateBlock] = 0;
            }
        }
        const s32 value_1583 = construct->field_158;
        if (value_1583 != 0) std::memcpy(pointer<void>(value_1583), pointer<void>(value_8), construct->sizedStoragePool_154.address);
        auto* allocate2 = as<ScenePropertyBagRef>(allocate(12u));
        s32 construct2{};
        if (!allocate2) {
            construct2 = 0;
        }
        else {
            construct2 = exe::ScenePropertyBagRef_Construct(allocate2, local.sceneUnit_4);
        }
        construct->field_C0 = construct2;
        if (callVirtual<bool>(child_0, 6, {6}) && i > 0) {
            checked::checkIndex<4>(&self->field_CC, 0);
            exe::Entity_RequestJoinFormation(construct, *self->field_CC.field_4.get());
        }
        auto* child_4 = self->field_CC.field_4.get();
        auto* object2 = &self->field_CC;
        const u32 value3 = child_4 ? u32(s32(object2->field_8.address - addressOf(child_4)) >> 2) : 0u;
        if (child_4 && value3 < u32(object2->field_C - s32(addressOf(child_4)) >> 2)) {
            auto* child_8 = object2->field_8.get();
            child_8->planeSquadronTickableEntity_0.address = addressOf(construct);
            object2->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = object2->field_8.get();
            checked::checkIteratorRange(addressOf(child_4), addressOf(child_82));
            exe::function_647A10(object2, &local.field_48, object2, child_82, &local);
        }
    }
    exe::function_9442A0(self);
    exe::SEntity_InitAll(0, self);
    exe::SpawnRequest_RunCompletion(self);
    self->field_C0 = 1;
}

// 9487D0
Object_30* function_9487D0(Object_30* self, Object_31* object) {
    const u32 value_4 = object->field_4;
    auto* bad_alloc_std = value_4 != 0u ? pointer<Bad_alloc_std>(object->field_8 - s32(value_4) >> 4) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0xFFFFFFF)) exe::function_946A80();
    const s32 result = exe::function_9416B0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4, value_8);
    const u32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, object->field_8);
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::record_uninit_copy(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// 9488F0
void insert_n_record(Object_1* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { IntStringIntRecord part; u8 rest[4]; } intStringIntRecord_{};
    IntStringIntRecord& intStringIntRecord = intStringIntRecord_.part;
    intStringIntRecord.field_14.address = addressOf(self);
    exe::IntStringIntRecord_CopyConstruct(&intStringIntRecord, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_946A80();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            intStringIntRecord.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_948080(self, value5, value_8, value_8);
                exe::function_946C00(arg2, value5, intStringIntRecord.field_10);
                exe::record_fill(arg2, value4 + arg2, &intStringIntRecord);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_948080(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_947900(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &intStringIntRecord);
                self->field_8 += value6;
                exe::record_fill(arg2, self->field_8 - value6, &intStringIntRecord);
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
            const s32 result = exe::function_9416B0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(intStringIntRecord.field_10, 0) = 0;
            const s32 result2 = exe::function_947900(self, exe::record_uninit_copy_9466A0(value_42, arg2, result, self, result, intStringIntRecord.field_10), arg3, &intStringIntRecord);
            const s32 value_83 = self->field_8;
            part<u8>(intStringIntRecord.field_10, 0) = 0;
            exe::record_uninit_copy_9466A0(arg2, value_83, result2, self, result2, intStringIntRecord.field_10);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::function_946D70(value_43, self->field_8, self, result2);
                exe::free_BF65AC(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->field_8 = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    intStringIntRecord.field_4.destroy();
}

// 948BB0
void spawn_request_destroy(Object_33* self) {
    const s32 value_D0 = self->field_D0;
    if (value_D0 != 0) exe::free_BF65AC(value_D0);
    self->field_D0 = 0;
    self->field_D4 = 0;
    self->field_D8 = 0;
    self->field_B8.destroy();
    const s32 value_90 = self->field_90;
    if (value_90 != 0) exe::free_BF65AC(value_90);
    self->field_90 = 0;
    self->field_94 = 0;
    self->field_98 = 0;
    self->field_84.destroy();
    exe::CallbackOwner_Destroy(&self->field_10);
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        exe::function_946D70(value_4, self->field_8, self, self);
        exe::free_BF65AC(self->field_4);
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 949530
void SpawnManager_EnqueueRequest(SpawnManager* self, s32 arg1, s32 arg2, s32 arg3, float x4, float x5, float x6, float x7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    s32 local{};
    local = arg14;
    auto* allocate2 = as<SpawnRequest>(allocate(220u));
    s32 construct{};
    if (!allocate2) {
        construct = 0;
    }
    else {
        construct = exe::SpawnRequest_Construct(allocate2, arg1, arg2, arg3, x4, x5, x6, x7, arg8, arg9, arg10, arg11, arg12, arg13, local);
    }
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    local = construct;
    auto* linkNode = exe::SpawnList_LinkNode(child_4, child_42, &local);
    exe::function_946AF0(self, 1);
    child_4->field_4.address = addressOf(linkNode);
    (*linkNode->field_4.get()).address = addressOf(linkNode);
}

// 95BA60
void VehicleClass_MarkPartyRequired(VehicleClass* self, s32 party) {
    if (party != 0 && party != 1) return;
    if (addressOf(self) >= u32(::game::limits::kUnitClasses)) {               // memreview: LaunchClassID of a scene, LaunchedClass of a catapult, Type of a stock
        x32::glog("there is no unit class %d (a stock or a catapult asks for it)", s32(addressOf(self)));
        return;
    }
    auto* singleton = exe::VehicleClassRegistry_GetSingleton(self);
    const s32 value_10 = singleton->items_10[s32(addressOf(self))];
    if (value_10 < 0) return;
    auto* vehicleClassPartyRows = &exe::VehicleClassRegistry_GetSingleton(0)->field_4010;
    if (value_10 >= vehicleClassPartyRows->field_4) exe::VehicleClassPartyRows_Resize(vehicleClassPartyRows, value_10 + 1);
    at<u8>(vehicleClassPartyRows->field_0, value_10 * 3 + party) = 1;
}

// 95BAB0
// to polish: 5 places without a name
bool VehicleClass_IsEnemyOfLocalParty(VehicleClass* self) {
    const s32 localPlayer = g_E188A8->localPlayer;
    if (localPlayer < 0 || localPlayer > 7) return false;
    auto* vehicleClassPartyRows = &exe::VehicleClassRegistry_GetSingleton(self)->field_4010;
    if (s32(addressOf(self)) >= vehicleClassPartyRows->field_4) {
        exe::VehicleClassPartyRows_Resize(vehicleClassPartyRows, &self->field_1);
    }
    auto* game2 = g_E188A8.get();
    const s32 value = at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40);
    return at<u8>(vehicleClassPartyRows->field_0, s32(addressOf(self)) * 3 + value) == 0;
}

// 9681D0
bool Unit_IsActiveForHitChannel(Object_41* entity) {
    if (entity->field_5C != 0 && entity->field_5D == 0 && entity->field_60 == 0 && entity->field_5E == 0) return true;
    return false;
}

// 96C630
Object_43* function_96C630(Object_42* self, Object_43* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const u32 to2 = *to;
        do {
            if (to2 >= child_42->field_C) {
                child_42 = child_42->field_8.get();
            }
            else {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
        } while (child_42->field_1D == 0);
    }
    auto* child_43 = self->field_4.get();
    auto* child_44 = child_43->field_4.get();
    if (child_44->field_1D == 0) {
        const u32 to3 = *to;
        do {
            if (child_44->field_C >= to3) {
                auto* child_02 = child_44->field_0.get();
                child_43 = child_44;
                child_44 = child_02;
            }
            else {
                child_44 = child_44->field_8.get();
            }
        } while (child_44->field_1D == 0);
    }
    object->field_4.address = addressOf(child_43);
    object->field_0.address = addressOf(self);
    object->field_8.address = addressOf(self);
    object->field_C.address = addressOf(child_4);
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::fn_947900), "auto_mission", "function_947900", GAME_MEMBER(function_947900)},
    {EXE_ROW(fn::other::BSP_SpawnRequest_RunCompletion), "auto_mission", "SpawnRequest_RunCompletion", GAME_MEMBER(SpawnRequest_RunCompletion)},
    {EXE_ROW(fn::other::spawn_message_construct_00947bc0), "auto_mission", "spawn_message_construct", GAME_MEMBER(spawn_message_construct)},
    {EXE_ROW(fn::mission::SpawnRequest_CreateMembers), "auto_mission", "SpawnRequest_CreateMembers", GAME_MEMBER(SpawnRequest_CreateMembers)},
    {EXE_ROW(fn::mission::function_9487D0), "auto_mission", "function_9487D0", GAME_MEMBER(function_9487D0)},
    {EXE_ROW(fn::mission::insert_n_record), "auto_mission", "insert_n_record", GAME_MEMBER(insert_n_record)},
    {EXE_ROW(fn::other::spawn_request_destroy_00948bb0), "auto_mission", "spawn_request_destroy", GAME_MEMBER(spawn_request_destroy)},
    {EXE_ROW(fn::spawnManager::enqueueRequest), "auto_mission", "SpawnManager_EnqueueRequest", GAME_MEMBER(SpawnManager_EnqueueRequest)},
    {EXE_ROW(fn::mission::needUnitClass), "auto_mission", "VehicleClass_MarkPartyRequired", GAME_REGISTERS(VehicleClass_MarkPartyRequired)},
    {EXE_ROW(fn::other::BSP_VehicleClass_IsEnemyOfLocalParty), "auto_mission", "VehicleClass_IsEnemyOfLocalParty", GAME_MEMBER(VehicleClass_IsEnemyOfLocalParty)},
    {EXE_ROW(fn::mission::Unit_IsActiveForHitChannel), "auto_mission", "Unit_IsActiveForHitChannel", GAME_STDCALL(Unit_IsActiveForHitChannel)},
    {EXE_ROW(fn::mission::fn_96C630), "auto_mission", "function_96C630", GAME_MEMBER(function_96C630)},
};
extern "C" const x32::Fn k3a_00947900 = GAME_MEMBER(function_947900); extern "C" void k3_00947900(x32::Cpu& c) { k3a_00947900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00947A30 = GAME_MEMBER(SpawnRequest_RunCompletion); extern "C" void k3_00947A30(x32::Cpu& c) { k3a_00947A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00947BC0 = GAME_MEMBER(spawn_message_construct); extern "C" void k3_00947BC0(x32::Cpu& c) { k3a_00947BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00948BB0 = GAME_MEMBER(spawn_request_destroy); extern "C" void k3_00948BB0(x32::Cpu& c) { k3a_00948BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00949530 = GAME_MEMBER(SpawnManager_EnqueueRequest); extern "C" void k3_00949530(x32::Cpu& c) { k3a_00949530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095BA60 = GAME_REGISTERS(VehicleClass_MarkPartyRequired); extern "C" void k3_0095BA60(x32::Cpu& c) { k3a_0095BA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095BAB0 = GAME_MEMBER(VehicleClass_IsEnemyOfLocalParty); extern "C" void k3_0095BAB0(x32::Cpu& c) { k3a_0095BAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096C630 = GAME_MEMBER(function_96C630); extern "C" void k3_0096C630(x32::Cpu& c) { k3a_0096C630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
