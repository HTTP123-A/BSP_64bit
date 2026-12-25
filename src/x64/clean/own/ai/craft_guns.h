// craft_guns.h - ours ([assault] craft_mg, ships/assault.h): which targets the machine guns of a landing craft take. Called by the gunnery
// AI's target test (863990, ai/gunnery_rules.cpp isInReach, before 8633D0): the shore first (forts, gun pits,
// headquarters, coast guns and airfields: the game's table ranks none of them for machine guns), a plane only when it is close and low.
// Reads the units through the commander's own types (units.h, ai_calls.h): no field by number here.
#pragma once
#include <cmath>
#include "ai_calls.h"
#include "own/ships/assault.h"
#include "own/weapons/aa/aa_layers_shots.h"

namespace game::ai {
enum class CraftGuns : s32 { kGameRules = 0, kShore = 1, kRefuse = 2 };
// `unit`: the unit whose gunnery asks, `category`: the gun category of the ask (1: machine guns), `target`: the candidate
// ours ([aa] layers, weapons/aa/aa_layers.cpp): the same first question also gives heavy AA guns their reach against a plane of this height
inline void askLayer(const Unit* unit, s32 category, const Unit* target) {
    aa_layers::Listing& list = aa_layers::listing();
    if (list.unit == nullptr) return;
    list.lower();
    if (!target || list.unit != unit || (category != 5 && category != 6)) return;
    const Vec3 &at = positionOf(target), &from = positionOf(unit);
    const float dx = from.x - at.x, dy = from.y - at.y, dz = from.z - at.z;
    list.ask(unit, category, std::sqrt(dx * dx + dy * dy + dz * dz), at.y);
}
inline CraftGuns craftGunAim(const Unit* unit, s32 category, const Unit* target) {
    askLayer(unit, category, target);
    const assault::Settings& s = assault::settings();
    if (!s.craftMg || category != 1 || !unit || !target) return CraftGuns::kGameRules;
    const ShipClass* const cls = static_cast<const Ship*>(unit)->type.get();     // its VehicleClass; the row number at +70h
    if (!cls || !assault::isCraft(s, cls->id)) return CraftGuns::kGameRules;
    const auto is = [target](s32 kind) { return isKind(target, static_cast<UnitKind>(kind)); };
    assault::TargetFacts facts{};
    facts.shore = is(assault::kFort) || is(assault::kHeadquarters) || is(assault::kCoastGun) || is(assault::kAirfield);
    facts.plane = !facts.shore && (is(assault::kPlane) || is(assault::kSquadron) || is(assault::kKamikaze));
    if (!facts.shore && !facts.plane) return CraftGuns::kGameRules;
    if (facts.shore && (target->side == unit->side || target->side > 1)) return CraftGuns::kRefuse;   // own side or neutral
    const Vec3& at = positionOf(target);
    const Vec3& from = positionOf(unit);
    const float dx = from.x - at.x, dy = from.y - at.y, dz = from.z - at.z;
    facts.distance = std::sqrt(dx * dx + dy * dy + dz * dz);
    facts.height = at.y;
    const assault::CraftAim aim = assault::craftAim(s, facts);
    return aim == assault::CraftAim::Shore ? CraftGuns::kShore : aim == assault::CraftAim::No ? CraftGuns::kRefuse : CraftGuns::kGameRules;
}
}  // namespace game::ai
