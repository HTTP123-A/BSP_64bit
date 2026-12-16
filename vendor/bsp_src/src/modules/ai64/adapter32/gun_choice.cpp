// gun_choice.cpp - [ai_clean] target=1: our rule (modules/ai/clean/gun_target.h) picks the ship a gun shoots at on its own. CHUA THU in game.
// BSP.exe chooses on its own copy of the world; when it has no answer (reasons are counted, the first ones logged) the same rule runs here.
// A gun chooses when its timer runs out, in the second half of a fixed step. After the first half (all poses done, mirror frame written) this file sends
// the lists of known enemies - facts, no positions - and the guns that are due; ai64.cpp carries the message. When a gun then asks, its question must
// still be the one that was sent (owner, range, wishes, the list, who is dead), else the answer is not used.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <unordered_map>
#include <vector>
#include "ultra.h"
#include "ai64_api.h"
#include "lg_choice.h"
#include "../../ai/game_calls.h"
#include "../../../dll/features/ai_clean.h"

namespace ultra::ai64 {
namespace {
using namespace ai::objects;
constexpr uintptr_t kChoose = ::game::exe::fn::ai::BSP_AutoTarget_ScanPartyList, kMaySwitch = ::game::exe::fn::ai::BSP_AutoTarget_SwitchAllowed;
constexpr uint32_t kForget = 400;                                            // steps without a choice until a gun is not expected any more
constexpr float kAlmostDue = 0.0501f;                                        // a step is 0.05 s

enum Why : int { kAnswered, kNoHost, kNoFrame, kNoAnswer, kNewGun, kNotExpected, kTooMany, kNoOwnerRow, kNoEnemyRow, kUnknownOrder, kGunChanged, kListChanged, kWhyCount };
const char* const kWhyText[kWhyCount] = {"-", "no BSP.exe", "no mirror frame in this step", "no answer in time", "first choice of this gun", "its timer was not expected to run out in this step",
    "too many enemies for one message", "the gun's unit has no usable row in the mirror", "an enemy has no usable row in the mirror", "an enemy outside of the map with an unknown order",
    "range, unit or wishes changed since the question", "the list or who is dead changed since the question"};

struct Gun {
    TargetChoice* choice;
    uint32_t lastStep;                                                       // when it chose
    uint32_t askedStep, askedIndex;
    bool hitsSubmerged;                                                      // seen at its last choice
    lg::ChoiceAnswer answer;
};
bool g_on, g_host;
SRWLOCK g_lock = SRWLOCK_INIT;                                               // for guns and gunAt: choices run on several threads
std::vector<Gun> g_guns;
std::unordered_map<const TargetChoice*, uint32_t> g_gunAt;
// the question of this step, not changed while the guns choose
std::vector<lg::ChoiceRow> g_rows;
std::vector<lg::ChoiceGun> g_asked;
std::vector<int32_t> g_classes;                                              // class bit i = is of kind g_classes[i]
std::vector<uint8_t> g_message;
uint32_t g_step = 0xFFFFFFFFu;
Why g_stepWhy = kNoFrame;
volatile long g_whyCount[kWhyCount], g_logged, g_choices, g_byHost, g_here, g_switchCalls;

// ---- what the rule wants to know
uint32_t nameOf(const Unit* unit) { return addressOf(unit); }
const SideNode* knownEnemies(const Unit* owner) { return sideOf(owner->side)->knownEnemies; }
int wishCount(const TargetChoice* c) { return static_cast<int>(c->wishesEnd - c->wishes); }
ai::MapRect mapRect() { const MapBounds& b = mapBounds(); return {b.minX, b.minZ, b.maxX, b.maxZ}; }
bool isPartOfKind(const Part* part, int32_t kind) { return vcall<bool, 0x5C>(part, kind); }
bool hitsSubmerged(const Unit* owner) {
    for (const Part* p = owner->parts; p != nullptr; p = p->next) if (isPartOfKind(p, kWeaponPart) && (p->weapon->type == 8 || p->weapon->type == 9)) return true;
    return false;
}
ai::TargetRow factsOf(Unit* unit, const ai::MapRect& map, const int32_t* kinds, int kindCount) {
    ai::TargetRow row{};
    row.id = nameOf(unit);
    if (const TargetInfo* const info = targetInfo(unit); info != nullptr && info->untouchable != 0) { row.facts = ai::kUntouchable; return row; }
    if (!isKind(unit, kShip)) return row;
    row.facts = ai::kIsShip;
    if (unit->dead != 0) { row.facts |= ai::kDead; return row; }
    row.position = position(unit);
    if (ai::isOutside(map, row.position) && hasLeaveOrder(unit)) row.facts |= ai::kMayLeaveMap;
    for (int i = 0; i < kindCount; ++i) if (isKind(unit, kinds[i])) row.classes |= 1u << i;
    if (isKind(unit, kSubmarine)) {
        const auto* const submarine = static_cast<const Submarine*>(unit);
        row.facts |= ai::kIsSubmarine;
        row.depthA = submarine->surfaceDepthA;
        row.depthB = submarine->surfaceDepthB;
    }
    return row;
}

// ---- the choice made here
lg::ChoiceAnswer chooseHere(const TargetChoice* c) {
    ai::GunQuery gun{};
    int32_t kinds[ai::kMaxWishes];
    gun.position = position(c->owner);
    gun.range = c->range;
    gun.hitsSubmerged = hitsSubmerged(c->owner);
    gun.wishCount = std::min(wishCount(c), ai::kMaxWishes);
    for (int i = 0; i < gun.wishCount; ++i) {
        kinds[i] = c->wishes[i].kind;
        gun.wishes[i] = {static_cast<uint8_t>(i), c->wishes[i].flag};
    }
    const ai::MapRect map = mapRect();
    std::vector<ai::TargetRow> rows;                                         // a few choices per second: not worth keeping
    for (const SideNode* n = knownEnemies(c->owner); n != nullptr; n = n->next) if (Unit* const unit = n->unit()) rows.push_back(factsOf(unit, map, kinds, gun.wishCount));
    const ai::GunChoice best = ai::chooseGunTarget(gun, map, rows.data(), static_cast<int>(rows.size()));
    return {lg::CS_OK, best.id, best.score, best.flag, {}};
}

// ---- BSP.exe's answer
bool sameGun(const TargetChoice* c, bool hits, const lg::ChoiceGun& asked) {
    if (wishCount(c) != static_cast<int>(asked.wishCount) || nameOf(c->owner) != asked.owner || c->range != asked.range || hits != (asked.hitsSubmerged != 0)) return false;
    for (uint32_t i = 0; i < asked.wishCount; ++i) if (c->wishes[i].flag != asked.wish[i].flag || c->wishes[i].kind != g_classes[asked.wish[i].classBit]) return false;
    return true;
}
bool sameList(const TargetChoice* c, const lg::ChoiceGun& asked) {
    uint32_t i = 0;
    for (const SideNode* n = knownEnemies(c->owner); n != nullptr; n = n->next, ++i) {
        if (i == asked.rowCount) return false;
        const Unit* const unit = n->unit();
        const lg::ChoiceRow& row = g_rows[asked.firstRow + i];
        if (row.unit != nameOf(unit)) return false;
        if ((row.facts & ai::kIsShip) != 0 && (unit->dead != 0) != ((row.facts & ai::kDead) != 0)) return false;
    }
    return i == asked.rowCount;
}
Why askHost(TargetChoice* c, lg::ChoiceAnswer& out) {
    if (!g_host) return kNoHost;
    const uint32_t step = stepNumber();
    const bool hits = hitsSubmerged(c->owner);                               // for the question of its next choice
    Gun gun{};
    AcquireSRWLockExclusive(&g_lock);
    const auto [at, isNew] = g_gunAt.try_emplace(c, static_cast<uint32_t>(g_guns.size()));
    if (isNew) g_guns.push_back({c, step, step - 1, 0, hits, {}});
    else {
        Gun& known = g_guns[at->second];
        gun = known;
        known.lastStep = step;
        known.hitsSubmerged = hits;
    }
    ReleaseSRWLockExclusive(&g_lock);
    if (isNew) return kNewGun;
    if (step != g_step) return kNoFrame;
    if (g_stepWhy != kAnswered) return g_stepWhy;
    if (gun.askedStep != step) return kNotExpected;
    if (gun.answer.state != lg::CS_OK) return gun.answer.state == lg::CS_OWNER ? kNoOwnerRow : gun.answer.state == lg::CS_ROW ? kNoEnemyRow : kUnknownOrder;
    const lg::ChoiceGun& asked = g_asked[gun.askedIndex];
    if (!sameGun(c, hits, asked)) return kGunChanged;
    if (!sameList(c, asked)) return kListChanged;
    out = gun.answer;
    return kAnswered;
}

// ---- in place of the game's functions
void __fastcall choose(TargetChoice* c) {
    InterlockedIncrement(&g_choices);
    lg::ChoiceAnswer best{};
    const Why why = askHost(c, best);
    if (why == kAnswered) InterlockedIncrement(&g_byHost);
    else {
        InterlockedIncrement(&g_here);
        if (InterlockedIncrement(&g_whyCount[why]) <= 8 && InterlockedIncrement(&g_logged) <= 40) Log("gun_choice: step %u gun %p not answered by BSP.exe: %s", stepNumber(), static_cast<void*>(c), kWhyText[why]);
        best = chooseHere(c);
    }
    c->chosen = ptr<Unit>(best.unit);
    c->score = best.score;
    if (best.unit != 0) c->flag = best.flag;
}
bool __stdcall maySwitch(float newScore, float keptScore) {
    InterlockedIncrement(&g_switchCalls);
    return ai::maySwitch(newScore, keptScore);
}

// ---- the question, between the two halves of a step: no other thread touches the guns
bool readGun(const TargetChoice* c, int32_t& side, lg::ChoiceGun& gun, Wish* wishes) {      // false: not due, or the gun is gone
    __try {
        if (c->timer > kAlmostDue) return false;
        const Unit* const owner = c->owner;
        if (!Ptr(owner) || !Ptr(c->director()) || static_cast<uint32_t>(owner->side) > 2) return false;
        const int count = wishCount(c);
        if (count < 0 || count > static_cast<int>(lg::kChoiceMaxWishes)) return false;
        side = owner->side;
        gun.owner = nameOf(owner);
        gun.range = c->range;
        gun.wishCount = static_cast<uint32_t>(count);
        for (int i = 0; i < count; ++i) wishes[i] = c->wishes[i];
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
int classBit(int32_t kind) {                                                 // -1 = no bit left
    for (size_t i = 0; i < g_classes.size(); ++i) if (g_classes[i] == kind) return static_cast<int>(i);
    if (g_classes.size() == 32) return -1;
    g_classes.push_back(kind);
    return static_cast<int>(g_classes.size()) - 1;
}
void forgetIdleGuns(uint32_t step) {
    for (uint32_t i = 0; i < g_guns.size();) {
        if (step - g_guns[i].lastStep <= kForget) { ++i; continue; }
        g_gunAt.erase(g_guns[i].choice);
        if (i + 1 < g_guns.size()) { g_guns[i] = g_guns.back(); g_gunAt[g_guns[i].choice] = i; }
        g_guns.pop_back();
    }
}
void collectGuns(uint32_t step, std::vector<int32_t>& sides) {
    for (Gun& known : g_guns) {
        lg::ChoiceGun gun{};
        Wish wishes[lg::kChoiceMaxWishes];
        int32_t side = 0;
        if (g_asked.size() >= lg::kChoiceMaxGuns || !readGun(known.choice, side, gun, wishes)) continue;
        gun.hitsSubmerged = known.hitsSubmerged;
        bool ok = true;
        for (uint32_t k = 0; ok && k < gun.wishCount; ++k) {
            const int bit = classBit(wishes[k].kind);
            ok = bit >= 0;
            gun.wish[k] = {static_cast<uint8_t>(bit), wishes[k].flag};
        }
        if (!ok) continue;
        known.askedStep = step;
        known.askedIndex = static_cast<uint32_t>(g_asked.size());
        known.answer.state = lg::CS_UNKNOWN;
        g_asked.push_back(gun);
        sides.push_back(side);
    }
}
bool collectEnemies(const std::vector<int32_t>& sides, const ai::MapRect& map) {      // false: too many
    struct { uint32_t first, count; bool done; } lists[3] = {};
    for (size_t i = 0; i < g_asked.size(); ++i) {
        auto& list = lists[sides[i]];
        if (!list.done) {
            list = {static_cast<uint32_t>(g_rows.size()), 0, true};
            for (const SideNode* n = sideOf(sides[i])->knownEnemies; n != nullptr; n = n->next) {
                if (g_rows.size() == lg::kChoiceMaxRows) return false;
                Unit* const unit = n->unit();
                const ai::TargetRow r = unit != nullptr ? factsOf(unit, map, g_classes.data(), static_cast<int>(g_classes.size())) : ai::TargetRow{};
                g_rows.push_back({r.id, r.facts, r.classes, r.depthA, r.depthB});
            }
            list.count = static_cast<uint32_t>(g_rows.size()) - list.first;
        }
        g_asked[i].firstRow = list.first;
        g_asked[i].rowCount = list.count;
    }
    return true;
}
template <class T> void append(const T* from, size_t count) {
    const auto* const bytes = reinterpret_cast<const uint8_t*>(from);
    g_message.insert(g_message.end(), bytes, bytes + count * sizeof(T));
}

void report(CompStats& s) {
    s.calls = g_choices;
    s.fallback = g_here;
    s.mode = "own64";
    char line[700] = "";
    int n = 0;
    for (int i = 1; i < kWhyCount; ++i) if (g_whyCount[i] != 0 && n < 600) n += snprintf(line + n, sizeof line - static_cast<size_t>(n), " [%ld] %.50s;", g_whyCount[i], kWhyText[i]);
    Log("gun_choice: choices=%ld by BSP.exe=%ld here=%ld switch=%ld. Not answered:%s", g_choices, g_byHost, g_here, g_switchCalls, n != 0 ? line : " none");
}
}  // namespace

void ChoiceNoFrame(uint32_t step) {
    g_step = step;
    g_stepWhy = kNoFrame;
}
bool ChoiceQuestion(uint32_t step, uint32_t frameNo, uint32_t waitUs, const void*& data, uint32_t& size, uint32_t& guns) {
    g_step = step;
    g_stepWhy = kNoAnswer;
    g_classes.clear();
    g_rows.clear();
    g_asked.clear();
    g_message.clear();
    std::vector<int32_t> sides;
    forgetIdleGuns(step);
    collectGuns(step, sides);
    guns = static_cast<uint32_t>(g_asked.size());
    if (guns == 0) return false;
    const ai::MapRect map = mapRect();
    if (!collectEnemies(sides, map)) { g_stepWhy = kTooMany; return false; }
    const lg::ChoiceHdr h{lg::kChoiceMagic, static_cast<uint32_t>(g_rows.size()), guns, frameNo, step, waitUs, {map.minX, map.minZ, map.maxX, map.maxZ}};
    append(&h, 1);
    append(g_rows.data(), g_rows.size());
    append(g_asked.data(), g_asked.size());
    data = g_message.data();
    size = static_cast<uint32_t>(g_message.size());
    return true;
}
void ChoiceAnswered(uint32_t step, const void* data, uint32_t size) {
    lg::ChoiceOutHdr o;
    if (size < sizeof o) return;
    std::memcpy(&o, data, sizeof o);
    if (o.magic != lg::kChoiceMagic || o.step != step || o.guns != g_asked.size() || size - sizeof o < uint64_t(o.guns) * sizeof(lg::ChoiceAnswer)) return;
    if (o.result != 0) { g_stepWhy = kNoFrame; return; }
    const uint8_t* const answers = static_cast<const uint8_t*>(data) + sizeof o;
    for (Gun& g : g_guns) if (g.askedStep == step) std::memcpy(&g.answer, answers + g.askedIndex * sizeof g.answer, sizeof g.answer);
    g_stepWhy = kAnswered;
}

void InstallChoice(bool host) {
    static const uint8_t kGameCode[6] = {0x53, 0x8B, 0xD9, 0x8B, 0x43, 0x14};
    g_host = host;
    g_on = HookJmp("gun_choice", kChoose, kGameCode, sizeof kGameCode, reinterpret_cast<const void*>(&choose));
    if (!g_on) return;
    CompRegister("gun_choice", "own64", &report);
    Log("gun_choice: on, BSP.exe %s - CHUA THU", host ? "answers" : "absent: the choice is made here");
}
void InstallSwitch() {                                                       // takes the place of the older copy
    if (g_on) aiclean::replaceOlderCopy(kMaySwitch, "gun_choice_switch", reinterpret_cast<const void*>(&maySwitch), 8, &g_switchCalls);
}
}  // namespace ultra::ai64
