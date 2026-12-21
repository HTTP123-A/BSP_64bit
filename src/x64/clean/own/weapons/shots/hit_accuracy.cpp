// hit_accuracy.cpp - how good a shooter hits: tables of the settings by kind of weapon, distance and skill. The place to tune the computer's aim.
#include "../own_functions.h"
#include "../../shared/owners.h"
#include "shots_types.h"
#include "own/ships/unit_state.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::shots {
namespace {
struct Accuracy {
    static constexpr int kSkills = 10;                                    // entry i stands for skill 0.1 * (i + 1)
    float nearEnds, farBegins;                                            // between them the two tables are mixed
    float nearTable[kSkills], farTable[kSkills];
    u32 unknown58;
};
FIELD_AT(Accuracy, farTable, 0x30);
float tableAt(const float* table, float skill) {
    const game::WorkingPrecision kept;                                        // 8384B7: both entries times their shares, then the sum is stored
    const double tenths = kept(double(skill) * 10.0);
    const s32 i = static_cast<s32>(std::clamp(tenths, 1.0, double(Accuracy::kSkills - 1))) - 1;
    const float share = std::clamp(float(kept(tenths - (i + 1))), 0.0f, 1.0f), rest = float(kept(1.0 - share));
    return float(kept(kept(double(table[i + 1]) * share) + kept(double(table[i]) * rest)));
}
float accuracyAt(const Accuracy* a, float distance, float skill) {
    const float nearPart = ramp(a->nearEnds, 1.0f, a->farBegins, 0.0f, distance);
    return tableAt(a->nearTable, skill) * nearPart + tableAt(a->farTable, skill) * (1.0f - nearPart);
}
Accuracy* setDefaults(Accuracy* a) {
    a->nearEnds = 100.0f;
    a->farBegins = 200.0f;
    std::fill(std::begin(a->nearTable), std::end(a->nearTable), 0.5f);
    std::fill(std::begin(a->farTable), std::end(a->farTable), 0.5f);
    return a;
}
struct Settings { u8 unknown000[0x240]; u8 tables[4][0x58]; };            // artillery, anti-air, torpedoes, depth charges
const Accuracy* tableOf(const Settings* settings, s32 category) {
    s32 table = -1;
    switch (category) {
    case kLightArtillery: case kMediumArtillery: case kHeavyArtillery: case kDualPurpose: table = 0; break;
    case kMachineGun: case kFlak: table = 1; break;
    case kTorpedoTube: table = 2; break;
    case 8: case 9: table = 3; break;
    default: return nullptr;
    }
    return reinterpret_cast<const Accuracy*>(settings->tables[table]);
}
float accuracyOf(const Settings* settings, s32 category, float distance, float skill) {
    const Accuracy* table = tableOf(settings, category);
    return table ? accuracyAt(table, distance, skill) : 1.0f;
}
// ? the part of the range where a shooter of that skill hits as often as wanted
float goodRange(const Settings* settings, s32 category, float wanted, float range, float skill) {
    const Accuracy* table = tableOf(settings, category);
    return table ? callFloat(exe::fn::settings::accuracyOf, table, {wanted, skill}) * range : range;
}
struct TorpedoSkill { float first, second, unknown08[3]; };               // ? of the computer's torpedo crews, one line per skill; the table begins 0x14 later
struct TorpedoBot { u8 unknown00[0x34]; s32 skill; u8 unknown38[0x20]; Ref<Gun> tube; };
FIELD_AT(TorpedoBot, tube, 0x58);
float torpedoAttackRange(const TorpedoBot* bot, float wanted, bool useFirst) {
    const TorpedoSkill& skill = (&global<TorpedoSkill>(global<u32>(exe::var::skills::torpedo) + 0x14))[bot->skill];
    const GunClass* cls = bot->tube->cls.get();
    const float range = cls->ammunitionCount != 0 ? cls->ammunition->shot->range : 1.0f;
    return goodRange(call<const Settings*>(exe::fn::settings::get, 0), kTorpedoTube, wanted, range, useFirst ? skill.first : skill.second);
}

// ---- how far apart the shells of the player's ship fall: better while he holds his fire or better while he fires, by the settings
struct SpreadSettings { u8 unknown00[0x30]; float growsFor, staysFor, growsZoomed, grows, shrinks; };
void stepSpread(Entity* ship, float seconds) {
    units::Fire& fire = units::stateOf(ship).fire;
    if (!call<bool>(exe::fn::unit::isLocalPlayersRole, ship, {4})) { fire.spread = 1.0f; return; }
    const float now = gameTime();
    const u8* trigger = call<const Ref<u8>*>(exe::fn::input::get, 0)[1].get() + 0x1CB0;
    const bool held = trigger[0x28] && *reinterpret_cast<const float*>(trigger + 0x24) > 0.0f;
    float pause = 0.0f;
    if (held && (fire.triggerWasHeld || fire.artilleryAt >= fire.triggerAt)) {
        fire.triggerAt = now;
        fire.triggerWasHeld = 1;
    } else {
        fire.triggerWasHeld = 0;
        pause = now - fire.triggerAt;
    }
    const u32 camera = global<u32>(owners::view<u32>() + 0xCC);
    const bool zoomed = global<u32>(camera + 0x4C) != 0;
    const auto* s = call<const SpreadSettings*>(exe::fn::settings::get, 0);
    if (pause <= s->growsFor) {
        if (fire.spread < 1.0f) fire.spread = std::min(fire.spread + (zoomed ? s->growsZoomed : s->grows) * seconds, 1.0f);
    } else if (pause > s->growsFor + s->staysFor && fire.spread > 0.0f) fire.spread = std::max(fire.spread - s->shrinks * seconds, 0.0f);
}

// ---- small questions about targets
struct TargetValues { u8 unknown000[0x764]; float ofSubmarine, ofOthers; };
float valueOf(const TargetValues* cls, const Entity* target) {
    constexpr s32 kSubmarine = 8;
    return target->isKindOf(kSubmarine) ? cls->ofSubmarine : cls->ofOthers;
}
struct VehicleClass { u32 table; u8 unknown004[0x4FC]; float topSpeed; u8 unknown504[0x304]; u8 isBig; };                            // ? words
FIELD_AT(VehicleClass, topSpeed, 0x500); FIELD_AT(VehicleClass, isBig, 0x808);
bool isSmallCraft(const VehicleClass* cls) {                              // torpedo boats and small landing ships
    constexpr s32 kTorpedoBoat = 14, kLandingShip = 12;
    const auto isKind = [cls](s32 kind) { return callVirtual<bool>(cls, 6, {kind}); };
    return isKind(kTorpedoBoat) || (isKind(kLandingShip) && !cls->isBig);
}
s32 isFastSmallCraft(const VehicleClass* cls) {                           // torpedoes are no use against them
    constexpr float kTwentyMilesPerHour = 8.93894672f;
    return isSmallCraft(cls) && cls->topSpeed >= kTwentyMilesPerHour;
}
struct SubmarineUnit : Entity { u8 unknown150[0x1200 - 0x150]; float deckHeight; };                                                  // ?
bool canUseDeckGun(SubmarineUnit* submarine) { return positionOf(submarine).y > submarine->deckHeight - 3.0f; }

x32::Rep rows[] = {
    {0x827F70, "weapon_accuracy", "isSmallCraft", GAME_MEMBER(isSmallCraft)},
    {0x828EC0, "weapon_accuracy", "isFastSmallCraft", GAME_MEMBER(isFastSmallCraft)},
    {0x836EB0, "weapon_accuracy", "valueOf", GAME_MEMBER(valueOf)},
    {0x836EF0, "weapon_accuracy", "setDefaults", GAME_MEMBER(setDefaults)},
    {0x8383D0, "weapon_accuracy", "accuracyAt", GAME_MEMBER(accuracyAt)},
    {0x8386F0, "weapon_accuracy", "accuracyOf", GAME_MEMBER(accuracyOf)},
    {0x8387B0, "weapon_accuracy", "goodRange", GAME_MEMBER(goodRange)},
    {0x8527A0, "weapon_accuracy", "canUseDeckGun", GAME_MEMBER(canUseDeckGun)},
    {0x901BA0, "weapon_accuracy", "torpedoAttackRange", GAME_MEMBER(torpedoAttackRange)},
    {0x95DC40, "weapon_accuracy", "stepSpread", GAME_MEMBER(stepSpread)},
};
extern "C" const x32::Fn k3a_00827F70 = GAME_MEMBER(isSmallCraft); extern "C" void k3_00827F70(x32::Cpu& c) { k3a_00827F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00828EC0 = GAME_MEMBER(isFastSmallCraft); extern "C" void k3_00828EC0(x32::Cpu& c) { k3a_00828EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008386F0 = GAME_MEMBER(accuracyOf); extern "C" void k3_008386F0(x32::Cpu& c) { k3a_008386F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008527A0 = GAME_MEMBER(canUseDeckGun); extern "C" void k3_008527A0(x32::Cpu& c) { k3a_008527A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00901BA0 = GAME_MEMBER(torpedoAttackRange); extern "C" void k3_00901BA0(x32::Cpu& c) { k3a_00901BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00836EF0 = GAME_MEMBER(setDefaults); extern "C" void k3_00836EF0(x32::Cpu& c) { k3a_00836EF0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::shots
namespace weapons::own {
bool canUseDeckGun(void* submarine) { return shots::canUseDeckGun(static_cast<shots::SubmarineUnit*>(submarine)); }
}  // namespace weapons::own
