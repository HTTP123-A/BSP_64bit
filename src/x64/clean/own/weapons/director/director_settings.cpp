// director_settings.cpp - what a unit may do: permissions, stances, switches of its weapons, and the target its guns shall fire at.
#include "../own_functions.h"
#include "director_types.h"
#include "../realism.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace weapons {
using namespace director;
namespace {
// ---- settings: every computer has to know of them, so they go out as messages and come back to applySetting
enum Setting { kMayFire, kMayMove, kFlags, kArtillery, kAntiAir, kTorpedoes, kDepthCharges, kAvoidTorpedoes, kAvoidShips, kAvoidLand };
struct SettingMessage : Message { s32 setting, value; };
static_assert(sizeof(SettingMessage) == 0x28);
void sendSetting(const Director* d, Setting setting, s32 value) {
    SettingMessage message;
    startMessage(message, 90, exe::vtable::DirectorSettingMessage);
    message.setting = setting;
    message.value = value;
    route(d, &message);
}
// the low byte goes out as the caller gave it, not as 0 or 1
void sendMayFire(Director* d, u32 allowed) { sendSetting(d, kMayFire, allowed & 0xFF); }
void sendMayMove(Director* d, u32 allowed) { sendSetting(d, kMayMove, allowed & 0xFF); }
void sendFlags(Director* d, s32 flags) { sendSetting(d, kFlags, flags); }
void sendDepthCharges(Director* d, u32 enabled) { sendSetting(d, kDepthCharges, enabled & 0xFF); }
void applySetting(Director* d, const SettingMessage* message) {
    const bool on = message->value != 0;
    switch (message->setting) {
    case kMayFire: storeFirePermission(d, on); break;
    case kMayMove: storeMovePermission(d, on); break;
    case kFlags: settingsOf(d).orderFlags = static_cast<u32>(message->value); break;
    case kArtillery: settingsOf(d).artillery = on; break;
    case kAntiAir: settingsOf(d).antiAir = on; break;
    case kTorpedoes: settingsOf(d).torpedoes = on; break;
    case kDepthCharges: settingsOf(d).depthCharges = on; break;
    default: break;
    }
}
void applySettingOfShip(Director* d, const SettingMessage* message) {
    const bool on = message->value != 0;
    switch (message->setting) {
    case kAvoidTorpedoes: shipSettingsOf(d).avoidsTorpedoes = on; break;
    case kAvoidShips: shipSettingsOf(d).avoidsShips = on; break;
    case kAvoidLand: shipSettingsOf(d).avoidsLand = on; break;
    default: applySetting(d, message); break;
    }
}
u32 setFlags(Director* d, u32 flags) { return settingsOf(d).orderFlags = flags; }
float newestShot(const Director* d) { return settingsOf(d).newestShot(); }
void setSnapshotFlags(Director* d, u32 artillery, u32 aa, u32 torpedo, u32 depthCharge) {
    auto& may = settingsOf(d);
    may.artillery = static_cast<u8>(artillery);
    may.antiAir = static_cast<u8>(aa);
    may.torpedoes = static_cast<u8>(torpedo);
    may.depthCharges = static_cast<u8>(depthCharge);
}
void setAvoidance(Director* d, u32 torpedoes, u32 ships, u32 land) {
    auto& ship = shipSettingsOf(d);
    ship.avoidsTorpedoes = static_cast<u8>(torpedoes);
    ship.avoidsShips = static_cast<u8>(ships);
    ship.avoidsLand = static_cast<u8>(land);
}
u8 avoidsLand(const Director* d) { return shipSettingsOf(d).avoidsLand; }
}  // namespace
void latchCruise(Director* d, float steer, float heading, float thrust) { shipSettingsOf(d).cruise(steer, heading, thrust); }
namespace {
template<u8 Settings::*Field> u8 permission(const DirectorLink* link) { return settingsOf(link->director.get()).*Field; }

bool mayFireAndMove(const Director* d) { return settingsOf(d).firesAndMoves(); }
bool holdsFireOrPlace(const Director* d) { return !settingsOf(d).firesAndMoves(); }
bool holdsFire(const Director* d) { return settingsOf(d).mayFire == 0; }
void keepMayMove(Director* d, u32 allowed) { settingsOf(d).mayMove = static_cast<u8>(allowed); }   // the exe stores the low byte as it is (no 0/1)
u8 keepMayFire(Director* d, u32 allowed) { return settingsOf(d).mayFire = static_cast<u8>(allowed); }
// Does the player have this kind of order for the unit? Units without a director take every kind.
bool allowsOrders(u32 kinds, const Entity* unit) {
    const u32 d = callVirtual(unit, 69);
    return !d || (settingsOf(d).orderFlags & kinds) != 0;
}

// A shot leaves: it belongs to the shooter from now on, and the shooter's director (or the one of the ship it stands on) keeps the time.
struct ShotClass { u8 unknown00[8]; u32 weaponGroup; u8 unknown0C[0x60 - 0xC]; float range; };
FIELD_AT(ShotClass, range, 0x60);
struct Shot { u32 table; Ref<ShotClass> shotClass; u8 unknown08[12]; u32 shooterKind; s32 side; };
struct Carried : Entity { u32 unknown9CC[2]; Ref<Entity> carrier; };
static_assert(offsetof(Shot, shooterKind) == 0x14 && offsetof(Carried, carrier) == 0x9D4);
void addShot(Entity* shooter, Shot* shot) {
    constexpr int kindOnDeck = 15, directorSlot = 69;                     // ?
    const auto isKind = [shooter](int kind) { return callVirtual<bool>(shooter, 23, {kind}); };
    if (shooter) isKind(kindOnDeck);                  // the answer is not used
    call(exe::fn::shot::setOwner, shot, {shooter});
    shot->shooterKind = callVirtual(reinterpret_cast<const u8*>(shooter) + 368, 0);
    shot->side = shooter->side;
    u32 d = callVirtual(shooter, directorSlot);
    if (!d) {
        if (!isKind(kindOnDeck)) return;
        const Entity* carrier = static_cast<const Carried*>(shooter)->carrier.get();
        if (!carrier) return;
        d = callVirtual(carrier, directorSlot);
        if (!d) return;
    }
    const u32 group = shot->shotClass->weaponGroup;                       // the game names twenty groups
    if (group < static_cast<u32>(weaponGroups)) {
        auto& state = settingsOf(d);
        const float now = gameTime();
        state.lastShot[group] = now;
        constexpr int kindShip = 6;
        if ((::realism::settings().gunFlash || ::realism::settings().openFire) && group >= 4 && group <= 7 && isKind(kindShip) &&
            ::realism::mainBattery(shot->shotClass->range, shooter->artilleryRange)) state.lastMainShot = now;
    }
}

// ---- stances: 0 holds fire and place, 1 may fire, 2 may fire and move, 3 may move
bool firesInStance(int stance) { return stance == 1 || stance == 2; }
bool movesInStance(int stance) { return stance == 2 || stance == 3; }
template <int STANCE> void takeStance(Director* d) {
    const bool fire = stanceAllowsFire(d, STANCE), move = stanceAllowsMove(d, STANCE);
    sendFirePermission(d, fire);
    sendMovePermission(d, move);
}
bool isCopiedCategory(int category) { return category == 0 || category == 2; }                                               // ?
bool isCopiedCategoryOfShip(int category) { return category == 0 || category == 2 || category == 3; }

// ---- the target the guns shall fire at
struct FireTargetMessage : Message { u16 id; u8 isEntity, isPrimary; };
static_assert(sizeof(FireTargetMessage) == 0x24);
FireTargetMessage* makeFireTargetMessage(FireTargetMessage* message, const Entity* target, u8 isPrimary) {
    startMessage(*message, 94, exe::vtable::FireTargetMessage);
    message->id = target ? target->id : 0;
    message->isEntity = target && isKind(target, kEntity);
    message->isPrimary = isPrimary;
    return message;
}
void watchFireTarget(Director* d, Entity* target) {
    if (Entity* before = d->fireTarget.entity.get()) callRegisters(exe::fn::entity::watchEnds, before, &d->fireTarget);
    setRef(d->fireTarget.entity, target);
    if (target) callRegisters(exe::fn::entity::watch, target, &d->fireTarget);
}
bool mayReplace(const Director* d, bool isPrimary) { return isPrimary || !targetRuleOf(d).isPrimary || !d->fireTarget.entity; }  // the player's target stays
void storeFireTarget(Director* d, Entity* target, u32 isPrimary) {      // the exe keeps the caller's byte as it is (836264: FF stays FF)
    if (!mayReplace(d, (isPrimary & 0xFF) != 0)) return;
    targetRuleOf(d).isPrimary = static_cast<u8>(isPrimary);
    if (d->fireTarget.entity.get() != target) watchFireTarget(d, target);
}
void storeMayFire(Director* d, u8 allowed) {
    settingsOf(d).mayFire = allowed;
    if (!allowed && d->fireTarget.entity) watchFireTarget(d, nullptr);
}
Entity* fireTarget(const Director* d) { return d->fireTarget.entity.get(); }
u32 shownTarget(Director* d) { return targetRuleOf(d).showsTarget ? callVirtual(d, 6) : 0; }
}  // namespace
bool isPresent(const Entity* e) { return e->isActive && !e->isDead && !e->isHidden && !e->isLeaving; }
void dropInvalidFireTarget(Director* d) {
    const Entity* target = d->fireTarget.entity.get();
    if (!target || isKind(target, kAlwaysATarget)) return;
    if (isPresent(target) && target->side != d->unit->side && (isKind(target, kBase) || call<bool>(exe::fn::entity::isHostileTo, d->unit, {target->side}))) return;
    FireTargetMessage message;
    route(d, makeFireTargetMessage(&message, nullptr, true));
}
void setFireTarget(Director* d, Entity* target, u32 isPrimary) {
    if (!mayReplace(d, (isPrimary & 0xFF) != 0)) return;
    FireTargetMessage message;
    route(d, makeFireTargetMessage(&message, target, static_cast<u8>(isPrimary)));
}

