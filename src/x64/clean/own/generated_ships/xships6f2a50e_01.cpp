// xships6f2a50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6f2a50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships6f2a50e {
namespace {
// 6F2A50
EntityPose* CommandBuilding_TakeLandingPad(CommandBuilding* self, EntityPose* entityPose) {
    auto* entityPose_798 = self->entityPose_798.get();
    if (!entityPose_798) return entityPose_798;
    auto* child_764 = self->field_764.get();
    auto* result = call<EntityPose*>(imported(kImport_EnterCriticalSection), 0, {child_764});
    ++child_764->field_18;
    Vec3* p{};
    if (!entityPose) {
        p = pointer<Vec3>(game::exe::var::nowhere);
    }
    else {
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result);
        p = &entityPose->field_FC;
    }
    auto* child_794 = self->field_794.get();
    const float x = p->x;
    const float y = p->y;
    const float z = p->z;
    EntityPose* entityPose_0{};
    Object_3* child_7642{};
    if (child_794 == advance(self->field_794.get(), s32(self->entityPose_798.address) * 4)) {
        entityPose_0 = nullptr;
        child_7642 = self->field_764.get();
        --child_7642->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_7642});
        return entityPose_0;
    }
    float x2 = 3.4028235e+38f;
    EntityPose* entityPose2 = nullptr;
    bool leave = false;
    for (;;) {
        entityPose_0 = child_794->entityPose_0.get();
        auto* result2 = exe::function_6AC220(entityPose_0);
        if (!result2) {
            if (entityPose == result2) break;
            if (entityPose_0->worldValid == u8(addressOf(result2))) exe::EntityPose_RefreshWorld(entityPose_0, result2);
            const float x3 = entityPose_0->field_FC.y - y;
            const float x4 = entityPose_0->field_FC.x - x;
            const float x5 = entityPose_0->field_FC.z - z;
            const float x6 = x3 * x3 + x4 * x4 + x5 * x5;
            if (x2 > x6) {
                entityPose2 = entityPose_0;
                x2 = x6;
            }
        }
        child_794 = advance(child_794, 4);
        if (child_794 == advance(self->field_794.get(), s32(self->entityPose_798.address) * 4)) {
            leave = true;
            break;
        }
    }
    if (!leave) {
        if (!entityPose_0) {
            child_7642 = self->field_764.get();
            --child_7642->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_7642});
            return entityPose_0;
        }
    }
    else {
        entityPose_0 = entityPose2;
        if (!entityPose_0) {
            child_7642 = self->field_764.get();
            --child_7642->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_7642});
            return entityPose_0;
        }
    }
    exe::BuildingPad_SetOccupant(entityPose_0, entityPose);
    child_7642 = self->field_764.get();
    --child_7642->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_7642});
    return entityPose_0;
}

// 6F35E0
GarrisonEntry* GarrisonEntry_CopyConstruct(GarrisonEntry* self, Object_6* object) {
    exe::ObserverHandle_Construct(self, object);
    self->field_0 = kTable_HudWeaponGroupArray;
    std::memcpy(&self->field_18, advance(object, 24), 64u);
    self->field_58 = exe::ScenePropertyBag_Clone(object->scenePropertyBag_58);
    self->field_5C = object->field_5C;
    self->field_60 = object->field_60;
    return self;
}

// 6F8E50
s32 CommandClass_CloseToShip_Name() {
    return kText_closetoship;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::base::takeLandingPlace), "auto_ships", "CommandBuilding_TakeLandingPad", GAME_MEMBER(CommandBuilding_TakeLandingPad)},
    {EXE_ROW(fn::other::BSP_GarrisonEntry_CopyConstruct), "auto_ships", "GarrisonEntry_CopyConstruct", GAME_MEMBER(GarrisonEntry_CopyConstruct)},
    {EXE_ROW(fn::ships::CommandClass_CloseToShip_Name), "auto_ships", "CommandClass_CloseToShip_Name", GAME_STDCALL(CommandClass_CloseToShip_Name)},
};
extern "C" const x32::Fn k3a_006F2A50 = GAME_MEMBER(CommandBuilding_TakeLandingPad); extern "C" void k3_006F2A50(x32::Cpu& c) { k3a_006F2A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F35E0 = GAME_MEMBER(GarrisonEntry_CopyConstruct); extern "C" void k3_006F35E0(x32::Cpu& c) { k3a_006F35E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
