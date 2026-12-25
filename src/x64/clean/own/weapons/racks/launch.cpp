// launch.cpp - how shots and flying bombs come into the world: their classes from the Lua table Bullets, the objects themselves, planes that are bombs.
#include "own/ai/ranges.h"
#include <atomic>
#include "../../shared/exe_fields.h"
#include "../own_functions.h"
#include "../../shared/owners.h"
#include "../../shared/strings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "saved_table.h"
#include "../../fx/muzzle_blast.h"
#include "../shell_kinds.h"
#include "own/shared/mission_end.h"
#include "../scale_fire.h"
#include "../realism.h"
#include "../night_fire.h"
#include "../torpedo_sight.h"
#include "own/ships/sub_realism.h"
#include "../random.h"
#include "../../ships/damage_model.h"
#include "../shell_trails_ini.h"
#include "own/fx/flak_splash_ini.h"
#include "../aa/aa_layers_ini.h"
#include "gen_src/modules/gui/mainmenu_map/missile_icons.h"
#include "own/planes/loadout_symbol.h"

namespace weapons::racks {
namespace {
namespace start {
}  // namespace start
u32 gameField(u32 offset) { return global<u32>(owners::game<u32>() + offset); }
template <class T> T& fieldOf(Entity* e, u32 offset) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(e) + offset); }

// ---- shots. Each class makes its own objects; bombs and torpedoes keep their Flight at 0x310, bullets at 0x170
constexpr Matrix kNoTurn = {{1, 0, 0}, 0, {0, 1, 0}, 0, {0, 0, 1}, 0, {0, 0, 0}, 1};
Entity* makeObject(u32 size, u32 constructor, std::initializer_list<Word> arguments) {
    void* memory = game::allocate(size);
    if (!memory) return nullptr;
    std::memset(memory, 0, size);
    return call<Entity*>(constructor, memory, arguments);
}
void startAt(Entity* shot, Flight* flight, const Vec3& place, const Vec3& direction) {
    flight->velocity = direction * flight->cls->speed;
    localOf(shot).forward = direction;
    call(exe::fn::math::makeSquare, &localOf(shot));
    localOf(shot).place = place;
    flight->settledPlace = flight->placeBefore = place;
    forgetWorld(shot);
}
struct ShotOrder { u32 unknown00; float course, depth; u8 unknown0C[0x14]; Ref<Entity> target; };                                    // ? words; of a torpedo
FIELD_AT(ShotOrder, target, 0x20);
// the class of a bomb / torpedo made now must be finished (6EAFE0: its look at +A8h): BombProjectile_Activate reads [[cls + A8h] + 0Ch].
// An unfinished one is told (BSPCHECK, the flight judges fail on it) before that read stops the game; keepFinished is the way to a kept class.
void tellUnfinished(const ShotClass* cls) {
    static std::atomic<unsigned> told{0};
    if (!cls || reinterpret_cast<const u8*>(cls)[0xC8] != 0 || told.fetch_add(1, std::memory_order_relaxed) >= 8) return;
    x32::glog("BSPCHECK shot class unfinished: class %08X kind %d id %d fired without BulletClass_AcquireAndFinalise (no look at +A8h)", addressOf(cls),
              cls->kind, *reinterpret_cast<const s32*>(cls->unknown0C));
}
Flight* makeBomb(const ShotClass* cls, u32 size, u32 constructor, u32 id, u32 party, const Vec3* place, const Vec3* direction) {
    tellUnfinished(cls);
    Entity* bomb = makeObject(size, constructor, {id});
    if (!bomb) return nullptr;
    fieldOf<u32>(bomb, 0x54) = party;
    auto* flight = &fieldOf<Flight>(bomb, 0x310);
    flight->cls.address = addressOf(cls);
    callVirtual(bomb, 38, {0, gameField(0x19CC), &kNoTurn});
    startAt(bomb, flight, *place, *direction);
    return flight;
}
Flight* makeTorpedo(const ShotClass* cls, u32 id, u32 party, const Vec3* place, const Vec3* direction, u32, u32, const ShotOrder* order) {
    constexpr float kStraight = 10000.0f;
    Flight* flight = makeBomb(cls, 0x51C, exe::fn::launch::makeTorpedo, id, party, place, direction);
    if (!flight) return nullptr;
    Entity* torpedo = flight->entity.get() ? flight->entity.get() : reinterpret_cast<Entity*>(reinterpret_cast<u8*>(flight) - 0x310);
    fieldOf<float>(torpedo, 0x46C) = order ? order->course : kStraight;
    if (order) fieldOf<float>(torpedo, 0x47C) = order->depth;
    watch(&fieldOf<Watcher>(torpedo, 0x4E4), order ? order->target.get() : nullptr);
    worldOf(torpedo);
    return flight;
}
Flight* makeFlyingBomb(const ShotClass* cls, u32 id, u32 party, const Vec3* place, const Vec3* direction, u32, u32, u32) { return makeBomb(cls, 0x4A4, exe::fn::launch::makeFlyingBomb, id, party, place, direction); }
Flight* makeDummySubmarine(const ShotClass* cls, u32 id, u32 party, const Vec3* place, const Vec3* direction, u32, u32, u32) { return makeBomb(cls, 0x4BC, exe::fn::launch::makeDummySubmarine, id, party, place, direction); }
Flight* makeFlakShell(const ShotClass* cls, u32, u32 party, const Vec3* place, const Vec3* direction, bool hasTracer, u32, const float* fuse) {
    Entity* shell = makeObject(664, exe::fn::launch::makeFlak, {});
    if (!shell) return nullptr;
    auto* flight = &fieldOf<Flight>(shell, 0x170);
    flight->cls.address = addressOf(cls);
    call(exe::fn::entity::enterScene, shell, {0, gameField(0x19CC), &kNoTurn});
    fieldOf<u32>(shell, 0x54) = party;
    localOf(shell).up = {0.0f, 1.0f, 0.0f};
    startAt(shell, flight, *place, {direction->x, 0.0f, direction->z});
    flight->velocity = *direction * cls->speed;
    callVirtual(flight, 9, {0});
    fieldOf<float>(shell, 0x1C8) = 0.0f;
    fieldOf<float>(shell, 0x290) = *reinterpret_cast<const float*>(reinterpret_cast<const u8*>(cls) + 0x70) * (fuse ? fuse[1] : 0.0f);                                               // ? where it bursts
    if (hasTracer) callVirtual(flight, 15);
    return flight;
}

