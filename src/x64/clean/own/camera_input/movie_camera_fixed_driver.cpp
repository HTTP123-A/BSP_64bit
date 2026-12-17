// by hand: fix_rest, 15.12.2026; the judge: proven
#include "movie_camera_fixed_driver_calls.h"

namespace game::camera_input_movie_camera_fixed_driver {
namespace {
// 790390
void movie_camera_fixed_driver(BSP* self, u32) {
    const auto* game = g_E188A8.get();
    if (game->field_634 == 0) {
        self->field_53C = 0.0f;
        return;
    }
    const float step = 0.05f;
    auto* camera = &self->field_170;
    self->field_53C += game->field_21EC;
    while (self->field_53C > step) {
        callVirtual(camera, 1, {step});
        callVirtual(camera, 3);
        callVirtual(camera, 2, {step});
        self->field_53C -= step;
    }
    callVirtual(camera, 1, {self->field_53C});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::movie_camera_fixed_driver), "camera_input_movie_camera_fixed_driver", "movie_camera_fixed_driver", GAME_MEMBER(movie_camera_fixed_driver)},
};
const bool installed = install(rows);
}  // namespace
}
