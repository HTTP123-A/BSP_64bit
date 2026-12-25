// airgroup.cpp - carrier air group presets in the game (MOD docs/proposals/airgroup_presets_1222.md). Module "airgroup" (clean\modules.json),
// switch [airgroup] on=1 in bsp_ultra.ini. The rules are in airgroup.h; this file reads and writes the AirBase of the game (air_base.h):
//   - the first time a base of the player's carrier is stepped in a mission (game time below 10 s) the chosen preset of its class is put on:
//     the hangar shared out again (total kept), SquadLimit per role, the free slots filled role by role with the preset's loadouts
//   - every step (wraps 6C0DA0 AirOps_UpdateSlots): a slot whose class, loadout or plane count the player changed costs deck-crew time
//     (rearmSeconds, one crew per carrier in a row), free before the first launch and in the first setup_seconds of the mission
//   - the start queue (wraps 6C64B0 AirOps_QueuedSlotWait): a queued slot still rearming waits (its seconds kept at 0, the game starts a
//     queued slot only after 1 s); the queue behind it waits too: one deck
//   - airgroupPanel / airgroupKey: what menu/airgroup_panel.cpp shows in the Support Manager and the keys F5-F7 (preset), Shift+F5-F7 (save
//     the carrier as that preset), F8 (launch all)
//   - profiles\airgroup_presets.ini: the chosen preset and the three presets of every carrier class (written with the defaults the first time)
// AI carriers keep the mission's hangar unless [airgroup] ai_presets=1. Without the switch nothing is wrapped: the game as before.
#include <mutex>
#include "../shared/owners.h"
#include "air_base.h"
#include "airgroup.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

namespace x32 { void glog(const char* format, ...); }
namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void IniString(const char*, const char*, const char*, char*, unsigned); }

namespace game::planes {
namespace {
using namespace ::airgroup;
struct Settings {
    bool on = false, ai = false;
    float rearmScale = 1.0f, setupSeconds = 90.0f;
    std::vector<std::pair<float, int>> test;                                // TEST ONLY: test_actions=T:A,... (A as airgroupKey) on the player's first carrier
};
const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        v.on = ultra::IniInt("airgroup", "on", 0) != 0;
        v.ai = ultra::IniInt("airgroup", "ai_presets", 0) != 0;
        v.rearmScale = ultra::IniFloat("airgroup", "rearm_scale", 1.0f);
        v.setupSeconds = ultra::IniFloat("airgroup", "setup_seconds", 90.0f);
        char list[256] = "";                                                 // the flights put it in the test package's bsp_ultra.ini
        ultra::IniString("airgroup", "test_actions", "", list, sizeof list);
        for (const char* s = list; *s;) {
            char* end = nullptr;
            const float at_ = std::strtof(s, &end);
            if (end == s || *end != ':') break;
            const int action = static_cast<int>(std::strtol(end + 1, &end, 10));
            v.test.push_back({at_, action});
            s = *end == ',' ? end + 1 : end;
        }
        return v;
    }();
    return s;
}
float now() { return global<float>(::game::exe::var::gameTime); }
int numberOf(const void* cls) { return cls ? at<s32>(cls, 0x70) : 0; }                       // VehicleClass +70h: its number in VehicleClass[]
int carrierClassOf(const Unit* u) { return u ? numberOf(at<Ref<void>>(u, 0x538).get()) : 0; }

// ---- the profile file
const char* kProfileFile = "profiles\\airgroup_presets.ini";
Profile g_profile;
bool g_profileRead = false;
void saveProfile() {
    if (FILE* f = std::fopen(kProfileFile, "wb")) { const std::string text = format(g_profile); std::fwrite(text.data(), 1, text.size(), f); std::fclose(f); }
    else x32::glog("airgroup: cannot write %s", kProfileFile);
}
Profile& profile() {
    if (g_profileRead) return g_profile;
    g_profileRead = true;
    std::string text;
    if (FILE* f = std::fopen(kProfileFile, "rb")) {
        char buffer[4096];
        for (size_t n; (n = std::fread(buffer, 1, sizeof buffer, f)) > 0;) text.append(buffer, n);
        std::fclose(f);
    }
    parse(g_profile, text);
    bool added = false;                                                     // every carrier class of the game with its defaults, to edit
    for (const CarrierRow& c : kCarriers) if (!g_profile.carriers.count(c.cls)) { profileOf(g_profile, c.cls); added = true; }
    if (added) saveProfile();
    return g_profile;
}