// ---- the classes: made when the first gun asks for them
// A row may make its class with another kind's constructor and then give it its own class table, kind, and a field read after loading.
struct ShotKind { const char* name; u32 size, constructor; u32 table = 0; s32 kind = 0; void (*finish)(ShotClass*, LuaValue& entry) = nullptr; };
namespace make = game::exe::fn::shotClass;                               // the constructors of the shot classes
void readVehicle(ShotClass* cls, LuaValue& entry);
constexpr ShotKind kShotKinds[] = {                                       // the field Type in Bullets: name, bytes, constructor
    {"Bullet", 0xD4, make::makeBullet}, {"Artillery", 0xD4, make::makeBullet, game::exe::vtable::ArtilleryClass, kArtilleryShell}, {"Kamikaze", 0xD4, make::makeKamikaze}, {"Bomb", 0xD8, make::makeBomb},
    {"Torpedo", 0xFC, make::makeTorpedo}, {"DepthCharge", 0xF8, make::makeDepthCharge}, {"DummyTarget", 0xE4, make::makeDummyTarget},
    {"DummyKamikazePlane", 0xE0, make::makeDummyKamikazePlane}, {"DummySubmarine", 0xE0, make::makeDummySubmarine}, {"Paratrooper", 0x100, make::makeParatrooper},
    {"Flak", 0xDC, make::makeFlak}, {"Rocket", missile::kRocketClassSize, make::makeRocket}, {"WaterMine", 0xEC, make::makeWaterMine},
    {"Missile", missile::kMissileClassSize, make::makeRocket, 0, kMissileShot, readVehicle}};   // ours: a rocket with its missile (missile_kind.h)
