// airgroup_test.cpp - offline test of the carrier air group presets (own/planes/airgroup.h). No game, no install.
//   airgroup_test [plant]      exit 0 = every check holds; a plant breaks one rule in airgroup.h on purpose and must exit 1
//   A1 squadrons: planes per squadron never above the game's 5 nor the planes the base may have outside (MaxInAirPlanes)  plant: squad
//   A2 hangar: a preset keeps the mission's total, leaves absent roles absent, every present role >= 1 squadron, recon untouched
//   A3 rearm: changes in battle cost time (torpedo <-> bomb 135 s, bombs 60 s, fighter 30 s, class 45 s, +6 s a plane), one crew in
//      a row, free in the setup phase                                                                                    plant: instant
//   A4 launch all: fighters first, the strike that suits the target, torpedo planes last, wrong loadouts stay       plant: order
//   A5 profile: presets kept per carrier class, written and read back                                                  plant: shared
//   A6 defaults: every carrier class of the game has a family, shares add up to 100, loadout wishes pick the right index  plant: nodefault
//   A7 names: loadout labels
//   A8 carrier types: a carrier's preset never grows nor launches a land plane (B-17, B-25, Betty, P-38 ...); an airfield flies carrier
//      types too; the tables' flag is corrected by history (Ki-44, A-20, N1K2-J land; F-14 carrier)                       plant: landok
//   A9 deck: a preset's squadrons are what it says and none loses its planes to the next one: planSlots' orders, filled in by the game's
//      own FillSlot (6C0F00, written down below), stand as ordered on every carrier; what does not fit stays an empty slot       plant: overfill
//   A10 panel: a line wider than its box is drawn smaller until it fits (every width up to the smallest scale; the real lines of every
//      language: tools/airgroup/panel_width.py)                                                                             plant: noscale
#define _CRT_SECURE_NO_WARNINGS
#define AIRGROUP_PLANTS
#include "../../own/planes/airgroup.h"
#include <cstdio>
#include <cstring>
#include <string>

static const char* g_plant = "";
namespace airgroup { bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; } }
#include "../test_fail.h"
static void same(const char* what, int got, int want) { if (got != want) fail(what, "got " + std::to_string(got) + ", want " + std::to_string(want)); }
static void sameF(const char* what, float got, float want) { if (std::fabs(got - want) > 0.01f) fail(what, "got " + std::to_string(got) + ", want " + std::to_string(want)); }
using namespace airgroup;

static void squads() {
    for (int most = 1; most <= 20; ++most)
        for (int want = -2; want <= 12; ++want) {
            const int s = clampSquad(want, most);
            if (s < 1 || s > std::min(5, most)) { fail("A1 clamp", std::to_string(want) + " in " + std::to_string(most) + " -> " + std::to_string(s)); return; }
        }
    for (const CarrierRow& c : kCarriers)                                       // every preset of every carrier, a small base (4 outside at once)
        for (int i = 1; i <= kPresets; ++i)
            for (int r = 0; r < kRoles; ++r)
                if (squadFor(defaultPreset(c.cls, i), r, 5, 4) > 4) { fail("A1 preset squadron above MaxInAirPlanes", c.name); return; }
    Preset big = defaultPreset(2, 2); big.squad[0] = 9;                          // a profile asking 9: still 5 at most
    if (squadFor(big, kFighter, 5, 12) != 5) fail("A1 profile squadron 9 not cut to 5");
}

