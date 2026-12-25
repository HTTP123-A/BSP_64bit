// loadout_symbol.h - the symbol of a weapon set (Equipments of a plane class) on the support manager: the picture of its main strike weapon.
// The game shows the picture (SmallPayloadIcon / BigPayloadIcon) of the FIRST platform of the set. Every jet of the mod has its air-to-air rails first
// (stations 50, 51), so the sets with bombs and with cruise missiles showed the same missile as the ones with nothing but AIM-9.
// Now the platform with the strongest kind (loadout_kind.h) gives the picture; of equal ones the first, so a set of one kind looks as before.
// Users: own/menu/set_symbol.h (the screens), src/game/ui/gui/support_rings/chosen_entry.h, weapons/racks/launch.cpp (the pictures of a missile).
// Pictures and check over all planes: tools/loadout_icons/icons_stage.py (it reads kStrength and kMissilePictures from this file).
// No game calls: the offline test (clean/tests/loadout_symbol) includes it as it is.
#pragma once
#include <cstdint>
#include "loadout_kind.h"

namespace planes_loadout {

// what a set is taken for: the higher number wins
struct KindStrength { Kind kind; int strength; };
inline constexpr KindStrength kStrength[] = {
    {Kind::MissileLand, 8}, {Kind::MissileShip, 7}, {Kind::Torpedo, 6}, {Kind::Bomb, 5}, {Kind::Rocket, 4}, {Kind::DepthCharge, 3}, {Kind::Mine, 3},
    {Kind::MissileAir, 2}, {Kind::Gun, 1}, {Kind::Other, 1},               // Other: paratroopers, the gunnery target
};
constexpr int strengthOf(Kind kind) {
    for (const KindStrength& k : kStrength) if (k.kind == kind) return k.strength;
    return 0;
}
static_assert(sizeof(kStrength) / sizeof(*kStrength) == kKinds);

// the pictures of a missile by what it is for (its Lua row names those of the Ohka, whose shot kind it had once); atlas common_loadout_icons.ats.
// The piloted bombs keep the Ohka, a missile without a kind here (the ships' SAMs) keeps its look of missile_icons.h.
struct SymbolPictures { Kind kind; const char* smallPicture; const char* bigPicture; };
inline constexpr SymbolPictures kMissilePictures[] = {
    {Kind::MissileAir, "common/icons/payload/missile_air_s.tga", "common/icons/payload/missile_air_l.tga"},
    {Kind::MissileShip, "common/icons/payload/missile_ship_s.tga", "common/icons/payload/missile_ship_l.tga"},
    {Kind::MissileLand, "common/icons/payload/missile_land_s.tga", "common/icons/payload/missile_land_l.tga"},
};
constexpr const SymbolPictures* missilePictures(int32_t vehicle) {
    for (const SymbolPictures& p : kMissilePictures) if (p.kind == missileKindOf(vehicle)) return &p;
    return nullptr;
}

// ---- the set in memory: record {count, first node}; node {previous, next, item}; item {place, platform number, ...}; a platform's class has its
// ammunition at +74h, that its shot class at +34h, that its kind at +8 (as weapon_groups.h reads them)
namespace at { inline constexpr uint32_t recordFirst = 4, nodeNext = 4, nodeItem = 8, itemPlatform = 4, classAmmunition = 116, ammunitionShot = 52, shotKind = 8; }
inline uint32_t wordAt(uint32_t address) { return *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(address)); }
inline Kind kindOfShot(uint32_t shot) {
    const int32_t kind = static_cast<int32_t>(wordAt(shot + at::shotKind));
    const int64_t field = weapons::missile::vehicleFieldOf(kind);
    const uint32_t vehicle = field < 0 ? 0 : wordAt(shot + static_cast<uint32_t>(field));
    return kindOf(kind, vehicle ? static_cast<int32_t>(wordAt(vehicle + weapons::missile::kVehicleIdAt)) : 0);
}
// the shot class whose picture stands for the set, 0 = the set has none; classOf(platform number) = its loaded class (443490) or 0
template <class ClassOf> inline uint32_t symbolShot(uint32_t record, ClassOf&& classOf) {
    uint32_t best = 0;
    int strongest = -1;
    for (uint32_t node = record ? wordAt(record + at::recordFirst) : 0; node; node = wordAt(node + at::nodeNext)) {
        const uint32_t item = wordAt(node + at::nodeItem), platform = item ? classOf(wordAt(item + at::itemPlatform)) : 0;
        const uint32_t ammunition = platform ? wordAt(platform + at::classAmmunition) : 0, shot = ammunition ? wordAt(ammunition + at::ammunitionShot) : 0;
        if (!shot) continue;
        const int strength = strengthOf(kindOfShot(shot));
        if (strength > strongest) best = shot, strongest = strength;
    }
    return best;
}

}  // namespace planes_loadout