namespace {
void copyFrom(Director* d, Director* from) {
    copyOrders(d, from);
    if (!keepsFireTarget(from, 2)) return;
    if (const u8 isPrimary = targetRuleOf(from).isPrimary) storeFireTarget(d, fireTargetOf(from), isPrimary);
}
bool isSameOccupant(Director* d, Entity* other) {                         // ?
    if (!call<bool>(exe::fn::entity::isOccupantOwner, d->unit)) return false;
    if (!other) return true;
    const void* const occupant = callVirtual<const void*>(other, 69);
    return callVirtual<bool>(occupant, 19, {callVirtual<const void*>(d->unit.get(), 69)});
}

// ---- named values for whoever wants to read or write them all
enum ValueType { kName = 0, kFloat = 2, kBool = 3, kEntity = 4 };
void visit(void* visitor, const char* name, ValueType type, void* value) { callVirtual(visitor, 4, {kName, name, type, value}); }
// the visitor may write, and it only knows places of the game's memory
template <class T> void visitOwned(void* visitor, const char* name, ValueType type, T& value) {
    T copy = value;
    visit(visitor, name, type, &copy);
    value = copy;
}
void visitSettings(Director* d, void* visitor) {
    auto& may = settingsOf(d);
    callVirtual(visitor, 1, {kName, "_gameUnit"});
    callVirtual(visitor, 2);
    visitOwned(visitor, "artilleryEnabled", kBool, may.artillery);
    visitOwned(visitor, "aaEnabled", kBool, may.antiAir);
    visitOwned(visitor, "torpedoEnabled", kBool, may.torpedoes);
    visitOwned(visitor, "depthChargeEnabled", kBool, may.depthCharges);
    Ref<Entity> target{0};
    u32 isPrimary = 0;
    visit(visitor, "fireTargetID", kEntity, &target);
    visit(visitor, "fireTargetIsPrimary", kBool, &isPrimary);
    if (target) storeFireTarget(d, target.get(), isPrimary);
}
void visitSettingsOfShip(Director* d, void* visitor) {
    visitSettings(d, visitor);
    auto& ship = shipSettingsOf(d);
    visitOwned(visitor, "torpedoAvoidance", kBool, ship.avoidsTorpedoes);
    visitOwned(visitor, "shipCollisionAvoidance", kBool, ship.avoidsShips);
    visitOwned(visitor, "landCollisionAvoidance", kBool, ship.avoidsLand);
    visitOwned(visitor, "cruiseIsHeading", kBool, ship.cruiseIsHeading);
    visitOwned(visitor, "cruiseSteerOrHeading", kFloat, ship.cruiseSteerOrHeading);
    visitOwned(visitor, "cruiseThrust", kFloat, ship.cruiseThrust);
}
// the same for a visitor that only reads: it gets the values themselves
template <class T> void show(void* visitor, const char* name, ValueType type, T value) { callVirtual(visitor, 3, {kName, name, type, value}); }
void showSettings(const Director* d, void* visitor) {
    callVirtual(visitor, 1, {kName, "_gameUnit"});
    callVirtual(visitor, 2);
    const auto& may = settingsOf(d);
    show(visitor, "artilleryEnabled", kBool, may.artillery);
    show(visitor, "aaEnabled", kBool, may.antiAir);
    show(visitor, "torpedoEnabled", kBool, may.torpedoes);
    show(visitor, "depthChargeEnabled", kBool, may.depthCharges);
    show(visitor, "fireTargetID", kEntity, d->fireTarget.entity);
    show(visitor, "fireTargetIsPrimary", kBool, targetRuleOf(d).isPrimary);
}
void showSettingsOfShip(const Director* d, void* visitor) {
    showSettings(d, visitor);
    const auto& ship = shipSettingsOf(d);
    show(visitor, "torpedoAvoidance", kBool, ship.avoidsTorpedoes);
    show(visitor, "shipCollisionAvoidance", kBool, ship.avoidsShips);
    show(visitor, "landCollisionAvoidance", kBool, ship.avoidsLand);
    show(visitor, "cruiseIsHeading", kBool, ship.cruiseIsHeading);
    show(visitor, "cruiseSteerOrHeading", kFloat, ship.cruiseSteerOrHeading);
    show(visitor, "cruiseThrust", kFloat, ship.cruiseThrust);
}

extern "C" const x32::Fn k3a_00835F60 = GAME_MEMBER(dropInvalidFireTarget); extern "C" void k3_00835F60(x32::Cpu& c) { k3a_00835F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071DD30 = GAME_MEMBER(sendFlags); extern "C" void k3_0071DD30(x32::Cpu& c) { k3a_0071DD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00835860 = GAME_MEMBER(setFireTarget); extern "C" void k3_00835860(x32::Cpu& c) { k3a_00835860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00836240 = GAME_MEMBER(storeFireTarget); extern "C" void k3_00836240(x32::Cpu& c) { k3a_00836240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00836510 = GAME_MEMBER(visitSettings); extern "C" void k3_00836510(x32::Cpu& c) { k3a_00836510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008367F0 = GAME_MEMBER(visitSettingsOfShip); extern "C" void k3_008367F0(x32::Cpu& c) { k3a_008367F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071C0A0 = GAME_MEMBER(setFlags); extern "C" void k3_0071C0A0(x32::Cpu& c) { k3a_0071C0A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080DC70 = GAME_MEMBER(mayFireAndMove); extern "C" void k3_0080DC70(x32::Cpu& c) { k3a_0080DC70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071C060 = GAME_REGISTERS(allowsOrders); extern "C" void k3_0071C060(x32::Cpu& c) { k3a_0071C060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008360C0 = GAME_MEMBER(showSettings); extern "C" void k3_008360C0(x32::Cpu& c) { k3a_008360C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008362A0 = GAME_MEMBER(showSettingsOfShip); extern "C" void k3_008362A0(x32::Cpu& c) { k3a_008362A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009555A0 = GAME_MEMBER(addShot); extern "C" void k3_009555A0(x32::Cpu& c) { k3a_009555A0(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x71D600, "weapon_director", "newestShot", entryOf<x32::CC_THISCALL, &newestShot>()},
    {0x720DE0, "weapon_director", "setSnapshotFlags", entryOf<x32::CC_THISCALL, &setSnapshotFlags>()},
    {0x720E40, "weapon_director", "avoidsLand", entryOf<x32::CC_THISCALL, &avoidsLand>()},
    {0x861970, "weapon_director", "mayFire", entryOf<x32::CC_THISCALL, &permission<&Settings::mayFire>>()},
    {0x861980, "weapon_director", "torpedoEnabled", entryOf<x32::CC_THISCALL, &permission<&Settings::torpedoes>>()},
    {0x861990, "weapon_director", "artilleryEnabled", entryOf<x32::CC_THISCALL, &permission<&Settings::artillery>>()},
    {0x8619A0, "weapon_director", "aaEnabled", entryOf<x32::CC_THISCALL, &permission<&Settings::antiAir>>()},
    {0x8619B0, "weapon_director", "depthChargeEnabled", entryOf<x32::CC_THISCALL, &permission<&Settings::depthCharges>>()},
    {0x8619C0, "weapon_director", "mayMove", entryOf<x32::CC_THISCALL, &permission<&Settings::mayMove>>()},
    {0x71BED0, "weapon_director", "holdFire", GAME_MEMBER(takeStance<0>)},
    {0x71BF20, "weapon_director", "freeFire", GAME_MEMBER(takeStance<1>)},
    {0x71BF70, "weapon_director", "freeAttack", GAME_MEMBER(takeStance<2>)},
    {0x71C0A0, "weapon_director", "setFlags", k3a_0071C0A0},
    {0x71C150, "weapon_director", "isSameOccupant", GAME_MEMBER(isSameOccupant)},
    {0x71C1E0, "weapon_director", "applySetting", GAME_MEMBER(applySetting)},
    {0x71D560, "weapon_director", "firesInStance", GAME_STDCALL(firesInStance)},
    {0x71D580, "weapon_director", "movesInStance", GAME_STDCALL(movesInStance)},
    {0x71D5E0, "weapon_director", "keepMayMove", GAME_MEMBER(keepMayMove)},
    {0x71DA50, "weapon_director", "sendMayFire", GAME_MEMBER(sendMayFire)},
    {0x71DAD0, "weapon_director", "sendMayMove", GAME_MEMBER(sendMayMove)},
    {0x71DD30, "weapon_director", "sendFlags", k3a_0071DD30},
    {0x71E150, "weapon_director", "sendDepthCharges", GAME_MEMBER(sendDepthCharges)},
    {0x80DC70, "weapon_director", "mayFireAndMove", k3a_0080DC70},
    {0x835610, "weapon_director", "applySettingToo", GAME_MEMBER(applySetting)},
    {0x835640, "weapon_director", "applySettingOfShip", GAME_MEMBER(applySettingOfShip)},
    {0x835740, "weapon_director", "makeFireTargetMessage", GAME_MEMBER(makeFireTargetMessage)},
    {0x835860, "weapon_director", "setFireTarget", k3a_00835860},
    {0x835F60, "weapon_director", "dropInvalidFireTarget", k3a_00835F60},
    {0x836210, "weapon_director", "storeMayFire", GAME_MEMBER(storeMayFire)},
    {0x836240, "weapon_director", "storeFireTarget", k3a_00836240},
    {0x8364B0, "weapon_director", "isCopiedCategory", GAME_STDCALL(isCopiedCategory)},
    {0x8364E0, "weapon_director", "fireTarget", GAME_MEMBER(fireTarget)},
    {0x836510, "weapon_director", "visitSettings", k3a_00836510},
    {0x836680, "weapon_director", "copyFrom", GAME_MEMBER(copyFrom)},
    {0x836790, "weapon_director", "isCopiedCategoryOfShip", GAME_STDCALL(isCopiedCategoryOfShip)},
    {0x8367F0, "weapon_director", "visitSettingsOfShip", k3a_008367F0},
    {0x71C060, "weapon_director", "allowsOrders", k3a_0071C060},
    {0x71D5D0, "weapon_director", "keepMayFire", GAME_MEMBER(keepMayFire)},
    {0x720E50, "weapon_director_settings", "setAvoidance", GAME_MEMBER(setAvoidance)},
    {0x8355F0, "weapon_director", "shownTarget", GAME_MEMBER(shownTarget)},
    {0x835AC0, "weapon_director_settings", "latchCruise", GAME_MEMBER(latchCruise)},
    {0x8360C0, "weapon_director_settings", "showSettings", k3a_008360C0},
    {0x8362A0, "weapon_director", "showSettingsOfShip", k3a_008362A0},
    {0x84D960, "weapon_director", "holdsFireOrPlace", GAME_MEMBER(holdsFireOrPlace)},
    {0x9555A0, "weapon_director_settings", "addShot", k3a_009555A0},
    {0x9F6AD0, "weapon_director", "holdsFire", GAME_MEMBER(holdsFire)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace weapons
namespace weapons::own {
void sendOrderFlags(void* director, u32 flags) { weapons::sendFlags(static_cast<Director*>(director), static_cast<s32>(flags)); }
}  // namespace weapons::own
