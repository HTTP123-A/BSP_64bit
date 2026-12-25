#include "../feature_bounds.h"
#include "../../own/ships/fire_team.h"
using namespace fire_team;

static Station plug(float z) {
    return {0,0,z,1,0,0,0,0,"ssssssssssssssssssssssssssssssss"};
}
static void cases() {
    check("nearest usable, tie and empty", [](bool bad) {
        Station plugs[] = {plug(0), plug(8), plug(8)};
        ClassTable c{};
        Lay l;
        if (plugFor(c, {}, nullptr, false, l) != -1) return false;
        c.stations = plugs;
        c.stationCount = 3;
        bool usable[] = {true,true,true};
        auto choose = [&]() { return plugFor(c, {0,1,20}, usable, false, l); };
        tuning().nearest = !bad;
        const int first = choose();
        tuning().nearest = true;
        usable[1] = false;
        return first == 1 && choose() == 2 && l.ok && nearValue(l.run, 9);
    });
    check("station index 63 and reach metres", [](bool bad) {
        Station plugs[65]{};
        bool usable[65]{};
        plugs[63] = plug(0);
        plugs[64] = plug(10);
        usable[63] = usable[64] = true;
        ClassTable c{};
        c.stations = plugs;
        c.stationCount = 65;
        Lay l;
        auto choose = [&](float z, bool far) { return plugFor(c, {0,1,z}, usable, far, l); };
        return choose(25, false) == 63 && choose(bad ? 25.f : 25.01f, false) == -1 &&
               choose(32, true) == 63 && choose(32.01f, true) == -1 && choose(missing, true) == -1;
    });
    check("half metre free runs and blocked paths", [](bool bad) {
        Station s = plug(0);
        s.free = "4000000000000000000000000000000A";
        if (freeRun(s, 0) != 2 || freeRun(s, 31) != 5) return false;
        s.free = bad ? "40000000000000000000000000000000" : "33333333333333333333333333333333";
        return !layFor(s, {0,1,12}).ok;
    });
    check("27 m run, riser budget and 2 m strips", [](bool bad) {
        for (float lip : {0.f, 3.f}) {
            Station s = plug(0);
            s.lip = lip;
            s.bow = .5f;
            Lay l = layFor(s, {lip,1,32});
            if (!l.ok || l.run != (lip ? 24.f : 27.f)) return false;
            P3 path[17]{};
            int n = hoseLine(s, l, path, bad ? 8 : 17);
            if (n < 2 || n > 17 || path[n-1].z != l.run || path[n-1].y != 1) return false;
            for (int i = 1; i < n; ++i) if (!(dist3(path[i-1], path[i]) <= 2)) return false;
            Strip out[16]{};
            if (strips(path, n, out, 16) != n-1 || strips(path, n, nullptr, 0)) return false;
        }
        return true;
    });
    check("spray limits after a blocked run", [](bool bad) {
        Station s = plug(0);
        s.free = "40000000000000000000000000000000";
        ClassTable c{};
        c.stations = &s;
        c.stationCount = 1;
        const bool usable = true;
        Lay l;
        auto choose = [&](float z, bool far) { return plugFor(c, {0,1,z}, &usable, far, l); };
        return choose(14, false) == 0 && l.reach == 12 && choose(14.01f, bad) == -1 &&
               choose(32, true) == 0 && l.reach == 30 && choose(32.01f, true) == -1;
    });
}
