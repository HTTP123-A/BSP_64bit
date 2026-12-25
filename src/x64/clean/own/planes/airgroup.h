// airgroup.h - the rules of the carrier air group presets (MOD docs/proposals/airgroup_presets_1222.md): three presets per carrier class
// (composition of the hangar, planes per squadron, default loadout per role), the time a change costs in battle, the order of "launch all",
// the names of loadouts and the profile file. Plain values only: no game memory, no game calls (airgroup.cpp reads and writes the game).
// Data rows (carriers, plane roles, loadouts) come from airgroup_data.inc, written by tools/airgroup/airgroup_data.py from the Lua tables.
// Offline: src/x64/clean/tests/airgroup/run.py --plant.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include "../shared/player_text.h"

namespace airgroup {
// plants of the offline test (tests/airgroup): the test defines AIRGROUP_PLANTS and planted(); the game build has none
#ifdef AIRGROUP_PLANTS
bool planted(const char* name);
#define AIRGROUP_PLANTED(name) ::airgroup::planted(name)
#else
#define AIRGROUP_PLANTED(name) false
#endif

enum Role : int { kFighter = 0, kBomber = 1, kTorpedo = 2, kRoles = 3, kOther = 3 };     // kBomber: dive and level bombers
enum Kind : int { kGunsW = 0, kTorpedoW, kBombW, kDepthW, kRocketW, kMissileW };
enum Want : int { kKeep = 0, kGuns, kHeavyBomb, kLightBomb, kTorpedoWant, kDepthWant, kRocketWant };
constexpr int kMostPerSquadron = 5;                                         // the game's limit (squadron_record.h kMostInFormation)
constexpr int kPresets = 3;

// ---- the data rows
struct CarrierRow { int cls; const char* family; const char* name; };
struct PlaneRow { int cls; Role role; const char* name; int defaultEquipment; bool carrier; };   // carrier: may fly from a carrier deck
struct LoadoutRow { int cls; int index; Kind kind; int kg; const char* label; };
inline constexpr CarrierRow kCarriers[] = {
#define AIRGROUP_CARRIER(n, family, name) {n, family, name},
#include "airgroup_data.inc"
#undef AIRGROUP_CARRIER
};
inline constexpr PlaneRow kPlanes[] = {
#define AIRGROUP_PLANE(n, role, name, def, carrier) {n, role, name, def, carrier},
#include "airgroup_data.inc"
#undef AIRGROUP_PLANE
};
inline constexpr LoadoutRow kLoadouts[] = {
#define AIRGROUP_LOADOUT(n, index, kind, kg, label) {n, index, kind, kg, label},
#include "airgroup_data.inc"
#undef AIRGROUP_LOADOUT
};

// ---- presets. share: per cent of the hangar per role (among the roles the mission gives the carrier); squad: planes per squadron
// (0 = the mission's own SquadLimit); want: the default loadout per role
struct Preset { char name[24]; int share[kRoles]; int squad[kRoles]; int want[kRoles]; };
struct Family { const char* key; int share[kPresets][kRoles]; };
// history in the design doc, section 2 (balanced = the real air group of that carrier and year)
inline constexpr Family kFamilies[] = {
    {"yorktown42", {{34, 47, 19}, {55, 30, 15}, {22, 48, 30}}},
    {"essex44",    {{41, 39, 20}, {65, 20, 15}, {30, 40, 30}}},
    {"us45",       {{71, 15, 14}, {80, 10, 10}, {45, 30, 25}}},
    {"us_cvl",     {{73, 0, 27}, {82, 0, 18}, {55, 0, 45}}},
    {"cve",        {{57, 0, 43}, {70, 0, 30}, {40, 0, 60}}},
    {"midway45",   {{50, 38, 12}, {70, 20, 10}, {35, 40, 25}}},
    {"akagi41",    {{29, 29, 42}, {50, 25, 25}, {20, 35, 45}}},
    {"kaga",       {{25, 38, 37}, {50, 25, 25}, {20, 40, 40}}},
    {"soryu",      {{33, 34, 33}, {50, 25, 25}, {20, 40, 40}}},
    {"shokaku42",  {{25, 38, 37}, {50, 25, 25}, {20, 40, 40}}},
    {"taiho",      {{40, 34, 26}, {60, 20, 20}, {25, 40, 35}}},
    {"unryu",      {{41, 41, 18}, {60, 25, 15}, {25, 45, 30}}},
    {"ijn_cvl",    {{73, 0, 27}, {82, 0, 18}, {55, 0, 45}}},
    {"uk",         {{50, 0, 50}, {70, 0, 30}, {30, 0, 70}}},
    {"german",     {{30, 70, 0}, {55, 45, 0}, {20, 80, 0}}},
};
inline constexpr const char* kPresetNames[kPresets] = {"Balanced", "Defensive CAP", "Strike"};
inline constexpr int kPresetSquad[kPresets][kRoles] = {{0, 0, 0}, {5, 3, 3}, {3, 5, 4}};
inline constexpr int kPresetWant[kPresets][kRoles] = {{kKeep, kKeep, kKeep}, {kGuns, kLightBomb, kTorpedoWant}, {kRocketWant, kHeavyBomb, kTorpedoWant}};

inline const CarrierRow* carrier(int cls) { for (const CarrierRow& c : kCarriers) if (c.cls == cls) return &c; return nullptr; }
inline const Family* familyOf(int carrierCls) {
    const CarrierRow* c = carrier(carrierCls);
    if (!c || (AIRGROUP_PLANTED("nodefault") && c == &kCarriers[0])) return nullptr;
    for (const Family& f : kFamilies) if (std::strcmp(f.key, c->family) == 0) return &f;
    return nullptr;
}
inline const PlaneRow* plane(int cls) { for (const PlaneRow& p : kPlanes) if (p.cls == cls) return &p; return nullptr; }
inline int roleOf(int planeCls) { const PlaneRow* p = plane(planeCls); return p ? p->role : kOther; }
// a carrier offers only carrier types (owner 22.12); an airfield offers every type, carrier types too. A land plane that a mission puts on a
// carrier (a scripted exception, e.g. Doolittle's B-25s) stays where the mission put it but counts as kOther: presets never grow it nor put it on a slot
inline bool carrierCapable(int planeCls) { const PlaneRow* p = plane(planeCls); return p && p->carrier; }
inline int baseRole(int planeCls, bool carrierBase) {
    if (carrierBase && !carrierCapable(planeCls) && !AIRGROUP_PLANTED("landok")) return kOther;
    return roleOf(planeCls);
}
// the class a preset puts on a free slot of this role: the one with most planes left, among those the base may fly (index into in, -1 = none)
inline int pickSlotClass(const struct StockIn* in, const int* left, int n, int role, bool carrierBase);
inline const LoadoutRow* loadout(int cls, int index) { for (const LoadoutRow& l : kLoadouts) if (l.cls == cls && l.index == index) return &l; return nullptr; }
inline Kind kindOf(int cls, int index) { const LoadoutRow* l = loadout(cls, index); return l ? l->kind : kGunsW; }
inline const char* labelOf(int cls, int index) { const LoadoutRow* l = loadout(cls, index); return l ? l->label : (index == 0 ? "guns only" : "loadout ?"); }

// the three presets of a carrier class as shipped (a class without a family: balanced keeps the mission, the others as Essex 1944)
inline Preset defaultPreset(int carrierCls, int number) {
    Preset p{};
    const int i = std::clamp(number, 1, kPresets) - 1;
    std::snprintf(p.name, sizeof p.name, "%s", kPresetNames[i]);
    const Family* f = familyOf(carrierCls);
    static constexpr Family kFallback = {"", {{0, 0, 0}, {65, 20, 15}, {30, 40, 30}}};
    for (int r = 0; r < kRoles; ++r) {
        p.share[r] = (f ? *f : kFallback).share[i][r];
        p.squad[r] = kPresetSquad[i][r];
        p.want[r] = kPresetWant[i][r];
    }
    return p;
}

// ---- a loadout index for a wish; -1 = none fits (keep the class's default)
inline int pickLoadout(int cls, int want) {
    const PlaneRow* p = plane(cls);
    if (!p || want == kKeep) return -1;
    if (want == kGuns) return p->role == kFighter ? 0 : -1;
    const LoadoutRow* best = nullptr;
    auto better = [&](const LoadoutRow& l) -> bool {
        switch (want) {
        case kHeavyBomb: return l.kind == kBombW && (!best || l.kg > best->kg);
        case kLightBomb: return l.kind == kBombW && (!best || l.kg < best->kg);
        case kTorpedoWant: return l.kind == kTorpedoW && !best;
        case kDepthWant: return l.kind == kDepthW && !best;
        case kRocketWant: return l.kind == kRocketW && !best;
        default: return false;
        }
    };
    for (const LoadoutRow& l : kLoadouts) if (l.cls == cls && better(l)) best = &l;
    if (best) return best->index;
    if (want == kRocketWant) return pickLoadout(cls, kHeavyBomb);              // no rockets: the heaviest bombs
    if (want == kDepthWant) return pickLoadout(cls, kLightBomb);
    return -1;
}

// ---- planes per squadron: at least 1, at most the game's 5 and the planes the base may have outside at once
inline int clampSquad(int want, int mostInAir) {
    const int most = std::min(kMostPerSquadron, std::max(1, mostInAir));
    if (AIRGROUP_PLANTED("squad")) return std::max(1, want);
    return std::clamp(want, 1, most);
}
inline int squadFor(const Preset& p, int role, int missionLimit, int mostInAir) {
    const int want = role < kRoles && p.squad[role] > 0 ? p.squad[role] : (missionLimit > 0 ? missionLimit : 3);
    return clampSquad(want, mostInAir);
}

// ---- the hangar: the planes of each stock row after a preset. The total of the three roles stays; a role the mission did not give stays
// empty; every role the mission gave keeps at least one squadron (when the total allows); other planes (recon, kamikaze) are not touched.
// Inside a role the planes go to its classes as the mission had them.
struct StockIn { int cls; int role; int count; };
inline int pickSlotClass(const StockIn* in, const int* left, int n, int role, bool carrierBase) {
    int best = -1;
    for (int i = 0; i < n; ++i)
        if (baseRole(in[i].cls, carrierBase) == role && role < kRoles && left[i] > 0 && (best < 0 || left[i] > left[best])) best = i;
    return best;
}
inline void largestRemainder(const double* want, int n, int total, int* out) {
    double sum = 0;
    for (int i = 0; i < n; ++i) sum += std::max(0.0, want[i]);
    int given = 0;
    double rest[64] = {};
    for (int i = 0; i < n; ++i) {
        const double exact = sum > 0 ? std::max(0.0, want[i]) * total / sum : 0.0;
        out[i] = static_cast<int>(std::floor(exact));
        rest[i] = exact - out[i];
        given += out[i];
    }
    while (given < total && sum > 0) {
        int k = 0;
        for (int i = 1; i < n; ++i) if (rest[i] > rest[k]) k = i;
        ++out[k]; rest[k] = -1.0; ++given;
    }
}
// ---- which squadrons stand on the slots. The base flies at most `room` planes more (MaxInAirPlanes less what its slots hold already). The
// game's own FillSlot (6C0F00) never goes over that number, but it gets the planes for a new squadron by TAKING them from the slots filled
// before: four squadrons of 5 on a deck of 12 became 5, 2, 0, 5 ("D3A Val x0 ready", 25.12). So the squadrons are worked out first and only
// what fits is ordered: every role of the shares gets its first squadron before any role gets its second one, and a squadron is
//   - as the preset says (squad > 0): whole or not at all, the slot stays empty and its planes stay in the hangar;
//   - the mission's own size (squad = 0): at least missionSquad planes, then what room is left goes round, up to the mission's SquadLimit.
// limit: planes per squadron of each stock row; out: fighters first, as the slots lie on the ring. Answers the number of squadrons.
struct SlotPlan { int item = -1; int planes = 0; };
constexpr int kMissionSquad = 3;                                              // what the missions put on a slot; for a carrier that starts with empty slots
inline int planSlots(const StockIn* in, const int* left, int n, const int* limit, const Preset& p, int missionSquad, int slots, int room, SlotPlan* out) {
    n = std::min(n, 64);
    slots = std::min(slots, 32);
    int rest[64] = {}, ofRole[kRoles] = {}, present = 0;
    for (int i = 0; i < n; ++i) { rest[i] = std::max(0, left[i]); if (in[i].role < kRoles) ofRole[in[i].role] += rest[i]; }
    double weight[kRoles];
    for (int r = 0; r < kRoles; ++r) { weight[r] = ofRole[r] > 0 ? std::max(1, p.share[r]) : 0; present += ofRole[r] > 0; }
    if (slots <= 0 || present == 0) return 0;
    const int least = slots >= present ? 1 : 0;
    int perRole[kRoles] = {};
    largestRemainder(weight, kRoles, slots - least * present, perRole);
    for (int r = 0; r < kRoles; ++r) if (ofRole[r] > 0) perRole[r] += least;
    if (AIRGROUP_PLANTED("overfill")) room = 1000;                             // as before 25.12: every slot ordered, the deck's limit not looked at
    struct Squadron { SlotPlan plan; int role, most; } got[32];
    int count = 0;
    for (int turn = 0; turn < slots; ++turn)
        for (int r = 0; r < kRoles; ++r) {
            if (turn >= perRole[r] || count >= slots) continue;
            const int i = pickSlotClass(in, rest, n, r, true);
            if (i < 0) continue;
            const int most = std::min(limit[i], rest[i]);
            const int size = p.squad[r] > 0 ? most : std::min(most, std::max(1, missionSquad));
            if (size <= 0 || size > room) continue;
            got[count++] = {{i, size}, r, p.squad[r] > 0 ? size : most};
            rest[i] -= size;
            room -= size;
        }
    for (bool grew = true; grew && room > 0;) {
        grew = false;
        for (int k = 0; k < count && room > 0; ++k) {
            Squadron& s = got[k];
            if (s.plan.planes >= s.most || rest[s.plan.item] <= 0) continue;
            ++s.plan.planes; --rest[s.plan.item]; --room;
            grew = true;
        }
    }
    int written = 0;
    for (int r = 0; r < kRoles; ++r) for (int k = 0; k < count; ++k) if (got[k].role == r) out[written++] = got[k].plan;
    return written;
}
inline void compose(const StockIn* in, int n, const int share[kRoles], const int squad[kRoles], int* out) {
    int have[kRoles] = {}, total = 0, present = 0;
    for (int i = 0; i < n; ++i) { out[i] = in[i].count; if (in[i].role < kRoles && in[i].count > 0) { have[in[i].role] += in[i].count; total += in[i].count; } }
    for (int r = 0; r < kRoles; ++r) present += have[r] > 0;
    if (present == 0) return;
    int least[kRoles] = {}, fixed = 0;
    for (int r = 0; r < kRoles; ++r) if (have[r] > 0) { least[r] = std::min(std::max(1, squad[r]), total / present); fixed += least[r]; }
    double weight[kRoles] = {};
    bool any = false;
    for (int r = 0; r < kRoles; ++r) if (have[r] > 0 && share[r] > 0) { weight[r] = share[r]; any = true; }
    if (!any) for (int r = 0; r < kRoles; ++r) weight[r] = have[r];
    int extra[kRoles] = {};
    largestRemainder(weight, kRoles, total - fixed, extra);
    int target[kRoles];
    for (int r = 0; r < kRoles; ++r) target[r] = have[r] > 0 ? least[r] + extra[r] : 0;
    for (int r = 0; r < kRoles; ++r) {                                         // the role's planes to its classes, as the mission had them
        double w[64] = {};
        int idx[64], m = 0;
        for (int i = 0; i < n && m < 64; ++i) if (in[i].role == r && in[i].count > 0) { w[m] = in[i].count; idx[m++] = i; }
        int got[64] = {};
        largestRemainder(w, m, target[r], got);
        for (int k = 0; k < m; ++k) out[idx[k]] = got[k];
    }
}

// ---- what a change costs in battle (design doc section 3): 1 historical minute = 3 s of the game, times [airgroup] rearm_scale
struct SlotLook { int cls = 0, index = 0, planes = 0; };
constexpr float kTorpedoSwap = 135.0f, kBombSwap = 60.0f, kFighterSwap = 30.0f, kRespot = 45.0f, kPerPlane = 6.0f;
inline float rearmSeconds(const SlotLook& before, const SlotLook& after, float scale) {
    if (after.cls == 0 || AIRGROUP_PLANTED("instant")) return 0.0f;           // emptied: nothing to arm
    float t = 0.0f;
    if (before.cls != after.cls) t += kRespot;                                 // another class comes up from the hangar
    else if (before.index != after.index) {
        const Kind a = kindOf(before.cls, before.index), b = kindOf(after.cls, after.index);
        if (roleOf(after.cls) == kFighter) t += kFighterSwap;
        else if ((a == kTorpedoW) != (b == kTorpedoW)) t += kTorpedoSwap;
        else t += kBombSwap;
    }
    if (before.cls == after.cls && after.planes > before.planes) t += kPerPlane * (after.planes - before.planes);
    return std::max(0.0f, t * std::max(0.0f, scale));
}
// one deck crew per carrier: a new job starts when the last one is done. Answers when this one is done
inline float schedule(float& crewFreeAt, float now, float cost) {
    if (!(cost > 0.0f)) return now;
    const float start = std::max(now, crewFreeAt);
    crewFreeAt = start + cost;
    return crewFreeAt;
}
// before the carrier's first launch and in the first seconds of the mission every change is free
inline bool isSetup(bool launched, float missionTime, float setupSeconds) { return !launched && missionTime < setupSeconds; }

// ---- "launch all": fighters first, then the strike that suits the carrier's target, recon last
enum Target : int { kNoTarget = 0, kShipTarget, kSubTarget, kLandTarget };
struct SlotView { int role = kOther; Kind kind = kGunsW; bool ready = false; };
struct Order { int slot; int cmd; };                                          // cmd 1 = no target (CAP), 3 = attack the target
struct Launch { int count = 0; int wrongLoadout = 0; Order order[32]; };
inline bool fits(Kind k, int target) {
    switch (target) {
    case kShipTarget: return k == kBombW || k == kTorpedoW || k == kRocketW || k == kMissileW;
    case kLandTarget: return k == kBombW || k == kRocketW || k == kMissileW;
    case kSubTarget: return k == kDepthW || k == kBombW || k == kRocketW;
    default: return false;
    }
}
inline Launch launchOrder(const SlotView* s, int n, int target, bool strikePreset) {
    Launch L;
    auto add = [&](int i, int cmd) { if (L.count < 32) L.order[L.count++] = {i, cmd}; };
    int fighters = 0;
    for (int i = 0; i < n; ++i) fighters += s[i].ready && s[i].role == kFighter;
    int escorts = target != kNoTarget && strikePreset ? (fighters + 1) / 2 : 0;
    const bool fightersLast = AIRGROUP_PLANTED("order");
    if (!fightersLast) for (int i = 0; i < n; ++i) if (s[i].ready && s[i].role == kFighter) add(i, escorts-- > 0 ? 3 : 1);
    if (target != kNoTarget) {
        // the order of the strike: against a submarine depth charges first; then bombers; torpedo planes last (slowest, arrive together)
        auto rank = [&](const SlotView& v) {
            if (target == kSubTarget && v.kind == kDepthW) return 0;
            return v.role == kBomber ? 1 : v.role == kTorpedo ? (v.kind == kTorpedoW ? 3 : 2) : 4;
        };
        for (int pass = 0; pass <= 4; ++pass)
            for (int i = 0; i < n; ++i) {
                if (!s[i].ready || (s[i].role != kBomber && s[i].role != kTorpedo) || rank(s[i]) != pass) continue;
                if (fits(s[i].kind, target)) add(i, 3);
                else ++L.wrongLoadout;                                          // stays on deck: the panel says "wrong loadout"
            }
    }
    if (fightersLast) for (int i = 0; i < n; ++i) if (s[i].ready && s[i].role == kFighter) add(i, escorts-- > 0 ? 3 : 1);
    for (int i = 0; i < n; ++i) if (s[i].ready && s[i].role == kOther) add(i, 1);
    return L;
}

// ---- the profile file (profiles\airgroup_presets.ini): per carrier class the chosen preset and the three presets
//   [carrier 50]
//   chosen=2
//   p1=Balanced;29,29,42;0,0,0;0,0,0          name; share F,B,T; planes per squadron F,B,T (0 = mission); want F,B,T
struct CarrierProfile { int chosen = 1; Preset preset[kPresets]; };
struct Profile { std::map<int, CarrierProfile> carriers; };
inline CarrierProfile defaultsFor(int carrierCls) {
    CarrierProfile c;
    for (int i = 0; i < kPresets; ++i) c.preset[i] = defaultPreset(carrierCls, i + 1);
    return c;
}
inline CarrierProfile& profileOf(Profile& p, int carrierCls) {
    if (AIRGROUP_PLANTED("shared")) carrierCls = 0;                            // one entry for every class
    auto it = p.carriers.find(carrierCls);
    if (it == p.carriers.end()) it = p.carriers.emplace(carrierCls, defaultsFor(carrierCls)).first;
    return it->second;
}
inline std::string format(const Profile& p) {
    std::string out = "; airgroup_presets.ini - carrier air group presets per carrier class (BSP mod, own/planes/airgroup.h)\r\n"
                      "; p<n>=name;share fighters,bombers,torpedo (%);planes per squadron (0 = mission);loadout want (0 keep 1 guns 2 heavy bomb 3 light bomb 4 torpedo 5 depth 6 rockets)\r\n";
    char line[160];
    for (const auto& [cls, c] : p.carriers) {
        const CarrierRow* row = carrier(cls);
        std::snprintf(line, sizeof line, "\r\n[carrier %d]\r\n; %s\r\nchosen=%d\r\n", cls, row ? row->name : "?", c.chosen);
        out += line;
        for (int i = 0; i < kPresets; ++i) {
            const Preset& q = c.preset[i];
            std::snprintf(line, sizeof line, "p%d=%s;%d,%d,%d;%d,%d,%d;%d,%d,%d\r\n", i + 1, q.name, q.share[0], q.share[1], q.share[2],
                          q.squad[0], q.squad[1], q.squad[2], q.want[0], q.want[1], q.want[2]);
            out += line;
        }
    }
    return out;
}
inline bool readTriple(const char*& s, int v[3]) {
    for (int i = 0; i < 3; ++i) {
        char* end = nullptr;
        const long long x = std::strtoll(s, &end, 10);
        if (end == s) return false;
        v[i] = static_cast<int>(x);
        s = end;
        if (i < 2) { if (*s != ',') return false; ++s; }
    }
    if (*s == ';') ++s;
    return true;
}
inline void parse(Profile& p, const std::string& text) {
    int cls = -1;
    size_t at = text.compare(0, 3, "\xEF\xBB\xBF") ? 0 : 3;                    // a file saved by an editor of Windows may begin with a mark
    while (at < text.size()) {
        size_t end = text.find('\n', at);
        if (end == std::string::npos) end = text.size();
        std::string line = text.substr(at, end - at);
        at = end + 1;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        if (line.empty() || line[0] == ';') continue;
        if (line[0] == '[') { cls = std::strncmp(line.c_str(), "[carrier ", 9) == 0 ? std::atoi(line.c_str() + 9) : -1; continue; }
        if (cls < 0) continue;
        CarrierProfile& c = profileOf(p, cls);
        if (line.rfind("chosen=", 0) == 0) { c.chosen = std::clamp(std::atoi(line.c_str() + 7), 1, kPresets); continue; }
        if (line.size() > 3 && line[0] == 'p' && line[2] == '=' && line[1] >= '1' && line[1] < '1' + kPresets) {
            Preset q{};
            const size_t semi = line.find(';', 3);
            if (semi == std::string::npos) continue;
            std::snprintf(q.name, sizeof q.name, "%s", line.substr(3, semi - 3).c_str());
            const char* s = line.c_str() + semi + 1;
            if (!readTriple(s, q.share) || !readTriple(s, q.squad) || !readTriple(s, q.want)) continue;
            for (int r = 0; r < kRoles; ++r) {
                q.share[r] = std::clamp(q.share[r], 0, 100);
                q.squad[r] = std::clamp(q.squad[r], 0, kMostPerSquadron);
                q.want[r] = std::clamp(q.want[r], 0, static_cast<int>(kRocketWant));
            }
            c.preset[line[1] - '1'] = q;
        }
    }
}

// ---- the panel (gui_support_full.lua airgroup_Text): one line per squadron slot
// Every line is one line in every language: a line wider than the panel is drawn smaller (25.12: the Vietnamese title of preset 2 broke in two and
// lay over the line below). tools/airgroup/panel_width.py measures every line the panel can show with the fonts and texts of the game: the widest
// still fits at kLeastTextScale. Steps of 0.02, so that a running clock does not make the letters swim.
constexpr float kLeastTextScale = 0.70f;
inline float textScale(float widest, float room) {
    if (!(widest > room) || AIRGROUP_PLANTED("noscale")) return 1.0f;
    return std::max(kLeastTextScale, std::floor(room / widest * 50.0f) / 50.0f);
}
inline int clock(char* out, size_t size, float seconds) {
    const int s = static_cast<int>(std::ceil(std::max(0.0f, seconds)));
    return std::snprintf(out, size, "%d:%02d", s / 60, s % 60);
}
// rearm: the time left ("2:10"), "" = the state is shown. A text for the lookup (player_text.h): every language puts the parts in its own order
inline std::string slotLine(int number, const char* planeName, int planes, const char* loadoutName, const char* state, const char* rearm = "") {
    using ::text::playerText;
    if (*rearm) return playerText("%1  %2 x%3  %4   rearm %5", {std::to_string(number), planeName, std::to_string(planes), loadoutName, rearm});
    return playerText("%1  %2 x%3  %4   %5", {std::to_string(number), planeName, std::to_string(planes), loadoutName, state});
}

}  // namespace airgroup