static void hangar() {
    const StockIn in[] = {{101, kFighter, 27}, {108, kBomber, 37}, {112, kTorpedo, 15}, {999, kOther, 2}};   // Yorktown 6.1942 + 2 recon
    int out[4];
    const Preset def = defaultPreset(2, 2);
    compose(in, 4, def.share, def.squad, out);
    same("A2 total kept", out[0] + out[1] + out[2], 79);
    same("A2 recon untouched", out[3], 2);
    same("A2 defensive fighters (55 %)", out[0], 43);
    const Preset bal = defaultPreset(2, 1);
    compose(in, 4, bal.share, bal.squad, out);
    same("A2 balanced = history F4F", out[0], 27);
    same("A2 balanced = history SBD", out[1], 37);
    const StockIn cvl[] = {{150, kFighter, 16}, {158, kBomber, 4}};             // a CVL family has 0 % bombers: the mission's bombers keep one squadron
    const Preset s = defaultPreset(300, 2);
    compose(cvl, 2, s.share, s.squad, out);
    same("A2 CVL total", out[0] + out[1], 20);
    if (out[1] < 3) fail("A2 a present role keeps a squadron", std::to_string(out[1]));
    const StockIn two[] = {{150, kFighter, 10}, {350, kFighter, 10}, {162, kTorpedo, 20}};   // two fighter classes share their role's planes
    const Preset st = defaultPreset(257, 3);
    compose(two, 3, st.share, st.squad, out);
    same("A2 total with two fighter classes", out[0] + out[1] + out[2], 40);
    if (out[0] != out[1]) fail("A2 fighter classes split as the mission had them");
    if (out[2] <= 20) fail("A2 strike gives the torpedo planes more", std::to_string(out[2]));
}

static void rearm() {
    sameF("A3 torpedo -> bomb (B5N)", rearmSeconds({162, 1, 3}, {162, 2, 3}, 1.0f), 135.0f);
    sameF("A3 bomb -> bomb (SBD)", rearmSeconds({108, 1, 3}, {108, 2, 3}, 1.0f), 60.0f);
    sameF("A3 fighter bombs (F4F)", rearmSeconds({101, 0, 4}, {101, 1, 4}, 1.0f), 30.0f);
    sameF("A3 another class", rearmSeconds({101, 0, 4}, {108, 1, 3}, 1.0f), 45.0f);
    sameF("A3 two planes more", rearmSeconds({108, 1, 3}, {108, 1, 5}, 1.0f), 12.0f);
    sameF("A3 half scale", rearmSeconds({162, 1, 3}, {162, 2, 3}, 0.5f), 67.5f);
    sameF("A3 scale 0 = instant", rearmSeconds({162, 1, 3}, {162, 2, 3}, 0.0f), 0.0f);
    float crew = 0.0f;
    sameF("A3 first job", schedule(crew, 10.0f, rearmSeconds({162, 1, 3}, {162, 2, 3}, 1.0f)), 145.0f);
    sameF("A3 second job waits for the crew", schedule(crew, 20.0f, rearmSeconds({158, 1, 3}, {150, 0, 3}, 1.0f)), 190.0f);
    if (!isSetup(false, 30.0f, 90.0f) || isSetup(true, 30.0f, 90.0f) || isSetup(false, 95.0f, 90.0f)) fail("A3 setup phase");
}

static void launches() {
    SlotView s[5];
    s[0] = {kTorpedo, kTorpedoW, true}; s[1] = {kFighter, kGunsW, true}; s[2] = {kBomber, kBombW, true}; s[3] = {kFighter, kGunsW, true}; s[4] = {kOther, kGunsW, true};
    Launch L = launchOrder(s, 5, kShipTarget, false);
    const int want[] = {1, 3, 2, 0, 4};
    same("A4 ship: count", L.count, 5);
    for (int i = 0; i < 5 && i < L.count; ++i) same("A4 ship: order", L.order[i].slot, want[i]);
    same("A4 fighters fly CAP", L.order[0].cmd, 1);
    same("A4 strike attacks", L.order[2].cmd, 3);
    L = launchOrder(s, 5, kLandTarget, false);
    same("A4 land: torpedo stays", L.count, 4);
    same("A4 land: wrong loadout counted", L.wrongLoadout, 1);
    L = launchOrder(s, 5, kNoTarget, false);
    same("A4 no target: fighters + recon", L.count, 3);
    L = launchOrder(s, 5, kShipTarget, true);
    same("A4 strike preset: first fighter escorts", L.order[0].cmd, 3);
    same("A4 strike preset: second fighter CAP", L.order[1].cmd, 1);
    SlotView sub[2] = {{kBomber, kBombW, true}, {kTorpedo, kDepthW, true}};
    L = launchOrder(sub, 2, kSubTarget, false);
    same("A4 submarine: depth charges first", L.count > 0 ? L.order[0].slot : -1, 1);
    SlotView held[2] = {{kFighter, kGunsW, false}, {kFighter, kGunsW, true}};
    L = launchOrder(held, 2, kNoTarget, false);
    same("A4 a slot not ready is left", L.count, 1);
}

