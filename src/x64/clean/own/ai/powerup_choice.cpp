// powerup_choice.cpp - when and on whom the computer uses the powerups of a party: near a fight of two groups that are about as strong.
#include "own/ai/ranges.h"
#include "group.h"
#include "judgement.h"
#include "unit_values.h"
#include <vector>

namespace game::ai {
namespace {
constexpr float kFightDistance = ranges::fightMetres, kFullValueDistance = 500.0f;       // metres
constexpr float kLeastWeight = 15.0f, kLeastShare = 0.5f;                    // smaller groups and one-sided fights are not worth a powerup
enum PowerupAction : s32 { kBringsUnits = 1, kChangesUnits = 2 };
enum PowerupScope : s32 { kOwnUnit = 1, kEnemyUnit = 2, kOwnParty = 4, kOwnSide = 5 };

struct Fight { Group *own, *enemy; float heat; };                            // heat: the strength of the enemy, less when he is far
struct Choice { float value = 0.0f; Unit* target = nullptr; Powerup* powerup = nullptr; };

std::vector<Fight> fightsOf(const PartyBrain* brain) {
    std::vector<Fight> fights;
    for (Ref<Group> own : groupsOfSide(brain->side)) {
        if (own->party != brain->party || !own->leader()) continue;
        for (Ref<Group> enemy : groupsOfSide(brain->side == 0 ? 1 : 0)) {
            if (!enemy->leader()) continue;
            const float square = squareOfDistance(leaderPoint(own.get()), leaderPoint(enemy.get()));
            if (square > kFightDistance * kFightDistance) continue;
            const float ours = totalWeight(own.get()), theirs = totalWeight(enemy.get());
            if (ours < kLeastWeight || ours * kLeastShare > theirs || theirs * kLeastShare > ours) continue;
            fights.push_back({own.get(), enemy.get(), theirs / std::max(square, kFullValueDistance * kFullValueDistance)});
        }
    }
    return fights;
}
void improve(Choice& best, float value, Unit* target) {
    if (value <= best.value) return;
    best.value = value;
    best.target = target;
}
// new units beside the own leader, or over the first enemy that the powerup can be used on
Choice bestSupport(const PowerupClass* type, const std::vector<Fight>& fights) {
    Choice best;
    for (const Fight& fight : fights) {
        if (type->scope == kOwnUnit) {
            Unit* leader = fight.own->leader();
            if (affects(type, leader)) improve(best, supportValue(fight.enemy, type) * fight.heat, leader);
        } else if (type->scope == kEnemyUnit) {
            for (Ref<Unit> unit : fight.enemy->members) {
                if (!affects(type, unit.get())) continue;
                improve(best, supportValue(fight.enemy, type) * fight.heat, unit.get());
                break;
            }
        }
    }
    return best;
}
Choice bestChange(const PowerupClass* type, const std::vector<Fight>& fights, const PartyBrain* brain) {
    Choice best;
    if (type->scope == kOwnParty) best.value = powerupGainOfParty(brain->party, type);
    if (type->scope == kOwnSide) best.value = powerupGainOfSide(brain->side, type);
    if (type->scope != kOwnUnit && type->scope != kEnemyUnit) return best;
    for (const Fight& fight : fights)
        for (Ref<Unit> unit : (type->scope == kOwnUnit ? fight.own : fight.enemy)->members)
            if (affects(type, unit.get())) improve(best, powerupGain(unit.get(), type) * fight.heat, unit.get());
    return best;
}
void considerPowerups(PartyBrain* brain) {
    Vector<Ref<Powerup>> ready{};
    listReadyPowerups(brain->party, &ready);
    const std::vector<Fight> fights = ready.isEmpty() ? std::vector<Fight>{} : fightsOf(brain);
    Choice best;
    if (!fights.empty()) for (Ref<Powerup> powerup : ready) {
        const PowerupClass* type = powerup->type.get();
        Choice choice = type->action == kBringsUnits ? bestSupport(type, fights) : type->action == kChangesUnits ? bestChange(type, fights, brain) : Choice{};
        if (choice.value <= best.value) continue;
        best = choice;
        best.powerup = powerup.get();
    }
    if (best.powerup) usePowerup(best.powerup, brain->party, best.target);   // one at a time
    ready.destroy();
}
x32::Rep rows[] = {{0xA179E0, "ai_rules", "considerPowerups", GAME_MEMBER(considerPowerups)}};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
