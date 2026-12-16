// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h41a200_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h41a200 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


// 41A200
// for every corner: direction and length of the edge behind it, the turn of the border there and the bisector. The border must run to the left;
// false = it runs to the right (and, if wanted, is turned round and measured again)
bool AvoidZone_DeriveCornerGeometryAndWinding(AvoidZone* self, bool turnRound) {
    float turns = 0.0f;
    for (auto* corner = self->corners.get(); corner != self->corners.get() + self->count; ++corner) {
        auto* first = self->corners.get();
        auto* last = first + self->count - 1;
        const auto* before = (self->count == 0 ? first : corner == first ? last : corner - 1)->get();
        const auto* after = (self->count == 0 || corner == last ? first : corner + 1)->get();
        const float beforeX = before->field_0, beforeZ = before->field_4, afterX = after->field_0, afterZ = after->field_4;
        auto* here = corner->get();
        const float x = here->field_0, z = here->field_4;
        const Vector2f in{x - beforeX, z - beforeZ};
        const float shorten = exe::Vector2f_ReciprocalLength(&in);
        const float inX = in.field_0 * shorten, inZ = shorten * in.field_4;
        const float outX = afterX - x, outZ = afterZ - z;
        const float squared = double(outX) * outX + double(outZ) * outZ;
        here->length = squared > 1e-10 ? std::sqrt(squared) : 0.0f;
        here = corner->get();
        const float length = here->length, directionX = outX / length, directionZ = outZ / length;
        here->directionX = directionX;
        here->directionZ = directionZ;
        const float turn = exe::Math_SubtractWrappedAngle(headingOf(directionX, directionZ), headingOf(inX, inZ));
        corner->get()->turn = turn;
        corner->get()->bisector.field_0 = inZ + directionZ;
        corner->get()->bisector.field_4 = -(inX + directionX);
        here = corner->get();
        const float shortenBisector = exe::Vector2f_ReciprocalLength(&here->bisector);
        const float bisectorX = here->bisector.field_0 * shortenBisector, bisectorZ = shortenBisector * here->bisector.field_4;
        here->bisector = {bisectorX, bisectorZ};
        turns += here->turn;
    }
    if (!(turns > 0.0f)) return true;
    if (turnRound) {
        for (s32 low = 0, high = self->count - 1; high > low; ++low, --high) {
            const auto corner = self->corners[low];
            self->corners[low] = self->corners[high];
            self->corners[high] = corner;
        }
        exe::AvoidZone_DeriveCornerGeometryAndWinding(self, 0);
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding), "auto_ai", "AvoidZone_DeriveCornerGeometryAndWinding", GAME_MEMBER(AvoidZone_DeriveCornerGeometryAndWinding)},
};
extern "C" const x32::Fn k3a_0041A200 = GAME_MEMBER(AvoidZone_DeriveCornerGeometryAndWinding); extern "C" void k3_0041A200(x32::Cpu& c) { k3a_0041A200(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