constexpr size_t kVehicleClass = 220;                                      // of a shot class with a vehicle (0 = its class does not exist)
using CountedClass = Counted<CountedObject>;
// the missile's vehicle (Lua KamikazePlaneClass): what the DummyKamikazePlane class reads at 6FF1CD..6FF1EE, kept behind the rocket's fields
void readGlobals(LuaValue& out) { call(exe::fn::lua::globals, owners::game<u32>() + 0x1A0C, {&out}); }
void readName(LuaValue& table, const char* name, LuaValue& out) { call(exe::fn::lua::byName, &table, {&out, name}); }
void readIndex(LuaValue& table, s32 id, LuaValue& out) { call(exe::fn::lua::byIndex, &table, {&out, id}); }
bool isTable(LuaValue& v) { return call<bool>(exe::fn::luaObject::isTable, &v); }
s32 integerOf(LuaValue& v) { return call<s32>(exe::fn::scriptArgs::toInteger, &v); }
float numberOf(LuaValue& v) { return callFloat(exe::fn::scriptArgs::toNumber, &v); }
const char* textOf(LuaValue& v) { return call<const char*>(exe::fn::lua::text, &v); }
s32 readVehicleId(LuaValue& entry) {
    LuaValue value;
    readName(entry, missile::kVehicleKey, value);
    return integerOf(value);
}
void readVehicle(ShotClass* cls, LuaValue& entry) {
    const s32 id = readVehicleId(entry);
    constexpr u32 kCreateWhenMissing = 1;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(cls) + missile::kVehicleAt) = id > 0 ? callRegisters(exe::fn::unitClass::byNumber, id, kCreateWhenMissing) : 0;
    if (cls->valueE0 <= 0.0f && missile::isSwitchedAirMissile(id)) {       // plane-rack bullets keep their drop clearance in OpenAfterTime
        LuaValue dropDelay;
        readName(entry, "OpenAfterTime", dropDelay);
        const float seconds = numberOf(dropDelay);
        if (seconds > 0.0f) cls->valueE0 = seconds;
    }
}
// a missile (DummyKamikazePlane today, Missile from M5) shows the payload pictures of what it is for in the weapon selector and as the symbol of a
// weapon set (planes/loadout_symbol.h: against planes, against ships, cruise missile), a ship's SAM those of its look (missile_icons.h):
// ShotClass+78h / +7Ch the small / big picture, +80h / +90h their areas in the atlas, as the class's own load (6E8770) resolves
// SmallPayloadIcon / BigPayloadIcon. A class without a look (the piloted bombs) keeps those of its Lua entry.
struct PayloadPicture { u32 texture, area; };
constexpr PayloadPicture kPayloadPictures[] = {{120, 128}, {124, 144}};   // small, big
void showAsMissile(ShotClass* cls) {
    const int64_t at = missile::vehicleFieldOf(cls->kind);
    const u32 vehicle = at < 0 ? 0 : *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(cls) + at);
    const s32 id = vehicle ? global<s32>(vehicle + missile::kVehicleIdAt) : 0;
    const missile_icons::Look look = missile_icons::lookOf(id);
    if (look == missile_icons::kNoLook) return;
    const planes_loadout::SymbolPictures* const symbol = planes_loadout::missilePictures(id);
    const char* const names[] = {symbol ? symbol->smallPicture : missile_icons::kPictures[look].payloadSmall, symbol ? symbol->bigPicture : missile_icons::kPictures[look].payloadBig};
    void* const gui = call<void*>(exe::fn::gui::managerOf, 0);
    for (int i = 0; i < 2; ++i) {
        const PayloadPicture& p = kPayloadPictures[i];
        const game::OwnedString name(names[i]);
        float size[2] = {};
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(cls) + p.texture) = call(exe::fn::gui::textureOf, gui, {&name, reinterpret_cast<u8*>(cls) + p.area, size, 1.0f});
    }
}
CountedClass& cachedClass(s32 id) {
    auto& cache = global<Array<CountedClass>>(call(exe::fn::shotClass::cache, 0) + 4);
    if (id >= cache.count) call(exe::fn::shotClass::resizeCache, &cache, {id + 1});
    return cache[id];
}
CountedObject* loadClass(s32 id) {
    LuaValue globals, bullets, entry, type;
    readGlobals(globals);
    readName(globals, "Bullets", bullets);
    readIndex(bullets, id, entry);
    readName(entry, "Type", type);
    const game::OwnedString name(textOf(type) ? textOf(type) : "");
    const game::OwnedString got("Got");                                   // marks the entries that are used
    call(exe::fn::lua::setBool, &entry, {&got, 1});
    const bool promoteToMissile = game::sameName(name, "DummyKamikazePlane") && missile::isSwitchedMissile(readVehicleId(entry));
    for (const ShotKind& kind : kShotKinds) {
        if (promoteToMissile ? kind.kind != kMissileShot : !game::sameName(name, kind.name)) continue;
        auto* cls = reinterpret_cast<ShotClass*>(makeObject(kind.size, kind.constructor, {}));
        if (!cls) return nullptr;
        if (kind.table) cls->table = kind.table;
        if (kind.kind) cls->kind = kind.kind;
        callVirtual(cls, 6, {&entry});
        if ((kind.constructor == make::makeDummyKamikazePlane || kind.constructor == make::makeDummySubmarine) && *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(cls) + kVehicleClass) == 0) {   // memreview: every later step asks its vehicle's class (6FE730, 6FF6A0, 6FEC00, 6FFA40)
            x32::glog("Bullets: %d is a %s whose vehicle is no class, it is left out", id, kind.name);
            callVirtual(cls, 0);
            return nullptr;
        }
        if (kind.finish) kind.finish(cls, entry);
        showAsMissile(cls);
        *reinterpret_cast<s32*>(cls->unknown0C) = id;
        return reinterpret_cast<CountedObject*>(cls);
    }
    return nullptr;
}
CountedClass* classOfId(CountedClass* out, s32 id);
// A class that our C++ holds for guns to fire (a shell kind, a torpedo's long setting) is taken as the game's guns take theirs: 6EAFE0
// BulletClass_AcquireAndFinalise = classOfId, then once its look (slot 5 resolveEffect: the Mesh named at +A0h into +A8h, +C8h set) and
// slot 4. classOfId alone (B20.4-B20.8) left +A8h empty: the first long-setting torpedo read [0 + 0Ch] in BombProjectile_Activate (USNAS,
// the AI submarine's shot). tools/checks/shot_class_finish.py: no other way to a kept class.
CountedObject* keepFinished(s32 id) {
    CountedClass kept;
    callRegisters(exe::fn::shot::classOf, &kept, id);                     // its user stays ours
    return kept.get();
}
// ours ([scale_fire] shells=1, shell_kinds.h): the other bullets of the gun that fires this one, from ShellFamilies[id] of
// classtables/one_mode_shells.lua, loaded now with the default (the game thread, like the class). Each kept class holds one user
// of ours for the rest of the game, so a remembered address never dies under a gun.
void readFamily(s32 id, CountedObject* normal) {
    shell_kinds::Family f;
    f.ids[shell_kinds::kDefault] = id;
    f.classes[shell_kinds::kDefault] = normal;
    LuaValue globals, families, family, normalKind;
    readGlobals(globals);
    readName(globals, "ShellFamilies", families);
    if (isTable(families)) {
        readIndex(families, id, family);
        if (isTable(family)) {
            readName(family, "Default", normalKind);
            f.normal = shell_kinds::kindNamed(textOf(normalKind));
            for (int k = shell_kinds::kAP; k < shell_kinds::kKinds; ++k) {
                LuaValue value;
                readName(family, shell_kinds::kNames[k], value);
                const s32 other = integerOf(value);
                if (other <= 0) continue;
                f.ids[k] = other;
                if (other == id) { f.classes[k] = normal; continue; }
                f.classes[k] = keepFinished(other);
            }
        }
    }
    shell_kinds::remember(normal, f);
    if (f.any()) x32::glog("shell kinds: bullet %d, default %s, AP %d APHE %d SAP %d HE %d", id, shell_kinds::nameOf(f.normal), f.ids[1], f.ids[2], f.ids[3], f.ids[4]);
}
// ours ([realism], realism.h): ShipGlobals.RealismOpenFire and ShipGlobals.RealismSubmergedKnots, read once on the game thread when the first
// bullet class is loaded (a later class load tries again while ShipGlobals is not there yet). Class numbers 1 .. 4095 are asked one by one.
// The mission's Lua state gets ShipGlobals from autoload/shipglobals.lua (tools/sub/fx); the game itself runs ShipGlobals.lua in its settings' state only.
// No line "realism: open fire" in a log = that file is missing and no table is in force (tests/detection/judge_flight.py fails such a flight).
// ours ([realism] night_fire=1, night_fire.h): ShipGlobals.RealismNightFire = { Sight = share, Most = metres, { Navy = "UsShip", Type = "BattleShip", From = 421001, Metres = 5270 }, .. }
void readNightFire(LuaValue& ship) {
    night_fire::Table& t = night_fire::table();
    LuaValue all, sight, most;
    readName(ship, "RealismNightFire", all);
    if (!isTable(all)) return;
    readName(all, "Sight", sight);
    readName(all, "Most", most);
    t.sight = numberOf(sight);
    t.most = numberOf(most);
    t.rows = 0;
    int wrong = 0;
    for (s32 i = 1; i <= night_fire::kMostRows + 1; ++i) {
        LuaValue row, navy, type, from, metres;
        readIndex(all, i, row);
        if (!isTable(row)) break;
        readName(row, "Navy", navy);
        readName(row, "Type", type);
        readName(row, "From", from);
        readName(row, "Metres", metres);
        if (night_fire::add(t, textOf(navy), textOf(type), numberOf(from), numberOf(metres))) continue;
        ++wrong;
        x32::glog("realism: night fire: row %d makes no sense and is left out", static_cast<int>(i));
    }
    if (!night_fire::isShare(t.sight) || !night_fire::isLimit(t.most)) { x32::glog("realism: night fire: Sight %.2f or Most %.0f makes no sense, the rule is off", t.sight, t.most); return; }
    x32::glog("realism: night fire: by sight %.2f of the distance a ship is seen at, at most %.0f m, %d radar rows, %d wrong", t.sight, t.most, t.rows, wrong);
    t.loaded.store(true, std::memory_order_release);
}
void readRealismTables() {
    realism::Tables& t = realism::tables();
    if (t.loaded.load(std::memory_order_acquire)) return;
    constexpr s32 kMostClassId = 4095;
    LuaValue globals, ship;
    readGlobals(globals);
    readName(globals, "ShipGlobals", ship);
    if (!isTable(ship)) return;
    LuaValue open, sub;
    readName(ship, "RealismOpenFire", open);
    if (isTable(open)) {
        for (int k = 0; k < realism::kTypes; ++k) {
            LuaValue value;
            readName(open, realism::kTypeKeys[k], value);
            t.openFire[k] = numberOf(value);
        }
    }
    readName(ship, "RealismSubmergedKnots", sub);
    if (isTable(sub)) {
        for (s32 id = 1; id <= kMostClassId; ++id) {
            LuaValue value;
            readIndex(sub, id, value);
            const float knots = numberOf(value);
            if (knots > 0.0f) t.submerged[id] = knots;
        }
    }
    // ShipGlobals.RealismSensorEnv is not set: with it smartweapons.lua (luaWeatherRecon) leaves its rain and storm cut (0.85 / 0.65) to us, but no mission sets
    // the engine's weather (SetCurrentWeather), so WeatherConfig +34h is always 1 and rain would cut nothing. sensorRangeFactor takes the stronger of cut and night.
    auto readFactors = [&](const char* name, float* factors) {
        LuaValue rows;
        readName(ship, name, rows);
        if (!isTable(rows)) return;
        for (s32 id = 1; id <= kMostClassId; ++id) {
            LuaValue value;
            readIndex(rows, id, value);
            const float factor = numberOf(value);
            if (factor > 0.0f && factor <= 4.0f) factors[id] = factor;
        }
    };
    if (realism::settings().radarSize) readFactors("RealismRadarSize", t.radarSize);
    if (realism::settings().nightLookout) readFactors("RealismNightLookout", t.lookout);
    if (realism::settings().nightSize) readFactors("RealismNightSize", t.nightSize);
    if (realism::settings().nightFire) readNightFire(ship);
    LuaValue boats;                                                          // the submarine rules (ships/sub_realism.h)
    readName(ship, "RealismSub", boats);
    if (isTable(boats))
        for (const sub_realism::NumberKey& key : sub_realism::kNumbers) {
            LuaValue value;
            readName(boats, key.name, value);
            sub_realism::takeNumber(key, numberOf(value));
        }
    t.loaded.store(true, std::memory_order_release);
    const auto rowsOf = [](const float (&factors)[4096]) { return static_cast<int>(std::count_if(factors, factors + 4096, [](float f) { return f > 0.0f; })); };
    x32::glog("realism: open fire DD %.2f CL %.2f CA %.2f BB %.2f, %d submerged speeds, %d radar sizes, %d night lookouts, %d night sizes", t.openFire[0], t.openFire[1],
              t.openFire[2], t.openFire[3], static_cast<int>(t.submerged.size()), rowsOf(t.radarSize), rowsOf(t.lookout), rowsOf(t.nightSize));
}
// ours ([realism] torpedo_settings=1): TorpedoSettings[id] = { Long = other id }: the class of the slower, longer setting is loaded with
// the fast one and kept (one user of ours) like a shell family
void readTorpedoSetting(s32 id, CountedObject* fast) {
    LuaValue globals, all, entry, other;
    readGlobals(globals);
    readName(globals, "TorpedoSettings", all);
    if (!isTable(all)) return;
    readIndex(all, id, entry);
    if (!isTable(entry)) return;
    readName(entry, "Long", other);
    const s32 slowId = integerOf(other);
    if (slowId <= 0 || slowId == id) return;
    const CountedObject* const slow = keepFinished(slowId);
    if (!slow) return;
    realism::rememberLong(fast, slow);
    constexpr int kLookReady = offsetof(exe_fields::BulletClass, lookIsReady);
    const bool ready = reinterpret_cast<const u8*>(slow)[kLookReady] != 0;
    x32::glog("torpedo settings: bullet %d, long setting %d%s", id, slowId, ready ? "" : " BSPCHECK shot class unfinished (no look: its first shot stops the game)");
}
// ours ([damage_model] enabled=1, ships/damage_model.h): the shell of a gun bullet, Bullets[id].Shell of classtables/one_mode_shells.lua
// (Kind, CalibreMm, MassKg, PenMm0, FuseDelay, V0 of the shell; without V0 the speed of the class), remembered by the class's address
void readShell(s32 id, CountedObject* object) {
    auto* const cls = reinterpret_cast<ShotClass*>(object);
    if (cls->kind < kArtilleryShell || cls->kind > 7) return;                  // shells: 4 as loaded, 5..7 after deriveRange (game_types.h kShellFirst..kShellLast)
    if (fx::blast::mode()) fx::blast::remember(cls, 0);
    LuaValue globals, bullets, entry, shell;
    readGlobals(globals);
    readName(globals, "Bullets", bullets);
    if (!isTable(bullets)) return;
    readIndex(bullets, id, entry);
    if (!isTable(entry)) return;
    readName(entry, "Shell", shell);
    if (!isTable(shell)) return;
    const auto number = [&shell](const char* key) {
        LuaValue value;
        readName(shell, key, value);
        return static_cast<double>(numberOf(value));
    };
    const double calibre = number("CalibreMm");
    if (fx::blast::mode()) fx::blast::remember(cls, static_cast<float>(calibre));
    if (!damage_model::settings().enabled) return;
    LuaValue kind;
    readName(shell, "Kind", kind);
    damage_model::Shell s;
    s.kind = damage_model::kindNamed(textOf(kind));
    s.calibre = calibre, s.mass = number("MassKg"), s.pen0 = number("PenMm0"), s.fuse = number("FuseDelay"), s.v0 = number("V0");
    if (!(s.v0 > 0)) s.v0 = cls->speed;                                          // old overlay without Shell.V0: the speed of the class
    if (damage_model::remember(cls, s))
        x32::glog("damage model: bullet %d %s %.0f mm %.0f kg pen %.0f mm fuse %.3f s V0 %.0f", id, damage_model::kKindNames[s.kind], s.calibre, s.mass, s.pen0, s.fuse, s.v0);
}
// ours ([shell_trails] enabled=1, shell_trails.h): the trail rows of this bullet, ShellTrails[id] = { Near, Far, Own, Life, Pool } of the layer
// tools/scale_release_stage/shelltrail_layer.py (zz_shelltrail_map.lua); a class without a row keeps the game's trail (said once here)
void readTrail(s32 id, CountedObject* cls) {
    LuaValue globals, all, entry;
    readGlobals(globals);
    readName(globals, "ShellTrails", all);
    if (!isTable(all)) return;
    readIndex(all, id, entry);
    if (!isTable(entry)) return;
    const auto number = [&entry](const char* key) { LuaValue v; readName(entry, key, v); return numberOf(v); };
    shell_trails::Entry e;
    e.nearRow = static_cast<int16_t>(number("Near"));
    e.farRow = static_cast<int16_t>(number("Far"));
    e.ownRow = static_cast<int16_t>(number("Own"));
    e.life = number("Life");
    e.pool = number("Pool") >= 1.0f ? shell_trails::kAa : shell_trails::kShells;
    if (!shell_trails::usable(e)) { x32::glog("shell trails: bullet %d has a bad row (near %d far %d life %.1f): the game's trail", id, e.nearRow, e.farRow, e.life); return; }
    shell_trails::remember(cls, e);
    x32::glog("shell trails: bullet %d near %d far %d own %d life %.1f s pool %d", id, e.nearRow, e.farRow, e.ownRow, e.life, e.pool);
}
// ours ([flak_splash] enabled=1, fx/flak_splash.h): the burst / splash rows of this bullet, FlakBursts[id] = { Near, Far, Life, SizeM } and
// Splashes[id] = { Near, Far, Life, HeightM, RadiusM, Foam, Dye } of the layer tools/scale_release_stage/flaksplash_layer.py (zz_shellflak_map.lua);
// a class without a row keeps the game's ExplAirEfx / ExplWaterEfx
void readFlakSplash(s32 id, CountedObject* cls) {
    LuaValue globals;
    readGlobals(globals);
    for (const flak_splash::Kind kind : {flak_splash::kFlak, flak_splash::kSplash}) {
        const char* const table = kind == flak_splash::kFlak ? "FlakBursts" : "Splashes";
        LuaValue all, entry;
        readName(globals, table, all);
        if (!isTable(all)) continue;
        readIndex(all, id, entry);
        if (!isTable(entry)) continue;
        const auto number = [&entry](const char* key) { LuaValue v; readName(entry, key, v); return numberOf(v); };
        flak_splash::Entry e;
        e.nearRow = static_cast<int16_t>(number("Near"));
        e.farRow = static_cast<int16_t>(number("Far"));
        e.life = number("Life");
        if (kind == flak_splash::kFlak) e.sizeM = number("SizeM");
        else {
            e.dyeRow = static_cast<int16_t>(number("Dye"));                // absent = 0 = no dye
            e.sizeM = number("HeightM");
            e.radiusM = number("RadiusM");
            e.foam = number("Foam");
        }
        if (!flak_splash::usable(kind, e)) {
            x32::glog("flak splash: bullet %d has a bad %s row (near %d far %d dye %d life %.1f): the game's effect", id, table, e.nearRow, e.farRow, e.dyeRow, e.life);
            continue;
        }
        flak_splash::remember(kind, addressOf(cls), e);
        x32::glog("flak splash: bullet %d %s near %d far %d dye %d life %.1f s size %.0f m radius %.0f m foam %.2f", id, table, e.nearRow, e.farRow, e.dyeRow, e.life,
                  e.sizeM, e.radiusM, e.foam);
    }
}
// The classes of a mission go with it (25.12: 37 of 53 freed), our tables keep their addresses. A new class at such an address must not take over the row of the old one.
void forgetClass(const CountedObject* cls) {
    { std::lock_guard g(shell_kinds::state().lock); shell_kinds::state().families.erase(cls); }
    { std::lock_guard g(realism::tables().lock); realism::tables().longOf.erase(cls); }
    { std::lock_guard g(shell_trails::state().lock); shell_trails::state().classes.erase(cls); }
    { std::lock_guard g(flak_splash::state().lock); for (auto& table : flak_splash::state().classes) table.erase(addressOf(cls)); }
    { std::lock_guard g(torpedo_sight::store().lock); torpedo_sight::store().classes.erase(cls); }
    damage_model::forgetClass(cls);
}
// what is kept by a gun, a unit or a running torpedo is over with the mission
void missionEnds() {
    { std::lock_guard g(shell_kinds::state().lock); shell_kinds::state().guns.clear(); shell_kinds::state().chosen.clear(); }
    { std::lock_guard g(realism::tables().lock); realism::tables().firesLong.clear(); }
    { std::lock_guard g(torpedo_sight::store().lock); torpedo_sight::store().tracks.clear(); torpedo_sight::store().judged = -1.0f; }
    damage_model::forgetWorths();
}
const game::mission_end::Registered kMissionEnd("shell classes", nullptr, &missionEnds);
CountedClass* classOfId(CountedClass* out, s32 id) {                      // null for a Type that does not exist
    out->address = 0;
    if (!cachedClass(id)) {
        CountedObject* cls = loadClass(id);
        if (!cls) return out;
        CountedClass& place = cachedClass(id);                            // loading may have asked for more classes and moved the list
        place.set(nullptr);
        const u32 classAt = addressOf(cls);                               // the class in the game's list, and the warhead's key
        place.address = classAt;
        forgetClass(cls);
        if (::scale_fire::settings().shells) readFamily(id, cls);
        if (realism::settings().any() || sub_realism::settings().any()) readRealismTables();
        if (realism::settings().torpedoSettings) readTorpedoSetting(id, cls);
        if (damage_model::settings().enabled || fx::blast::mode()) readShell(id, cls);
        if (damage_model::settings().enabled && reinterpret_cast<ShotClass*>(cls)->kind == kTorpedoShot) damage_model::rememberTorpedo(classAt, id);   // slice 5: warhead
        if (shell_trails::settings().enabled) readTrail(id, cls);
        if (flak_splash::settings().enabled) readFlakSplash(id, cls);
        aa_layers::remember(classAt, aa_layers::ceilingOfBullet(aa_layers::ceilings(), id), id == aa_layers::kVtBullet);   // ours [aa] layers: the ceiling of heavy AA guns
        if ((torpedo_sight::settings().wake || torpedo_sight::settings().detect) && reinterpret_cast<ShotClass*>(cls)->kind == kTorpedoShot)
            torpedo_sight::rememberClass(cls, id);             // ours [realism] torpedo_wake / torpedo_detect: the drive of the torpedo
    }
    CountedObject* cls = cachedClass(id).get();
    _InterlockedIncrement(reinterpret_cast<WinLong*>(&cls->users));
    out->address = addressOf(cls);
    return out;
}
struct LinkedEffect { u8 unknown00[0xA0]; game::String name; Ref<void> effect; u8 unknownAC[0x1C]; u8 isResolved; };
FIELD_AT(LinkedEffect, isResolved, 0xC8);
void resolveEffect(LinkedEffect* cls) {
    if (!cls->effect && !cls->name.isEmpty()) {
        const game::OwnedString name(cls->name.view());
        cls->effect.address = callRegisters(exe::fn::effect::load, &name, 0);
    }
    cls->isResolved = 1;
}

