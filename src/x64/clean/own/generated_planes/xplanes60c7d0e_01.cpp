// xplanes60c7d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes60c7d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes60c7d0e {
namespace {
// 60CB60
Vec3* PlaneSpawnCamera_GetTargetPosition(PlaneSpawnCamera* self, Vec3* host) {
    auto* airOps_384 = self->airOps_384.get();
    if (airOps_384 && callVirtual<bool>(airOps_384, 23, {9})) {
        auto* child_538 = airOps_384->field_538.get();
        auto* p = as<Vec3>(&child_538->field_808);
        host->x = child_538->field_808;
        host->y = p->y;
        host->z = p->z;
        return host;
    }
    auto* entityPose_388 = self->entityPose_388.get();
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    u32 local[16]{};
    Vec3* result{};
    if (entityPose_388->field_5C == 0 && entityPose_388->field_900 == 1) {
        auto* block = exe::AirOps_GetBlock(self->airOps_384, 0);
        if (!block) {
            host->x = 0.0f;
            host->y = 0.0f;
            host->z = 0.0f;
            return host;
        }
        result = pointer<Vec3>(callVirtual<s32>(block->field_3C.get(), 16, {local, self->entityPose_388}) + 48);
    }
    else {
        auto* airOps_3842 = self->airOps_384.get();
        if (entityPose_388->parent.get() == airOps_3842 || !airOps_3842) {
            host->x = entityPose_388->field_A4;
            host->y = entityPose_388->field_A8;
            host->z = entityPose_388->field_AC;
            return host;
        }
        if (entityPose_388->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_388, airOps_3842);
        result = exe::Vector3f_TransformAffinePointViaScratch(&vector3f, advance(&entityPose_388->world, 48), exe::EntityPose_GetDerivedAffineInverse(self->airOps_384));
    }
    host->x = result->x;
    host->y = result->y;
    host->z = result->z;
    return host;
}

// 60CD50
void PlaneSpawnCamera_SetTargets(PlaneSpawnCamera* self, AirOps* airOps, EntityPose* entityPose) {
    auto* airOps_384 = self->airOps_384.get();
    if (airOps_384) {
        exe::Observer_UnregisterPair(airOps_384, &self->field_10);
        self->airOps_384.address = 0;
    }
    auto* entityPose_388 = self->entityPose_388.get();
    if (entityPose_388) {
        exe::Observer_UnregisterPair(entityPose_388, &self->field_10);
        self->entityPose_388.address = 0;
    }
    self->airOps_384.address = addressOf(airOps);
    self->entityPose_388.address = addressOf(entityPose);
    if (airOps) exe::Observer_RegisterPair(airOps, &self->field_10);
    auto* entityPose_3882 = self->entityPose_388.get();
    if (entityPose_3882) exe::Observer_RegisterPair(entityPose_3882, &self->field_10);
    auto* block = exe::AirOps_GetBlock(self->airOps_384, 0);
    if (!block) {
        auto* entityPose_3883 = self->entityPose_388.get();
        if (entityPose_3883) {
            if (entityPose_3883->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3883, block);
            auto* copy4x4X87 = exe::Matrix_Copy4x4X87(&self->field_38C, &entityPose_3883->world);
            auto* entityPose_3884 = self->entityPose_388.get();
            if (entityPose_3884->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3884, copy4x4X87);
            auto* airOps2 = &entityPose_3884->world;
            auto* entityPose_3885 = self->entityPose_388.get();
            const float x_20 = entityPose_3884->world.field_20;
            const float x_28 = airOps2->field_28;
            if (entityPose_3885->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3885, airOps2);
            const float x = -entityPose_3885->world.field_0;
            const float x2 = -entityPose_3885->world.field_8;
            auto* singleton = exe::GameTuning_GetSingleton(0);
            const float x_7C = singleton->field_7C;
            const float x3 = 0.0f * x_7C;
            const float x4 = self->field_3BC + x_20 * x_7C * 1.5f + x * x_7C;
            self->field_3BC = x4;
            const float x5 = self->field_3C0 + x_7C * 1.2f + x3 * 1.5f + x3;
            self->field_3C0 = x5;
            const float x6 = self->field_3C4 + 1.5f * x_28 * x_7C + x2 * x_7C;
            self->field_3C4 = x6;
        }
    }
    else {
        exe::Matrix_Copy4x4X87(&self->field_38C, callVirtual<AirOps*>(block, 6));
    }
    callVirtual(self, 43, {self->airOps_384});
    exe::Matrix_Copy4x4X87(&self->field_74, &self->field_38C);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneSpawnCamera_GetTargetPosition), "auto_planes", "PlaneSpawnCamera_GetTargetPosition", GAME_MEMBER(PlaneSpawnCamera_GetTargetPosition)},
    {EXE_ROW(fn::planes::BSP_PlaneSpawnCamera_SetTargets), "auto_planes", "PlaneSpawnCamera_SetTargets", GAME_MEMBER(PlaneSpawnCamera_SetTargets)},
};
extern "C" const x32::Fn k3a_0060CD50 = GAME_MEMBER(PlaneSpawnCamera_SetTargets); extern "C" void k3_0060CD50(x32::Cpu& c) { k3a_0060CD50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
