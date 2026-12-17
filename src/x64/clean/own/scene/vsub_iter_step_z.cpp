// by hand: fix_scene, 15.12.2026; the judge: proven
#include "vsub_iter_step_z_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_vsub_iter_step_z {
namespace {
// AEB310
s32 vsub_iter_step_z(Object_1* self) {
    const float x_3C = self->field_3C;
    self->field_50 = self->field_0 + self->field_28 * x_3C;
    self->field_54 = self->field_4 + x_3C * self->field_2C;
    self->field_54 = float(s32(self->field_54 + 0.5f));
    const float x_50 = self->field_50;
    const s32 value = s32(std::rint(std::floor(x_50)));
    const s32 value2 = float(value) == x_50 ? value : value + 1;
    self->field_60 = value;
    self->field_64 = s32(self->field_54);
    self->field_68 = value2;
    self->field_6C = s32(self->field_54);
    const s32 value3 = s32(self->field_54);
    s32 value4 = s32(self->field_4C);
    self->field_70 = std::fmod(self->field_50, 1.0f);
    if (value4 >= value3) value4 = value3;
    self->field_58 = self->field_60;
    self->field_5C = value4;
    ++self->field_44;
    const s32 value_44 = self->field_44;
    self->field_34 = x_3C;
    self->field_3C = self->field_1C * float(value_44) + self->field_24;
    return value_44;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::vsub_iter_step_z_00aeb310), "scene_vsub_iter_step_z", "vsub_iter_step_z", GAME_MEMBER(vsub_iter_step_z)},
};
extern "C" const x32::Fn k3a_00AEB310 = GAME_MEMBER(vsub_iter_step_z); extern "C" void k3_00AEB310(x32::Cpu& c) { k3a_00AEB310(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