// ---- planes that are bombs: carried below another plane, they become a squadron of their own some seconds after the release
struct FlyingBomb : Entity {
    u8 unknown150[0x180 - 0x150];
    s32 ownerPlayer;
    u8 unknown184[0x310 - 0x184];
    Flight flight;
    u8 step[0x98];
    Ref<Entity> target;                                                   // 47C
    float releasedAt;
    s32 dummyId;
    Watcher squadron;
    s32 skill;
};
FIELD_AT(FlyingBomb, target, 0x47C); FIELD_AT(FlyingBomb, squadron, 0x488); FIELD_AT(FlyingBomb, skill, 0x4A0);
struct PropertyBag { u32 words[276 / 4]; };
Entity* hangsBelow(const Entity* e) { return call<Entity*>(exe::fn::entity::ancestor, e, {1}); }
void createSquadron(FlyingBomb* bomb) {
    const u32 planeClass = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(bomb->flight.cls.get()) + kVehicleClass);
    const s32 type = global<s32>(planeClass + 0x70);
    const char* name = global<Ref<const char>>(planeClass + 0x13C).get();
    constexpr s32 kFallsFree = 7, kFireAtWill = 2;                        // ?
    PropertyBag bag;
    call(exe::fn::bag::make, &bag, {0});
    const auto add = [&bag](const char* key, s32 value) { call(exe::fn::bag::addInt, &bag, {key, value}); };
    add("Type", type);
    add("WingCount", 1);
    add("Skill", bomb->skill);
    add("Race", fieldOf<s32>(bomb, 0x58));
    add("Party", fieldOf<s32>(bomb, 0x54));
    add("OwnerPlayer", bomb->ownerPlayer);
    add("State", kFallsFree);
    const Vec3& velocity = bomb->flight.velocity;
    call(exe::fn::bag::addFloat, &bag, {"VelocitySI", lengthOf(velocity)});
    call(exe::fn::bag::addVector, &bag, {"Vel3D", velocity.x, velocity.y, velocity.z});
    call(exe::fn::bag::addFloat, &bag, {"Invincible", 0.0f});
    add("FireStance", kFireAtWill);
    if (bomb->target) add("AutoAttackTarget", fieldOf<game::u16>(bomb->target.get(), 0x174));
    add("DummyObjectID", bomb->dummyId);
    auto* squadron = callRegisters<Entity*>(exe::fn::squadron::create, type, name ? name : "", {0, &localOf(bomb), &bag, 0});
    if (squadron) {
        if (void* kept = game::allocate(0xC)) fieldOf<u32>(squadron, 0xC0) = call(exe::fn::bag::keep, kept, {&bag});
        call(exe::fn::launch::setSquadron, &bomb->squadron, {squadron});
    }
    call(exe::fn::bag::end, &bag);
}
void stepFlyingBomb(u8* step, float seconds) {
    auto* bomb = reinterpret_cast<FlyingBomb*>(step - 0x3E4);
    if (bomb->releasedAt < 0.0f && !hangsBelow(bomb)) {
        bomb->releasedAt = gameTime();
        const Vec3& velocity = bomb->flight.velocity;
        if (dot(velocity, velocity) > 0.01f) {
            localOf(bomb).forward = velocity;
            call(exe::fn::math::makeSquare, &localOf(bomb));
        }
    }
    call(exe::fn::bomb::step, step, {seconds});
    if (bomb->squadron.target || sessionMode() == kGuest || hangsBelow(bomb)) return;
    if (gameTime() - bomb->releasedAt > bomb->flight.cls->topSpeed) createSquadron(bomb);                        // ? seconds in this kind of class
}
void initFlyingBomb(FlyingBomb* bomb) {
    constexpr s32 kUnitKind = kinds::kUnit;
    call(exe::fn::entity::readState, bomb);
    own::showBomb(bomb, true);
    Entity* carrier = hangsBelow(bomb);
    if (!carrier) return;
    while (Entity* above = hangsBelow(carrier)) {
        if (carrier->isKindOf(kUnitKind)) break;
        carrier = above;
    }
    fieldOf<u32>(bomb, 0x54) = fieldOf<u32>(carrier, 0x54);
    bomb->skill = callVirtual<s32>(carrier, 75);
    bomb->ownerPlayer = fieldOf<s32>(carrier, 0x180);
}

