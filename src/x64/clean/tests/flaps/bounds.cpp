#include "../feature_bounds.h"
#include "../../own/planes/flap_rules.h"
using namespace plane_flaps;

// a plane in the air, its gear where the caller says
static Inputs flying(float gear, bool landing = false) { Inputs in; in.phase = Phase::kFlying; in.gear = gear; in.landing = landing; return in; }

static void cases() {
    check("flight gear and flap radians", [](bool bad) {
        for (float gear : {-1.f, 0.f, .5f, 1.f, 2.f}) {
            for (bool landing : {false, true}) {
                auto w = wanted(flying(gear, bad ? !landing : landing), 0);
                const float radians = (landing ? .78539816f : .26179939f) * std::clamp(gear, 0.f, 1.f);
                if (!nearValue(angleOf(Role::kFlap, w.flap, w.dive), radians) || w.dive) return false;
            }
        }
        return true;
    });
    check("park, rollout seconds and takeoff", [](bool bad) {
        auto ready = [](float t) {
            Inputs in; in.phase = Phase::kReadyToFly; in.gear = 1; in.airBrake = 1; in.secondsOnWheels = t;
            return wanted(in, 1);
        };
        return wanted({}, 1).flap == 0 && ready(3.999f).flap == 1 && !ready(0).dive &&
               nearValue(ready(bad ? 3.f : 4.f).flap, 1.f / 3);
    });
    check("no gear to fold: a float plane goes by the landing flag, fixed wheels by the pilot's lever", [](bool bad) {
        Inputs floats = flying(0, true); floats.gearFolds = floats.hasWheels = false;
        Inputs fixed = flying(0); fixed.gearFolds = false; fixed.gearLever = !bad;
        Inputs up = fixed; up.gearLever = false;
        return wanted(floats, 0).flap == 1 && wanted(fixed, 0).flap == kTakeoffShare && wanted(up, 0).flap == 0;
    });
    check("brake lever threshold in a dive with the gear up", [](bool bad) {
        auto dive = [](float gear, float lever, float nose) {
            Inputs in = flying(gear); in.airBrake = lever; in.nose = nose; in.playerSteers = true;
            return wanted(in, 0).dive;
        };
        const float down = kDiveNose - .01f;
        return !dive(.001f, 1, down) && !dive(0, missing, down) && !dive(0, .02f, down) && !dive(0, 1, kDiveNose) && !dive(0, 1, missing) &&
               dive(0, bad ? .02f : .021f, down) == 1;
    });
    check("the computer pilot's bombing dive ends at the pull-out", [](bool bad) {
        auto dive = [](float nose, bool wantedBefore, bool player) {
            Inputs in = flying(0); in.nose = nose; in.diveWanted = wantedBefore; in.playerSteers = player;
            return wanted(in, 0).dive;
        };
        return dive(kBombDiveNose - .01f, false, bad) == 1 && !dive(kBombDiveNose, false, false) && dive(kPullOutNose - .01f, true, false) == 1 &&
               !dive(kPullOutNose, true, false) && !dive(kBombDiveNose - .01f, true, true);
    });
    check("split brake direction and angle stops", [](bool bad) {
        return nearValue(angleOf(Role::kDiveUpper, 0, bad ? 0.f : 1.f), .87266463f) &&
               wayOf(Role::kDiveUpper) == 1 && wayOf(Role::kSplitLower) == -1 &&
               nearValue(angleOf(Role::kSplitLower, 1, 1), .87266463f) &&
               nearValue(angleOf(Role::kDiveLower, 0, 2), 1.04719755f) &&
               angleOf(Role::kFlap, -1, 0) == 0 && !angleOf(Role::kNone, 1, 1);
    });
    check("three seconds full travel", [](bool bad) {
        return travel(0, 1, bad ? 3.f : 1.5f) == .5f && travel(1, 0, 4) == 0 && travel(0, 1, -1) == 0;
    });
}
