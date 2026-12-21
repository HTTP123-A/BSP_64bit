#pragma once
#include <cstdint>
#include <bit>
#include <cstddef>
#include "own/shared/limits.h"

namespace ships {
struct HelmOrder {
    float throttle, rudder;
    std::uint8_t isFilledIn, unknown09[3];
    float throttleMax, throttleMin, rudderMax, rudderMin;
    std::uint8_t isEmergency, unknown1D[3];
};
static_assert(sizeof(HelmOrder) == 32);

struct Controls {
    HelmOrder orders[game::limits::kHelmOrders];
    int current, newest;
    float throttle, rudder;
    std::uint8_t isEmergency;
    float lastThrottle, lastRudder;
    std::uint8_t lastIsEmergency;

    HelmOrder& pending() { return orders[newest]; }
};
static_assert(offsetof(Controls, current) == 320 && offsetof(Controls, throttle) == 328 && offsetof(Controls, isEmergency) == 336);
Controls& controlsOf(const void* ship);
inline Controls& controlsOf(std::uint32_t vehicle) {
    return controlsOf(reinterpret_cast<const void*>(std::uintptr_t(vehicle)));
}

struct LeverRates {
    Controls controls;
    float throttle = 8, rudder = 2;

    static int next(int i) {
        const int successor = int(std::uint32_t(i) + 1);
        return successor < game::limits::kHelmOrders ? successor : 0;
    }
    template<class Ring> static void immediate(Ring& ring, float value) {
        int i = ring.current;
        while (i != ring.newest) {
            ring.orders[i].throttle = value;
            i = next(i);
        }
        ring.orders[i].throttle = value;
        ring.throttle = value;
    }
    template<class Ring> static void backfill(Ring& ring, float power, float steering,
                                             std::uint8_t emergency, int steps, int delay) {
        if (steps > delay) steps = delay;
        int i = int(std::uint32_t(ring.newest) - std::uint32_t(steps));
        if (i < 0) i += game::limits::kHelmOrders;
        for (;;) {
            auto& order = ring.orders[i];
            order.throttle = power;
            order.rudder = steering;
            order.isEmergency = emergency;
            order.isFilledIn = 0;
            if (i == ring.newest) break;
            i = next(i);
        }
    }
};
void followEstimate(void* helm, const float& throttle, const float& rudder);
void endHelm(void* ship);
}