// ---- values that a saved game keeps
void loadRack(Gun* rack) {
    call(exe::fn::gun::load, rack);
    if (isFromSavedGame(rack)) {
        RackState& s = stateOf(rack);
        SavedTable saved(rack, "_bombPlatform");
        saved.read("ammo", s.ammo);
        saved.read("orgAmmo", s.fullAmmo);
        saved.read("toRepeatTime", s.untilNextDrop);
        saved.read("dropBombs", s.drops);
    }
    for (Entity* round = rack->firstChild.get(); round; round = round->next.get()) fieldOf<u32>(round, 0x58) = fieldOf<u32>(rack->unit.get(), 0x58);          // country
    applyNodeFlags(rack);
}
struct DepthCharge : Entity { u8 unknown150[0x310 - 0x150]; Flight flight; u8 unknown3E4[0x84]; float sinks, slowsDown, burstsAt; };
FIELD_AT(DepthCharge, sinks, 0x468);
struct DepthChargeClass { u8 unknown00[0xD8]; float scatter, sinkSpeed, depthMin, depthMax; };
void activateDepthCharge(DepthCharge* charge) {
    const auto* cls = reinterpret_cast<const DepthChargeClass*>(charge->flight.cls.get());
    const bool decides = sessionMode() != kGuest;
    call(exe::fn::bomb::activate, charge);
    if (!charge->flight.isInWater) callVirtual(&charge->flight, 8, {0.25f});                                                         // ?
    if (decides) charge->flight.velocity = charge->flight.velocity * randomBetween(1.0f - cls->scatter, 1.0f + cls->scatter);
    charge->sinks = kGravity / cls->sinkSpeed;                            // the drag at which it sinks just that fast
    if (decides) charge->sinks *= randomBetween(0.9f, 1.1f);
    charge->slowsDown = charge->sinks;
    if (decides) charge->burstsAt = randomBetween(cls->depthMin, cls->depthMax);
    if (!isFromSavedGame(charge)) return;
    SavedTable saved(charge, "_depthCharge");
    saved.read("dragvert", charge->sinks);
    saved.read("dragside", charge->slowsDown);
    saved.read("divedepth", charge->burstsAt);
}

