#include "../feature_bounds.h"
#include "../../own/ships/sinking.h"
using namespace sinking;

static void cases() {
    const Settings s{};
    const Hull hull{1000, 500, 100, 10, kDD};
    const float side[] = {-1, 1}, along[] = {0, 0};
    const float water[] = {missing, 250};
    check("empty zones", [&](bool bad) {
        return attitudeOf(hull, bad ? water : nullptr, bad ? side : nullptr,
                          bad ? along : nullptr, bad ? 2 : 0, s, true).water == 0;
    });
    check("NaN zone and final index", [&](bool bad) {
        return attitudeOf(hull, water, side, along, bad ? 1 : 2, s, true).share == .5f;
    });
    check("starboard list radians", [&](bool bad) {
        const float w[] = {0, 10000};
        const auto a = attitudeOf(hull, w, side, along, 2, s, !bad);
        return nearValue(a.list, -.95f * 35 * 3.14159265f / 180);
    });
    for (Kind kind : {static_cast<Kind>(-1), kKinds}) {
        check(kind < 0 ? "negative kind" : "kind past end", [&](bool bad) {
            Hull h = hull;
            h.kind = bad ? kCV : kind;
            return attitudeOf(h, water, side, along, 2, s, true).gm ==
                   attitudeOf(hull, water, side, along, 2, s, true).gm;
        });
    }
    const auto& k = s.kinds[kDD];
    Attitude a;
    a.share = k.leastShare;
    a.listRatio = .5f;
    check("minimum flood share", [&](bool bad) {
        auto b = a;
        if (!bad) b.share = std::nextafter(a.share, 0.f);
        return fateOf(b, k) == kEven;
    });
    check("half angle inclusive", [&](bool bad) {
        auto b = a;
        if (bad) b.listRatio = std::nextafter(.5f, 0.f);
        return fateOf(b, k) == kCapsize;
    });
    check("trim dominates list", [&](bool bad) {
        auto b = a;
        b.trimRatio = bad ? .5f : .51f;
        b.trim = -.05f;
        return fateOf(b, k) == kBowFirst;
    });
    check("counterflood room and opposite index", [&](bool bad) {
        float w[] = {0, 250};
        const auto c = damageControl(hull, w, side, along, 2, bad ? 10.f : 1.f, 1, 1, s);
        return c.into == 0 && c.from == 1 && w[0] == 1 && w[1] < 250;
    });
    check("invalid elapsed seconds", [&](bool bad) {
        float w[] = {0, 250};
        const auto c = damageControl(hull, w, side, along, 2, 10, 1, bad ? 1.f : missing, s);
        return c.into == -1 && c.from == -1 && w[1] == 250;
    });
}
