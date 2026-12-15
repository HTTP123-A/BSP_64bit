// weapon_spread.h - the direction a shot really takes (stage 11 lane D; exe 0x730160 Gun_Fire, the middle part). No game memory.
#pragma once
#include "weapon_aim.h"

namespace weapon64 {

struct Muzzle { Vec3 right, up, forward; };                // axes of the barrel in the world

// A scattered shot: one random point in a cone. turn = 0 .. 2 pi around the barrel, out = how far from its axis.
struct Scatter { float turn, out; };
template <class Reg> inline float scatter_out(double tangentOfSpread, double random0to1) { return store(constant<Reg>(tangentOfSpread) * constant<Reg>(random0to1)); }

inline Vec3 scattered_shot(const Muzzle& m, const Scatter& s) {
    const float c = static_cast<float>(std::cos(static_cast<double>(s.turn))), n = static_cast<float>(std::sin(static_cast<double>(s.turn)));
    const auto part = [&](float right, float up, float forward) { return right * n * s.out + (up * c * s.out + forward); };
    return {part(m.right.x, m.up.x, m.forward.x), part(m.right.y, m.up.y, m.forward.y), part(m.right.z, m.up.z, m.forward.z)};
}

// Launchers with several tubes spread evenly: the angle of tube `index` of `tubes`, from -spread/2 to spread/2
template <class Reg> inline float tube_angle(float spread, int32_t tubes, int32_t index) {
    if (tubes < 2) return 0.0f;
    return store(load<Reg>(spread) / constant<Reg>(tubes - 1) * constant<Reg>(index) + load<Reg>(-spread) * constant<Reg>(0.5));
}

}  // namespace weapon64
