// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h864880_calls.h"

namespace game::h864880 {
namespace {
// 864880
GunneryTargetRecord* GunneryTargetRecord_Construct(GunneryTargetRecord* self, EntityPose* entityPose, Observer* observer) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_0 = kTable_GunneryTargetRecord;
    self->entityPose_18.address = addressOf(entityPose);
    self->field_14 = entityPose->field_390;
    self->observer_1C.address = addressOf(observer);
    exe::Observer_RegisterPair(observer, self);
    auto* observer_1C = self->observer_1C.get();
    self->field_84 = g_F876A4;
    self->field_80 = self->field_84;
    float x = at<float>(g_E19994, self->field_14 * 40 + 12);
    if (observer_1C->field_C8 == 0) exe::EntityPose_RefreshWorld(observer_1C);
    auto* entityPose_18 = self->entityPose_18.get();
    if (entityPose_18->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_18);
    const float x2 = entityPose_18->field_100 - observer_1C->field_100;
    const float x3 = entityPose_18->field_FC - observer_1C->field_FC;
    const float x4 = entityPose_18->field_104 - observer_1C->field_104;
    const float x5 = x2 * x2 + x3 * x3 + x4 * x4;
    const float x6 = !(x5 > 1e-10) ? 0.0f : std::sqrt(x5);
    auto* object_7 = g_E19994.get();
    const s32 value = self->field_14 * 5;
    auto* object = as<Object_8>(object_7 + value);
    const float x7 = at<float>(object_7, value * 8 + 16) * x6;
    if (x > x7) x = x7;
    self->field_70 = exe::Random_UniformFloatRange(1, x * object->field_14, x);
    self->field_6C = exe::Random_UniformFloatRange(1, 0, 0x40c90fdb);
    auto* vector3f = &self->field_74;
    vector3f->field_8 = self->field_70;
    vector3f->field_0 = 0.0f;
    vector3f->field_4 = 0.0f;
    const s32 value_6C = bitsOf(self->field_6C);
    struct { Object_6 part; u8 rest[8]; } local_{};
    Object_6& local = local_.part;
    local.field_0 = 0.0f;
    local.field_4 = 1.0f;
    local.field_8 = 0.0f;
    exe::Vector3f_RotateAboutAxis(vector3f, vector3f, &local, value_6C);
    auto* singleton = exe::GlobalConfig_GetSingleton(0);
    auto* observer_1C2 = self->observer_1C.get();
    const float x_88 = singleton->field_88;
    if (observer_1C2->field_C8 == 0) exe::EntityPose_RefreshWorld(observer_1C2);
    exe::Matrix_Copy4x4X87(&self->field_20, &observer_1C2->field_CC);
    auto* result = callVirtual<Vec3*>(self->observer_1C.get(), 13, {&local});
    const float x8 = result->y * x_88;
    const float x9 = x_88 * result->z;
    self->field_50 = self->field_50 - result->x * x_88;
    self->field_54 -= x8;
    self->field_58 -= x9;
    auto* result2 = callVirtual<Vec3*>(self->observer_1C.get(), 13, {&local.field_C});
    auto* observer_1C3 = self->observer_1C.get();
    const float x10 = result2->x * x_88;
    const float x11 = result2->y * x_88;
    const float x12 = x_88 * result2->z;
    if (observer_1C3->field_C8 == 0) exe::EntityPose_RefreshWorld(observer_1C3);
    local.field_0 = observer_1C3->field_FC + x10;
    local.field_4 = observer_1C3->field_100 + x11;
    local.field_8 = observer_1C3->field_104 + x12;
    self->field_60 = local.field_0;
    self->field_64 = local.field_4;
    self->field_68 = local.field_8;
    self->field_64 = 0.0f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_GunneryTargetRecord_Construct), "auto_weapons", "GunneryTargetRecord_Construct", GAME_MEMBER(GunneryTargetRecord_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
