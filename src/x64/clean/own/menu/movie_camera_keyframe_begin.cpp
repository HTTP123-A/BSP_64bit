// by hand: fix_menu, 15.12.2026; the judge: proven
#include "movie_camera_keyframe_begin_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_movie_camera_keyframe_begin {
namespace {
// 791020
void MovieCameraKeyframe_Begin(MovieCameraKeyframe* self, Object_2* object, float x2) {
    self->field_F8 = 1;
    self->idDa.address = addressOf(object);
    self->field_40 = self->field_34;
    self->field_44 = self->field_38;
    self->field_48 = self->field_3C;
    self->field_64 = self->field_58;
    self->field_68 = self->field_5C;
    self->field_6C = self->field_60;
    const float x_C0 = self->field_C0;
    self->field_D0 = self->field_CC;
    if (x_C0 > 0.0f) {
        self->field_C4 = float(double(object->field_74->field_410) / x_C0 * self->field_C4);
    }
    auto* child_E4 = self->field_E4.get();
    self->field_C8 = self->field_C4;
    if (child_E4) callVirtual(child_E4, 6, {object->field_74, x2});
    if (self->field_D8 == 0) return;
    auto* child_E42 = self->field_E4.get();
    self->field_24 = 0;
    self->field_2C = 0;
    if (child_E42) {
        callVirtual(child_E42, 0, {1});
        self->field_E4.address = 0;
    }
    auto* child_74 = object->field_74.get();
    if (self->field_28 == 0) {
        const float x3 = child_74->field_55C + child_74->field_54C * 300.0f;
        const float x4 = child_74->field_560 + 300.0f * child_74->field_550;
        const float x5 = child_74->field_558 + child_74->field_548 * 300.0f;
        self->field_34 = x5;
        self->field_38 = x3;
        self->field_3C = x4;
        self->field_40 = x5;
        self->field_44 = self->field_38;
        self->field_48 = self->field_3C;
        return;
    }
    self->field_34 = child_74->field_558;
    self->field_38 = child_74->field_55C;
    self->field_3C = child_74->field_560;
    self->field_40 = self->field_34;
    self->field_44 = self->field_38;
    self->field_48 = self->field_3C;
    self->field_58 = child_74->field_538;
    self->field_5C = child_74->field_53C;
    self->field_60 = child_74->field_540;
    self->field_64 = self->field_58;
    self->field_68 = self->field_5C;
    self->field_6C = self->field_60;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::beginKey), "menu_movie_camera_keyframe_begin", "MovieCameraKeyframe_Begin", GAME_MEMBER(MovieCameraKeyframe_Begin)},
};
extern "C" const x32::Fn k3a_00791020 = GAME_MEMBER(MovieCameraKeyframe_Begin); extern "C" void k3_00791020(x32::Cpu& c) { k3a_00791020(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