// ---- kamikaze ships (Kaiten, Shinyo): they burst on what they touch
bool isFit(const Entity* e) { return !e->isDead && !e->isLeaving && !e->isDying; }
void detonate(Unit* ship, Entity* target, const Vec3* towards) {
    u8* cls = reinterpret_cast<u8*>(ship->cls.get());
    const auto value = [cls](u32 offset) -> float& { return *reinterpret_cast<float*>(cls + offset); };
    constexpr u32 kDamage = 0x510, kBlast = 0x514, kBlastDamage = 0x518, kEffect = 0x51C;                                            // ? words
    fieldOf<u8>(ship, 0x100A) = 1;
    const Vec3 place = positionOf(ship);
    if (target && target->isActive && isFit(target) && value(kDamage) > 0.0f) {
        struct { Ref<Entity> entity, shot; Vec3 place; float unknown14, values[5]; u8 unknown2C[0x28]; } hit{};
        static_assert(sizeof(hit) == 0x54);
        call(exe::fn::hit::reset, &hit);                                     // as the exe: no part and no section (-1) until the trace names them; zeros are the first of both
        const Vec3 end = *towards * ::game::ai::ranges::approachMetres;                              // ? the game does not add the own place
        if (call<bool>(exe::fn::hit::traceInTree, target->collisionNode(), {&place, &end, 0, &hit, 0})) {
            hit.unknown14 = value(kDamage);
            hit.values[0] = place.x; hit.values[1] = place.y; hit.values[2] = place.z;
            hit.values[3] = value(kBlastDamage);
            hit.values[4] = value(kBlast);
            own::setShot(&hit, ship);
            callRegisters(exe::fn::entity::queueHit, &hit, towards);
            call(exe::fn::score::hit, gameField(0x21A0), {target, &hit});
        }
        call(exe::fn::hit::letGo, &hit);
    }
    if (value(kBlast) > 0.0f) callRegisters(exe::fn::shot::burstDamage, &place, &value(kBlastDamage), {&value(kBlast), 0, 0, 0});
    auto* description = reinterpret_cast<const Ref<Effect>*>(cls + kEffect)->get();
    if (!description) return;
    _InterlockedIncrement(reinterpret_cast<WinLong*>(&description->users));
    Counted<Effect> made{};
    callRegisters(exe::fn::effect::startAtPlace, &made, gameField(0x19EC), {description, &place, 0, 0});
    if (made) made->isEnding = 1;
    made.set(nullptr);
}
void touch(Unit* ship, const Vec3* place, u32, Entity* other, u32) {                            // 814607: the place comes first, the force (not used) second
    constexpr s32 kEnemy = 1, kEverybodyAlso = 7;                         // ? receiver
    if (sessionMode() == kGuest || !other) return;
    if (callRegisters<s32>(exe::fn::entity::areHostile, fieldOf<u32>(ship, 0x54), fieldOf<u32>(other, 0x54)) != kEnemy) return;
    const auto order = [place](Entity* kamikaze, Entity* target) {
        if (!isFit(kamikaze) || kamikaze->unknown5F || !call<bool>(exe::fn::plane::isKamikaze, kamikaze)) return;
        const Vec3 towards = *place - positionOf(kamikaze);
        Message m;
        route(kamikaze, own::kamikazeMessage(&m, target, &towards), kEverybodyAlso);
    };
    order(ship, other);
    order(other, ship);
}

