#pragma once
#include "../shared/vectors.h"
#include <cstdint>

namespace game::planes {
struct FlightMotion {
    Vec3 velocity, spin;
    std::uint8_t turbo;

    void push(int i, float force, float seconds, float most) {
        float& rate = i == 0 ? spin.x : i == 1 ? spin.y : spin.z;
        const double limit = double(force) * most;
        if (force < 0 ? limit < rate : rate < limit) rate = float(rate + double(force) * seconds);
    }
};
void acceptFlightLaw(void* controller);
}