// ---- what we keep of a base
struct Shadow { SlotLook look; s32 state = 0; float readyAt = 0.0f; };
struct BaseState {
    Unit* owner = nullptr;
    bool player = false, launched = false;
    int carrierCls = 0, preset = 1;
    float crewFreeAt = 0.0f, seen = 0.0f, steppedAt = 0.0f;                  // steppedAt: fix2010, the last step of this base
    std::map<int, int> missionLimit;                                        // SquadLimit of each plane class as the mission gave it
    std::vector<Shadow> slots;
    char message[96] = "";
    float messageAt = -100.0f;
};
std::map<const AirBase*, BaseState> g_bases;
// fix2010 (23.12): the base steps run in FrameJobPool jobs, several carriers at once (AG_F2311 JM07: four carriers made their entries at 45.19 s on
// four threads): g_bases (a std::map), the profile file and the messages were changed by more threads at once. One lock for every entry point
// (base step, start queue, panel, keys); our code never takes it while holding unitLock.
std::recursive_mutex g_basesLock;
float g_lastTime = 0.0f;

void say(BaseState& b, const char* text) { std::snprintf(b.message, sizeof b.message, "%s", text); b.messageAt = now(); x32::glog("airgroup: %s", text); }
bool isFreeState(s32 state) { return state == kSlotFree || state == kSlotFilled; }
SlotLook lookOf(const Slot& s) { return SlotLook{numberOf(s.cls.get()), s.ordnance, s.planes}; }

// ---- putting a preset on a base. whole: also share the hangar out again (only in the setup phase: in battle a bomber does not become a fighter)
void applyPreset(AirBase* base, BaseState& b, int number, bool whole) {
    const Preset& p = profileOf(profile(), b.carrierCls).preset[std::clamp(number, 1, kPresets) - 1];
    std::vector<StockItem*> items;
    for (StockItem& item : base->stock) items.push_back(&item);
    const int n = static_cast<int>(std::min<size_t>(items.size(), 64));
    StockIn in[64];
    for (int i = 0; i < n; ++i) in[i] = {numberOf(items[i]->cls.get()), baseRole(numberOf(items[i]->cls.get()), true), items[i]->planes};   // a carrier: land planes are kOther
    if (whole && n > 0) {
        int out[64];
        compose(in, n, p.share, p.squad, out);
        for (int i = 0; i < n; ++i) {
            const int delta = out[i] - in[i].count;
            if (delta > 0) call(::game::exe::fn::planes::addStock, base, {items[i]->cls.get(), delta});
            else if (delta < 0) call(::game::exe::fn::planes::removeStock, base, {items[i]->cls.get(), -delta});
        }
    }
    for (int i = 0; i < n; ++i) {                                            // planes per squadron
        const int cls = in[i].cls, role = in[i].role;
        if (role >= kRoles) continue;
        if (!b.missionLimit.count(cls)) b.missionLimit[cls] = items[i]->ordnance;
        items[i]->ordnance = squadFor(p, role, b.missionLimit[cls], base->mostPlanes);
    }
    // the free slots, role by role as the shares say (fighters first on the ring), each with the carrier type of that role that has most left
    std::vector<int> freeSlots;
    {
        Guard guard(base->slotLock.get());
        for (s32 i = 0; i < base->slotCount; ++i) {
            Slot& s = *base->slot(i);
            if (!isFreeState(s.state) || s.squadron) continue;
            if (s.cls && baseRole(numberOf(s.cls.get()), true) >= kRoles) continue;   // a slot the mission gave a land plane (scripted exception): left as it is
            freeSlots.push_back(i);
            s.cls.address = 0; s.ordnance = 0; s.planes = 0;                   // emptied first: fillSlot takes from slots that hold planes
            s.state = kSlotFree;
        }
    }
    int leftOfItem[64] = {}, left[kRoles] = {};
    auto readLeft = [&] {
        for (int i = 0; i < n; ++i) { Stock stock{}; call(::game::exe::fn::planes::stockOf, base, {&stock, items[i]->cls.get()}); leftOfItem[i] = stock.left; }
    };
    readLeft();
    for (int i = 0; i < n; ++i) if (in[i].role < kRoles) left[in[i].role] += std::max(0, leftOfItem[i]);
    double weight[kRoles];
    int present = 0;
    for (int r = 0; r < kRoles; ++r) { weight[r] = left[r] > 0 ? std::max(1, p.share[r]) : 0; present += left[r] > 0; }
    const int k = static_cast<int>(freeSlots.size());
    int perRole[kRoles] = {};
    if (k > 0 && present > 0) {
        const int least = k >= present ? 1 : 0;
        for (int r = 0; r < kRoles; ++r) perRole[r] = left[r] > 0 ? least : 0;
        int extra[kRoles] = {};
        largestRemainder(weight, kRoles, k - least * present, extra);
        for (int r = 0; r < kRoles; ++r) perRole[r] += extra[r];
    }
    int next = 0;
    for (int role = 0; role < kRoles; ++role)
        for (int j = 0; j < perRole[role] && next < k; ++j) {
            readLeft();
            const int i = pickSlotClass(in, leftOfItem, n, role, true);
            if (i < 0) continue;
            const int slot = freeSlots[next++];
            const int cls = in[i].cls;
            call(::game::exe::fn::planes::fillSlot, base, {slot, items[i]->cls.get(), std::min(items[i]->ordnance, leftOfItem[i])});
            const int index = pickLoadout(cls, p.want[role]);
            if (index >= 0) base->slot(slot)->ordnance = index;
            publishSlot(base, slot);
        }
    b.preset = number;
    if (!b.player) return;                                                  // fix2010 (item 12): an AI carrier of the class must not overwrite the player's choice
    profileOf(profile(), b.carrierCls).chosen = number;
    saveProfile();
}