static void profiles() {
    Profile p;
    profileOf(p, 50).chosen = 2;
    CarrierProfile& z = profileOf(p, 257);
    z.chosen = 3;
    z.preset[2].share[0] = 11; z.preset[2].squad[1] = 4; z.preset[2].want[2] = kHeavyBomb;
    std::snprintf(z.preset[2].name, sizeof z.preset[2].name, "Coral Sea");
    Profile q;
    parse(q, format(p));
    same("A5 Akagi chosen", profileOf(q, 50).chosen, 2);
    same("A5 Zuikaku chosen", profileOf(q, 257).chosen, 3);
    same("A5 Zuikaku strike fighters", profileOf(q, 257).preset[2].share[0], 11);
    same("A5 Zuikaku strike bombers per squadron", profileOf(q, 257).preset[2].squad[1], 4);
    same("A5 Zuikaku torpedo planes want", profileOf(q, 257).preset[2].want[2], kHeavyBomb);
    if (std::strcmp(profileOf(q, 257).preset[2].name, "Coral Sea") != 0) fail("A5 preset name");
    same("A5 Akagi strike untouched", profileOf(q, 50).preset[2].share[0], defaultPreset(50, 3).share[0]);
    same("A5 a new class starts at preset 1", profileOf(q, 2).chosen, 1);
    Profile bad;
    parse(bad, "[carrier 2]\r\nchosen=9\r\np1=x;500,0,0;99,0,0;77,0,0\r\n");
    same("A5 chosen clamped", profileOf(bad, 2).chosen, 3);
    same("A5 squad clamped", profileOf(bad, 2).preset[0].squad[0], 5);
}

static void defaults() {
    for (const CarrierRow& c : kCarriers) if (!familyOf(c.cls)) fail("A6 carrier without defaults", c.name);
    for (const Family& f : kFamilies)
        for (int i = 0; i < kPresets; ++i) {
            const int sum = f.share[i][0] + f.share[i][1] + f.share[i][2];
            if (sum < 99 || sum > 101) fail("A6 shares", std::string(f.key) + " " + std::to_string(sum));
        }
    same("A6 Avenger prefers torpedo", pickLoadout(113, kTorpedoWant), 1);
    same("A6 Kate heavy bomb", pickLoadout(162, kHeavyBomb), 2);
    same("A6 Corsair rockets", pickLoadout(102, kRocketWant), 1);
    same("A6 Zero: no rockets -> bombs", pickLoadout(150, kRocketWant), 1);
    same("A6 Wildcat guns only", pickLoadout(101, kGuns), 0);
    same("A6 Dauntless heavy = 1000 lb", pickLoadout(108, kHeavyBomb), 1);
    same("A6 Dauntless light = 2 x 450 lb", pickLoadout(108, kLightBomb), 2);
    same("A6 a bomber never gets guns only", pickLoadout(108, kGuns), -1);
    same("A6 Devastator has no bombs: keep", pickLoadout(112, kHeavyBomb), -1);
}

static void names() {
    if (std::strcmp(labelOf(162, 1), "1 x Type 91 torpedo") != 0) fail("A7 Kate torpedo", labelOf(162, 1));
    if (std::strcmp(labelOf(101, 0), "guns only") != 0) fail("A7 guns only", labelOf(101, 0));
    if (std::strcmp(labelOf(102, 1), "8 x 5in HVAR rocket") != 0) fail("A7 Corsair", labelOf(102, 1));
    char b[96];
    const std::string line = text::inEnglish(slotLine(3, "D3A Val", 3, labelOf(158, 1), "ready"));
    if (line != std::string("3  D3A Val x3  ") + labelOf(158, 1) + "   ready" || line.find("500 kg") == std::string::npos) fail("A7 slot line", line.c_str());
    const std::string rearm = text::inEnglish(slotLine(3, "D3A Val", 3, labelOf(158, 1), "ready", "2:10"));
    if (rearm.find("rearm 2:10") == std::string::npos || rearm.find("ready") != std::string::npos) fail("A7 slot line, rearm", rearm.c_str());
    clock(b, sizeof b, 72.2f);
    if (std::strcmp(b, "1:13") != 0) fail("A7 clock", b);
}

