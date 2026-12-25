// approach.h - ours [realism] open_fire: does a ship that holds its fire until it is nearer really get nearer? (25.12.2026, Ultra H1)
// Denmark Strait: Hood cannot catch Bismarck, she stays 7.8 km behind her (0.95 of the range of her guns) and with the rule "the first shell inside 0.7 of the range" no
// ship fired for 20 minutes. So a ship waits only while it closes: every kLook seconds the distance is compared, and when it would need more than kPatience
// seconds at this speed to come to the distance where it opens fire, it opens fire now. The state lies with the ship's director (director/state/settings.h).
#pragma once
#include <cstdint>

namespace realism {
struct Approach {
    static constexpr float kLook = 30.0f, kPatience = 120.0f;
    static constexpr float kAtNight = 420.0f;                             // night_fire.h, a named target: a cruiser comes from the range of its guns (9 km) into sight (2.3 km) in 6.5 minutes
    std::uint32_t target = 0;                                             // network id
    float since = 0.0f, last = 0.0f, from = 0.0f;                         // this look began at .. from this distance; last = the last question
    bool waits = true, begun = false;

    // asked while the target is inside the whole range but not yet at `opening` metres; true = wait
    bool isWorthWaiting(std::uint32_t id, float now, float distance, float opening, float patience = kPatience) {
        if (!begun || id != target || now < last || now - last > kLook) *this = {id, now, now, distance, true, true};
        last = now;
        if (now - since < kLook) return waits;
        const float closing = (from - distance) / (now - since);          // metres per second
        waits = closing * patience > distance - opening;
        since = now;
        from = distance;
        return waits;
    }
};
}  // namespace realism
