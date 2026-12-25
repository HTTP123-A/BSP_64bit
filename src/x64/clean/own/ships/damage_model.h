// damage_model.h - what a shell does where it hits a ship (ours, [damage_model]; owner 21.12: zones, armour, angle, fuse). Design and numbers:
// MOD/docs/proposals/scale_ranges/DAMAGE_MODEL.md; the same rules in Python: damage_sim.py (its --cases rows are this file's offline test,
// tests/damage_model). This file keeps no game memory and calls nothing of the game: the shell data of each bullet class (read when the class is
// loaded, racks/launch.cpp readShell), the rules, and the switch. Used by ships/hits.cpp takeHit, which scales the hull damage of the hit:
//   new = armour + (old - armour) x factor      (the game then takes armour off again, ShipHullDamage 470510 / applyHitRecord 8777D0)
// Without [damage_model] enabled=1 nothing changes. Not in a saved game (nothing to save: every hit is decided when it lands).
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include "../shared/exe_fields.h"
#include <cstring>
#include <map>
#include <mutex>
#include <tuple>
#include <unordered_map>
#include "damage_armour_data.h"   // written by MOD/docs/proposals/scale_ranges/damage_armour.py: kClassRows, one row per game ship class
#include "../weapons/scale_fire.h"   // ultra::IniInt / IniFloat and their stand-ins for builds without the settings reader