static void carrierTypes() {
    if (carrierCapable(116) || carrierCapable(118) || carrierCapable(167) || carrierCapable(104)) fail("A8 a land plane counts as a carrier type");
    if (carrierCapable(907) || carrierCapable(912) || carrierCapable(329) || carrierCapable(183) || carrierCapable(151)) fail("A8 LAND_ONLY not applied");
    if (!carrierCapable(312) || !carrierCapable(326) || !carrierCapable(322)) fail("A8 a what-if carrier type (A8M / N1K2 / A7M, owner 23.12) is missing");
    if (!carrierCapable(1025) || !carrierCapable(108) || !carrierCapable(162)) fail("A8 a carrier type is missing");
    same("A8 B-17 on a carrier is not a bomber of the preset", baseRole(116, true), kOther);
    same("A8 SBD at an airfield is a bomber", baseRole(108, false), kBomber);
    same("A8 B-25 at an airfield is a bomber", baseRole(118, false), roleOf(118));
    const StockIn in[] = {{150, kOther, 18}, {158, kOther, 4}, {118, kOther, 16}};    // a carrier with Doolittle's B-25s
    StockIn ship[3], field[3];
    for (int i = 0; i < 3; ++i) { ship[i] = in[i]; ship[i].role = baseRole(in[i].cls, true); field[i] = in[i]; field[i].role = baseRole(in[i].cls, false); }
    int out[3];
    const Preset strike = defaultPreset(2, 3);
    compose(ship, 3, strike.share, strike.squad, out);
    same("A8 the B-25s are not grown on a carrier", out[2], 16);
    same("A8 carrier total of its own types kept", out[0] + out[1], 22);
    const int left[] = {18, 4, 16};
    same("A8 a carrier's bomber slot gets the D3A", pickSlotClass(ship, left, 3, kBomber, true), 1);
    same("A8 an airfield's bomber slot may get the B-25", pickSlotClass(field, left, 3, kBomber, false), 2);
}

