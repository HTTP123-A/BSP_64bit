// shell_kinds.h - the kinds of ammunition of a gun (ours, [scale_fire] shells=1; data: classtables/one_mode_shells.lua, 21.12).
// ShellFamilies[default bullet] = { Default = "APHE", APHE = id, HE = id, SAP = id, AP = id } names the bullets of one gun; the bullet that
// the device fires today is the default. This file keeps no game memory and calls nothing of the game: the families (read once when the
// default class is loaded, racks/launch.cpp), what each gun has loaded, the player's choice per ship, and the rules. Fired in
// gun_fire.h createShot (shell_fire.h), chosen with key B (parts/weapon_groups.cpp), shown on the HUD weapon line.
//
// One reload to switch: the round in the barrel is fired as it is and the next one is of the new kind (AI); the player's key empties
// the barrels of his ship's guns and starts a whole reload, after which they fire the chosen kind.
// Not in a saved game: after loading every gun has its default kind again.
#pragma once
#include <cstdint>
#include <initializer_list>
#include <mutex>
#include <unordered_map>

namespace shell_kinds {
enum Kind : int8_t { kDefault = 0, kAP = 1, kAPHE = 2, kSAP = 3, kHE = 4, kKinds = 5 };
constexpr const char* kNames[kKinds] = {"Default", "AP", "APHE", "SAP", "HE"};          // the keys of ShellFamilies
inline const char* nameOf(Kind k) { return k > kDefault && k < kKinds ? kNames[k] : "?"; }
inline Kind kindNamed(const char* name) {
    if (!name) return kDefault;
    for (int k = kAP; k < kKinds; ++k) {
        const char *a = name, *b = kNames[k];
        while (*a && *a == *b) ++a, ++b;
        if (!*a && !*b) return static_cast<Kind>(k);
    }
    return kDefault;
}

// one gun's family: classes[k] = the loaded class of kind k (null = this gun has no such shell)
struct Family {
    int32_t ids[kKinds] = {};
    const void* classes[kKinds] = {};
    Kind normal = kDefault;                                                   // the kind of the bullet the device fires (Default)
    bool has(Kind k) const { return k > kDefault && k < kKinds && classes[k] != nullptr; }
    const void* classOf(Kind k) const { return has(k) ? classes[k] : classes[kDefault]; }
    bool any() const { for (int k = kAP; k < kKinds; ++k) if (has(static_cast<Kind>(k))) return true; return false; }
};

// ---- what the AI fires (by target and distance). Historical practice, simplified:
//   battleships and carriers: armour-piercing with a burster (APHE; AP where a nation had no burster; SAP, "common", if neither);
//   cruisers: APHE at the shorter half of the range (belt), SAP beyond (deck and upper works: APHE often passed through unarmed);
//   destroyers, small craft, submarines, merchants: HE (AP passed through thin plating without bursting);
//   planes and anything ashore: HE.
enum class Target : uint8_t { None, Heavy, Cruiser, Light, Plane, Land };
inline Kind firstOf(const Family& f, std::initializer_list<Kind> order) {
    for (Kind k : order) if (f.has(k)) return k;
    return f.normal;
}
inline Kind aiChoice(const Family& f, Target t, float distance, float range) {
    switch (t) {
    case Target::Heavy: return firstOf(f, {kAPHE, kAP, kSAP});
    case Target::Cruiser: return distance <= range * 0.5f ? firstOf(f, {kAPHE, kAP, kSAP}) : firstOf(f, {kSAP, kAPHE, kAP});
    case Target::Light: case Target::Plane: case Target::Land: return firstOf(f, {kHE, kSAP});
    default: return f.normal;
    }
}
// the player's key: the next kind any of the guns has, in a fixed order
constexpr Kind kCycle[] = {kAPHE, kSAP, kHE, kAP};
inline Kind nextKind(bool (&available)[kKinds], Kind now) {
    int at = -1;
    for (int i = 0; i < 4; ++i) if (kCycle[i] == now) at = i;
    for (int step = 1; step <= 4; ++step) {
        const Kind k = kCycle[(at + step + 4) % 4];
        if (available[k]) return k;
    }
    return now;
}

// ---- the state (the game thread loads classes; guns may fire from the step jobs: one lock)
struct GunState { const void* normalClass; Kind loaded; };
struct State {
    std::mutex lock;
    std::unordered_map<const void*, Family> families;                        // by the default class
    std::unordered_map<const void*, GunState> guns;                          // by the gun
    std::unordered_map<const void*, Kind> chosen;                            // by the player's unit
};
inline State& state() { static State s; return s; }
inline void remember(const void* normalClass, const Family& f) { std::lock_guard g(state().lock); state().families[normalClass] = f; }
inline void forgetClasses() { std::lock_guard g(state().lock); state().families.clear(); }
inline void forgetUnits() { std::lock_guard g(state().lock); state().guns.clear(); state().chosen.clear(); }
inline bool familyOf(const void* normalClass, Family* out) {
    std::lock_guard g(state().lock);
    const auto it = state().families.find(normalClass);
    if (it == state().families.end() || !it->second.any()) return false;
    *out = it->second;
    return true;
}
// the kind in the barrel of that gun (its default for a gun not seen yet or with another default class)
inline Kind loadedIn(const void* gun, const void* normalClass, Kind normal) {
    std::lock_guard g(state().lock);
    GunState& s = state().guns[gun];
    if (s.normalClass != normalClass) s = {normalClass, normal};
    return s.loaded;
}
inline void load(const void* gun, const void* normalClass, Kind kind) { std::lock_guard g(state().lock); state().guns[gun] = {normalClass, kind}; }
inline void choose(const void* unit, Kind kind) { std::lock_guard g(state().lock); state().chosen[unit] = kind; }
inline Kind chosenFor(const void* unit) {
    std::lock_guard g(state().lock);
    const auto it = state().chosen.find(unit);
    return it != state().chosen.end() ? it->second : kDefault;
}
}  // namespace shell_kinds
