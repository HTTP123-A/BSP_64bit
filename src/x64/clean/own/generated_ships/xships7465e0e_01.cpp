// xships7465e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships7465e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships7465e0e {
namespace {
// 7465E0
void LandFort_StartDeathFire(LandFort* self) {
    auto* pointEffect_740 = self->pointEffect_740.get();
    if (pointEffect_740) {
        exe::PointEffect_StopChildren(pointEffect_740);
        pointEffect_740->field_9 = 1;
        auto* pointEffect_7402 = self->pointEffect_740.get();
        if (pointEffect_7402) {
            letGo(pointEffect_7402);
            self->pointEffect_740.address = 0;
        }
        self->pointEffect_740.address = 0;
    }
    auto* child_538 = self->field_538.get();
    auto* retainedReference = &self->field_744;
    Object_3 local{};
    PointEffect pointEffect{};
    if (self->field_744.field_0 != 0) {
        local.field_10 = bitsOf(child_538->field_16C);
        local.field_C = bitsOf(child_538->field_168);
        pointEffect.field_0 = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
        const float x_748 = self->field_748;
        if (!(x_748 > pointEffect.field_0)) {
            self->field_748 = pointEffect.field_0;
            return;
        }
        self->field_748 = x_748;
        return;
    }
    if (child_538->field_160) {
        local.field_10 = 0;
        local.field_C = 0;
        local.field_8 = 1;
        const s32 result = exe::function_744C40(&child_538->field_18, 0);
        const s32 value_4A4 = self->field_4A4;
        local.field_4 = result + 24;
        auto* child_5382 = self->field_538.get();
        local.field_0.address = 0;
        auto* child_160 = child_5382->field_160.get();
        if (child_160) {
            local.field_0.address = addressOf(child_160);
            hold(child_160);
        }
        exe::RetainedReference_Assign(retainedReference, exe::PointEffect_Create(&pointEffect, value_4A4, local.field_0, local.field_4, local.field_8, local.field_C, local.field_10));
        const s32 value_0 = bitsOf(pointEffect.field_0);
        if (value_0 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_0 + 4}) == 0) {
            callVirtual(pointer<void>(value_0), 0);
        }
        auto* child_5383 = self->field_538.get();
        local.field_10 = bitsOf(child_5383->field_16C);
        local.field_C = bitsOf(child_5383->field_168);
        const float uniformFloatRange = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
        const s32 value_02 = retainedReference->field_0;
        pointEffect.field_0 = uniformFloatRange;
        const float x_0 = pointEffect.field_0;
        self->field_748 = x_0;
        if (value_02 != 0) {
            local.field_10 = bitsOf(x_0);
            struct { SessionMessage part; u8 rest[37]; } sessionMessage_{};
            SessionMessage& sessionMessage = sessionMessage_.part;
            exe::Session_RouteMessage(self, exe::SessionMessage_LANDFORT_EFFECT_ConstructWithPoint(&sessionMessage, 7, local.field_10), 4, 0);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LandFort_StartDeathFire), "auto_ships", "LandFort_StartDeathFire", GAME_MEMBER(LandFort_StartDeathFire)},
};
extern "C" const x32::Fn k3a_007465E0 = GAME_MEMBER(LandFort_StartDeathFire); extern "C" void k3_007465E0(x32::Cpu& c) { k3a_007465E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