// the game's FillSlot 6C0F00 on slots that are all free: never more planes than the hangar and the deck have, but it takes them from the
// other slots, the last one first: first those of the same class, then any
struct DeckSlot { int item = -1, planes = 0; };
static void stockFill(DeckSlot* slot, int slots, const int* hangar, int mostOutside, int s, int item, int planes) {
    const auto take = [&](bool sameClass, int have) {
        for (int i = slots - 1; i >= 0 && have < planes; --i) {
            if (i == s || (sameClass && slot[i].item != item)) continue;
            const int t = std::min(slot[i].planes, planes - have);
            slot[i].planes -= t; have += t;
        }
    };
    planes = std::min({planes, hangar[item], mostOutside});
    int ofClass = 0, outside = 0;
    for (int i = 0; i < slots; ++i) { if (slot[i].item == item && i != s) ofClass += slot[i].planes; if (i != s) outside += slot[i].planes; }
    take(true, hangar[item] - ofClass);
    outside = 0;
    for (int i = 0; i < slots; ++i) if (i != s) outside += slot[i].planes;
    take(false, mostOutside - outside);
    slot[s] = {item, planes};
}
static std::string deckOf(const DeckSlot* slot, int slots) {
    std::string t;
    for (int i = 0; i < slots; ++i) t += (i ? " " : "") + (slot[i].item < 0 ? std::string("-") : std::to_string(slot[i].item) + "x" + std::to_string(slot[i].planes));
    return t;
}
static std::string deckAfter(const StockIn* in, int n, const Preset& p, int missionLimit, int missionSquad, int slots, int mostOutside, std::string* wrong) {
    int left[8] = {}, limit[8] = {};
    for (int i = 0; i < n; ++i) { left[i] = in[i].count; limit[i] = squadFor(p, in[i].role, missionLimit, mostOutside); }
    SlotPlan plan[32];
    const int count = planSlots(in, left, n, limit, p, missionSquad, slots, mostOutside, plan);
    DeckSlot slot[32];
    for (int k = 0; k < count; ++k) stockFill(slot, slots, left, mostOutside, k, plan[k].item, plan[k].planes);
    int sum = 0;
    for (int k = 0; k < count; ++k) {
        sum += slot[k].planes;
        const int role = in[plan[k].item].role;
        if (slot[k].planes <= 0) *wrong = "a squadron without planes (x0)";
        else if (slot[k].planes != plan[k].planes) *wrong = "another squadron took its planes";
        else if (p.squad[role] > 0 && slot[k].planes != limit[plan[k].item]) {        // smaller than the preset says: only when the hangar has no more
            int ofClass = 0;
            for (int j = 0; j < count; ++j) if (slot[j].item == slot[k].item) ofClass += slot[j].planes;
            if (ofClass != left[plan[k].item]) *wrong = "a squadron smaller than the preset says";
        }
    }
    if (sum > mostOutside) *wrong = "more planes outside than the base may have";
    if (count == 0 && slots > 0 && mostOutside >= 7) *wrong = "nothing on deck";
    return deckOf(slot, slots);
}
static void deck() {
    const StockIn kaga[] = {{150, kFighter, 18}, {158, kBomber, 27}, {162, kTorpedo, 27}};       // JM07: 4 slots, SquadLimit 5, 12 outside
    std::string wrong;
    const auto is = [&](const char* what, const std::string& got, const char* want) { if (got != want) fail(what, "got " + got + ", want " + want); };
    is("A9 Kaga balanced", deckAfter(kaga, 3, defaultPreset(51, 1), 5, 3, 4, 12, &wrong), "0x3 1x3 1x3 2x3");
    is("A9 Kaga defensive: 5, 3, 3, the fourth slot empty", deckAfter(kaga, 3, defaultPreset(51, 2), 5, 3, 4, 12, &wrong), "0x5 1x3 2x3 -");
    is("A9 Kaga strike: 3, 5, 4, the fourth slot empty", deckAfter(kaga, 3, defaultPreset(51, 3), 5, 3, 4, 12, &wrong), "0x3 1x5 2x4 -");
    if (!wrong.empty()) fail("A9 Kaga", wrong);
    for (const CarrierRow& c : kCarriers)
        for (int number = 1; number <= kPresets; ++number)
            for (int slots = 1; slots <= 6; ++slots)
                for (int most = 3; most <= 24; ++most)
                    for (int limit = 1; limit <= 7; ++limit)
                        for (int hangar = 0; hangar < 4; ++hangar) {
                            StockIn in[] = {{150, kFighter, 18}, {158, kBomber, 27}, {162, kTorpedo, 27}, {101, kFighter, 9}};
                            if (hangar == 1) { in[0].count = 4; in[1].count = 2; in[2].count = 1; in[3].count = 0; }         // nearly empty
                            if (hangar == 2) { in[1].count = 0; in[2].count = 6; }                                          // no bombers
                            if (hangar == 3) in[0].count = in[3].count = 7;                                                  // two fighter classes
                            wrong.clear();
                            const std::string got = deckAfter(in, 4, defaultPreset(c.cls, number), limit, std::min(3, limit), slots, most, &wrong);
                            if (wrong.empty()) continue;
                            fail("A9 deck", std::string(c.name) + " preset " + std::to_string(number) + ", " + std::to_string(slots) + " slots, " + std::to_string(most)
                                 + " outside, limit " + std::to_string(limit) + ": " + got + ": " + wrong);
                            return;
                        }
}

static void panelLine() {
    for (float room = 300.0f; room <= 900.0f; room += 7.0f)
        for (float widest = 0.0f; widest <= room / kLeastTextScale; widest += 1.0f) {
            const float s = textScale(widest, room);
            if (widest * s > room + 0.01f || s > 1.0f || (widest <= room && s != 1.0f)) { fail("A10 line", std::to_string(widest) + " in " + std::to_string(room) + " -> " + std::to_string(s)); return; }
        }
}

int main(int argc, char** argv) {
    if (argc > 1) g_plant = argv[1];
    squads(); hangar(); rearm(); launches(); profiles(); defaults(); names(); carrierTypes(); deck(); panelLine();
    if (g_fail) { std::printf("airgroup: %d checks failed%s%s\n", g_fail, *g_plant ? " with plant " : "", g_plant); return 1; }
    std::printf("airgroup: A1-A10 hold (%zu carriers, %zu planes, %zu loadouts)\n", std::size(kCarriers), std::size(kPlanes), std::size(kLoadouts));
    return 0;
}
