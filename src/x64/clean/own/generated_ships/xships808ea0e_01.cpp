// xships808ea0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships808ea0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships808ea0e {
namespace {
// 808EA0
Object_1* SensorClassRegistry_GetSingleton() {
    auto* object_1 = g_F874E4.get();
    if (object_1) return object_1;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_F874E4) {
        auto* allocate2 = as<Object_1>(allocate(16u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = kTable_SensorClassRegistry;
            allocate2->field_4 = 0;
            allocate2->field_8 = 0;
            allocate2->field_C = 0;
        }
        g_F874E4.address = addressOf(allocate2);
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_F874E4);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* object_12 = g_F874E4.get();
    return object_12;
}

// 809290
void CreateMessageStoreCarrierType(BSP* self, Object_5* source) {
    const bool yes = source->field_8.address != 0;
    self->order = yes;
    if (yes) self->field_6 = u16(callVirtual<s32>(source->field_8->field_18.get(), 10));
}

// 809380
// to polish: block left with break
void RepairZoneArea_ResolvePath(RepairZoneArea* self, EntityRegistry* entityRegistry, Object_9* object) {
    do {
        const s32 value_4 = object->field_4;
        Entity* entityByName{};
        if (value_4 == 1) {
            entityByName = exe::EntityRegistry_FindEntityByName(entityRegistry, exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(object->scenePropertyBag_8, kText_RepairZoneArea)));
        }
        else {
            if (value_4 != 2) break;
            auto* result = callVirtual<Object_12*>(object->scenePropertyBag_8.get(), 6);
            const s32 value_6 = result->field_6;
            if (value_6 >= g_F89A10) {
                entityByName = pointer<Entity>(at<s32>(g_F89AA8, (value_6 - g_F89A60) * 16 + 12));
            }
            else {
                entityByName = pointer<Entity>(at<s32>(g_F89A54, (value_6 - g_F89A0C) * 16 + 12));
            }
        }
        self->scenePath_18.address = addressOf(exe::Entity_PathInterfaceForKind(entityByName));
    } while (false);
    Vec3 place2{};
    auto* transformPointToWorld = exe::ScenePath_TransformPointToWorld(self->scenePath_18, &place2, 1);
    Vec3 place3{};
    auto* transformPointToWorld2 = exe::ScenePath_TransformPointToWorld(self->scenePath_18, &place3, 2);
    Vec3 place{};
    place.x = transformPointToWorld2->x - transformPointToWorld->x;
    place.y = transformPointToWorld2->y - transformPointToWorld->y;
    place.z = transformPointToWorld2->z - transformPointToWorld->z;
    const float y = place.y;
    const float x = place.x;
    const float z = place.z;
    const float x2 = y * y + x * x + z * z;
    const float x3 = !(x2 > 1e-10) ? 0.0f : std::sqrt(x2);
    self->field_34 = x3;
    auto* transformPointToWorld3 = exe::ScenePath_TransformPointToWorld(self->scenePath_18, &place3, 0);
    self->field_1C = transformPointToWorld3->x;
    self->field_20 = transformPointToWorld3->y;
    self->field_24 = transformPointToWorld3->z;
    auto* transformPointToWorld4 = exe::ScenePath_TransformPointToWorld(self->scenePath_18, &place3, 1);
    self->field_28 = transformPointToWorld4->x;
    self->field_2C = transformPointToWorld4->y;
    self->field_30 = transformPointToWorld4->z;
    place.x = self->field_28 + self->field_1C;
    place.y = self->field_2C + self->field_20;
    place.z = self->field_30 + self->field_24;
    place2.x = place.x * 0.5f;
    place2.y = place.y * 0.5f;
    place2.z = 0.5f * place.z;
    self->field_3C = place2.x;
    self->field_40 = place2.y;
    self->field_44 = place2.z;
    auto* transformPointToWorld5 = exe::ScenePath_TransformPointToWorld(self->scenePath_18, &place3, 0);
    auto* transformPointToWorld6 = exe::ScenePath_TransformPointToWorld(self->scenePath_18, &place, 1);
    place2.x = transformPointToWorld6->x - transformPointToWorld5->x;
    place2.y = transformPointToWorld6->y - transformPointToWorld5->y;
    place2.z = transformPointToWorld6->z - transformPointToWorld5->z;
    const float y2 = place2.y;
    const float x4 = place2.x;
    const float z2 = place2.z;
    const float x5 = y2 * y2 + x4 * x4 + z2 * z2;
    const float x6 = !(x5 > 1e-10) ? 0.0f : std::sqrt(x5);
    self->field_38 = x6 * 0.5f;
    place2.x = self->field_3C - self->field_1C;
    place2.y = self->field_40 - self->field_20;
    place2.z = self->field_44 - self->field_24;
    const float y3 = place2.y;
    const float x7 = place2.x;
    const float z3 = place2.z;
    const float x8 = y3 * y3 + x7 * x7 + z3 * z3;
    const float x9 = !(x8 > 1e-10) ? 0.0f : std::sqrt(x8);
    const float x10 = self->field_34 + x9;
    self->field_48 = x10 * x10;
}

