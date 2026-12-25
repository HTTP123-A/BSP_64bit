#include "../feature_bounds.h"
#include "../../own/ai/tactics.h"
using namespace tactics;

static void cases() {
    Settings s;
    s.engageShare = s.reachSlack = 1;
    Group g;
    g.members.push_back({1, 0, kDestroyer});
    g.longRange = 1000;
    Contact nearShip{2, 1, kTransport, 10};
    Contact gun{3, 1, kBattleship, 600, 800, 1000};
    check("nearest instead of threat", [&](bool bad) {
        const std::vector<Contact> v{nearShip, gun};
        return (bad ? &v.front() : bestOf(g, v, s).contact) == &v.back();
    });
    check("range in metres", [&](bool bad) {
        Contact e = gun;
        e.z += bad ? 1.f : 0.f;
        return threatOf(g, e, s) > 0;
    });
    check("beyond both ranges", [&](bool bad) {
        Contact e = gun;
        e.z = bad ? 800.f : 801.f;
        return !bestOf(g, {e}, s).contact;
    });
    check("empty lookup", [&](bool bad) { return !find({gun}, bad ? 3 : 0); });
    check("empty group", [&](bool bad) { return !bestOf(bad ? g : Group{}, {gun}, s).contact; });
    for (int i = 0; i < 4; ++i) {
        const char* names[] = {"own side", "unseen", "dead", "NaN position"};
        check(names[i], [&](bool bad) {
            Contact e = gun;
            if (!bad) {
                if (i == 0) e.side = 0;
                if (i == 1) e.known = false;
                if (i == 2) e.health = 0;
                if (i == 3) e.x = missing;
            }
            return !bestOf(g, {e}, s).contact;
        });
    }
    check("attack grace seconds", [&](bool bad) {
        Pick p;
        const std::vector<Contact> enemies{nearShip, gun};
        decide(p, g, enemies, 2, true, 0, s);
        const auto early = decide(p, g, enemies, 2, true, bad ? 4.f : 3.99f, s);
        const auto due = decide(p, g, enemies, 2, true, 4, s);
        return early.action == kKeep && due.action == kSwitch && due.target == 3;
    });
    check("restore scripted target", [&](bool bad) {
        Pick p;
        p.plan.kind = kAttackPlan;
        p.plan.order = p.plan.target = p.scripted = 2;                       // the old form of decide() names every attack order 2
        p.chosen = 3;
        const auto d = decide(p, g, {nearShip}, bad ? 4 : 3, true, 10, s);
        return d.action == kRestore && d.target == 2;
    });
}