// ---- the preset that a carrier is now (Shift+F5..F7): shares of its hangar, planes per squadron and loadouts per role
void savePreset(AirBase* base, BaseState& b, int number) {
    Preset& p = profileOf(profile(), b.carrierCls).preset[std::clamp(number, 1, kPresets) - 1];
    int planes[kRoles] = {}, total = 0;
    for (StockItem& item : base->stock) {
        const int cls = numberOf(item.cls.get()), role = baseRole(cls, true);
        if (role >= kRoles) continue;
        planes[role] += item.planes; total += item.planes;
        p.squad[role] = std::clamp(item.ordnance, 1, kMostPerSquadron);
    }
    for (int r = 0; r < kRoles && total > 0; ++r) p.share[r] = planes[r] * 100 / total;
    for (s32 i = 0; i < base->slotCount; ++i) {
        const Slot& s = *base->slot(i);
        const int cls = numberOf(s.cls.get()), role = baseRole(cls, true);
        if (!cls || role >= kRoles) continue;
        const LoadoutRow* l = loadout(cls, s.ordnance);
        p.want[role] = !l ? (role == kFighter ? kGuns : kKeep) : l->kind == kTorpedoW ? kTorpedoWant : l->kind == kDepthW ? kDepthWant
                     : l->kind == kRocketW ? kRocketWant : l->kind == kBombW ? (pickLoadout(cls, kHeavyBomb) == s.ordnance ? kHeavyBomb : kLightBomb) : kKeep;
    }
    saveProfile();
}

// ---- launch all
Target targetOf(const AirBase* base, Unit** target) {
    const void* director = callVirtual<void*>(base->owner.get(), 69);
    Unit* t = director ? callVirtual<Unit*>(director, 6) : nullptr;
    *target = t;
    if (!t || t->dead) return kNoTarget;
    if (isKind(t, 8)) return kSubTarget;                                     // submarine (hud_readouts kSubmarineKind)
    if (isKind(t, kShip)) return kShipTarget;
    if (isKind(t, kPlane) || isKind(t, kSquadron)) return kNoTarget;
    return kLandTarget;
}
void launchAll(AirBase* base, BaseState& b) {
    SlotView views[32];
    const int n = std::min<int>(base->slotCount, 32);
    for (int i = 0; i < n; ++i) {
        const Slot& s = *base->slot(i);
        const int cls = numberOf(s.cls.get());
        views[i] = SlotView{baseRole(cls, true), kindOf(cls, s.ordnance), cls != 0 && carrierCapable(cls) && isFreeState(s.state) && !s.squadron && s.planes > 0};
    }
    Unit* aim = nullptr;
    const Target target = targetOf(base, &aim);
    const bool strike = b.preset == 3;
    const Launch L = launchOrder(views, n, target, strike);
    for (int i = 0; i < L.count; ++i) {
        const Order& o = L.order[i];
        call(::game::exe::fn::planes::slotCommand, base, {o.slot, o.cmd, o.cmd == 3 ? aim : nullptr, 9, 1});
    }
    char text[96];
    std::snprintf(text, sizeof text, "Launch all: %d squadrons%s%s", L.count, target == kNoTarget ? " (no target: CAP only)" : "",
                  L.wrongLoadout ? ", wrong loadout stays on deck" : "");
    say(b, text);
}
// a strike needs the target the carrier has; the line names it
const char* targetName(Target t) { return t == kShipTarget ? "ship" : t == kSubTarget ? "submarine" : t == kLandTarget ? "land" : "none"; }

