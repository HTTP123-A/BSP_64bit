// aa_layers_test.cpp - the rules of own/weapons/aa/aa_layers.h and the class table of aa_layers_shots.h. argv[1] = a planted fault (run.py --plant):
// the test must then fail.
#include "../../own/weapons/aa/aa_layers_shots.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>
using namespace aa_layers;
static const char* g_plant = "";
static bool plant(const char* name) { return !std::strcmp(g_plant, name); }
static int g_bad = 0;
static void hold(bool ok, const char* what, float a = 0, float b = 0) { if (!ok) { ++g_bad; std::printf("FAIL %s (%g, %g)\n", what, a, b); } }

struct Shot { float range, lifeTime; };                                      // the two fields of a class the rules read
struct Gun { const char* name; int bullet; float speed, life, ceiling; };
static const Gun kGuns[] = {{"5in/38", 44, 800, 3.526f, 3500}, {"Type 89 a", 39, 800, 2.868f, 2900}, {"Type 89 b", 49, 800, 2.868f, 2900}, {"Type 98", 14, 800, 3.681f, 3400}};

static float reach(float low, float ceiling, float height) {
    if (plant("low")) return ceiling;                                       // the old way out: a longer FlyTime for every target
    if (plant("jump")) return height > kLowHeight ? ceiling : low;
    return reachAgainst(low, ceiling, height);
}
static float strength(float d, float low, float ceiling) { if (plant("early") && d > low) return 1.0f - smooth((d - low) / (ceiling - low)); return plant("edge") ? (d <= ceiling ? 1.0f : 0.0f) : strengthAt(d, low, ceiling); }

