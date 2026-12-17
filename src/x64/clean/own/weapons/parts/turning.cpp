// turning.cpp - sums for weapons and their cameras: turning a matrix about an axis, the gap between two directions, a box of a scene node.
#include "../racks/racks_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::parts {
using namespace weapons::racks;
namespace {
Vec3 turnedAbout(const Vec3& v, const Vec3& axis, float angle) {          // axis has length 1
    const Vec3 along = axis * dot(v, axis), side = v - along;
    return along + side * std::cos(angle) + cross(axis, side) * std::sin(angle);
}
void turnInPlace(Matrix* out, const Matrix* from, const Vec3* axis, float angle) {
    out->forward = turnedAbout(from->forward, *axis, angle);
    out->up = turnedAbout(from->up, *axis, angle);
    call(exe::fn::math::makeSquare, out);
}
void turnAround(Matrix* out, const Matrix* from, const Vec3* centre, const Vec3* axis, float angle) {
    const Vec3 arm = from->place - *centre;                               // out may be the same matrix
    turnInPlace(out, from, axis, angle);
    out->place = *centre + turnedAbout(arm, *axis, angle);
}
Matrix* turnBy(Matrix* m, const Vec3* centre, const Vec3* turn, float seconds) {                                                        // turn: direction = axis, length = angle for each second
    const float xx = turn->x * turn->x, yy = turn->y * turn->y, zz = turn->z * turn->z;   // 419440: each square a float, the sum in extended precision
    const float length = static_cast<float>(std::sqrt(static_cast<double>(static_cast<float>(static_cast<double>(yy) + xx + zz)))), negative = -length;            // as the exe (42D610): no check; a turn of no length gives an axis that is no number
    const Vec3 axis = {turn->x / negative, turn->y / negative, turn->z / negative};
    turnAround(m, m, centre, &axis, length * seconds);
    return m;
}
float (*transpose(float (*m)[4]))[4] {
    for (int row = 0; row < 4; ++row) for (int column = 0; column < row; ++column) std::swap(m[row][column], m[column][row]);
    return m;
}
// how far the direction b lies beside and below the direction a
float finiteOrZero(float v) { return std::isfinite(v) ? v : 0.0f; }
Vec3 lengthOne(const Vec3& v) { const float n = std::sqrt(dot(v, v)); return v * (n > 0.0f ? 1.0f / n : 0.0f); }
void gapOf(float* yaw, float* pitch, Vec3& a, Vec3& b) {
    const Angles from = anglesOf(lengthOne(a)), to = anglesOf(lengthOne(b));
    *yaw = finiteOrZero(wrapped(to.yaw - from.yaw));
    *pitch = finiteOrZero(-wrapped(to.pitch - from.pitch));
}
struct NodeBox { u8 unknown00[0x10C]; Vec3 low, high; };
Vec3* boxOf(const NodeBox* node, Vec3* low, Vec3* high) { *low = node->low; *high = node->high; return high; }

x32::Rep rows[] = {
    {0x85E880, "weapon_turning", "turnInPlace", GAME_REGISTERS(turnInPlace)},
    {0x85E8C0, "weapon_turning", "turnAround", GAME_REGISTERS(turnAround)},
    {0x42D610, "weapon_turning", "turnBy", GAME_MEMBER(turnBy)},
    {0x6FDD00, "weapon_turning", "transpose", GAME_MEMBER(transpose)},
    {0x605630, "weapon_turning", "gapOf", game::entryOf<x32::CC_FASTCALL, &gapOf>()},
    {0x98A710, "weapon_turning", "boxOf", GAME_MEMBER(boxOf)},
};
extern "C" const x32::Fn k3a_0085E880 = GAME_REGISTERS(turnInPlace); extern "C" void k3_0085E880(x32::Cpu& c) { k3a_0085E880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098A710 = GAME_MEMBER(boxOf); extern "C" void k3_0098A710(x32::Cpu& c) { k3a_0098A710(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::parts
extern "C" const x32::Fn k3a_00605630 = &x32::FnT<decltype(&::weapons::parts::gapOf)>::adapt<x32::CC_FASTCALL, &::weapons::parts::gapOf>; extern "C" void k3_00605630(x32::Cpu& c) { k3a_00605630(c); }   // K3 direct target (batch 6: adapter of this module)