// ---- every step of a base
BaseState* stateOf(AirBase* base) {
    const float t = now();
    if (t + 1.0f < g_lastTime) g_bases.clear();                             // time ran back: another mission
    g_lastTime = t;
    Unit* owner = base->owner.get();
    // fix2010 (23.12, review_b2010 item 7): the state is kept by the base's address, and the base lives inside its carrier, so "same owner" was
    // always true: a carrier made where a sunk one was took over its player flag, class, preset and rearm clocks. Now the entry of a dead (or
    // non-carrier) owner is erased at once, and an entry is only reused for the same class and slot count, stepped within the last 3 s.
    if (!owner || owner->dead || !isKind(owner, 9)) { g_bases.erase(base); return nullptr; }   // carriers only (9 = the kind with the AirBase at +1188h)
    auto it = g_bases.find(base);
    if (it != g_bases.end() && it->second.owner == owner && it->second.carrierCls == carrierClassOf(owner) && t - it->second.steppedAt <= 3.0f
        && (it->second.slots.empty() || it->second.slots.size() == static_cast<size_t>(std::max(0, base->slotCount)))) {
        it->second.steppedAt = t;
        return &it->second;
    }
    BaseState& b = g_bases[base];
    b = BaseState{};
    b.owner = owner;
    b.seen = b.steppedAt = t;
    b.carrierCls = carrierClassOf(owner);
    b.player = callRegisters<bool>(::game::exe::fn::unit::isSelectableForCurrentPlayer, owner, 1);
    for (StockItem& item : base->stock) {
        const int cls = numberOf(item.cls.get());
        b.missionLimit[cls] = item.ordnance;
        if (item.planes > 0 && !carrierCapable(cls))                         // the mission put a land plane on a carrier: kept (scripted), never grown or launched by a preset
            x32::glog("airgroup: LAND PLANE ON CARRIER kept as the mission put it: class %d (%s) x%d on carrier class %d", cls, plane(cls) ? plane(cls)->name : "?", item.planes, carrierClassOf(owner));
    }
    const bool fresh = t < 10.0f;
    x32::glog("airgroup: carrier class %d (%s) %s, %d slots, %d outside at most, at %.1f s%s", b.carrierCls,
              carrier(b.carrierCls) ? carrier(b.carrierCls)->name : "not in the table", b.player ? "player" : "AI", base->slotCount, base->mostPlanes, t,
              fresh ? "" : " (mission running: preset not put on)");
    if (fresh && carrier(b.carrierCls) && (b.player || settings().ai)) {
        const int chosen = b.player ? profileOf(profile(), b.carrierCls).chosen : 1;
        applyPreset(base, b, chosen, true);
        char text[96];
        std::snprintf(text, sizeof text, "Preset %d (%s) on %s", chosen, profileOf(profile(), b.carrierCls).preset[chosen - 1].name, carrier(b.carrierCls)->name);
        say(b, text);
    }
    return &b;
}
size_t g_testNext = 0;
const AirBase* g_testBase = nullptr;
float g_testLog = 0.0f;
void testActions(AirBase* base, BaseState& b, float t);
void watchSlots(AirBase* base) {
    BaseState* b = stateOf(base);
    if (!b) return;
    const float t = now();
    if (!settings().test.empty() && b->player) testActions(base, *b, t);
    b->slots.resize(static_cast<size_t>(std::max(0, base->slotCount)));
    for (s32 i = 0; i < base->slotCount; ++i) {
        const Slot& s = *base->slot(i);
        Shadow& sh = b->slots[static_cast<size_t>(i)];
        const SlotLook look = lookOf(s);
        if (s.state == kSlotAway) b->launched = true;
        const bool both = isFreeState(sh.state) && isFreeState(s.state) && !s.squadron;
        // fix2010 (review_b2010 item 8): rearm time is the player's cost (design); AI carriers only with [airgroup] ai=1
        if ((b->player || settings().ai) && both && (look.cls != sh.look.cls || look.index != sh.look.index || look.planes > sh.look.planes)
            && !isSetup(b->launched, t, settings().setupSeconds)) {
            const float cost = rearmSeconds(sh.look, look, settings().rearmScale);
            if (cost > 0.0f) {
                sh.readyAt = schedule(b->crewFreeAt, t, cost);
                char text[96], c[16];
                clock(c, sizeof c, sh.readyAt - t);
                std::snprintf(text, sizeof text, "Slot %d: rearming, ready in %s", i + 1, c);
                say(*b, text);
            }
        }
        sh.look = look;
        sh.state = s.state;
    }
}
// the head of the start queue waits while it is rearming
void holdQueue(AirBase* base) {
    if (base->startQueue.count == 0) return;
    auto it = g_bases.find(base);
    if (it == g_bases.end() || !(it->second.player || settings().ai)) return;   // fix2010: AI queues are never held (item 8)
    const s32 number = base->startQueue.head->next->value;
    if (number < 0 || number >= base->slotCount || static_cast<size_t>(number) >= it->second.slots.size()) return;
    Slot& s = *base->slot(number);
    if (s.state == kSlotQueued && it->second.slots[static_cast<size_t>(number)].readyAt > now()) s.seconds = 0.0f;
}