namespace damage_model {
enum Face : int8_t { kBelt, kUpperSide, kDeck, kSuperstructure, kEnds, kBelowBelt, kTurret, kBarbette, kConning, kFaces };   // the last three: slice 3
enum Comp : int8_t { kNoComp, kMagazine, kEngine, kFuel, kSteering, kHangar, kComps };
enum Outcome : int8_t { kRicochet, kStop, kShatter, kHeDeck, kHeBurst, kOverpen, kPenSolid, kPenBurst, kOutcomes };
enum ShellKind : int8_t { kNoShell = 0, kAP = 1, kAPHE = 2, kSAP = 3, kHE = 4 };        // as shell_kinds::Kind
constexpr const char* kFaceNames[kFaces] = {"Belt", "UpperSide", "Deck", "Superstructure", "Ends", "BelowBelt", "Turret", "Barbette", "Conning"};
constexpr const char* kCompNames[kComps] = {"None", "Magazine", "Engine", "Fuel", "Steering", "Hangar"};
constexpr const char* kOutcomeNames[kOutcomes] = {"Ricochet", "Stop", "Shatter", "HeDeck", "HeBurst", "Overpen", "PenSolid", "PenBurst"};
constexpr const char* kKindNames[5] = {"?", "AP", "APHE", "SAP", "HE"};
constexpr double kPi = 3.14159265358979323846;

// ---- the numbers (DAMAGE_MODEL.md tables 3-5); a test may change a copy to plant a fault
struct Model {
    double ricochetAP = 67.0, ricochetSAP = 62.0, ricochetJitter = 5.0;           // degrees of obliquity from the plate normal
    double penSpread = 0.10;                                                     // +-10 %: plate quality, shell lot
    double velocityPower = 1.43;                                                 // DeMarre: penetration ~ v^1.43
    double armAPHE = 0.08, armSAP = 0.04;                                        // plate (effective mm) / calibre that starts the base fuse
    double belowWaterPen = 0.6;                                                  // a shell that dives before the hull keeps this share
    double innerDeck = 50.0;                                                     // mm of deck from which a ship has armour inside its hull
    double out[kOutcomes] = {0.1, 0.25, 0.3, 0.6, 1.2, 0.4, 1.0, 2.0};            // x the game's damage
    double face[kFaces] = {1.3, 1.0, 1.1, 0.6, 0.8, 1.5, 1.6, 1.8, 1.0};          // turret: guns and hoists; barbette: the way to the magazine
    double comp[kComps] = {1.0, 2.0, 1.3, 1.0, 0.9, 1.2};
    double depth[kFaces] = {0.85, 0.85, 0.35, 0.4, 0.5, 0.85, 0.35, 0.35, 0.25};  // x beam: the way to the far side
    double most = 4.0;
    // slice 3: where the turrets and the conning tower stand on the hull (shares of the half length / half beam; heights over the freeboard, m)
    double turretAt = 0.45, turretHalf = 0.12, turretBeam = 0.3, turretTop = 4.5;   // a band on each side of the middle: turrets fore and aft
    double conningFrom = 0.15, conningTo = 0.3, conningBeam = 0.25, conningTop = 6.0;
    // torpedoes: by the torpedo bulkhead (mm) of the class, rows from the thinnest; the hit amidships (citadel) or in the ends
    struct TorpedoRow { double fromTds, amidships, ends; };
    // slice 4: by class through the bulkhead: destroyer (none) 1.25, cruiser / carrier (19-29 mm) 1.0 = 0.8 of a destroyer, battleship system
    // (30-59 mm) 0.65 = 0.52 of a destroyer, deep system (Yamato, Montana, Shinano: >= 60 mm) 0.5 (DAMAGE_MODEL.md 2d)
    TorpedoRow torpedo[4] = {{0, 1.25, 1.0}, {1, 1.0, 1.0}, {30, 0.65, 1.0}, {60, 0.5, 1.0}};   // no bulkhead: the keel breaks (DD); BB system
    // what follows the hull damage (the game's own effects): failure roll amount by compartment, leak by face, fire by outcome
    double failure[kComps] = {1.0, 1.0, 1.5, 1.5, 1.5, 1.0};                     // engine jam, fuel fire, steering / shafts jam: likelier, not bigger
    double leak[kFaces] = {1.25, 1.0, 1.0, 0.25, 1.1, 1.5, 0.25, 0.5, 0.25};       // through: water comes in at the waterline, not up high
    double leakStopped = 0.5;                                                    // a hit that does not get through: half the leak
    double fire[kOutcomes] = {0.3, 0.5, 1.0, 1.0, 1.0, 0.5, 0.7, 1.0};          // HE bursts set fires, a solid shot or a glancing one hardly
    double fuelFire = 1.5;
    // slice 4 (DAMAGE_MODEL.md 2d): a shell that bursts inside a barbette or a turret rolls the magazine's own failure (Explosion) as well, with
    // this share of its damage (Jutland / Dogger Bank: about half of the barbette and turret penetrations that burst inside reached the charges)
    double flash[kFaces] = {0, 0, 0, 0, 0, 0, 0.35, 0.5, 0};
    // the gun mounts (device units, their hits relayed to the ship): main battery = the class turret face; secondary / dual purpose x this share
    // of it within [mountLow, mountHigh] mm (Iowa 5"/38 63 mm, KGV 5.25" 40 mm, Baltimore 5"/38 25 mm); light / flak / machine guns: a shield
    double mountShare = 0.15, mountLow = 6.0, mountHigh = 100.0, mountShield = 10.0, mountMediumFrom = 250.0;
    int fireCap = 3;                                                             // fires burning at once on one ship (seconds of fire / one fire)
    double aiMargin = 1.15;                                                      // the AI leaves its historical kind only for 15 % more
    double waterShare = 0.5;                                                     // of a hit's water after the pumps (as the game's own estimate, torpedoHitsToSink)
    double aiMarginHeavy = 1.5;                                                  // battleships and carriers: AP by doctrine unless 50 % worse
    // slice 5: a torpedo's contact hit x (warhead kg / 300)^power, within [warheadLow, warheadHigh]: the shock of an underwater burst on the hull
    // goes as the square root of the charge (keel shock factor sqrt(W) / R); 300 kg = the reference torpedo the game's damage was tuned on
    double warheadRef = 300.0, warheadPower = 0.5, warheadLow = 0.3, warheadHigh = 1.5;
};
inline const Model& model() { static const Model m; return m; }

struct Shell { ShellKind kind = kNoShell; double calibre = 0, pen0 = 0, fuse = 0, v0 = 0, mass = 0; };
struct Result { Outcome outcome; double factor; };

inline double obliquityCos(Face face, double fall, double side) {
    return face == kDeck ? std::max(0.05, std::sin(fall)) : std::max(0.05, std::cos(fall) * std::cos(side));
}
// plate: mm of the face hit; beam m; deckMm: the deck of the ship (inner armour); u1, u2 in [0, 1): the two rolls of this hit
inline Result resolve(const Shell& sh, double plate, Face face, Comp comp, double vRatio, double fall, double side, double beam, double deckMm,
                      double u1, double u2, const Model& m = model()) {
    const double c = obliquityCos(face, fall, side);
    const double theta = std::acos(std::min(1.0, c)) * 180.0 / kPi;
    const double tEff = plate / c;
    const double zone = comp != kNoComp ? m.comp[comp] : m.face[face];
    const auto done = [&](Outcome o) {
        const double f = m.out[o] * (o == kPenBurst || o == kPenSolid || o == kHeBurst ? zone : 1.0);
        return Result{o, std::min(f, m.most)};
    };
    if (sh.kind == kHE) {
        if (plate <= sh.pen0) return done(kHeBurst);                                // it bursts on contact: the angle hardly matters
        return done(face == kDeck ? kHeDeck : kShatter);
    }
    const double critical = (sh.kind == kSAP ? m.ricochetSAP : m.ricochetAP) + m.ricochetJitter * (2.0 * u1 - 1.0);
    if (theta > critical) return done(kRicochet);
    double pen = sh.pen0 * std::pow(std::max(0.05, vRatio), m.velocityPower) * (1.0 - m.penSpread + 2.0 * m.penSpread * u2);
    if (face == kBelowBelt) pen *= m.belowWaterPen;
    if (pen < tEff) return done(kStop);
    if (sh.kind == kAP) return done(kPenSolid);
    const double arm = (sh.kind == kSAP ? m.armSAP : m.armAPHE) * sh.calibre;
    if (tEff < arm) return done(kOverpen);                                          // the fuse never started: two holes
    const double left = std::sqrt(std::max(0.0, 1.0 - (tEff / pen) * (tEff / pen)));
    if (face == kDeck || face == kTurret || face == kBarbette) return done(kPenBurst);   // through a deck (inside / under the keel), into a turret or barbette
    if ((face == kBelt || face == kUpperSide || face == kBelowBelt) && deckMm >= m.innerDeck) return done(kPenBurst);   // held by the inner armour
    const double travel = left * vRatio * sh.v0 * sh.fuse;
    if (travel > m.depth[face] * beam) return done(kOverpen);
    return done(kPenBurst);
}

// ---- armour of a ship class without its own row (DAMAGE_MODEL.md table 2): by kind and tonnes
enum ShipType : int8_t { kBattleship, kCruiser, kCarrier, kSubmarine, kOtherShip };
struct Scheme { double belt, deck, upper, superstructure, ends, turret = 0, barbette = 0, conning = 0, tds = 0; };   // 0 = none (no such zone)
inline Scheme ruleArmour(ShipType type, double tonnes) {
    const double kt = tonnes / 1000.0;
    const auto clamp = [](double v, double a, double b) { return std::max(a, std::min(b, v)); };
    switch (type) {   // turret face / barbette / conning tower as shares of the belt, torpedo bulkhead by kind (slice 3; DAMAGE_MODEL.md table 2)
    case kBattleship: { const double b = clamp(110 + 4.5 * kt, 200, 420); return {b, clamp(40 + 2.4 * kt, 75, 210), 38, 20, 30, 1.3 * b, 0.9 * b, 0.9 * b, 38}; }
    case kCruiser: { const double b = clamp(50 + 6 * kt, 50, 230); return {b, clamp(15 + 3.3 * kt, 20, 100), 16, 12, 16, 0.8 * b, 0.6 * b, b, 19}; }
    case kCarrier: return {clamp(40 + 2.5 * kt, 50, 170), clamp(30 + 1.2 * kt, 30, 100), 16, 10, 12, 0, 0, 0, 19};
    case kSubmarine: return {20, 12, 12, 8, 12};
    default:
        if (tonnes >= 600) { const double b = clamp(8 + 4 * kt, 8, 25); return {b, 0.7 * b, b, 6, 0.7 * b, 0.6 * b, 0, 0, 0}; }
        return {6, 6, 6, 4, 6};
    }
}
// ---- armour of a game ship class with its own row (historical, damage_armour.py): by VehicleClass[id]; hull carries turret face, barbette,
// conning tower and torpedo bulkhead too (slice 3), the loose copies stay for the D7 test
struct ClassArmour { Scheme hull; double turret, barbette, conning, tds; const char* scheme; };
inline bool classArmour(int32_t classId, ClassArmour* out) {
    int lo = 0, hi = kClassRowCount - 1;
    while (lo <= hi) {
        const int mid = (lo + hi) / 2;
        const ClassRow& r = kClassRows[mid];
        if (r.id == classId) {
            *out = {{r.belt, r.deck, r.upper, r.superstructure, r.ends, r.turret, r.barbette, r.conning, r.tds}, r.turret, r.barbette, r.conning, r.tds, r.scheme};
            return true;
        }
        (r.id < classId ? lo : hi) = r.id < classId ? mid + 1 : mid - 1;
    }
    return false;
}
inline double plateOf(const Scheme& s, Face face) {
    switch (face) {
    case kBelt: return s.belt;
    case kUpperSide: return s.upper;
    case kDeck: return s.deck;
    case kSuperstructure: return s.superstructure;
    case kEnds: return s.ends;
    case kBelowBelt: return 0.5 * s.belt;
    case kTurret: return s.turret;
    case kBarbette: return s.barbette;
    case kConning: return s.conning;
    default: return s.belt;
    }
}

// ---- where: the game's hit mesh names some parts (vd_classes.h MshCategoryIndex, exe 007149D0), the rest from the place on the hull
enum MeshPart : int32_t { kUnderwaterPart = 4, kEngineRoom = 5, kFuelTank = 6, kSteeringPart = 7, kMagazinePart = 8, kRunway = 11, kHangarPart = 12 };
inline Comp compOf(int32_t part) {
    switch (part) {
    case kEngineRoom: return kEngine;
    case kFuelTank: return kFuel;
    case kSteeringPart: return kSteering;
    case kMagazinePart: return kMagazine;
    case kRunway: case kHangarPart: return kHangar;
    default: return kNoComp;
    }
}
// x across, z along the hull from its middle (m); height above the sea (m); halves of the beam and length; fall of the shell (rad)
inline Face faceOf(int32_t part, double x, double z, double height, double halfBeam, double halfLength, double fall) {
    const double freeboard = std::max(2.5, std::min(10.0, 0.1 * halfLength));       // 0.05 x length
    const double beltTop = std::max(2.0, std::min(4.0, 0.5 * freeboard));
    const bool citadel = std::fabs(z) <= 0.6 * halfLength;
    if (part == kUnderwaterPart || height < -2.0) return kBelowBelt;
    if (height > freeboard + 0.5) return kSuperstructure;
    if (height >= freeboard - 1.0 && fall > 10.0 * kPi / 180.0 && std::fabs(x) < 0.85 * halfBeam) return citadel ? kDeck : kEnds;
    if (!citadel) return kEnds;
    return height <= beltTop ? kBelt : kUpperSide;
}
inline double freeboardOf(double halfLength) { return std::max(2.5, std::min(10.0, 0.1 * halfLength)); }
// slice 3: a hit on the deck or low superstructure over a turret band is the barbette / turret; high on the bridge band the conning tower.
// The game's turrets are device units of their own (their hits do not come here): this is the hull round them. A zone the class does not
// have (plate 0: carriers have no barbettes) keeps the face. Which end is the bow does not matter: both bands, both sides of the middle.
inline Face zoneOf(Face face, double x, double z, double height, double halfBeam, double halfLength, const Scheme& s, const Model& m = model()) {
    const double along = std::fabs(z) / halfLength, across = std::fabs(x) / halfBeam, over = height - freeboardOf(halfLength);
    if (std::fabs(along - m.turretAt) <= m.turretHalf && across <= m.turretBeam) {
        if (face == kDeck && s.barbette > 0) return kBarbette;
        if (face == kSuperstructure && over <= m.turretTop && s.turret > 0) return kTurret;
    }
    if (face == kSuperstructure && along >= m.conningFrom && along <= m.conningTo && across <= m.conningBeam && over <= m.conningTop && s.conning > 0)
        return kConning;
    return face;
}

// ---- slice 3: a torpedo by the torpedo bulkhead of the class (mm) and where it hits (the citadel: the middle 60 % of the length)
inline double torpedoFactor(double tds, bool amidships, const Model& m = model()) {
    const Model::TorpedoRow* row = &m.torpedo[0];
    for (const Model::TorpedoRow& r : m.torpedo) if (tds >= r.fromTds) row = &r;
    return amidships ? row->amidships : row->ends;
}

// ---- slice 5: the warhead of a torpedo bullet (kg of charge; DAMAGE_MODEL.md 2f, sources in damage_sim.py WARHEADS). The bullets as
// torpedo_sight.h kDrives (realism_stage torpedoes.tsv); a long setting 1100 + N is bullet N. 0 = not known: factor 1
struct Warhead { int32_t bullet; double kg; const char* torpedo; };
inline constexpr Warhead kWarheads[] = {
    {4, 42, "Mark 24 Fido"}, {27, 240, "Type 91 Mod 3"}, {69, 240, "Type 91 Mod 3"}, {29, 272, "Mark 13 (Mod 6+, Torpex)"}, {63, 272, "Mark 13"},
    {61, 292, "Mark 14"}, {65, 292, "Mark 14"}, {62, 375, "Mark 15"}, {64, 176, "Mark XII"}, {66, 405, "Type 95 Mod 1"}, {70, 405, "Type 95 Mod 1"},
    {67, 490, "Type 93 Mod 1"}, {180, 44, "Mark 46"}, {190, 45, "Yu-7"}, {191, 307, "53-65K"}, {192, 200, "USET-80"}, {193, 557, "65-76A"},
};
inline double warheadKgOf(int32_t bullet) {
    if (bullet > 1100) bullet -= 1100;
    for (const Warhead& w : kWarheads) if (w.bullet == bullet) return w.kg;
    return 0.0;
}
inline double warheadFactor(double kg, const Model& m = model()) {
    if (!(kg > 0)) return 1.0;
    return std::max(m.warheadLow, std::min(m.warheadHigh, std::pow(kg / m.warheadRef, m.warheadPower)));
}

// ---- slice 3: what follows the hull damage. failure: x the amount the game's failure roll sees (engine jam, fire, steering jam, explosion);
// leak: x the water of the hit (valueB); fire: x the chance of a fire (valueA). Through = the shell got inside (or burst on the plate it beat).
struct Effects { double failure = 1, leak = 1, fire = 1, flash = 0; };   // flash: share of the damage that rolls the magazine (slice 4)
inline bool through(Outcome o) { return o == kPenSolid || o == kPenBurst || o == kHeBurst || o == kOverpen; }
inline Effects effectsOf(Outcome o, Face face, Comp comp, const Model& m = model()) {
    Effects e;
    const bool in = through(o);
    e.failure = in && o != kOverpen ? m.failure[comp] : 1.0;
    e.leak = in ? m.leak[face] : m.leakStopped;
    e.fire = m.fire[o] * (comp == kFuel && in ? m.fuelFire : 1.0);
    e.flash = o == kPenBurst || o == kHeBurst ? m.flash[face] : 0.0;
    return e;
}

// ---- slice 4: the gun mounts. Every gun device relays its hit to its ship (exe 43F7F0, the slot-59 takeHit of every gun class: parent is a
// ship and the hit has a section -> the ship's 826F10 with the same record, then the gun's own applyHitRecord with what is left of it), so the
// hull rules judge it; scene/device_relay_hit.cpp says which gun it came through. The plate and face by the mount (GunClass kind, game_types.h)
enum Mount : int8_t { kNoMount, kHeavyMount, kMediumMount, kDualMount, kLightMount };
constexpr const char* kMountNames[5] = {"none", "heavy", "medium", "dual", "light"};
inline Mount mountOfGunKind(int32_t gunKind) {   // 1 machine gun, 2 light, 3 medium, 4 heavy artillery, 5 flak, 6 dual purpose
    switch (gunKind) {
    case 4: return kHeavyMount;
    case 3: return kMediumMount;
    case 6: return kDualMount;
    case 1: case 2: case 5: return kLightMount;
    default: return kNoMount;                                                    // tubes, throwers: the hull as it is
    }
}
struct MountZone { Face face; double plate; };
// the classes whose secondary / dual-purpose mounts the share rule gets far wrong (> 1.5 x or < 0.67 x history): their historical faces (mm,
// -1 = the rule). Same table in damage_sim.py MOUNT_HISTORY (sources there); DAMAGE_MODEL.md 2e
struct MountRow { const char* scheme; double medium, dual; };
inline constexpr MountRow kMountRows[] = {
    {"Yamato", 25, 13},            // 15.5 cm/60 turrets 25 mm (the known weak point), 12.7 cm Type 89 mounts splinter shields
    {"South Dakota", -1, 51},      // 5"/38 Mk 28 twin mounts 2 in
    {"North Carolina", -1, 51},    // 5"/38 Mk 28 twin mounts 2 in
    {"Kongo", 152, 6},             // 15.2 cm guns in casemates behind 6 in, 12.7 cm AA open mounts
    {"Bismarck", 100, 20},         // 15 cm Drh LC/34 turret face 100 mm, 10.5 cm mounts 20 mm shields
    {"Scharnhorst", 140, 20},      // 15 cm twin turret face 140 mm, 10.5 cm 20 mm
    {"Richelieu", 130, 10},        // 152 mm turret face 130 mm, 100 mm mounts shields
    {"Littorio", 280, 12},         // 152 mm turret face 280 mm, 90 mm mounts 12 mm
    {"Atlanta", -1, 32},           // 5"/38 Mk 29 mounts 1.25 in (her main battery is dual purpose)
    {"Colorado", 13, 13},          // est: all-or-nothing standard battleships, 5"/51 casemates and 5"/25 mounts unarmoured
    {"Tennessee", 13, 51},         // est: as Colorado; rebuilt with 5"/38 Mk 32 mounts
    {"New York", 13, 13},          // est
    {"Wyoming", 13, 13},           // est
    {"Nagato", 25, 6},             // est: 14 cm casemates behind 25 mm, 12.7 cm open AA mounts
    {"Ise", 25, 6},                // est
    {"Queen Elizabeth", 152, 6},   // 6 in casemates behind the 6 in upper belt
    {"Renown", 10, 6},             // est: 4 in triple mounts with shields (the rule gave them the 229 mm main face)
    {"Hood", 25, 10},              // est: 5.5 in open mounts with shields
    {"Deutschland", 10, 21},       // 15 cm single mounts 10 mm shields (the rule gave them the 140 mm main face)
};
inline const MountRow* mountRowOf(const char* scheme) {
    if (!scheme) return nullptr;
    for (const MountRow& r : kMountRows) if (std::strcmp(r.scheme, scheme) == 0) return &r;
    return nullptr;
}
inline MountZone mountZone(Mount mount, const Scheme& s, const Model& m = model(), const char* scheme = nullptr) {
    const double share = std::max(m.mountLow, std::min(m.mountHigh, m.mountShare * s.turret));
    const MountRow* const row = mountRowOf(scheme);
    switch (mount) {
    case kHeavyMount: return {kTurret, s.turret > 0 ? s.turret : 25.0};
    case kMediumMount:
        if (row && row->medium > 0) return {kTurret, row->medium};
        return {kTurret, s.turret > 0 && s.turret <= m.mountMediumFrom ? s.turret : share};   // a cruiser's main battery, else secondary
    case kDualMount: return {kTurret, row && row->dual > 0 ? row->dual : share};
    default: return {kSuperstructure, m.mountShield};
    }
}
// which gun a hit came through: scene/device_relay_hit.cpp sets it around its relay to the ship (same thread), hits.cpp reads it
struct Relay { const void* gun = nullptr; const void* ship = nullptr; };
inline Relay& relayed() { static thread_local Relay r; return r; }
// ---- slice 4: the magazine of a hit that flashed: of the class's damage sections (part, section, place) those of `part`, the nearest along
// the hull to the hit (z, then x); -1 = the class has none
template <class Section> int nearestSection(const Section* sections, int count, int32_t part, double x, double z) {
    int best = -1;
    double bestD = 0;
    for (int i = 0; i < count; ++i) {
        if (sections[i].part != part) continue;
        const double d = std::fabs(sections[i].place.z - z) + 0.25 * std::fabs(sections[i].place.x - x);
        if (best < 0 || d < bestD) best = i, bestD = d;
    }
    return best;
}
// ---- slice 4: fire cap. The game keeps one pool of fire seconds per ship (Repair +34h, burns at one rate); a hit adds `one` seconds of fire.
// At most `cap` fires: the pool never holds more than cap x one; what is left of the room is added, a scrap of it (< a quarter fire) is not
inline double fireToAdd(double left, double one, int cap) {
    if (cap <= 0 || !(one > 0)) return one;
    const double room = cap * one - std::max(0.0, left);
    return room >= 0.25 * one ? std::min(one, room) : 0.0;
}

// ---- slice 4: what a kind of shell is worth against a ship (the AI's choice): the mean factor over the faces a shell meets at that fall,
// the compartments behind them, the angle to the side and the two rolls (a fixed grid: the same answer every time; damage_sim.py expected_factor)
// Slice 6 adds the water and the fire of these hits and keeps the angles apart: a battleship end on turns away what goes through her side.
constexpr int kAngles = 3;                                                           // target broadside (0-30 degrees off its side), slanting, end on (60-90)
struct HitShare { double factor = 1.0, leak = 1.0, fire = 1.0; };                    // means over the grid: x the damage, x the water, x the chance of a fire
struct Expected { HitShare by[kAngles]; };
inline int angleBin(double sideAngle) { return std::max(0, std::min(kAngles - 1, static_cast<int>(sideAngle / (kPi / 6.0)))); }   // radians off the side, 0 .. pi/2
inline Expected expectedHits(const Shell& sh, const Scheme& s, double beam, double length, double vRatio, double fall, const Model& m = model()) {
    const double free = std::max(2.5, std::min(10.0, 0.05 * length));
    const double beltBand = 2.0 + std::max(2.0, std::min(4.0, 0.5 * free)), height = free + 2.0 + 0.5 * free;
    const double sideArea = length * height * std::cos(fall), topArea = length * beam * 0.8 * std::sin(fall);
    const double top = topArea / std::max(1e-9, sideArea + topArea), side = 1.0 - top;
    struct W { Face face; double w; };
    W faces[12];
    int n = 0;
    const auto add = [&](Face f, double w) { if (w > 0) faces[n++] = {f, w}; };
    const double barbette = s.barbette > 0 ? 0.15 : 0.0, turretTop = s.turret > 0 ? 0.3 : 0.0;
    add(kEnds, top * 0.85 * 0.4);
    add(kBarbette, top * 0.85 * 0.6 * barbette);
    add(kDeck, top * 0.85 * 0.6 * (1.0 - barbette));
    add(kTurret, top * 0.15 * turretTop);
    add(kSuperstructure, top * 0.15 * (1.0 - turretTop));
    const double hull = (free + 2.0) / height, belt = beltBand / height, high = 1.0 - hull;
    add(kEnds, side * hull * 0.4);
    add(kBelt, side * belt * 0.6);
    add(kUpperSide, side * (hull - belt) * 0.6);
    const double tw = s.turret > 0 ? 0.25 : 0.0, cw = s.conning > 0 ? 0.35 - tw : 0.0;
    add(kTurret, side * high * tw);
    add(kConning, side * high * cw);
    add(kSuperstructure, side * high * (1.0 - tw - cw));
    Expected out;
    double weight = 0;
    for (HitShare& h : out.by) h = {0.0, 0.0, 0.0};
    for (int i = 0; i < n; ++i) {
        const Face f = faces[i].face;
        struct C { Comp c; double w; };
        C comps[4] = {{kNoComp, 1.0}, {kNoComp, 0}, {kNoComp, 0}, {kNoComp, 0}};
        if (f == kEnds) comps[0] = {kSteering, 0.15}, comps[1] = {kNoComp, 0.85};
        else if (f == kBelt || f == kUpperSide || f == kDeck || f == kBelowBelt)
            comps[0] = {kMagazine, 0.18}, comps[1] = {kEngine, 0.22}, comps[2] = {kFuel, 0.10}, comps[3] = {kNoComp, 0.50};
        for (const C& c : comps) {
            if (c.w <= 0) continue;
            for (int a = 0; a < 6; ++a)
                for (int r1 = 0; r1 < 3; ++r1)
                    for (int r2 = 0; r2 < 3; ++r2) {
                        const double sideAngle = (7.5 + 15.0 * a) * kPi / 180.0, u1 = (1 + 2 * r1) / 6.0, u2 = (1 + 2 * r2) / 6.0;
                        const double w = faces[i].w * c.w / 18.0;                      // 2 angles x 3 x 3 rolls in each bin
                        const Result r = resolve(sh, plateOf(s, f), f, c.c, vRatio, fall, sideAngle, beam, s.deck, u1, u2, m);
                        const Effects e = effectsOf(r.outcome, f, c.c, m);
                        HitShare& h = out.by[a / 2];
                        h.factor += w * r.factor, h.leak += w * e.leak, h.fire += w * e.fire;
                        weight += w / kAngles;
                    }
        }
    }
    if (!(weight > 0)) return Expected{};
    for (HitShare& h : out.by) h.factor /= weight, h.leak /= weight, h.fire /= weight;
    return out;
}
inline double expectedFactor(const Shell& sh, const Scheme& s, double beam, double length, double vRatio, double fall, const Model& m = model()) {
    const Expected e = expectedHits(sh, s, beam, length, vRatio, fall, m);
    return (e.by[0].factor + e.by[1].factor + e.by[2].factor) / kAngles;
}
// Slice 6 (25.12): the worth in HULL POINTS, what the hit takes from the ship as ships/hits.cpp counts it. The factor alone is not the worth: a 20.3 cm HE
// shell of 105 on 90 of armour does 15 x the factor, the armour-piercing one of 220 does 130 x (Takao fired HE at Baltimore: 9.5 a hit against 214).
struct Punch { double low = 0, high = 0, water = 0, fire = 0, fireChance = 0; };     // of the bullet class: DamageMin / Max, seconds of water, of fire, chance 0 .. 1
struct Rates { double water = 100.0, fire = 40.0; };                                 // hull points a second (ShipGlobals WaterTickDamage, FireTickDamage)
// armour: the class's; burning: seconds of fire the ship already has (a ship with all the fires it can have gains nothing from HE's)
inline double hullPoints(const HitShare& h, const Punch& p, double armour, double burning, const Rates& rates, int cap, const Model& m = model()) {
    const double high = std::max(p.low, p.high), width = high - p.low;
    const double share = armour <= p.low ? 1.0 : armour >= high ? 0.0 : (high - armour) / width;               // of the hits that get past the armour
    const double through = armour <= p.low ? 0.5 * (p.low + high) - armour : share * 0.5 * (high - armour);
    return std::max(0.0, through) * h.factor + share * std::min(1.0, p.fireChance * h.fire) * fireToAdd(burning, p.fire, cap) * rates.fire +
           p.water * h.leak * rates.water * m.waterShare;
}
// the kind to fire: the historical one (shell_kinds aiChoice) unless another the gun has is worth more than margin x it (no flip-flop)
inline int bestKind(const double (&worth)[5], int historical, double margin) {
    int best = historical;
    for (int k = kAP; k <= kHE; ++k)
        if (worth[k] > 0 && worth[k] > (best == historical ? margin : 1.0) * worth[best]) best = k;
    return best;
}

// ---- the flight to a historical range (same constants as damage_sim.py): speed left and fall angle
struct Flight { double vRatio, fall; };
inline double dragCoefficient(double mach) { return mach > 0.9 ? 0.35 + 0.12 * std::max(0.0, 1.4 - mach) : 0.2; }
struct Landing { double range, vRatio, fall; };
inline Landing fly(double mass, double calibre, double v0, double elevation, double dt = 0.05) {
    const double area = kPi * (calibre / 2000.0) * (calibre / 2000.0);
    double x = 0, y = 0, vx = v0 * std::cos(elevation), vy = v0 * std::sin(elevation);
    for (int i = 0; i < 20000; ++i) {
        const double v = std::hypot(vx, vy);
        const double k = 0.5 * 1.225 * std::exp(-y / 9000.0) * dragCoefficient(v / 340.0) * area / mass;
        const double nx = x + vx * dt, ny = y + vy * dt;
        vx -= k * v * vx * dt;
        vy -= (9.81 + k * v * vy) * dt;
        if (ny < 0) return {x, std::hypot(vx, vy) / v0, std::atan2(-vy, vx)};
        x = nx, y = ny;
    }
    return {x, std::hypot(vx, vy) / v0, std::atan2(-vy, vx)};
}
struct RangeTable {
    static constexpr int kRows = 90;                                                 // 0.5 .. 45 degrees
    Landing rows[kRows];
    void build(double mass, double calibre, double v0) { for (int i = 0; i < kRows; ++i) rows[i] = fly(mass, calibre, v0, (0.5 * (i + 1)) * kPi / 180.0); }
    Flight at(double metres) const {
        if (metres <= rows[0].range) return {rows[0].vRatio, rows[0].fall * metres / std::max(1.0, rows[0].range)};
        for (int i = 0; i + 1 < kRows; ++i)
            if (rows[i].range <= metres && metres <= rows[i + 1].range) {
                const double s = (metres - rows[i].range) / (rows[i + 1].range - rows[i].range);
                return {rows[i].vRatio + s * (rows[i + 1].vRatio - rows[i].vRatio), rows[i].fall + s * (rows[i + 1].fall - rows[i].fall)};
            }
        return {rows[kRows - 1].vRatio, rows[kRows - 1].fall};
    }
};

// ---- two rolls of a hit from its place (the game's random numbers are left alone: replays and the oracle see the same sequence)
inline void rollsOf(float x, float y, float z, double* u1, double* u2) {
    uint32_t bits[3];
    static_assert(sizeof(float) == 4);
    std::memcpy(bits + 0, &x, 4), std::memcpy(bits + 1, &y, 4), std::memcpy(bits + 2, &z, 4);
    uint64_t h = 0x9E3779B97F4A7C15ull ^ bits[0] ^ (uint64_t{bits[1]} << 21) ^ (uint64_t{bits[2]} << 42);
    const auto mix = [](uint64_t v) { v ^= v >> 30; v *= 0xBF58476D1CE4E5B9ull; v ^= v >> 27; v *= 0x94D049BB133111EBull; return v ^ (v >> 31); };
    h = mix(h);
    *u1 = static_cast<double>(h >> 40) / 16777216.0;
    *u2 = static_cast<double>(mix(h) >> 40) / 16777216.0;
}

// the hull damage that, with the game's armour taken off again, leaves (old - armour) x factor; a hit the armour already stops stays as it is
inline float scaledHullDamage(float old, float armour, double factor) {
    if (!(old > armour)) return old;
    return armour + static_cast<float>((static_cast<double>(old) - armour) * factor);
}

// ---- the switch: config/game/bsp_ultra.ini [damage_model]
struct Settings {
    bool enabled = false;
    double historyPerEngineMetre = 1.0 / 0.31;                                       // the scale plan: machine metres x 0.31 of history
    int logHits = 40;                                                                // the first hits go to bsp_ultra.log
    bool classRows = true;                                                           // the historical row of the class (when its id is known), else the rule
    bool zones = true, torpedoes = true, effects = true;                             // slice 3: turret / barbette / conning tower, torpedo bulkhead, effects
    bool flash = true, mounts = true, aiExpected = true;                             // slice 4: magazine flash, gun mounts, the AI's shell by worth
    int fireCap = 3;                                                                 // slice 4: fires at once per ship (0 = no cap)
    bool warhead = true;                                                             // slice 5: torpedo contact hits x by the warhead
};
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        int (*volatile keepInt)(const char*, const char*, int) = &scale_fire_no_int;
        float (*volatile keepFloat)(const char*, const char*, float) = &scale_fire_no_float;
        (void)keepInt; (void)keepFloat;
        v.enabled = ultra::IniInt("damage_model", "enabled", 0) != 0;
        const float k = ultra::IniFloat("damage_model", "history_per_engine_m", static_cast<float>(v.historyPerEngineMetre));
        if (k >= 1.0f && k <= 10.0f) v.historyPerEngineMetre = k;
        const int n = ultra::IniInt("damage_model", "log_hits", v.logHits);
        if (n >= 0 && n <= 100000) v.logHits = n;
        v.classRows = ultra::IniInt("damage_model", "class_rows", 1) != 0;
        v.zones = ultra::IniInt("damage_model", "zones", 1) != 0;
        v.torpedoes = ultra::IniInt("damage_model", "torpedoes", 1) != 0;
        v.effects = ultra::IniInt("damage_model", "effects", 1) != 0;
        v.flash = ultra::IniInt("damage_model", "flash", 1) != 0;
        v.mounts = ultra::IniInt("damage_model", "mounts", 1) != 0;
        v.aiExpected = ultra::IniInt("damage_model", "ai_expected", 1) != 0;
        v.warhead = ultra::IniInt("damage_model", "warhead", 1) != 0;
        const int cap = ultra::IniInt("damage_model", "fire_cap", v.fireCap);
        if (cap >= 0 && cap <= 20) v.fireCap = cap;
        return v;
    }();
    return s;
}

