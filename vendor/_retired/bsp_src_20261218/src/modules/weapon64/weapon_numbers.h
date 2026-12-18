// weapon_numbers.h - the number types of the clean weapon code (claude_sub world_projectiles, stage 11 lane D, 14/12/2026). CHUA THU in game.
//
// The game computed on the x87 with two precisions: 24 bits on the device (main) thread, 53 bits on the job and AI threads. A result must stay
// the same bit for bit, so every formula is written once as a template over the register type:
//   Single = 24 bits after every operation (the exponent stays wide, as in an x87 register)
//   Double = 53 bits
// `float` is a value stored in memory. Rule of thumb for a reader: Reg x = ...; float y = store(x);
// x86 and x64 give the same bits (SSE2, /fp:precise, no FMA). No game memory, no addresses in this folder.
#pragma once
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include "../ballistic/src/bal_core.h"

namespace weapon64 {

using Single = bal::F24;
using Double = double;
// Single for numbers that stay between 1e-37 and 1e38 (angles, turning speeds): the same bits, 4 times faster. Not for squares and products of distances.
struct AngleSingle {
    double v;
    AngleSingle() : v(0) {}
    AngleSingle(float f) : v(f) {}
    static AngleSingle exact(double d) { AngleSingle a; a.v = d; return a; }
    static AngleSingle rounded(double d) { return AngleSingle(static_cast<float>(d)); }
    friend AngleSingle operator+(AngleSingle a, AngleSingle b) { return rounded(a.v + b.v); }
    friend AngleSingle operator-(AngleSingle a, AngleSingle b) { return rounded(a.v - b.v); }
    friend AngleSingle operator*(AngleSingle a, AngleSingle b) { return rounded(a.v * b.v); }
    friend AngleSingle operator/(AngleSingle a, AngleSingle b) { return rounded(a.v / b.v); }
    friend bool operator>(AngleSingle a, AngleSingle b) { return a.v > b.v; }
    friend bool operator>=(AngleSingle a, AngleSingle b) { return a.v >= b.v; }
};
enum class Precision : uint32_t { Single = 0, Double = 1 };

template <class Reg> inline Reg load(float value) { return Reg(value); }
template <class Reg> inline Reg constant(double value) { return bal::K<Reg>(value); }   // a number that enters the register as it is, without rounding
template <> inline AngleSingle constant<AngleSingle>(double value) { return AngleSingle::exact(value); }
inline float store(Single value) { return bal::st(value); }
inline float store(Double value) { return bal::st(value); }
inline float store(AngleSingle value) { return static_cast<float>(value.v); }

constexpr float kPi = 3.1415927410125732f, kTwoPi = 6.2831854820251465f;

struct Vec3 { float x, y, z; };

// calls fn(Reg{}) with the register type of the calling thread's precision
template <class Fn> inline auto with_precision(Precision p, Fn&& fn) {
    return p == Precision::Double ? fn(Double{}) : fn(Single{});
}

template <class Fn> inline auto with_angle_precision(Precision p, Fn&& fn) { return p == Precision::Double ? fn(Double{}) : fn(AngleSingle{}); }

template <class Reg> inline Reg dot_yxz(const Vec3& a, const Vec3& b) {   // the order of the additions matters for the last bit
    return load<Reg>(a.y) * load<Reg>(b.y) + load<Reg>(a.x) * load<Reg>(b.x) + load<Reg>(a.z) * load<Reg>(b.z);
}
inline float square_root(float x) { return static_cast<float>(std::sqrt(static_cast<double>(x))); }
inline Vec3 minus(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }

}  // namespace weapon64
