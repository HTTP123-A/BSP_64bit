#pragma once
#include <cstdint>

namespace weapons::shots { struct Flight; }

namespace weapons::projectile {
struct Projectile {
    shots::Flight* shell = nullptr;
    std::uint32_t aim[6]{};
    std::uint8_t flag21 = 0, aimSet = 0;

    void rememberAim(const float* values);

    float speed(bool wide) const;
    void drag(float seconds);
    bool graceExpired(float seconds);
    float damage() const;
    void setDamage(float factor);
    void end();
};

void begin(shots::Flight* shell);
Projectile& of(shots::Flight* shell);
const Projectile& of(const shots::Flight* shell);

namespace bridge {
void endObservers(shots::Flight& shell);
void releaseTrails(shots::Flight& shell);
}
}
