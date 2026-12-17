// by hand: fix_network, 15.12.2026; the judge: proven
#include "warning_manager_play_collision_sound_calls.h"

namespace game::sound_warning_manager_play_collision_sound {
namespace {
// 977820
Object_2* WarningManager_PlayCollisionSound(WarningManager* self, Object_2* object) {
    PointEffect pointEffect{};
    pointEffect.field_0.address = addressOf(object);
    auto* child_24 = self->field_24.get();
    if (child_24) {
        call(imported(game::exe::var::imports::enterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    auto* result = exe::function_975D00(&self->field_184, &pointEffect);
    const float global_F876A4 = g_F876A4;
    Object_2 local{};
    Object_3 local2{};
    if (global_F876A4 > floatOf(result->table)) {
        auto* child_0 = pointEffect.field_0.get();
        local.field_10 = 0;
        result->table = bitsOf(global_F876A4 + 3e+01f);
        local.field_C = 0;
        local.field_8 = 1;
        local.field_4.address = addressOf(&local2);
        local.table = addressOf(&local2);
        local2.field_0 = 1.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local2.field_C = 0.0f;
        local2.field_10 = 0.0f;
        local2.field_14 = 1.0f;
        local2.field_18 = 0.0f;
        local2.field_1C = 0.0f;
        local2.field_20 = 0.0f;
        local2.field_24 = 0.0f;
        local2.field_28 = 1.0f;
        local2.field_2C = 0.0f;
        local2.field_30 = 0.0f;
        local2.field_34 = 0.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 1.0f;
        const s32 value_4A4 = child_0->field_4A4;
        pointEffect.field_0.address = addressOf(&local);
        local.table = 0u;
        const s32 value_190 = self->field_190;
        if (value_190 != 0) {
            local.table = value_190;
            hold(pointer<void>(value_190));
        }
        auto* withParentMatrix = exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A4, local.table, local.field_4, local.field_8, local.field_C, local.field_10);
        auto* withParentMatrix2 = (*withParentMatrix).get();
        auto* child_02 = pointEffect.field_0.get();
        if (!child_02) {
            result = child_02;
        }
        else {
            result = call<Object_2*>(imported(game::exe::var::imports::interlockedDecrement), 0, {&child_02->field_4});
            if (!result) result = callVirtual<Object_2*>(child_02, 0);
        }
        withParentMatrix2->field_9 = 1;
    }
    if (!child_24) return result;
    --child_24->field_18;
    auto* result2 = call<Object_2*>(imported(game::exe::var::imports::leaveCriticalSection), 0, {child_24});
    return result2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shipAi::collisionWarning), "sound_warning_manager_play_collision_sound", "WarningManager_PlayCollisionSound", GAME_MEMBER(WarningManager_PlayCollisionSound)},
};
const bool installed = install(rows);
}  // namespace
}
