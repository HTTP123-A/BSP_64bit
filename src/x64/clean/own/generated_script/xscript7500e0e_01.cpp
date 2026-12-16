// xscript7500e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript7500e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript7500e0e {
namespace {
// 7500E0
LineOfSightTrigger* LineOfSightTrigger_Construct(LineOfSightTrigger* self, Observer* target, float range) {
    self->timer4c.address = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_18 = 2;
    self->field_11 = 1;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_14 = 1;
    auto* object = as<Object_2>(self->items_30);
    object->field_0 = kTable_EntityWarning;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    self->field_48 = range * range;
    self->rangeSq48 = kTable_LineOfSightTrigger;
    object->field_0 = kTable_LineOfSightTrigger_;
    self->observer_44.address = addressOf(target);
    self->field_4C = 0.0f;
    exe::Observer_RegisterPair(target, object);
    return self;
}

// 750190
// to polish: 3 places without a name
s32 LineOfSightTrigger_OnTargetGone(LineOfSightTrigger* self, s32 arg1) {
    if (arg1 != self->field_14) return arg1;
    const s32 result = call<s32>(u32(at<s32>(pointer<u8>(at<s32>(self, -48)), 16)), advance(self, -48));
    return result;
}

// 750230
Object_5* LineOfSightTrigger_Check(LineOfSightTrigger* self, float x1) {
    auto* timer4c = self->timer4c.get();
    auto* entityPose_28 = timer4c->entityPose_28.get();
    if (entityPose_28->worldValid == 0) timer4c = exe::EntityPose_RefreshWorld(entityPose_28, timer4c);
    const float x_FC = entityPose_28->field_FC;
    auto* observer_44 = self->observer_44.get();
    const float x_100 = entityPose_28->field_100;
    const float x_104 = entityPose_28->field_104;
    if (observer_44->field_C8 == 0) timer4c = exe::EntityPose_RefreshWorld(observer_44, timer4c);
    const float x_FC2 = observer_44->field_FC;
    const float x_1002 = observer_44->field_100;
    const float x_1042 = observer_44->field_104;
    const float x = x_100 - x_1002;
    const float x2 = x_FC - x_FC2;
    const float x3 = x_104 - x_1042;
    HitRecord hitRecord{};
    if (self->field_48 > x * x + x2 * x2 + x3 * x3) {
        const float x4 = self->field_4C - x1;
        self->field_4C = x4;
        if (0.0f > x4) {
            self->field_4C = x4 + 0.5f;
            exe::HitRecord_Reset(&hitRecord);
            hitRecord.field_54 = x_FC;
            hitRecord.field_58 = x_100;
            hitRecord.field_5C = x_104;
            hitRecord.field_60 = x_FC2;
            hitRecord.field_64 = x_1002;
            hitRecord.field_68 = x_1042;
            hitRecord.field_114 = 1;
            if (callVirtual<bool>(entityPose_28, 23, {24})) entityPose_28 = entityPose_28->entityPose_3D0.get();
            if (exe::function_84B6B0(&hitRecord.field_54, &hitRecord, entityPose_28) && hitRecord.unit.get() == self->observer_44.get()) {
                exe::LuaTrigger_FireCallback(self);
            }
            auto* destroy = exe::HitRecord_Destroy(&hitRecord);
            return destroy;
        }
    }
    return timer4c;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LineOfSightTrigger_Construct), "auto_script", "LineOfSightTrigger_Construct", GAME_MEMBER(LineOfSightTrigger_Construct)},
    {EXE_ROW(fn::script::LineOfSightTrigger_OnTargetGone), "auto_script", "LineOfSightTrigger_OnTargetGone", GAME_MEMBER(LineOfSightTrigger_OnTargetGone)},
    {EXE_ROW(fn::script::LineOfSightTrigger_Check), "auto_script", "LineOfSightTrigger_Check", GAME_MEMBER(LineOfSightTrigger_Check)},
};
extern "C" const x32::Fn k3a_007500E0 = GAME_MEMBER(LineOfSightTrigger_Construct); extern "C" void k3_007500E0(x32::Cpu& c) { k3a_007500E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