// 809740
// to polish: 4 places without a name
RepairZoneArea* RepairZoneArea_Construct(RepairZoneArea* self, EntityPose* entityPose) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_0 = kTable_RepairZoneArea;
    self->entityPose_14.address = addressOf(entityPose);
    const u32 global_F874F8 = g_F874F8;
    if (g_F874F4 == global_F874F8) {
        const u32 value = global_F874F8 * 2 + 2;
        g_F874F8 = value;
        auto* new_ = exe::operator_new(value * 4);
        auto* object = new_;
        for (u32 i = 0u; i < g_F874F4; ++i) {
            if (object) at<s32>(object, s32(i) * 4) = at<s32>(g_F874F0, s32(i) * 4);
        }
        auto* object_18 = g_F874F0.get();
        if (object_18) exe::free(object_18);
        g_F874F0.address = addressOf(new_);
    }
    auto* object2 = advance(g_F874F0.get(), s32(g_F874F4) * 4);
    if (object2) object2->items_0[0] = addressOf(self);
    ++g_F874F4;
    return self;
}

// 809820
// to polish: 3 places without a name
void RepairZoneArea_Destruct(RepairZoneArea* self) {
    self->field_0 = kTable_RepairZoneArea;
    auto* object_18 = g_F874F0.get();
    auto* object = advance(object_18, s32(g_F874F4) * 4);
    if (object_18 != object) {
        while (object_18->items_0[0] != s32(addressOf(self))) {
            object_18 = advance(object_18, 4);
            if (object_18 == object) {
                exe::CallbackOwner_Destroy(self);
                return;
            }
        }
        if (object_18 != advance(object, -4)) {
            do {
                object_18->items_0[0] = object_18->field_4.address;
                object_18 = advance(object_18, 4);
            } while (object_18 != advance(g_F874F0.get(), s32(g_F874F4) * 4 + -4));
        }
        --g_F874F4;
    }
    exe::CallbackOwner_Destroy(self);
}

// 809940
void RepairZoneArea_UpdateFromOwnerPose(RepairZoneArea* self, u32) {
    auto* result = callVirtual<Object_17*>(self->entityPose_14.get(), 23, {6});
    if (u8(addressOf(result)) == 0) return;
    auto* entityPose_14 = self->entityPose_14.get();
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, result);
    auto* refreshWorld = &entityPose_14->world;
    auto* entityPose_142 = self->entityPose_14.get();
    const float x_38 = self->field_38;
    const float x = x_38 * refreshWorld->field_20;
    const float x2 = refreshWorld->field_24 * x_38;
    const float x3 = x_38 * refreshWorld->field_28;
    if (entityPose_142->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_142, refreshWorld);
    self->field_3C = entityPose_142->field_FC;
    self->field_40 = entityPose_142->field_100;
    self->field_44 = entityPose_142->field_104;
    auto* entityPose_143 = self->entityPose_14.get();
    if (entityPose_143->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_143, refreshWorld);
    const float x4 = entityPose_143->field_100 + x2;
    const float x5 = entityPose_143->field_104 + x3;
    self->field_1C = entityPose_143->field_FC + x;
    self->field_20 = x4;
    self->field_24 = x5;
    auto* entityPose_144 = self->entityPose_14.get();
    if (entityPose_144->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_144, refreshWorld);
    const float x6 = entityPose_144->field_100 - x2;
    const float x7 = entityPose_144->field_104 - x3;
    self->field_28 = entityPose_144->field_FC - x;
    self->field_2C = x6;
    self->field_30 = x7;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::SensorClassRegistry_GetSingleton), "auto_ships", "SensorClassRegistry_GetSingleton", GAME_STDCALL(SensorClassRegistry_GetSingleton)},
    {EXE_ROW(fn::planes::BSP_CreateMessageStoreCarrierType), "auto_ships", "CreateMessageStoreCarrierType", GAME_MEMBER(CreateMessageStoreCarrierType)},
    {EXE_ROW(fn::ships::RepairZoneArea_ResolvePath), "auto_ships", "RepairZoneArea_ResolvePath", GAME_MEMBER(RepairZoneArea_ResolvePath)},
    {EXE_ROW(fn::ships::RepairZoneArea_Construct), "auto_ships", "RepairZoneArea_Construct", GAME_MEMBER(RepairZoneArea_Construct)},
    {EXE_ROW(fn::ships::RepairZoneArea_Destruct), "auto_ships", "RepairZoneArea_Destruct", GAME_MEMBER(RepairZoneArea_Destruct)},
    {EXE_ROW(fn::ships::RepairZoneArea_UpdateFromOwnerPose), "auto_ships", "RepairZoneArea_UpdateFromOwnerPose", GAME_MEMBER(RepairZoneArea_UpdateFromOwnerPose)},
};
extern "C" const x32::Fn k3a_00809290 = GAME_MEMBER(CreateMessageStoreCarrierType); extern "C" void k3_00809290(x32::Cpu& c) { k3a_00809290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
