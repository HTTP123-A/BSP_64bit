// settings.h - what a unit may do on its orders, and when its weapons last fired: native state, found by the shell of its director.
#pragma once
#include <cmath>
#include <cstdint>
#include "own/weapons/approach.h"
#include "own/weapons/night_look.h"

namespace weapons::director {
inline constexpr int weaponGroups = 20;
inline constexpr float neverFired = -10000000000.0f;

// Every director has these: ships, forts, airfields and plane squadrons. The switches are bytes, since the game keeps any value it is given.
struct Settings {
    std::uint8_t mayFire = 0, mayMove = 0;
    std::uint8_t artillery = 1, antiAir = 1, torpedoes = 1, depthCharges = 1;
    std::uint32_t orderFlags = 511;                                       // the kinds of orders the player may give
    float lastMainShot = neverFired;                                      // mission time, native only
    ::realism::Approach approach;                                         // native only
    ::night_fire::Look nightLook;                                         // native only
    float lastShot[weaponGroups];                                         // game time

    Settings() { for (float& time : lastShot) time = neverFired; }
    bool firesAndMoves() const { return mayFire && mayMove; }
    // The next value wins ties and unordered comparisons.
    float newestShot() const {
        float best = neverFired;
        for (const float time : lastShot) if (!(best > time)) best = time;
        return best;
    }
};

// Ships, forts and airfields.
struct TargetRule {
    std::uint8_t isPrimary = 0;                                           // the player chose the target of the guns
    std::uint8_t showsTarget = 0;
};

// Ships only.
struct ShipSettings {
    std::uint8_t avoidsTorpedoes = 1, avoidsShips = 1, avoidsLand = 1;
    std::uint8_t cruiseIsHeading = 0;
    float cruiseSteerOrHeading = 0.0f, cruiseThrust = 0.0f;

    void cruise(float steer, float heading, float thrust) {
        constexpr float straight = 0.01f;
        cruiseIsHeading = straight > std::fabs(steer);
        cruiseSteerOrHeading = cruiseIsHeading ? heading : steer;
        cruiseThrust = thrust;
    }
};

Settings& settingsOf(std::uint32_t director);
TargetRule& targetRuleOf(std::uint32_t director);
ShipSettings& shipSettingsOf(std::uint32_t director);
Settings& settingsOf(const void* director);
TargetRule& targetRuleOf(const void* director);
ShipSettings& shipSettingsOf(const void* director);

void beginSettings(const void* director);
void beginTargetRule(const void* director);
void beginShipSettings(const void* director);
void endDirector(const void* director);
}  // namespace weapons::director