x32::Fn g_slotsNext = nullptr, g_queueNext = nullptr;
void slotsStep(x32::Cpu& c) {                                               // 6C0DA0 thiscall(base, seconds)
    AirBase* base = reinterpret_cast<AirBase*>(static_cast<uintptr_t>(c.ecx));
    g_slotsNext(c);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    if (base) { const std::lock_guard<std::recursive_mutex> hold(g_basesLock); watchSlots(base); }
    c.eax = eax; c.ecx = ecx; c.edx = edx;
}
void queueStep(x32::Cpu& c) {                                               // 6C64B0 thiscall(base, seconds)
    AirBase* base = reinterpret_cast<AirBase*>(static_cast<uintptr_t>(c.ecx));
    if (base) { const std::lock_guard<std::recursive_mutex> hold(g_basesLock); holdQueue(base); }
    g_queueNext(c);
}
AirBase* carrierBase(u32 unit) {
    Unit* u = reinterpret_cast<Unit*>(static_cast<uintptr_t>(unit));
    if (!u || u->dead || !isKind(u, 9)) return nullptr;
    return &at<AirBase>(u, 0x1188);
}
int panelOf(AirBase* base, BaseState& b, char (*lines)[96], int most) {
    const float t = now();
    int n = 0;
    const CarrierProfile& cp = profileOf(profile(), b.carrierCls);
    const bool setup = isSetup(b.launched, t, settings().setupSeconds);
    std::snprintf(lines[n++], 96, "%s - Preset %d: %s%s   F5/F6/F7 preset  F8 launch all", carrier(b.carrierCls) ? carrier(b.carrierCls)->name : "Carrier",
                  b.preset, cp.preset[b.preset - 1].name, setup ? " (setup: changes free)" : "");
    for (s32 i = 0; i < base->slotCount && n < most - 2; ++i) {
        const Slot& s = *base->slot(i);
        const int cls = numberOf(s.cls.get());
        if (!cls) { std::snprintf(lines[n++], 96, "%d  -", i + 1); continue; }
        char state[24] = "ready";
        const float ready = static_cast<size_t>(i) < b.slots.size() ? b.slots[static_cast<size_t>(i)].readyAt : 0.0f;
        if (ready > t) { char c[12]; clock(c, sizeof c, ready - t); std::snprintf(state, sizeof state, "rearm %s", c); }
        else if (s.state == kSlotQueued) std::snprintf(state, sizeof state, "queued");
        else if (s.state == kSlotAway || s.state == 4) std::snprintf(state, sizeof state, "airborne");
        else if (s.state == kSlotLost) std::snprintf(state, sizeof state, "lost");
        const PlaneRow* pr = plane(cls);
        slotLine(lines[n++], 96, i + 1, pr ? pr->name : "plane", s.state == kSlotAway ? s.planesOut() : s.planes, labelOf(cls, s.ordnance), state);
    }
    int hangar[kRoles] = {};
    for (StockItem& item : base->stock) { const int r = baseRole(numberOf(item.cls.get()), true); if (r < kRoles) hangar[r] += item.planes; }
    Unit* target = nullptr;
    const Target tk = targetOf(base, &target);
    char crew[16] = "free";
    if (b.crewFreeAt > t) clock(crew, sizeof crew, b.crewFreeAt - t);
    std::snprintf(lines[n++], 96, "Hangar %d F / %d B / %d T   outside %d / %d   crew %s   target %s", hangar[0], hangar[1], hangar[2],
                  call<s32>(::game::exe::fn::planes::committed, base), base->mostPlanes, crew, targetName(tk));
    if (t - b.messageAt < 8.0f && n < most) std::snprintf(lines[n++], 96, "%s", b.message);
    return n;
}
// 1..3 = preset, 11..13 = save as preset, 20 = launch all
void act(AirBase* base, BaseState& b, int action) {
    char text[96];
    if (action >= 1 && action <= kPresets) {
        const bool setup = isSetup(b.launched, now(), settings().setupSeconds);
        applyPreset(base, b, action, setup);
        std::snprintf(text, sizeof text, "Preset %d (%s)%s", action, profileOf(profile(), b.carrierCls).preset[action - 1].name,
                      setup ? "" : ": squadrons rearm (hangar stays)");
        say(b, text);
    } else if (action >= 11 && action < 11 + kPresets) {
        savePreset(base, b, action - 10);
        std::snprintf(text, sizeof text, "Saved as preset %d of %s", action - 10, carrier(b.carrierCls) ? carrier(b.carrierCls)->name : "this class");
        say(b, text);
    } else if (action == 20) launchAll(base, b);
}
// TEST ONLY ([airgroup] test_actions, written by the flight into the test package): the actions at their mission seconds on the player's
// first carrier, and the panel's lines in the log every 20 s (the hidden flight cannot open the Support Manager)
void testActions(AirBase* base, BaseState& b, float t) {
    if (!g_testBase) g_testBase = base;
    if (g_testBase != base) return;
    while (g_testNext < settings().test.size() && t >= settings().test[g_testNext].first) {
        x32::glog("airgroup: TEST action %d at %.1f s", settings().test[g_testNext].second, t);
        act(base, b, settings().test[g_testNext++].second);
    }
    if (t - g_testLog < 20.0f) return;
    g_testLog = t;
    char lines[12][96];
    const int n = panelOf(base, b, lines, 12);
    for (int i = 0; i < n; ++i) x32::glog("airgroup: PANEL %.0f | %s", t, lines[i]);
}
}  // namespace

