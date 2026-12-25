// plane_flaps_test.cpp - offline test of own/planes/flap_rules.h ([realism] plane_flaps / flap_flight). No game.
//   plane_flaps_test [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
#include "../../own/planes/flap_rules.h"
#include <cstdio>
#include <cstring>

using namespace plane_flaps;
#include "../test_plant.h"
static int g_failed = 0;
static void check(bool ok, const char* what) { if (!ok) { ++g_failed; std::printf("FAIL %s\n", what); } }

// the rules as the game calls them, with the plants
static Wanted want(Inputs in, float now) {
    if (planted("fixed_gear_minute") && !in.gearFolds) in.hasWheels = false;                         // the rule before 24.12: fixed wheels follow "flying for a minute"
    if (planted("level_brakes")) in.nose = -1.0f;                                                    // dive brakes with every pull of the brake lever (before 24.12)
    if (planted("lever_only_dive")) in.playerSteers = true;                                          // the AI's dive with closed panels (before 24.12)
    if (planted("player_auto")) in.playerSteers = false;                                             // the player's panels open without his lever
    Wanted w = wanted(in, now);
    if (planted("cruise_flaps") && in.phase == Phase::kFlying) w.flap = 1.0f;                       // flaps down in cruise
    if (planted("dive_on_landing") && in.airBrake > 0.0f) w.dive = 1.0f;                             // dive brakes with the gear down
    return w;
}
static float move(float now, float target, float seconds) { return planted("instant") ? target : travel(now, target, seconds); }
static float angle(Role r, float flap, float dive) { return planted("too_far") ? angleOf(r, flap, dive) * 1.6f : angleOf(r, flap, dive); }
static float way(Role r) { return planted("upper_down") ? -1.0f : wayOf(r); }
static float drag(float flap) { return planted("combat_drag") ? dragScale(flap + 0.2f) : dragScale(flap); }

