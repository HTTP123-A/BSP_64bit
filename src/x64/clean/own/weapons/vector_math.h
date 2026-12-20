// vector_math.h - vectors, rotations and angles in the game's way: y is up, angles in radians within (-pi, pi], yaw 0 looks along z.
#pragma once
#include <cmath>
#include "gui_abi.h"

namespace weapon_cpp {
using gui::Vec3;
constexpr float kPi = 3.14159274f, kTwoPi = 6.28318548f, kHalfPi = 1.57079637f, kDegree = 0.0174532924f, kGravity = 9.81f;

#if defined(GUI_FUZZ)                                                        // the test links no library
inline double sine(double angle) {
    const double turns = angle / 6.283185307179586, a = angle - 6.283185307179586 * static_cast<int32_t>(turns + (turns > 0 ? .5 : -.5));
    double term = a, sum = a;
    for (int k = 2; k < 30; k += 2) sum += term *= -a * a / (k * (k + 1));
    return sum;
}
inline float sineOf(float angle) { return static_cast<float>(sine(angle)); }
inline float cosineOf(float angle) { return static_cast<float>(sine(static_cast<double>(angle) + 1.5707963267948966)); }
#else
inline float sineOf(float angle) { return std::sin(angle); }
inline float cosineOf(float angle) { return std::cos(angle); }
#endif
inline float rootOf(float x) { return static_cast<float>(gui::squareRoot(x)); }
inline float arcTangent(float y, float x) { return static_cast<float>(gui::arcTangent2(y, x)); }
inline float sizeOf(float x) { return x < 0.0f ? -x : x; }
inline float held(float x, float low, float high) { return x < low ? low : x > high ? high : x; }
inline float smaller(float a, float b) { return b < a ? b : a; }
inline float larger(float a, float b) { return b > a ? b : a; }

// ---- vectors
inline Vec3 operator+(const Vec3& a, const Vec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator-(const Vec3& a) { return {-a.x, -a.y, -a.z}; }
inline Vec3 operator*(const Vec3& a, float k) { return {a.x * k, a.y * k, a.z * k}; }
inline float dot(const Vec3& a, const Vec3& b) { return a.y * b.y + a.x * b.x + a.z * b.z; }
inline Vec3 cross(const Vec3& a, const Vec3& b) { return {a.y * b.z - b.y * a.z, a.z * b.x - b.z * a.x, a.x * b.y - b.x * a.y}; }
inline float length2(const Vec3& a) { return dot(a, a); }
constexpr float kNoLength = 1e-5f;                                           // shorter than this counts as no length at all
inline float lengthOf(const Vec3& a) { const float n = rootOf(length2(a)); return n > kNoLength ? n : 0.0f; }
inline Vec3 unitOf(const Vec3& a) { const float n = rootOf(length2(a)); return n > 0.0f ? a * (1.0f / n) : Vec3{0, 0, 0}; }
inline Vec3 flat(const Vec3& a) { return {a.x, 0.0f, a.z}; }                 // on the map

// ---- rotations: a direction d turns into d.x * right + d.y * up + d.z * forward
struct Axes { Vec3 right, up, forward; };
struct Matrix {                                                              // axes and place of an object
    Vec3 right; float value0C;
    Vec3 up; float value1C;
    Vec3 forward; float value2C;
    Vec3 place; float value3C;
    Axes axes() const { return {right, up, forward}; }
    void setAxes(const Axes& a) { right = a.right; up = a.up; forward = a.forward; }
};
static_assert(sizeof(Matrix) == 64);
inline Matrix matrixOf(const Axes& a, const Vec3& place) { return {a.right, 0, a.up, 0, a.forward, 0, place, 1}; }
constexpr Axes kUpright{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};

inline Vec3 turned(const Vec3& d, const Axes& m) { return m.right * d.x + m.up * d.y + m.forward * d.z; }
inline Vec3 placed(const Vec3& point, const Matrix& m) { return turned(point, m.axes()) + m.place; }
inline Axes turned(const Axes& a, const Axes& m) { return {turned(a.right, m), turned(a.up, m), turned(a.forward, m)}; }
inline Matrix operator*(const Matrix& a, const Matrix& m) { return matrixOf(turned(a.axes(), m.axes()), placed(a.place, m)); }
inline Axes turnAroundX(float angle) { const float s = sineOf(angle), c = cosineOf(angle); return {{1, 0, 0}, {0, c, s}, {0, -s, c}}; }
inline Axes turnAroundY(float angle) { const float s = sineOf(angle), c = cosineOf(angle); return {{c, 0, -s}, {0, 1, 0}, {s, 0, c}}; }
inline Vec3 turnedAround(const Vec3& v, const Vec3& axis, float angle) {     // axis: length 1
    const Vec3 along = axis * dot(v, axis), across = v - along;
    if (length2(across) < 1e-4f) return v;
    return across * cosineOf(angle) + along + cross(axis, across) * sineOf(angle);
}
// makes the axes square again; forward keeps its direction
inline void squareToForward(Axes& a) {
    a.forward = unitOf(a.forward);
    const float along = dot(a.up, a.forward);
    if (sizeOf(along) > 0.999f) {                                            // up lies along forward: start from right instead
        a.right = unitOf(a.right - a.forward * dot(a.forward, a.right));
        a.up = unitOf(cross(a.forward, a.right));
    } else {
        a.up = unitOf(a.up - a.forward * along);
        a.right = unitOf(cross(a.up, a.forward));
    }
}
inline void turnBody(Axes& a, Vec3 axis, float angle) {                      // axis: one of its own
    a.forward = turnedAround(a.forward, axis, angle);
    a.up = turnedAround(a.up, axis, angle);
    squareToForward(a);
}

// ---- angles
struct Angles { float yaw, pitch; };
inline float wrapped(float angle) {
    float a = angle;
    if (sizeOf(a) >= kTwoPi && sizeOf(a) < 1e9f) a = static_cast<float>(a - static_cast<double>(kTwoPi) * static_cast<int32_t>(a / static_cast<double>(kTwoPi)));
    if (a <= -kPi) return a + kTwoPi;
    return a > kPi ? a - kTwoPi : a;
}
// 438AA0 / 438B10: the sum or difference is wrapped one whole turn at a time (float after each add, the doubles of the float pi and 2 pi); NaN stays NaN
inline float wrappedByTurns(float angle) {
    constexpr double kPiD = 3.1415927410125732, kTwoPiD = 6.2831854820251465;
    if (!(-kPiD < angle)) {
        do angle = static_cast<float>(angle + kTwoPiD); while (-kPiD >= angle);
    } else {
        while (angle > kPiD) angle = static_cast<float>(angle - kTwoPiD);
    }
    return angle;
}
inline float turnBetween(float from, float to) { return wrapped(to - from); }                        // the short way round
inline float gapBetween(float a, float b) { return sizeOf(wrapped(a - b)); }
// straight line through (x0, y0) and (x1, y1), held between y0 and y1
inline float ramp(float x0, float y0, float x1, float y1, float x) {
    if (x1 == x0) return y0;
    return held((x - x0) / (x1 - x0) * (y1 - y0) + y0, smaller(y0, y1), larger(y0, y1));
}
inline float arcSine(float x) { return x >= 1.0f ? kHalfPi : x <= -1.0f ? -kHalfPi : arcTangent(x, rootOf(1.0f - x * x)); }
inline Angles anglesOf(const Vec3& direction) { return {arcTangent(direction.x, direction.z), arcSine(direction.y)}; }                  // direction: length 1
inline Vec3 directionOf(const Angles& a) { const float c = cosineOf(a.pitch); return {sineOf(a.yaw) * c, sineOf(a.pitch), cosineOf(a.yaw) * c}; }
}  // namespace weapon_cpp