// ---- for the Support Manager (menu/airgroup_panel.cpp). Lines of the panel; 0 = the unit is no carrier of the player that we know
BaseState* playerBase(u32 unit, AirBase** base) {
    *base = carrierBase(unit);
    if (!settings().on || !*base) return nullptr;
    auto it = g_bases.find(*base);
    return it == g_bases.end() || !it->second.player ? nullptr : &it->second;
}
int airgroupPanel(u32 unit, char (*lines)[96], int most) {
    const std::lock_guard<std::recursive_mutex> hold(g_basesLock);
    AirBase* base = nullptr;
    BaseState* b = playerBase(unit, &base);
    return b ? panelOf(base, *b, lines, most) : 0;
}
void airgroupKey(u32 unit, int action) {
    const std::lock_guard<std::recursive_mutex> hold(g_basesLock);
    AirBase* base = nullptr;
    if (BaseState* b = playerBase(unit, &base)) act(base, *b, action);
}
}  // namespace game::planes

namespace x32 {
bool rep_on(const char* module, u32 va);
Fn wrap_fn(u32 va, Fn f);
// replace_install() calls it after the last row is in the table (clean\replace.cpp)
void airgroup_install() {
    using namespace game::planes;
    if (!settings().on) { glog("airgroup: off ([airgroup] on=0)"); return; }
    struct Hook { u32 va; Fn fn; Fn* next; const char* name; };
    const Hook hooks[] = {
        {::game::exe::fn::other::BSP_AirOps_UpdateSlots, &slotsStep, &g_slotsNext, "AirOps_UpdateSlots"},
        {::game::exe::fn::other::BSP_AirOps_QueuedSlotWait, &queueStep, &g_queueNext, "AirOps_QueuedSlotWait"},
    };
    int on = 0;
    for (const Hook& h : hooks) {
        if (!rep_on("airgroup", h.va)) continue;
        const Fn f = wrap_fn(h.va, h.fn);
        if (f && f != h.fn) { *h.next = f; ++on; continue; }
        if (f) wrap_fn(h.va, f);
        glog("airgroup: no %s to wrap", h.name);
    }
    glog("airgroup: %d of 2 air base steps wrapped (presets, rearm time, hold of the start queue), rearm_scale %.2f, setup %.0f s, AI presets %d",
         on, settings().rearmScale, settings().setupSeconds, settings().ai ? 1 : 0);
}
}  // namespace x32
