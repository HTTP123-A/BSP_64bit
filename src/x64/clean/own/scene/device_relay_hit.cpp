// by hand: fix_network, 15.12.2026; the judge: proven
#include "device_relay_hit_calls.h"
#include "../ships/damage_model.h"   // ours [damage_model] mounts: which gun the ship's takeHit is judging (slice 4)

namespace game::scene_device_relay_hit {
namespace {
// 43F7F0
void device_relay_hit(GunBase* self, Object_2* object) {
    auto* child_4 = object->field_4.get();
    if (child_4 && callVirtual<bool>(child_4, 23, {44})) {
        if (!self->field_3C) {
            exe::UnitInstance_ApplyHitRecord(self, object);
            return;
        }
        if (!callVirtual<bool>(self->field_3C.get(), 23, {8})) return;
    }
    if (!self->field_3C || !callVirtual<bool>(self->field_3C.get(), 23, {6}) || object->field_34 == -1) {
        exe::UnitInstance_ApplyHitRecord(self, object);
        return;
    }
    damage_model::relayed() = {self, self->field_3C.get()};                 // the ship's takeHit (826F10) is the slot-59 call
    callVirtual(self->field_3C.get(), 59, {object});
    damage_model::relayed() = {};
    exe::UnitInstance_ApplyHitRecord(self, object);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::device_relay_hit), "scene_device_relay_hit", "device_relay_hit", GAME_MEMBER(device_relay_hit)},
};
const bool installed = install(rows);
}  // namespace
}
