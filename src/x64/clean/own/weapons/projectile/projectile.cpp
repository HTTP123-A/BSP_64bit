#include "../shots/shots_types.h"
#include "projectile.h"

namespace weapons::projectile {
void Projectile::rememberAim(const float* values) {
    std::memcpy(aim, values, sizeof aim);
    aimSet = 1;
}

// The squared length is stored as a float before the comparison.
template<class T> static float squared(const game::Vec3& v) {
    const T x = v.x, y = v.y, z = v.z;
    return static_cast<float>((x * x + y * y) + z * z);
}

float Projectile::speed(bool wide) const {
    const auto& v = shell->velocity;
    const float square = wide ? squared<double>(v) : squared<float>(v);
    return square > 1e-10 ? std::sqrt(square) : 0.0f;
}

void Projectile::drag(float seconds) {
    using namespace guns;
    shell->velocity = shell->velocity - shell->velocity * seconds;
}

bool Projectile::graceExpired(float seconds) {
    shell->ownerIsSafe -= seconds;
    return shell->ownerIsSafe < 0.0f;
}

float Projectile::damage() const { return shell->damageFactor; }
void Projectile::setDamage(float factor) { shell->damageFactor = factor; }

void Projectile::end() {
    bridge::endObservers(*shell);
    bridge::releaseTrails(*shell);
}
}
