// by hand: fix_ai, 15.12.2026; the judge: proven
#include "circle_2d_tangent_chord_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_circle_2d_tangent_chord {
namespace {
// 4F3810
// the two points where the tangents from a point outside touch the circle: the middle of their chord and half of the chord
bool Circle2D_TangentChord(Circle2D* self, Object_2* point, Object_3* middle, Object_4* half) {
    const float centerX = self->field_0, centerY = self->field_4, radius = self->field_8;
    float x = point->field_0 - centerX, y = point->field_4 - centerY;
    const float squared = double(x) * x + double(y) * y;
    const float distance = squared > 1e-10 ? std::sqrt(squared) : 0.0f;
    if (radius >= distance) return false;
    x /= distance;
    y /= distance;
    const float toChord = double(radius) * radius / distance;
    const float tangent = double(distance) * distance - double(radius) * radius;
    const float halfChord = double(std::sqrt(tangent)) * radius / distance;
    middle->field_0 = centerX + x * toChord;
    middle->field_4 = centerY + y * toChord;
    half->field_0 = -y * halfChord;
    half->field_4 = x * halfChord;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Circle2D_TangentChord), "ai_circle_2d_tangent_chord", "Circle2D_TangentChord", GAME_MEMBER(Circle2D_TangentChord)},
};
extern "C" const x32::Fn k3a_004F3810 = GAME_MEMBER(Circle2D_TangentChord); extern "C" void k3_004F3810(x32::Cpu& c) { k3a_004F3810(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