// ---- the shells of the bullet classes (game thread loads, hits may come from step jobs: one lock)
struct Known { Shell shell; RangeTable table; };
struct Registry { std::mutex lock; std::unordered_map<const void*, Known> byClass; };   // key: the bullet class (its object)
inline Registry& registry() { static Registry r; return r; }
inline ShellKind kindNamed(const char* name) {
    if (!name) return kNoShell;
    for (int k = kAP; k <= kHE; ++k) {
        const char *a = name, *b = kKindNames[k];
        while (*a && *a == *b) ++a, ++b;
        if (!*a && !*b) return static_cast<ShellKind>(k);
    }
    return kNoShell;
}
// ---- the VehicleClass id of a loaded ship class. BSP_VehicleClass_GetOrCreate (964790) builds the class of number n from the Lua row
// VehicleClass[placeOf[n]] and writes that row number at class + 70h (964F5C: mov [esi+70h], edx), then puts the class in the registry
// list at the same place (965138: mov [edi], esi; registry = 437F50, +4 the list, +8 its length). BSP_VehicleClass_GetRegistryId (95B9C0)
// reads the same +70h. So the id of the armour rows (VehicleClass[id]) is class + 70h; hits.cpp also checks registry[id] == the class.
constexpr uint32_t kClassIdOffset = offsetof(exe_fields::VehicleClass, number);
inline int32_t classIdIn(const void* shipClass) { int32_t id; std::memcpy(&id, static_cast<const uint8_t*>(shipClass) + kClassIdOffset, 4); return id; }
constexpr int32_t kMostClasses = 2048;                                      // no list is longer: a larger number is not a row
inline bool registryHolds(const uint32_t* slots, int32_t count, int32_t id, uint32_t classAddress) {
    return slots && id > 0 && id < count && id < kMostClasses && slots[id] == classAddress;
}
struct ClassIds { std::mutex lock; std::unordered_map<uint32_t, int32_t> byClass; };   // class address -> id (0 = not a row: the rule)
inline ClassIds& classIds() { static ClassIds r; return r; }
inline void rememberShipClass(uint32_t classAddress, int32_t id) { std::lock_guard g(classIds().lock); classIds().byClass[classAddress] = id; }
inline bool knownShipClass(uint32_t classAddress, int32_t* id) {
    std::lock_guard g(classIds().lock);
    const auto it = classIds().byClass.find(classAddress);
    if (it == classIds().byClass.end()) return false;
    *id = it->second;
    return true;
}
// the scheme of a ship: its own row when the class id is known and the row is on, else the rule by type and tonnes
inline Scheme schemeOf(uint32_t classAddress, ShipType type, double tonnes, bool useRows = true, const char** name = nullptr) {
    if (name) *name = "rule";
    if (useRows) {
        int32_t id = 0;
        ClassArmour a;
        if (knownShipClass(classAddress, &id) && id && classArmour(id, &a)) {
            if (name) *name = a.scheme;
            return a.hull;
        }
    }
    return ruleArmour(type, tonnes);
}
// slice 5: torpedo bullet classes (racks/launch.cpp classOfId) -> their bullet number, for the warhead
struct TorpedoIds { std::mutex lock; std::unordered_map<uint32_t, int32_t> byClass; };
inline TorpedoIds& torpedoIds() { static TorpedoIds r; return r; }
inline void rememberTorpedo(uint32_t classAddress, int32_t bullet) { std::lock_guard g(torpedoIds().lock); torpedoIds().byClass[classAddress] = bullet; }
inline int32_t torpedoBulletOf(uint32_t classAddress) {
    std::lock_guard g(torpedoIds().lock);
    const auto it = torpedoIds().byClass.find(classAddress);
    return it != torpedoIds().byClass.end() ? it->second : 0;
}
inline bool plausible(const Shell& s) { return s.kind != kNoShell && s.calibre >= 10 && s.calibre <= 600 && s.mass > 0 && s.v0 >= 150 && s.v0 <= 1600; }
inline void forgetHits();
inline bool remember(const void* shellClass, const Shell& s) {
    if (!plausible(s)) return false;
    Known k{s, {}};
    k.table.build(s.mass, s.calibre, s.v0);
    forgetHits();                                                                    // the object may stand where another class stood
    std::lock_guard g(registry().lock);
    registry().byClass[shellClass] = k;
    return true;
}
inline bool known(const void* shellClass, Known* out) {
    std::lock_guard g(registry().lock);
    const auto it = registry().byClass.find(shellClass);
    if (it == registry().byClass.end()) return false;
    *out = it->second;
    return true;
}

