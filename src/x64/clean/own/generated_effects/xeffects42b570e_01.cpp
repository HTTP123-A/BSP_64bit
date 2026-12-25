// xeffects42b570e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects42b570e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffects42b570e {
namespace {
// 42B570
// to polish: 3 places without a name
void ContactPointList_Append(ContactPointList* self, Vec3* a, Vec3* b) {
    const u32 value_C0 = self->field_C0;
    if (value_C0 >= 8u) return;
    const s32 value = value_C0 * 3;
    at<float>(self, value * 8) = a->x;
    auto* p = as<Vec3>(advance(self, value * 8));
    p->y = a->y;
    p->z = a->z;
    auto* p2 = as<Vec3>(advance(self, s32(self->field_C0) * 24 + 12));
    p2->x = b->x;
    p2->y = b->y;
    p2->z = b->z;
    ++self->field_C0;
}

// 42D9A0
PointEffect* PointEffect_ConsumeParentReference(PointEffect* self, Object_3* object) {
    auto* child_0 = self->field_0.get();
    if (!child_0) {
        self->field_0.address = addressOf(object);
        return self;
    }
    letGo(child_0);
    self->field_0.address = 0;
    self->field_0.address = addressOf(object);
    return self;
}

// 439950
Vector3f* Vector3f_SetRandomUnitDirection(Vector3f* self) {
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -1.0f, 1.0f);
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, 0, 0x40c90fdb);
    const float x = std::sqrt(1.0f - uniformFloatRange * uniformFloatRange);
    self->field_8 = uniformFloatRange;
    self->field_0 = float(std::cos(double(uniformFloatRange2))) * x;
    self->field_4 = x * float(std::sin(double(uniformFloatRange2)));
    return self;
}

// 475990
void CloudEntity_Destruct(CloudEntity* self, s32 extra, s32 extra2) {
    self->field_0 = kText_cG;
    self->field_10 = kText_G;
    self->field_24 = kTable_CloudEntity;
    const s32 value_1A4 = self->field_1A4;
    if (value_1A4 != 0) {
        auto* object_10 = g_E188A8.get();
        if (object_10->atmosphere_19E8) {
            exe::CloudManager_ReleaseInstance(exe::Atmosphere_GetCloudManager(object_10->atmosphere_19E8), extra2, value_1A4);
        }
    }
    exe::ClassEntity37_DestructBase(self, extra);
}

// 476310
s32 Cloud_IsKindOf(CloudEntity* self, s32 arg1) {
    if (arg1 != 61 && arg1 != 55 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

// 476360
ClassEntity37* CloudClass_CreateEntity(CloudClass* self) {
    auto* new_ = exe::operator_new(428);
    std::memset(new_, 0, 428u);
    if (!new_) {
        new_ = nullptr;
    }
    else {
        exe::ClassEntity37_ConstructBase(new_);
        new_->field_0 = kText_cG;
        new_->field_10 = kText_G;
        new_->field_24 = kTable_CloudEntity;
        new_->field_1A8 = 0;
        new_->field_1A4 = 0;
        new_->field_C4 = 61;
    }
    exe::ClassEntity_SetClass(new_, self);
    new_->cloudClass_188.address = addressOf(self);
    exe::SEntity_PushPending(new_);
    return new_;
}

// ---- functions whose arguments come in registers
void enter_475990(Cpu& c) { enterPrivate(c, 0, [&] { return CloudEntity_Destruct(incoming<CloudEntity*>(c.ecx), incoming<s32>(c.ebx), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ContactPointList_Append), "auto_effects", "ContactPointList_Append", GAME_MEMBER(ContactPointList_Append)},
    {EXE_ROW(fn::effects::PointEffect_ConsumeParentReference), "auto_effects", "PointEffect_ConsumeParentReference", GAME_MEMBER(PointEffect_ConsumeParentReference)},
    {EXE_ROW(fn::planes::randomDirection), "auto_effects", "Vector3f_SetRandomUnitDirection", GAME_MEMBER(Vector3f_SetRandomUnitDirection)},
    {s32(game::exe::fn::ocean::BSP_CloudEntity_Destruct), "auto_effects", "CloudEntity_Destruct", enter_475990},
    {EXE_ROW(fn::effects::Cloud_IsKindOf), "auto_effects", "Cloud_IsKindOf", GAME_MEMBER(Cloud_IsKindOf)},
    {EXE_ROW(fn::effects::CloudClass_CreateEntity), "auto_effects", "CloudClass_CreateEntity", GAME_MEMBER(CloudClass_CreateEntity)},
};
extern "C" const x32::Fn k3a_00439950 = GAME_MEMBER(Vector3f_SetRandomUnitDirection); extern "C" void k3_00439950(x32::Cpu& c) { k3a_00439950(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00475990 = &::game::xeffects42b570e::enter_475990; extern "C" void k3_00475990(x32::Cpu& c) { k3a_00475990(c); }   // K3 direct target (batch 6: adapter of this module)