x32::Rep rows[] = {
    {0x6E6010, "weapon_launch", "loadRack", GAME_MEMBER(loadRack)},
    {0x6E97F0, "weapon_launch", "resolveEffect", GAME_MEMBER(resolveEffect)},
    {0x6EA910, "weapon_launch", "classOfId", GAME_REGISTERS(classOfId)},
    {0x6FD9B0, "weapon_launch", "activateDepthCharge", GAME_MEMBER(activateDepthCharge)},
    {0x6FE820, "weapon_launch", "initFlyingBomb", GAME_MEMBER(initFlyingBomb)},
    {0x6FEC00, "weapon_launch", "stepFlyingBomb", GAME_MEMBER(stepFlyingBomb)},
    {0x6FEF10, "weapon_launch", "makeFlyingBomb", GAME_MEMBER(makeFlyingBomb)},
    {0x6FFDF0, "weapon_launch", "makeDummySubmarine", GAME_MEMBER(makeDummySubmarine)},
    {0x70CC30, "weapon_launch", "makeFlakShell", GAME_MEMBER(makeFlakShell)},
    {0x8145B0, "weapon_launch", "touch", GAME_MEMBER(touch)},
    {0x819A20, "weapon_launch", "detonate", GAME_MEMBER(detonate)},
    {0x856420, "weapon_launch", "makeTorpedo", GAME_MEMBER(makeTorpedo)},
};
extern "C" const x32::Fn k3a_006EA910 = GAME_REGISTERS(classOfId); extern "C" void k3_006EA910(x32::Cpu& c) { k3a_006EA910(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::racks
