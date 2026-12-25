// cases_matrix.cpp - the inverse of a pose, the view of an eye (own/shared/geometry.cpp) and the view of a camera (own/scene/node_places.cpp) against the frozen translation
// modules: own/shared/geometry.cpp own/scene/node_places.cpp
// lifted: B63D50 B63B30 B63F10 B6FCB0 B6E0D0 419440 4F9B30 4134F0
#include "../effects_twin/chip.h"
#include "../effects_twin/twin.h"
#include "../../own/shared/containers.h"
#include <cmath>
#include <cstdlib>
using namespace twin;
void game::String::assign(std::string_view) { std::puts("FAIL a text is made"); std::exit(1); }   // for constructScene of node_places.cpp, which no test here runs
namespace {
enum { kMatrixBytes = 0x40, kPlace = 0x30 };
struct Axis { float x, y, z; };
Axis anyAxis(float size) { return {real(-size, size), real(-size, size), real(-size, size)}; }
Axis times(Axis a, float s) { return {a.x * s, a.y * s, a.z * s}; }
Axis across(Axis a, Axis b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
Axis unitOf(Axis a) { const float l = std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z); return l > 0 ? times(a, 1 / l) : Axis{0, 0, 1}; }
void put(u32 at, Axis a) { mf(at) = a.x; mf(at + 4) = a.y; mf(at + 8) = a.z; }
// rows at right angles, each with a size of its own; the fourth column holds anything
u32 newPose(float shareWithoutLength) {
    const u32 m = arena(kMatrixBytes);
    Axis front = unitOf(anyAxis(1)), up = unitOf(across(front, anyAxis(1))), right = across(up, front);
    if (chance(0.15f)) { right = {1, 0, 0}; up = {0, 1, 0}; front = {0, 0, 1}; }
    const bool isScaled = chance(0.5f);
    u32 row = m;
    for (const Axis a : {right, up, front}) {
        put(row, chance(shareWithoutLength) ? Axis{0, 0, 0} : times(a, isScaled ? (chance(0.3f) ? -1.0f : 1.0f) * real(0.01f, 30.0f) : 1.0f));
        row += 0x10;
    }
    put(m + kPlace, chance(0.1f) ? Axis{0, 0, 0} : anyAxis(oneOf<float>({1, 300, 20000})));
    for (u32 w = 0; w < 4; ++w) mf(m + 0x10 * w + 0xC) = chance(0.6f) ? (w == 3 ? 1.0f : 0.0f) : real(-3, 3);
    return m;
}
void equalFloats(u32 at, u32 count) { floats(at, count, 0.0f); }           // the same number; only the sign of a zero and the bits of a NaN may differ
}  // namespace

TWIN(inverseOfPose) {
    const u32 in = newPose(0.05f), out = arena(kMatrixBytes); fill(out, kMatrixBytes);
    equalFloats(out, 16);
    both({0xB63D50, "Matrix_BuildOrthogonalScaledAffineInverse", 0, Pops::All, Gives::Eax}, out, in, {});   // eax stays as it was
}
TWIN(inverseKeepingTheFourthColumn) {
    const u32 in = newPose(0.05f), out = arena(kMatrixBytes); fill(out, kMatrixBytes);
    equalFloats(out, 16);
    both({0xB63B30, "Matrix_InvertOrthogonalScaledAffine", 0, Pops::All, Gives::Eax}, out, in, {});
}

TWIN(view) {
    enum Kind { kAny, kAlongUp, kNearlyAlongUp, kAlongAnAxis, kTwoLongestParts, kNoWay, kNoUp, kNoNumber };
    const Kind kind = oneOf({kAny, kAny, kAny, kAlongUp, kAlongUp, kNearlyAlongUp, kAlongAnAxis, kTwoLongestParts, kNoWay, kNoUp, kNoNumber});
    const u32 eye = arena(12), target = arena(12), out = chance(0.1f) ? eye : arena(kMatrixBytes);           // over the eye and the target: both are read first
    const Axis from = kind == kTwoLongestParts || chance(0.1f) ? Axis{0, 0, 0} : anyAxis(oneOf<float>({5, 300, 20000}));
    Axis way = anyAxis(oneOf<float>({0.01f, 1, 500})), up = chance() ? Axis{0, 1, 0} : anyAxis(2);
    const float side = chance() ? 1.0f : -1.0f;
    switch (kind) {
        case kAlongUp: up = times(way, side * real(0.1f, 3)); break;
        case kNearlyAlongUp: up = unitOf(way); up.x += real(-0.09f, 0.09f); up.z += real(-0.09f, 0.09f); up = times(up, side); break;   // on both sides of the limit, 0.999
        case kAlongAnAxis: way = up = {0, 0, 0}; (&way.x)[number(3)] = side * real(0.5f, 90); up = times(way, real(-2, 2)); break;
        case kTwoLongestParts: { const float a = real(1, 9), b = chance() ? a : real(0, 1); way = oneOf<Axis>({{a, a, b}, {a, b, -a}, {b, a, a}, {-a, b, b}}); up = times(way, side); break; }
        case kNoWay: way = {0, 0, 0}; break;
        case kNoUp: up = {0, 0, 0}; break;
        case kNoNumber: (chance() ? way : up).y = oneOf<float>({NAN, INFINITY, -INFINITY}); break;
        default: break;
    }
    put(eye, from); put(target, {from.x + way.x, from.y + way.y, from.z + way.z});
    fill(out, out == eye ? 0 : kMatrixBytes); equalFloats(out, 16);
    through(0x419440); through(0x4F9B30);
    both({0xB63F10, "Matrix_BuildLookAt", 4, Pops::All, Gives::Eax}, out, eye, {target, bits(up.x), bits(up.y), bits(up.z)});
}

// a node: flags +5Ch (2 the place in the world is known, 8 the inverse is known), the inverse +60h, the place in the world +F0h
static void viewOfNode(u32 function, const char* name) {
    enum { kState = 0x5C, kInverse = 0x60, kWorldPlace = 0xF0, kNodeBytes = 0x174 };
    const u32 node = arena(kNodeBytes), place = newPose(0.02f), moved = newPose(0.02f);
    fill(node, kNodeBytes);
    for (u32 i = 0; i < kMatrixBytes; i += 4) m32(node + kWorldPlace + i) = m32(place + i);
    equalFloats(node + kInverse, 16);
    callee(0xB6DB70, {"refreshWorld", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) {
        for (u32 i = 0; i < kMatrixBytes; i += 4) m32(c.ecx + kWorldPlace + i) = m32(moved + i);
        m32(c.ecx + kState) |= 2;
    }});
    through(0xB63B30); through(0x4134F0);
    both({function, name, 0, Pops::All, Gives::Eax}, node, 0, {});
}
TWIN(viewOfCamera) { viewOfNode(0xB6FCB0, "Camera_GetViewMatrix"); }
TWIN(inverseOfNode) { viewOfNode(0xB6E0D0, "Transform_GetInverseWorldMatrix"); }
