// spawn_choice.cpp - which units a party should buy against given targets, and how badly a headquarters needs help.
#include "group.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "judgement.h"
#include "unit_values.h"
#include <cstdio>
#include "../exe/addresses.h"

namespace game::ai {
namespace {
constexpr s32 kMostAttackers = 64;                                           // the game has no limit: classes that cost nothing could go on for ever
using Classes = Vector<Ref<const VehicleClass>>;

struct SpawnRules {                                                          // what stays the same during one search
    const UnitValues* targets;
    const Point* place;                                                      // null = the distance is given
    float distance, speedFactor;
    u32 isDefence;
    bool costCounts;                                                         // island capture; in the other modes all classes cost the same
};
struct BestClass { const VehicleClass* type; float weight, value; };

float bonusOfLast(const UnitValues& attackers) {                             // of the new one with each of the others
    float sum = 0.0f;
    const s32 last = attackers.size() - 1;
    for (s32 i = 0; i < last; ++i) sum += pairBonus(attackers[i].type.get(), attackers[last].type.get());
    return sum;
}
float costFactor(float spent, float cost) {                                  // a dear class counts less, and the less so the more was spent before
    const float part = std::clamp(tuning().groupCostModifier, 0.0f, 1.0f);
    return 1.0f - part + part * spent / (cost + spent);
}
void tryClass(const VehicleClass* type, UnitValues& attackers, float spent, const SpawnRules& rules, BestClass& best) {
    attackers.append(valueOf(type, rules.place));
    const float value = attackValue(&attackers, rules.targets, true, rules.distance, rules.isDefence, rules.speedFactor) + bonusOfLast(attackers);
    if (value > 0.0f) {
        const float counter = attackValue(rules.targets, &attackers, false, 100.0f, 0, 1.0f);
        float weight = tuning().attackerMul * value - tuning().targetMul * counter;
        if (rules.costCounts && spent > 0.1f) weight *= costFactor(spent, static_cast<float>(type->cost));
        if (weight > best.weight) best = {type, weight, value};
    }
    attackers.last.address -= sizeof(UnitValue);
}
// puts the classes to buy behind those that are in attackers already, never above limit, until goal is spent; answers the value of the whole group
float composeAttackers(UnitValues* attackers, const UnitValues* targets, const Classes* classes, float limit, float goal, const Vec3* where, u32 isDefence, bool mayMix, float distance) {
    const Point place{where->x, where->z};
    const SpawnRules rules{targets, distance < 0.0f ? &place : nullptr, distance, (isDefence & 0xFF) != 0 ? defenceFactor() : 1.0f, isDefence, gameMode() < kDuel};
    float spent = 0.0f, value = 0.0f, threshold = rules.costCounts ? 0.001f : -1e8f;
    const VehicleClass* first = nullptr;
    bool isTight = false;                                                    // something did not fit: from now on only what fits
    for (s32 count = 0; spent < goal && count < kMostAttackers; ++count) {
        BestClass best{nullptr, threshold, 0.0f};
        for (Ref<const VehicleClass> type : *classes) {
            if (isTight && static_cast<float>(type->cost) + spent > limit) continue;
            if (first && !mayMix && isKind(first, kPlane) != isKind(type.get(), kPlane)) continue;                      // ships or planes, not both
            tryClass(type.get(), *attackers, spent, rules, best);
        }
        if (!best.type) break;
        if (!first) first = best.type;
        const float cost = static_cast<float>(best.type->cost);
        if (rules.costCounts && !isTight && cost + spent > limit) {
            if (spent > goal * 0.75f) break;
            isTight = true;
            continue;
        }
        spent += cost;
        attackers->append(valueOf(best.type, rules.place));
        value = threshold = best.value;                                      // the game compares the next WEIGHT with this value
    }
    return value;
}

// ---- how badly a headquarters needs defenders
struct DefenceNeed {
    float threat, weight;                                                    // weight = threat * importance
    float ownIdle, enemy, enemyWeak;                                         // sums of capture weights
    float importance, cost;                                                  // cost: resource points that should go there
    UnitValues enemies;
};
AT(DefenceNeed, enemies, 0x1C);
bool isWeakOnLand(const Unit* unit) {                                        // ? torpedo boats, and planes without bombs
    if (unit->classId == kTorpedoBoat) return true;
    if (unit->classId != kSquadron) return false;
    const s32 ordnance = ordnanceOf(static_cast<const Squadron*>(unit));
    return ordnance == 0 || ordnance == 2 || ordnance == 3;
}
bool isFreeToDefend(const Unit* unit) {                                      // in a group that neither attacks nor moves
    const Command* command = unit->group ? unit->group->command.get() : nullptr;
    return command && !isCommand(command, kAttack) && !isCommand(command, kMove);
}
void writeNeed(String* text, const DefenceNeed& need) {
    char line[256];
    const int length = std::snprintf(line, sizeof line, "threat: %.2f\n=((%.2f-%.2f)-%.2f)\nweight: %.2f=%.2fx%.2f\nres. req: %.2f=%.2f/%.2f", need.threat, need.enemy, need.enemyWeak, need.ownIdle,
                                     need.weight, need.importance, need.threat, need.cost, need.enemy, 1.0f / tuning().capturePointCost);
    text->assign({line, static_cast<size_t>(std::clamp(length, 0, static_cast<int>(sizeof line) - 1))});
}
float defenceNeed(s32 side, const Headquarters* home, DefenceNeed* out, String* text) {
    const s32 enemySide = side == 0 ? 1 : 0;
    const float reach = tuning().defendCollect;
    DefenceNeed need{};
    for (Unit* unit : chainOf(kAllUnits)) {
        if (isKind(unit, kHeadquarters)) continue;
        const float weight = captureWeight(unit);
        if (weight <= 0.0f || squareOfDistance(positionOf(home), positionOf(unit)) >= reach * reach) continue;
        if (unit->side == side) {
            if (isFreeToDefend(unit)) need.ownIdle += weight;
        } else if (unit->side == enemySide) {
            need.enemy += weight;
            if (isWeakOnLand(unit)) need.enemyWeak += weight;
            if (out) out->enemies.append(valueOf(unit, 1));
        }
    }
    need.threat = need.enemy - need.enemyWeak - need.ownIdle;
    need.importance = scriptNumber(home, "StrategicGain", 0.0f) + 1.0f;
    need.weight = need.importance * need.threat;
    need.cost = std::max(tuning().capturePointCost * need.enemy * tuning().defendCostMul, tuning().defendLeastCost);
    if (out) {
        need.enemies = out->enemies;
        *out = need;
    }
    if (text) writeNeed(text, need);
    return need.threat;
}
x32::Rep rows[] = {
    {0xA0D1D0, "ai_rules", "composeAttackers", GAME_REGISTERS(composeAttackers)},
    {0xA243D0, "ai_rules", "defenceNeed", GAME_REGISTERS(defenceNeed)},
};
extern "C" const x32::Fn k3a_00A0D1D0 = GAME_REGISTERS(composeAttackers); extern "C" void k3_00A0D1D0(x32::Cpu& c) { k3a_00A0D1D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A243D0 = GAME_REGISTERS(defenceNeed); extern "C" void k3_00A243D0(x32::Cpu& c) { k3a_00A243D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
