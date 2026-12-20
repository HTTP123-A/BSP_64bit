// debug_lines.cpp - lines, arrows, circles and arcs drawn into the world to see what the game is thinking.
#include "../shared/owners.h"
#include "render_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {
constexpr float kPi = 3.14159274f, kTurn = 6.28318548f;
struct Colour { u8 blue, green, red, alpha; };
Colour packed(const Vec4& c) {
    const auto part = [](float f) { return static_cast<u8>(static_cast<int>(f * 255)); };
    return {part(c.z), part(c.y), part(c.x), part(c.w)};
}
void drawLine(const Vec3& from, const Vec3& to, Colour a, Colour b) {
    constexpr int kDrawLine = 45;
    callVirtual(owners::renderer<Ref<Renderer>>().get(), kDrawLine, {&from, &to, std::bit_cast<u32>(a), std::bit_cast<u32>(b)});
}
void drawLine(const Vec3& from, const Vec3& to, const Vec4& colour) { drawLine(from, to, packed(colour), packed(colour)); }

void line(const Vec3* from, const Vec3* to, const Vec4& a, const Vec4& b) { drawLine(*from, *to, packed(a), packed(b)); }
void lineOfOneColour(const Vec3* from, const Vec3* to, const Vec4& colour) { drawLine(*from, *to, colour); }
void arrow(const Vec3* from, const Vec3* to, const Vec4& a, const Vec4& b) {            // the head lies flat before the camera, a tenth as long as the arrow
    constexpr u32 kCameraAt = 0x19FC;
    const Colour end = packed(b);
    drawLine(*from, *to, packed(a), end);
    const Vec3 way = *to - *from;
    const float size = length(way);
    const Vec3 direction = way * (1 / size), side = cross(worldOf(global<Ref<Camera>>(owners::game<u32>() + kCameraAt).get()).front.v, direction);
    if (!(length(side) > 0.01f)) return;                                    // 85FE28 jbe: not a number (an arrow without length) draws no head
    const Vec3 back = *to - direction * (0.1f * size), wing = unit(side) * (0.1f * 0.1f * size);
    const Vec3 left = back + wing, right = back - wing;
    drawLine(left, *to, end, end);
    drawLine(right, *to, end, end);
}
void arrowOfOneColour(const Vec3* from, const Vec3* to, const Vec4& colour) { arrow(from, to, colour, colour); }

// points on a circle between two angles, joined
template <class PLACE> void drawArc(float start, float step, int count, const Vec4& colour, PLACE placeAt) {
    for (int i = 0; i < count; ++i) drawLine(placeAt(start + step * static_cast<float>(i)), placeAt(start + step * static_cast<float>(i + 1)), colour);
}
int partsOf(float angle, int partsOfTurn) { return std::max(static_cast<int>(angle / kTurn * static_cast<float>(partsOfTurn)), 1); }
void arcInFrame(const Matrix* frame, const Vec4* colour, float radius, float start, float angle, int partsOfTurn) {
    const int count = partsOf(std::fabs(angle), partsOfTurn);
    drawArc(start, angle / static_cast<float>(count), count, *colour, [&](float at) {
        const float x = std::sin(at) * radius, y = std::cos(at) * radius;
        return frame->right.v * x + frame->up.v * y + frame->place.v;
    });
}
void arcBetween(const Vec3* middle, const Vec3* sideways, const Vec3* ahead, float start, float angle, const Vec4* colour, int partsOfTurn) {
    const int count = partsOf(angle, partsOfTurn);
    drawArc(start, angle / static_cast<float>(count), count, *colour, [&](float at) { return *middle + *sideways * std::sin(at) + *ahead * std::cos(at); });
}
void circle(const Vec3* middle, const Vec4* colour, float radius) {
    constexpr int kParts = 64;
    drawArc(0, kPi / 32, kParts, *colour, [&](float at) { return *middle + Vec3{std::sin(at) * radius, 0, std::cos(at) * radius}; });
}
void arcAroundAxis(const Vec3* middle, const Vec3* axis, float radius, float start, float angle, const Vec4* colour, int partsOfTurn) {
    Matrix frame = Matrix::of({{{1, 0, 0}, {axis->y, axis->z, axis->x}, *axis}, *middle});                                 // the second: anything that is not along the axis
    call(::game::exe::fn::math::makeSquare, &frame);
    arcInFrame(&frame, colour, radius, start, angle, partsOfTurn);
}
void circleAroundAxis(const Vec3* middle, const Vec3* axis, float radius, const Vec4* colour, int parts) { arcAroundAxis(middle, axis, radius, 0, kTurn, colour, parts); }

x32::Rep rows[] = {
    {0x85F990, "render_debug_lines", "line", GAME_REGISTERS(line)},
    {0x85FB30, "render_debug_lines", "lineOfOneColour", GAME_REGISTERS(lineOfOneColour)},
    {0x85FB70, "render_debug_lines", "arrow", GAME_REGISTERS(arrow)},
    {0x85FFF0, "render_debug_lines", "arrowOfOneColour", GAME_REGISTERS(arrowOfOneColour)},
    {0x860140, "render_debug_lines", "arcInFrame", GAME_REGISTERS(arcInFrame)},
    {0x860340, "render_debug_lines", "arcBetween", GAME_REGISTERS(arcBetween)},
    {0x860710, "render_debug_lines", "circle", GAME_REGISTERS(circle)},
    {0x860AD0, "render_debug_lines", "arcAroundAxis", GAME_REGISTERS(arcAroundAxis)},
    {0x860BB0, "render_debug_lines", "circleAroundAxis", GAME_REGISTERS(circleAroundAxis)},
};
extern "C" const x32::Fn k3a_0085FFF0 = GAME_REGISTERS(arrowOfOneColour); extern "C" void k3_0085FFF0(x32::Cpu& c) { k3a_0085FFF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00860710 = GAME_REGISTERS(circle); extern "C" void k3_00860710(x32::Cpu& c) { k3a_00860710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085F990 = GAME_REGISTERS(line); extern "C" void k3_0085F990(x32::Cpu& c) { k3a_0085F990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085FB30 = GAME_REGISTERS(lineOfOneColour); extern "C" void k3_0085FB30(x32::Cpu& c) { k3a_0085FB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00860AD0 = GAME_REGISTERS(arcAroundAxis); extern "C" void k3_00860AD0(x32::Cpu& c) { k3a_00860AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00860BB0 = GAME_REGISTERS(circleAroundAxis); extern "C" void k3_00860BB0(x32::Cpu& c) { k3a_00860BB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
