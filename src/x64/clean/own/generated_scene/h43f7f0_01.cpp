// by hand: fix_network, 15.12.2026; the judge: proven
#include "h43f7f0_calls.h"

namespace game::h43f7f0 {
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
    callVirtual(self->field_3C.get(), 59, {object});
    exe::UnitInstance_ApplyHitRecord(self, object);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::device_relay_hit), "auto_scene", "device_relay_hit", GAME_MEMBER(device_relay_hit)},
};
const bool installed = install(rows);
}  // namespace
}
