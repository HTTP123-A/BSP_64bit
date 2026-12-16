// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h79a260_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h79a260 {
namespace {
// 79A260
void HudMovieCamera_Destruct(HudMovieCamera* self) {
    self->field_0 = kTable_HudMovieCamera;
    self->field_10 = kTable_HudMovieCamera_;
    self->field_24 = kTable_HudMovieCamera__;
    self->field_170 = kTable_HudMovieCamera___;
    Object_4 room{};
    const auto* clock = callVirtual<Object_4*>(g_1090AB0.get(), 8, {&room});          // ticks and ticks per second
    const float seconds = float(double(int64_t(clock->field_0)) / double(int64_t(clock->field_8)));
    const float milliseconds = float(double(seconds) * 1000.0);
    exe::RandomThreads_Seed(1, u32(int64_t(milliseconds)));
    exe::MovieCameraTrack_Destruct(&self->field_498);
    exe::MovieCameraTrack_Destruct(&self->field_414);
    exe::CameraMover_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_HudMovieCamera_Destruct), "auto_menu", "HudMovieCamera_Destruct", GAME_MEMBER(HudMovieCamera_Destruct)},
};
extern "C" const x32::Fn k3a_0079A260 = GAME_MEMBER(HudMovieCamera_Destruct); extern "C" void k3_0079A260(x32::Cpu& c) { k3a_0079A260(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
