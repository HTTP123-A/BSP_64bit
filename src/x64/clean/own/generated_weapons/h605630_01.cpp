// by hand: fix_network, 15.12.2026; the judge: proven
#include "h605630_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h605630 {
namespace {
// 605630
// the difference of two directions: how far it is to turn from one to the other, sideways (yaw) and up or down (pitch). What is no number counts as 0
void Math_DirectionAngleDeltas(float* yaw, float* pitch, float x1, float y1, float z1, float x2, float y2, float z2) {
    const Vector3f from{x1, y1, z1}, to{x2, y2, z2};
    const float fromLength = exe::Vector3f_Length(&from);
    const float fromScale = fromLength > 0.0f ? float(1.0 / fromLength) : 0.0f;
    const float fromX = float(double(from.x) * fromScale), fromY = float(double(from.y) * fromScale), fromZ = float(double(from.z) * fromScale);
    const float toLength = exe::Vector3f_Length(&to);
    const float toScale = toLength > 0.0f ? float(1.0 / toLength) : 0.0f;
    const float toX = float(double(to.x) * toScale), toY = float(double(to.y) * toScale), toZ = float(double(to.z) * toScale);

    const float fromYaw = float(std::atan2(double(fromX), double(fromZ)));
    const float toYaw = float(std::atan2(double(toX), double(toZ)));
    *yaw = exe::isFinite(fromYaw) && exe::isFinite(toYaw) ? exe::Math_SubtractWrappedAngle(toYaw, fromYaw) : 0.0f;

    const float fromPitch = exe::Geometry_AsinClamped(fromY);
    const float toPitch = exe::Geometry_AsinClamped(toY);
    *pitch = exe::isFinite(fromPitch) && exe::isFinite(toPitch) ? -exe::Math_SubtractWrappedAngle(toPitch, fromPitch) : 0.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Math_DirectionAngleDeltas), "auto_weapons", "Math_DirectionAngleDeltas", GAME_REGISTERS(Math_DirectionAngleDeltas)},
};
const bool installed = install(rows);
}  // namespace
}
