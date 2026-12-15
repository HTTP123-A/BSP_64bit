// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h42d0d0_calls.h"

namespace game::h42d0d0 {
namespace {
// 42D0D0
Vector3f* Vector3f_TransformDirectionOptionalNormalize(Vector3f* self, const Vec3* direction, const Object_2* matrix, bool normalize) {
    const float x = direction->x;
    const float y = direction->y;
    const float z = direction->z;
    Vec3 turned{};
    turned.x = x * matrix->field_0 + y * matrix->field_10 + z * matrix->field_20;
    turned.y = x * matrix->field_4 + y * matrix->field_14 + z * matrix->field_24;
    turned.z = x * matrix->field_8 + y * matrix->field_18 + z * matrix->field_28;
    if (normalize) {
        exe::Vector3f_Normalize(self, &turned);
        return self;
    }
    self->field_0 = turned.x;
    self->field_4 = turned.y;
    self->field_8 = turned.z;
    return self;
}

x32::Rep rows[] = {
    {0x42D0D0, "auto_scene", "Vector3f_TransformDirectionOptionalNormalize", GAME_REGISTERS(Vector3f_TransformDirectionOptionalNormalize)},
};
const bool installed = install(rows);
}  // namespace
}
