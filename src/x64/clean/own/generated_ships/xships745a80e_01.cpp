// xships745a80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships745a80e_calls.h"

namespace game::xships745a80e {
namespace {
// 745A80
LandFort* function_745A80(LandFort* self, u32 arg1) {
    auto* landFort = advance(self, -784);
    exe::LandFort_Destruct(landFort);
    if (arg1 & 1) exe::free(landFort);
    return landFort;
}

// 745A90
LandFort* function_745A90(LandFort* self, u32 arg1) {
    auto* landFort = advance(self, -16);
    exe::LandFort_Destruct(landFort);
    if (arg1 & 1) exe::free(landFort);
    return landFort;
}

// 746320
void LandFort_StartFire(LandFort* self) {
    auto* pointEffect_744 = self->pointEffect_744.get();
    if (pointEffect_744) {
        exe::PointEffect_StopChildren(pointEffect_744);
        pointEffect_744->field_9 = 1;
        auto* pointEffect_7442 = self->pointEffect_744.get();
        if (pointEffect_7442) {
            letGo(pointEffect_7442);
            self->pointEffect_744.address = 0;
        }
        self->pointEffect_744.address = 0;
    }
    auto* child_538 = self->field_538.get();
    Object_2 local{};
    PointEffect pointEffect{};
    if (self->field_740) {
        local.field_10 = bitsOf(child_538->field_16C);
        local.field_C = bitsOf(child_538->field_168);
        pointEffect.field_0 = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
        float x_748 = self->field_748;
        if (!(x_748 > pointEffect.field_0)) x_748 = pointEffect.field_0;
        self->field_748 = x_748;
        return;
    }
    auto* child_144 = child_538->field_144.get();
    const u32 value = child_144 ? u32(child_538->field_148 - s32(addressOf(child_144)) >> 2) : 0u;
    const s32 value2 = exe::RandomThreads_NextU32(0) % value;
    auto* child_5382 = self->field_538.get();
    const s32 value_1C = child_5382->field_1C;
    local.field_10 = 0;
    local.field_C = 0;
    local.field_8 = 1;
    auto* child_5383 = self->field_538.get();
    const s32 value_4A4 = self->field_4A4;
    local.field_4 = child_5382->field_1C + 24;
    auto* child_1442 = child_5383->field_144.get();
    auto* child_1443 = child_5383->field_144.get();
    local.field_0.address = addressOf(child_1442);
    local.field_0.address = 0;
    auto* child_0 = child_1443->items_0[value2].get();
    if (child_0) {
        local.field_0.address = addressOf(child_0);
        hold(child_0);
    }
    auto* create = exe::PointEffect_Create(&pointEffect, value_4A4, local.field_0, local.field_4, local.field_8, local.field_C, local.field_10);
    auto* create2 = (*create).get();
    auto* child_740 = self->field_740.get();
    if (child_740 != create2) {
        self->field_740.address = addressOf(create2);
        hold(create2);
        if (child_740 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_740->field_4}) == 0) callVirtual(child_740, 0);
    }
    const s32 value_0 = bitsOf(pointEffect.field_0);
    if (value_0 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_0 + 4}) == 0) {
        callVirtual(pointer<void>(value_0), 0);
    }
    auto* child_5384 = self->field_538.get();
    local.field_10 = bitsOf(child_5384->field_16C);
    local.field_C = bitsOf(child_5384->field_168);
    const float uniformFloatRange = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
    self->field_748 = uniformFloatRange;
    if (!self->field_740) return;
    pointEffect.field_0 = uniformFloatRange;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 209);
    sessionMessage.name = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.field_1A = 0;
    sessionMessage.vtable = kTable_SessionMessage;
    sessionMessage.direction = value2;
    sessionMessage.field_24 = pointEffect.field_0;
    sessionMessage.field_28 = 1;
    exe::Session_RouteMessage(self, &sessionMessage, 4, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_745A80), "auto_ships", "function_745A80", GAME_MEMBER(function_745A80)},
    {EXE_ROW(fn::ships::function_745A90), "auto_ships", "function_745A90", GAME_MEMBER(function_745A90)},
    {EXE_ROW(fn::ships::LandFort_StartFire), "auto_ships", "LandFort_StartFire", GAME_MEMBER(LandFort_StartFire)},
};
const bool installed = install(rows);
}  // namespace
}
