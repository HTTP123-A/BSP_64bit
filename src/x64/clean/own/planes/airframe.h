#pragma once
#include <cstdint>
#include "own/shared/vectors.h"

namespace game::planes {
struct Plane;
struct LandingState {
    float probeSeconds;
    std::int32_t landingTries;
    std::uint8_t gearIsOut;

    void requestProbe() { probeSeconds = -1; }
    void tickProbe(float seconds) {
        if (seconds < 0) requestProbe();
        else probeSeconds -= seconds > 0.5f ? 0.5f : seconds;
    }
    template<class Real> void schedule(float distance) {
        probeSeconds = float((Real(distance) - 200) * 0.004f);
    }
};
struct RackSlots;
struct DeviceLinks {
    static constexpr int capacity = 8;
    void* items[capacity]{};
    DeviceLinks() = default;
    explicit DeviceLinks(const RackSlots& slots);
    explicit operator RackSlots() const;
};
struct ReleaseQueue {
    std::int32_t pending, orders, doorMode;
    std::uint8_t dropping, selected;
    float delay;
    bool doorsOpen() const { return selected || dropping || pending; }
    bool due(float seconds) {
        delay -= seconds;
        if (!(delay < 0) || pending <= 0) return false;
        --pending;
        return true;
    }
};
struct OrdnanceBay {
    DeviceLinks devices;
    std::int32_t count;
    std::uint32_t loadout;
    ReleaseQueue queue;
    template<class T> T* rack(int index) const { return static_cast<T*>(devices.items[index]); }
    std::uint8_t refill;
    std::uint8_t inside[2];

    bool takeRefill(float seconds, bool hasClass) {
        if (!refill || !(seconds > 0) || !hasClass) return false;
        refill = 0;
        return true;
    }
};
struct FlightStatus {
    std::int32_t state, gearMode;
    std::uint8_t isLanding, isSwept;
    std::uint32_t commandKind;
    float commandTime, launchDelay, wreckSeconds;
    std::uint8_t cockpitShown, rammed;
    Matrix cockpitPose, cockpitInverse;
    float stateSeconds, waterFill, noContactSeconds, headTurn, headTilt;
};
struct Attitude {
    float pitch, roll, heading, headingRate, pitchRate, rollRate;
    float climb, climbRate, climbBefore, climbBeforeRate;
};
struct Airframe {
    FlightStatus status;
    Attitude attitude;
    LandingState landing;
    OrdnanceBay bay;
};
Airframe& airframeOf(Plane* plane);
inline const Attitude& attitudeOf(const Plane* plane) { return airframeOf(const_cast<Plane*>(plane)).attitude; }
inline FlightStatus& statusOf(Plane* plane) { return airframeOf(plane).status; }
inline Airframe& airframeAt(std::uint32_t plane) {
    return airframeOf(reinterpret_cast<Plane*>(std::uintptr_t(plane)));
}
inline const FlightStatus& statusOf(const Plane* plane) { return statusOf(const_cast<Plane*>(plane)); }
inline FlightStatus& statusAt(std::uint32_t plane) {
    return statusOf(reinterpret_cast<Plane*>(std::uintptr_t(plane)));
}
inline LandingState& landingOf(Plane* plane) { return airframeOf(plane).landing; }
std::uint8_t insideBay(const void* plane, unsigned step);
void beginAirframe(void* plane);
OrdnanceBay& bayOf(const void* plane);
void publishQueue(void* plane);
void setLoadout(void* plane, std::uint32_t loadout);
int addRack(void* plane, void* rack);
void endAirframe(void* plane);
}