// a plane flown through a whole sortie: deck, take-off, climb with the gear coming up, cruise, a dive with the brake, approach, landing
struct Sample { float t, flap, dive; Phase phase; float gear, brake; };
int main(int argc, char** argv) {
    if (argc > 1) g_plant = argv[1];
    // 1. names of the parts
    check(roleOfName("Dauntless:jobbfeklap_felul") == Role::kDiveUpper, "SBD upper dive flap");
    check(roleOfName("Dauntless:balfeklap_alul") == Role::kSplitLower, "SBD lower dive flap");
    check(roleOfName("Dauntless:kozepfeklap") == Role::kSplitLower, "SBD middle flap");
    check(roleOfName("zero:Flap_L") == Role::kFlap && roleOfName("wildcat:flap_r") == Role::kFlap, "landing flaps");
    check(roleOfName("D3A:divebrake_l") == Role::kDiveLower, "Val dive brake");
    check(roleOfName("zero:balszarny letorik") == Role::kNone && roleOfName("zero:jobbcsuro") == Role::kNone && roleOfName("rudder") == Role::kNone, "other parts");
    check(way(Role::kDiveUpper) > 0.0f && way(Role::kFlap) < 0.0f && way(Role::kSplitLower) < 0.0f, "ways");

    // 2. a sortie, 0.05 s pictures
    float flap = 0.0f, dive = 0.0f, most = 0.0f, onWheels = 1e9f, flying = 0.0f;
    float firstFull = -1.0f, landingStart = -1.0f;
    bool fastest = false, cruiseClean = true, diveOnlyInDive = true, diveOpen = false, deckTakeoff = false, gearUpClean = true;
    for (float t = 0.0f; t < 400.0f; t += 0.05f) {
        Inputs in;
        float gear = 1.0f, brake = 0.0f;
        bool landing = false;
        if (t < 10.0f) in.phase = Phase::kParked;
        else if (t < 20.0f) in.phase = Phase::kReadyToFly;                  // on the catapult / deck run
        else if (t < 380.0f) in.phase = Phase::kFlying;
        else in.phase = Phase::kReadyToFly;                                  // trapped, rolling out
        if (in.phase == Phase::kFlying) {
            if (t < 30.0f) gear = 1.0f; else if (t < 34.0f) gear = 1.0f - (t - 30.0f) / 4.0f;   // gear up after the climb-out
            else if (t < 340.0f) gear = 0.0f; else gear = std::min(1.0f, (t - 340.0f) / 4.0f); // down for the approach
            if (t > 200.0f && t < 230.0f) brake = 0.5f;                      // the dive
            landing = t >= 340.0f;
            if (t > 350.0f) brake = 0.3f;                                    // the air brake on the approach: no dive brakes with the gear down
        }
        in.nose = t > 200.0f && t < 232.0f ? -60.0f * kDegree : 0.0f; in.diveNow = dive;
        in.gear = gear; in.airBrake = brake; in.landing = landing || flying > 60.0f; in.secondsOnWheels = onWheels;
        if (in.phase == Phase::kFlying) { flying += 0.05f; onWheels = 0.0f; } else { if (flying > 0.0f) onWheels = 0.0f; flying = 0.0f; onWheels += 0.05f; }
        const Wanted w = want(in, flap);
        flap = move(flap, w.flap, 0.05f);
        dive = move(dive, w.dive, 0.05f);
        for (Role r : {Role::kFlap, Role::kSplitLower, Role::kDiveUpper, Role::kDiveLower}) most = std::max(most, angle(r, flap, dive));
        if (t > 60.0f && t < 190.0f && (flap > 0.0f || dive > 0.0f)) cruiseClean = false;
        if (in.phase == Phase::kFlying && gear <= 0.0f && brake <= 0.0f && t > 60.0f && flap > 0.0f) gearUpClean = false;
        if (dive > 0.0f && !(t > 200.0f && t < 235.0f)) diveOnlyInDive = false;
        static float lastFlap = 0.0f, lastDive = 0.0f;
        if (std::fabs(flap - lastFlap) > 0.05f / 2.0f + 1e-5f || std::fabs(dive - lastDive) > 0.05f / 2.0f + 1e-5f) fastest = true;
        lastFlap = flap; lastDive = dive;
        if (t > 210.0f && t < 230.0f && dive >= 1.0f) diveOpen = true;
        if (t > 15.0f && t < 20.0f && std::fabs(flap - kTakeoffShare) < 1e-4f) deckTakeoff = true;
        if (t >= 340.0f && landingStart < 0.0f) landingStart = t;
        if (landingStart > 0.0f && firstFull < 0.0f && flap >= 1.0f) firstFull = t;
        if (t > 9.0f && t < 10.0f) check(flap == 0.0f, "parked: flaps up");
    }
    check(!fastest, "no part travels its range in under 2 s");
    check(deckTakeoff, "take-off flaps on deck");
    check(cruiseClean, "cruise: flaps and dive brakes up");
    check(gearUpClean, "gear up: flaps up");
    check(diveOpen, "dive brakes open in the dive");
    check(diveOnlyInDive, "dive brakes only in the dive");
    const float travelTime = firstFull - landingStart;
    check(firstFull > 0.0f && travelTime >= 2.0f && travelTime <= 8.0f, "landing flaps reach full in 2..4 s after the gear starts down");
    check(most <= kMostAngle + 1e-5f && most >= 40.0f * kDegree, "angles within 40..60 degrees");

    // 2b. the same sortie with fixed wheels (a Val): the lever is out for 14 s after the start and on the approach, the brake lever is also pulled in a
    // climb (nose +65) and to keep the formation (level); the flaps must be in after the climb-out although it has flown for more than a minute
    flap = dive = 0.0f; flying = 0.0f; onWheels = 1e9f;
    bool offDeck = true, clean = true, levelShut = true, open = false, shutAfter = true, full = false;
    for (float t = 0.0f; t < 380.0f; t += 0.05f) {
        Inputs in;
        in.phase = t < 10.0f ? Phase::kReadyToFly : Phase::kFlying;
        in.gearFolds = false; in.hasWheels = true;
        in.gearLever = t < 24.0f || t > 340.0f;
        in.landing = flying > 60.0f;
        in.airBrake = (t > 40.0f && t < 60.0f) || (t > 100.0f && t < 120.0f) || (t > 200.0f && t < 230.0f) ? 0.5f : 0.0f;
        in.nose = (t > 40.0f && t < 60.0f ? 65.0f : t > 200.0f && t < 226.0f ? -60.0f : 0.0f) * kDegree; in.diveNow = dive;
        if (in.phase == Phase::kFlying) { flying += 0.05f; onWheels = 0.0f; } else onWheels += 0.05f;
        in.secondsOnWheels = onWheels;
        const Wanted w = want(in, flap);
        flap = move(flap, w.flap, 0.05f); dive = move(dive, w.dive, 0.05f);
        if (t > 5.0f && t < 23.0f && std::fabs(flap - kTakeoffShare) > 1e-4f) offDeck = false;
        if (t > 30.0f && t < 339.0f && flap > 0.0f) clean = false;
        if (t < 199.0f && dive > 0.0f) levelShut = false;
        if (t > 210.0f && t < 225.0f && dive >= 1.0f) open = true;
        if (t > 230.0f && dive > 0.0f) shutAfter = false;                    // pulled out at 226 s with the lever still on
        if (t > 350.0f && flap >= 1.0f) full = true;
    }
    check(offDeck, "fixed wheels: take-off flaps on deck and in the first seconds in the air");
    check(clean, "fixed wheels: flaps in from the climb-out to the approach");
    check(full, "fixed wheels: landing flaps on the approach");
    check(levelShut, "dive brakes shut in level flight and in a climb");
    check(open && shutAfter, "dive brakes open in the dive, shut after the pull-out");

    // 2c. a bombing dive: the computer pilot does not touch the lever until the pull-out, the panels are out all the same, open once and shut once;
    // the player's panels wait for his lever; a shallow descent (-20) opens nothing
    for (const bool player : {false, true}) {
        dive = 0.0f;
        bool wantedBefore = false, openInDive = false, openElsewhere = false, shallow = false;
        int openings = 0;
        for (float t = 0.0f; t < 90.0f; t += 0.05f) {
            Inputs in;
            in.phase = Phase::kFlying; in.playerSteers = player;
            const float down = t < 20.0f ? -20.0f : t < 30.0f ? 0.0f : t < 34.0f ? (t - 30.0f) * -15.0f : t < 55.0f ? -60.0f + 26.0f * std::sin(t) : t < 58.0f ? -20.0f : 10.0f;
            in.nose = down * kDegree; in.diveNow = dive; in.diveWanted = wantedBefore;
            const Wanted w = want(in, 0.0f);
            if (w.dive > 0.0f && !wantedBefore) ++openings;
            wantedBefore = w.dive > 0.0f;
            dive = move(dive, w.dive, 0.05f);
            if (t < 30.0f && dive > 0.0f) shallow = true;
            if (t > 38.0f && t < 55.0f && dive >= 1.0f) openInDive = true;
            if (t > 62.0f && dive > 0.0f) openElsewhere = true;
        }
        if (player) check(!openInDive && openings == 0, "the player's dive brakes wait for his lever");
        else check(openInDive && openings == 1 && !openElsewhere && !shallow, "the computer pilot's dive: panels out in the steep dive, once, shut after");
    }

    // 2d. an Avenger on deck: the wing (and the flap below it) is folded back until 14 s, spread at 16 s. The flap's x axis runs along the hinge;
    // folded, the wing's turn (90 degrees about a skew axis: x -> aft, y -> span, z -> down) has another axis along the span
    int axis = -2;
    float spreadFor = 0.0f;
    for (float t = 0.0f; t < 20.0f && axis == -2; t += 0.05f) {
        const float place = std::clamp((t - 14.0f) / 2.0f, 0.0f, 1.0f);
        const float turned = (1.0f - place) * 90.0f * kDegree, c = std::cos(turned), s = std::sin(turned);
        const bool spread = planted("folded_hinge") || wingsSpread(true, place);
        spreadFor = spread ? spreadFor + 0.05f : 0.0f;
        if (spreadFor >= kSpreadSeconds) axis = hingeAxis(std::fabs(c), std::fabs(s), 0.05f);
    }
    check(axis == 0, "the hinge is read off spread wings: the flap's x axis");
    check(wingsSpread(false, 0.0f), "wings that do not fold are spread");
    check(hingeAxis(0.6f, 0.6f, 0.5f) == -1, "no axis along the span: not a flap");

    // 3. flight: nothing changes without flaps (combat), landing flaps slow and lower the stall
    check(drag(0.0f) == 1.0f && stallScale(0.0f) == 1.0f && slowedSpeed(150.0f, 1e-4f, 0.0f, 0.05f) == 150.0f, "no flaps: flight unchanged");
    check(stallScale(1.0f) > 0.85f && stallScale(1.0f) < 0.95f, "stall -5..15 % at full flaps");
    check(drag(1.0f) > 1.2f && drag(1.0f) < 1.6f, "drag +20..60 % at full flaps");
    // a Hellcat-like class: top 105 m/s, thrust 8 m/s^2 -> dragPerSpeed 7.3e-4; approach at 40 m/s for 10 s, flaps only: loses a few m/s
    float v = 40.0f;
    for (int i = 0; i < 200; ++i) v = slowedSpeed(v, 8.0f / 105.0f / 105.0f, 1.0f, 0.05f);
    check(v < 40.0f && v > 34.0f, "approach: flap drag alone takes a few m/s in 10 s");
    std::printf("plane_flaps: most angle %.1f deg, landing travel %.2f s, stall x%.2f, drag x%.2f, 40 m/s -> %.1f m/s in 10 s\n",
                most / kDegree, travelTime, stallScale(1.0f), dragScale(1.0f), v);
    return g_failed ? 1 : 0;
}