int main(int n, char** a) {
    if (n > 1) g_plant = a[1];
    const Ceilings ceilings;
    static Shot shots[4], light{1147, 1.434f};
    for (int i = 0; i < 4; ++i) {
        const Gun& g = kGuns[i];
        shots[i] = {g.speed * g.life, g.life};
        remember(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&shots[i])), plant("number") && g.bullet == 49 ? 0.0f : ceilingOfBullet(ceilings, g.bullet), g.bullet == kVtBullet || plant("everybody"));
    }
    hold(ceilingOfBullet(ceilings, 40) == 0.0f && ceilingOfBullet(ceilings, 174) == 0.0f, "light guns and the Mk 45 have no ceiling");
    { Ceilings off; off.enabled = false; hold(ceilingOfBullet(off, 44) == 0.0f, "layers=0: none"); }
    for (int i = 0; i < 4; ++i) {
        const Gun& g = kGuns[i];
        const Shot& s = shots[i];
        const float low = s.range;
        hold(ceilingOf(&s) == g.ceiling, "the ceiling of the class", ceilingOf(&s), g.ceiling);
        // below 1200 m to the last bit the tables', at the ceiling height whole, never shrinking, no step larger than the height's own
        for (float h = -50; h <= kLowHeight; h += 10) hold(reach(low, g.ceiling, h) == low && reachOf(&s, h) == low && lifeOf(&s, h) == s.lifeTime, "low planes: today's reach and life", h);
        hold(reach(low, g.ceiling, kHighHeight) == g.ceiling && reach(low, g.ceiling, 9000) == g.ceiling, "high planes: the ceiling");
        for (float h = 0; h < 3000; h += 5) {
            const float step = reach(low, g.ceiling, h + 5) - reach(low, g.ceiling, h);
            hold(step >= 0 && step < 7.5f, "the reach grows smoothly", h, step);
        }
        // strength: whole up to today's reach, then down to nothing without an edge
        for (float d = 0; d <= low; d += 25) hold(strength(d, low, g.ceiling) == 1.0f, "whole strength inside today's reach", d);
        for (float part : {0.0f, 0.25f, 0.5f}) hold(strength(low + (g.ceiling - low) * part, low, g.ceiling) > 0.9999f, "whole over the first half of what it gains", part);
        hold(std::fabs(strength(low + (g.ceiling - low) * 0.75f, low, g.ceiling) - 0.5f) < 0.001f, "half gone at three quarters");
        hold(strength(g.ceiling, low, g.ceiling) < 1e-5f && strength(9000, low, g.ceiling) == 0.0f, "nothing at the ceiling");
        for (float d = low - 50; d < g.ceiling + 50; d += 5) {
            const float second = strength(d, low, g.ceiling) - strength(d + 40, low, g.ceiling);   // a bomber flies 40 m/s, at most straight away from the gun
            hold(second >= 0 && second < 0.3f, "no edge: less than 0.3 of the strength in a second", d, second);
        }
        // crew and shell agree: what the crew fires at, the shell reaches alive, at every height and distance; and it is gone soon after its reach
        for (float h = 100; h <= g.ceiling; h += 50) {
            hold(plant("shell") ? s.lifeTime * g.speed >= reachAgainst(low, g.ceiling, h) : outlivesItsWay(low, g.ceiling, h), "the shell lives all the way to its target", h);
            const float r = reachOf(&s, h);
            if (h > r) continue;
            for (float t = 0; t <= r / g.speed; t += 0.05f) {
                const float at = h * (t * g.speed / r);                     // straight way; gravity only bends it down later, it starts higher
                hold(t <= lifeOf(&s, at) + 1e-4f, "alive on the way", h, t);
            }
        }
        hold(strengthOf(&s, s.lifeTime, 2500) == 1.0f && strengthOf(&s, g.ceiling / g.speed, 2500) < 1e-5f, "a burst's strength by its age");
        // the list of targets: the game's rule (distance < reach) for low planes, the ceiling's for high ones; other categories and units are not touched
        const int unit = 0;
        float reaches[2] = {low, low};
        Listing l;
        l.unit = &unit; l.reach[0] = &reaches[0]; l.reach[1] = &reaches[1]; l.low[0] = l.low[1] = low; l.ceiling[0] = l.ceiling[1] = g.ceiling;
        // what the game then answers: nearer than the number that lies there
        const auto takes = [&](const void* who, int category, float d, float h) {
            if (plant("list")) reaches[category == 6] = g.ceiling; else l.ask(who, category, d, h);
            return category >= 5 && d < reaches[category - 5];
        };
        for (float h = 0; h <= kLowHeight; h += 50) for (float d = low - 200; d < g.ceiling + 200; d += 50)
            hold(takes(&unit, 5, d, h) == (d < low) && reaches[0] == low && reaches[1] == low, "against low planes nothing is written", h, d);
        for (float h = 1250; h <= 3500; h += 50) for (float d = low - 200; d < g.ceiling + 200; d += 25)
            hold(takes(&unit, 6, d, h) == (d < reachAgainst(low, g.ceiling, h)) && reaches[0] == low, "high planes to the reach at their height", h, d);
        hold(takes(&unit, 6, low + 100, 2500), "a high plane beyond the table");
        hold(!takes(&unit, 5, g.ceiling, 2500) && reaches[1] == low, "the next question finds the table's number");
        hold(takes(&unit, 6, low + 100, 2500), "again");
        if (!plant("left")) l.lower();
        hold(reaches[0] == low && reaches[1] == low, "after the tick the table's number", reaches[1]);
        hold(!takes(&l, 5, low + 100, 2500) && !takes(nullptr, 6, low + 100, 2500) && reaches[0] == low && reaches[1] == low, "other units");
        l.ask(&unit, 1, low + 100, 2500);
        hold(reaches[0] == low && reaches[1] == low, "other guns");
        l.ask(&unit, 5, low + 100, 2500);
        reaches[0] = 1.0f;                                                   // the last gun lost during the tick
        l.lower();
        hold(reaches[0] == 1.0f, "a rebuilt number stays");
    }
    // the fuze of the day: only US shells, only before 1944, only against high planes; it grows through 1943 without a step
    const auto ofDay = [](int date) { return plant("year") ? kTimeFuze : fuzeOfDay(date); };
    hold(ofDay(0) == kNoDateFuze && kTimeFuze < kNoDateFuze && kNoDateFuze < kVtFuze && ofDay(19440106) == kVtFuze && ofDay(19450407) == kVtFuze && ofDay(19420604) == kTimeFuze && ofDay(19411207) == kTimeFuze, "no VT before 1943, all of it from 1944");
    for (int m = 1; m <= 12; ++m) hold(ofDay(19430000 + m * 100 + 28) > ofDay(19430000 + m * 100 + 1) && ofDay(19430000 + m * 100 + 31) <= (m < 12 ? ofDay(19430001 + m * 100 + 100) : kVtFuze), "1943 grows", static_cast<float>(m));
    known().fuze = kTimeFuze;
    hold(std::fabs(strengthOf(&shots[0], 2.0f, 2500) - kTimeFuze) < 1e-6f && strengthOf(&shots[0], 2.0f, 1200) == 1.0f, "a US shell of 1942: weaker against high planes, today's against low ones");
    hold(strengthOf(&shots[1], 2.0f, 2500) == 1.0f && strengthOf(&shots[3], 2.0f, 2500) == 1.0f, "Japanese shells never change");
    for (float h = 1000; h < 2200; h += 5) hold(std::fabs(fuzeAgainst(kTimeFuze, h) - fuzeAgainst(kTimeFuze, h + 5)) < 0.002f, "the fuze blends in", h);
    known().fuze = 1.0f;
    // a class without a ceiling: the tables', also when it lies where a heavy one was
    hold(ceilingOf(&light) == light.range && reachOf(&light, 3000) == light.range && lifeOf(&light, 3000) == light.lifeTime && strengthOf(&light, 1.0f, 3000) == 1.0f, "light guns stay");
    if (!plant("stale")) remember(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&shots[0])), 0.0f);
    hold(reachOf(&shots[0], 3000) == shots[0].range, "a place used again keeps no ceiling");
    std::printf(g_bad ? "aa_layers: %d FAILED\n" : "aa_layers: all hold\n", g_bad);
    return g_bad ? 1 : 0;
}
