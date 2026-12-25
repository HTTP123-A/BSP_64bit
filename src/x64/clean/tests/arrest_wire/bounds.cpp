#include "../feature_bounds.h"
#include "../../own/planes/arrest_core.h"
using namespace arrest;

static void cases() {
    const Settings s;
    check("wire indices and hook limits", [&](bool bad) {
        auto l = layoutFor(180, 40, s);
        if (l.n != 5 || l.n > kMostWires || layoutFor(missing, missing, s).n != 4) return false;
        const float z = l.z[4];
        auto caught = [&](float x, float h, float v, float a) {
            return wireCaught(l, s, {x,z-1,h}, {x,z,h}, v, a);
        };
        return caught(14, .5f, bad ? 7.f : 8.f, .866f) == 4 && caught(14.01f, 0, 9, 1) == -1 &&
               caught(0, .501f, 9, 1) == -1 && caught(0, 0, 9, .865f) == -1 &&
               wireCaught({}, s, {}, {0,1,0}, 10, 1) == -1;
    });
    check("run-out metres at deck speeds", [&](bool bad) {
        auto run = [&](float v, bool barrier) {
            Run r;
            engage(r, barrier ? 5 : 0, -20, 0, v, barrier, s);
            return r.R;
        };
        return run(10, false) == 35 && run(100, false) == 90 && run(10, true) == 8 &&
               run(100, true) == 30 && nearValue(run(bad ? 25.f : 50.f, false), 50.508077f);
    });
    check("cap in g, ramp and monotone payout", [&](bool bad) {
        for (bool barrier : {false, true}) {
            Run r;
            engage(r, barrier ? 5 : 1, 0, 0, 100, barrier, s);
            const float cap = (barrier ? 4.5f : 3.4f) * 9.81f;
            if (!nearValue(engineDecel(r, 100, 0, .1f, barrier, s), cap / 4) ||
                !nearValue(engineDecel(r, 100, bad ? 2.f : 3.f, .1f, barrier, s), cap)) return false;
            engineDecel(r, 100, missing, .1f, barrier, s);
            if (r.payout != 3 || !nearValue(r.peakG, cap / 9.81f)) return false;
        }
        return true;
    });
    check("last metre, stop, hold and retract", [&](bool bad) {
        Run r;
        engage(r, 0, 0, 0, 30, false, s);
        if (!nearValue(engineDecel(r, 1, 34.5f, .1f, false, s), 900.f/70)) return false;
        engineDecel(r, bad ? .61f : .6f, 35, .5f, false, s);
        if (r.phase != Phase::Held || r.decel != 3) return false;
        engineDecel(r, 0, 35, .5f, false, s);
        if (r.phase != Phase::Done || r.payout != 28 || r.decel) return false;
        engineDecel(r, 0, 35, 2, false, s);
        return atRest(r);
    });
}