// ---- slice 4 / 6: what the hits of a shell class do to a ship class at a distance (machine metres), remembered per (shell, ship class, its row, km of
// history): the scheme of the class, the flight of the shell, expectedHits. False = not known. The row is part of the key: a ship judged before its class
// had a name (weapons/shell_fire.h names it now, hits.cpp named it at the first hit) kept the thin plates of the rule for the whole session.
struct HitCache { std::mutex lock; std::map<std::tuple<const void*, uint32_t, int32_t, int32_t>, Expected> known; };
inline HitCache& hitCache() { static HitCache c; return c; }
inline void forgetHits() { std::lock_guard g(hitCache().lock); hitCache().known.clear(); }
inline void forgetClass(const void* shellClass) {                                          // a new class at this address: nothing of the old one holds
    { std::lock_guard g(registry().lock); registry().byClass.erase(shellClass); }
    forgetHits();
    std::lock_guard g(torpedoIds().lock);
    torpedoIds().byClass.erase(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(shellClass)));
}
inline bool hitsAgainst(const void* shellClass, uint32_t shipClass, ShipType type, double tonnes, double beam, double length, double machineMetres, Expected* out) {
    if (!(beam > 0.5) || !(length > 2.0)) return false;
    const double metres = machineMetres * settings().historyPerEngineMetre;
    const int32_t km = static_cast<int32_t>(std::lround(metres / 1000.0));
    int32_t row = -1;                                                                // no name yet
    if (!knownShipClass(shipClass, &row)) row = -1;
    const std::tuple<const void*, uint32_t, int32_t, int32_t> key{shellClass, shipClass, row, std::min(255, std::max(0, km))};
    HitCache& cache = hitCache();
    {
        std::lock_guard g(cache.lock);
        if (const auto it = cache.known.find(key); it != cache.known.end()) { *out = it->second; return true; }
    }
    Known shell;
    if (!known(shellClass, &shell)) return false;
    const Scheme s = schemeOf(shipClass, type, tonnes, settings().classRows);
    const Flight f = shell.table.at(std::max(500.0, km * 1000.0));
    *out = expectedHits(shell.shell, s, beam, length, f.vRatio, std::max(0.0, f.fall));
    if (!settings().effects) for (HitShare& h : out->by) h.leak = h.fire = 1.0;
    std::lock_guard g(cache.lock);
    cache.known[key] = *out;
    return true;
}
// ---- slice 6: the seconds of fire of a ship, as its last hit left them (hits.cpp cappedFire tells; they burn down with the clock)
struct Fires { std::mutex lock; std::unordered_map<uint32_t, std::pair<float, float>> byShip; };   // when, how many seconds
inline Fires& fires() { static Fires f; return f; }
inline void noteFire(uint32_t ship, float now, float seconds) { std::lock_guard g(fires().lock); fires().byShip[ship] = {now, seconds}; }
inline double burningOf(uint32_t ship, float now) {
    std::lock_guard g(fires().lock);
    const auto it = fires().byShip.find(ship);
    if (it == fires().byShip.end() || now < it->second.first) return 0.0;            // an earlier clock: a new mission
    return std::max(0.0f, it->second.second - (now - it->second.first));
}
inline void forgetWorths() {                                                               // a mission's end: its classes and ships may go, others come to their addresses
    forgetHits();
    { std::lock_guard g(classIds().lock); classIds().byClass.clear(); }
    std::lock_guard g(fires().lock);
    fires().byShip.clear();
}
// the classes of a mission end with it, and the next ones get their places: a class without a row of its own would inherit the old one's
inline void forgetClasses() {
    { std::lock_guard g(registry().lock); registry().byClass.clear(); }
    { std::lock_guard g(torpedoIds().lock); torpedoIds().byClass.clear(); }
    forgetWorths();
}
}  // namespace damage_model
