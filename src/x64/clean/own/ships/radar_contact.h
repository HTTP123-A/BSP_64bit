// radar_contact.h - ours ([realism] radar_contact=1): what a computer ship does with an enemy ship that is only an echo on a radar screen.
// The game gives a radar contact level 1 of 2 ("something is there"). Its computer never takes such a contact as a target (its lists hold level 2 only), so an
// escort sailed past a surfaced submarine 2.7 km away that it had on its screen; but a target that a script ordered was fired at in the dark, seen or not.
// The rule, for both sides:
//   1. close: a ship without orders and without a target it can see goes for the enemy ship that its own radar holds (the radar of the day, radar_date.h). On the
//      way it fires star shells ([night] star_shells, fx/night_light.cpp does that already) until its lookouts see the target.
//   2. fire: at night no gun and no torpedo tube of a computer ship fires at a ship that its side does not see and has not seen in the last 30 s, except by radar:
//      its own radar holds the target and its class had fire control radar on that day (radar_date.h kFireControls).
// Not touched: the player's ship, planes as targets, depth charges, forts, the day. Absent or 0 = the game.
// Asked by ai/radar_contacts.h, which reads the game; nothing here does. Offline: tests/radar_contact/run.py --plant.
#pragma once
#include "../weapons/scale_fire.h"   // ultra::IniInt and its stand-in for builds without the settings reader

namespace radar_contact {
inline bool isOn() {
    static const bool on = ultra::IniInt("realism", "radar_contact", 0) != 0;
    return on;
}
constexpr int kRecognised = 2;                                              // the level of a unit that a side sees; an echo is 1
constexpr int kDepthCharge = 8, kDepthChargeThrower = 9;                    // gun categories: they go by sonar
constexpr bool goesBySight(int category) { return category != kDepthCharge && category != kDepthChargeThrower; }

struct Contact {                                                            // a target as the ship that asks has it now
    bool isEnemyShip = false;                                               // of the other side, a ship or a submarine
    int level = 0;                                                          // what the side of the asking ship knows of it, the last 30 s counted
    bool onOwnRadar = false;                                                // read only for a contact below kRecognised
};
constexpr bool isUnseen(const Contact& c) { return c.isEnemyShip && c.level < kRecognised; }
constexpr bool closesOn(const Contact& c) { return isUnseen(c) && c.onOwnRadar; }
constexpr bool mayFireAt(const Contact& c, bool hasFireControl) { return !isUnseen(c) || (c.onOwnRadar && hasFireControl); }
}  // namespace radar_contact
