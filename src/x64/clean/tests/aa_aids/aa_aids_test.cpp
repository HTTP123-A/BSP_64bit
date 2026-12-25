// aa_aids_test.cpp - the rules of own/menu/aids/aa_aids.h and the size rule of far_marks_packet.h. "aa_aids_test PLANT" runs with one rule broken: must fail.
#include "../../own/menu/aids/aa_aids.h"
#include "../../../renderer/src/host_dx11/far_marks_packet.h"
#include <cstdio>
#include <cstring>
#include <string>
using namespace aa_aids;
static int failed = 0;
static const char* plant = "";
static bool is(const char* name) { return !std::strcmp(plant, name); }
static void check(bool ok, const char* what) { if (!ok) { ++failed; std::printf("FAIL %s\n", what); } }
static std::string altitude(float machine, float perKm, bool feet) { char t[24]; altitudeText(t, sizeof t, is("machine") ? machine * 0.5f : machine, perKm, feet); return t; }

int main(int argc, char** argv) {
    if (argc > 1) plant = argv[1];
    // ---- shown altitude
    check(altitude(1300, 500, false) == "2600 m", "1300 m of the machine are shown as 2600 m");
    check(altitude(2250, 500, false) == "4500 m", "2250 -> 4500 m");
    check(altitude(2250, 500, true) == "14800 ft", "4500 m = 14764 ft -> 14800 ft");
    check(altitude(2250, 1000, false) == "2250 m", "a game without a scale shows the machine's metres");
    check(altitude(-3, 500, false) == "0 m", "never below the sea");
    check(altitude(2252, 500, false) == altitude(2259, 500, false), "a few metres do not change the number");
    // ---- colours: apart by brightness alone
    { const Rgb out = is("colour") ? Rgb{0.95f, 0.88f, 0.5f} : kOutOfReach; check(brightness(kInReach) > 2.0f * brightness(out), "in reach is more than twice as bright as out of reach"); }
    // ---- the plane aimed at
    const auto aim = [&](std::vector<Candidate> all, std::uint32_t before) { if (is("plane_only")) for (auto& c : all) c.lead = c.plane; return aimedAt(all, is("sticky") ? 0 : before); };
    check(aim({{1, 0.20f, 0.25f, false}, {2, 0.05f, 0.10f, false}}, 0) == 2, "the nearest to the middle");
    check(aim({{1, 0.20f, 0.02f, false}, {2, 0.15f, 0.18f, false}}, 0) == 1, "whoever aims at the lead mark aims at its plane");
    check(aim({{1, 0.10f, 0.12f, false}, {2, 0.08f, 0.09f, false}}, 1) == 1, "the mark stays while another is only a little nearer");
    check(aim({{1, 0.20f, 0.20f, false}, {2, 0.05f, 0.05f, false}}, 1) == 2, "and goes when another is clearly nearer");
    check(aim({{1, 0.01f, 0.01f, false}, {2, 0.90f, 0.90f, true}}, 1) == 2, "the target of the player's order comes first");
    check(aim({{1, 0.50f, 0.60f, false}}, 1) == 0, "nothing near the middle: no mark");
    // ---- bursts
    { Puffs p; for (int i = 0; i < 200; ++i) p.add({float(i), 0, 0}, 10.0f + 0.01f * i, is("cap") ? 500 : 96);
      const auto& a = p.alive(12.0f, 4.0f); check(a.size() == 96 && a.front().at.x == 104.0f, "at most 96 at a time, the newest");
      check(p.alive(20.0f, 4.0f).empty(), "gone after their life"); p.add({1, 0, 0}, 2.0f, 96); check(p.alive(2.0f, 4.0f).size() == 1, "a new mission starts empty"); }
    { float jump = 0, before = puffShare(0.0f, 4.0f); for (float t = 0; t < 4.2f; t += 1 / 60.0f) { const float s = is("puff_ends") && t > 3 && t < 4 ? 1.0f : puffShare(t, 4.0f); jump = std::max(jump, before - s); before = s; }
      check(jump < 0.03f && puffShare(4.0f, 4.0f) == 0.0f && puffShare(1.0f, 4.0f) == 1.0f, "a burst fades without a jump"); }
    // ---- the size of the discs
    { const float least = 3.0f / 1080; float smallest = 1, jump = 0, before = -1;
      for (float body = 0; body < 20 * least; body += least / 50) {
          float disc = farmk::discShare(body, least); if (is("pop") && body > least) disc = 0; if (is("always")) disc = least;
          const float seen = std::max(disc, body); smallest = std::min(smallest, seen); if (before >= 0) jump = std::max(jump, std::fabs(disc - before)); before = disc; }
      check(smallest > 0.999f * least, "never smaller than the least size"); check(jump < 0.05f * least, "no jump between disc and model"); check(before == 0, "no disc when the model is large"); }
    // ---- a burst: soft smoke whose visible half is the least size at any age; it grows fainter, not smaller
    { const float least = 4.0f / 1080;
      for (float body = 0; body < 0.99f * least; body += least / 10) for (float share = 0.1f; share <= 1; share += 0.1f) {
          farmk::PuffDisc d = farmk::puffDisc(body, least, share); if (is("puff_shrinks")) d.across *= share; if (is("puff_black")) d.strength = 1;
          check(d.across * 0.5f > 0.999f * least, "a burst is never narrower than the least size"); check(d.strength <= 0.6001f && d.strength > 0, "never as dark as a plane"); }
      check(farmk::puffDisc(2.1f * least, least, 1).strength == 0, "the game's own puff alone when it is large"); }
    // ---- the warning
    const V own{1000, 0, 1000}; WarnRules rules; if (is("spam")) rules.together = 0;
    const auto group = [&](float z, float height) { std::vector<Found> g; for (int i = 0; i < 3; ++i) g.push_back({std::uint32_t(10 + i), {1000 + 900.0f * i, height, z}, {0, 0, -75}, i == 2}); return g; };
    { Warner w; int lines = 0; Report first;
      for (float t = 0; t < 300; t += 1) { const Report r = w.step(t, own, group(20000 - 75 * t, 1300), rules); if (r.any) { ++lines; if (lines == 1) first = r; } }
      check(lines == 1, "one line for an air group of three squadrons");
      check(first.bearing == (is("bearing") ? 180 : 0), "from the north: bearing 0"); check(first.minutes == (is("minutes") ? 8 : 4), "19 km at 75 m/s: 4 minutes");
      check(first.byRadar, "radar holds one of them: the radar tells it"); check(std::fabs(first.height - 1300) < 1, "its height"); }
    { Warner w; const Report r = w.step(0, own, {{1, {-9000, 800, 1000}, {60, 0, 0}, false}}, rules); check(r.any && r.bearing == 270 && !r.byRadar && r.minutes == 3, "from the west, seen by eye"); }
    { Warner w; check(!w.step(0, own, {{1, {1000, 800, 9000}, {0, 0, 75}, true}}, rules).any, "one that flies away is no warning");
      check(!w.step(1, own, {{1, {1000, 800, 9000}, {75, 0, 0}, true}}, rules).any, "nor one that passes by");
      check(w.step(2, own, {{1, {1000, 800, 9000}, {0, 0, -75}, true}}, rules).any, "until it turns this way"); }
    { Warner w; const Found a{1, {1000, 800, 9000}, {0, 0, -75}, true}, b{2, {-9000, 800, 1000}, {75, 0, 0}, true}; check(w.step(0, own, {a}, rules).any, "first group");
      check(!w.step(5, own, {a, b}, rules).any && w.step(16, own, {a, b}, rules).any, "another group, but not in the same breath"); check(!w.step(40, own, {a, b}, rules).any, "then quiet");
      check(w.step(is("mission") ? 41.0f : 1.0f, own, {a}, rules).any, "a new mission forgets"); }
    std::printf(failed ? "%d checks failed\n" : "aa_aids: all rules hold\n", failed);
    return failed ? 1 : 0;
}
