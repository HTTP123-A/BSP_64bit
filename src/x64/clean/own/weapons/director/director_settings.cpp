// director_settings.cpp - what a unit may do: permissions, stances, switches of its weapons, and the target its guns shall fire at.
#include "director_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace weapons {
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
void sendMayFire(Director* d, bool allowed) { sendSetting(d, kMayFire, allowed); }
void sendMayMove(Director* d, bool allowed) { sendSetting(d, kMayMove, allowed); }
void sendFlags(Director* d, s32 flags) { sendSetting(d, kFlags, flags); }
void sendDepthCharges(Director* d, bool enabled) { sendSetting(d, kDepthCharges, enabled); }
void applySetting(Director* d, const SettingMessage* message) {
    const bool on = message->value != 0;
    switch (message->setting) {
    case kMayFire: storeFirePermission(d, on); break;
    case kMayMove: storeMovePermission(d, on); break;
    case kFlags: d->flags = static_cast<u32>(message->value); break;
    case kArtillery: d->artilleryEnabled = on; break;
    case kAntiAir: d->aaEnabled = on; break;
    case kTorpedoes: d->torpedoEnabled = on; break;
    case kDepthCharges: d->depthChargeEnabled = on; break;
    default: break;
    }
}
void applySettingOfShip(Director* d, const SettingMessage* message) {
    const bool on = message->value != 0;
    switch (message->setting) {
    case kAvoidTorpedoes: d->torpedoAvoidance = on; break;
    case kAvoidShips: d->shipAvoidance = on; break;
    case kAvoidLand: d->landAvoidance = on; break;
    default: applySetting(d, message); break;
    }
}
u32 setFlags(Director* d, u32 flags) { return d->flags = flags; }
bool mayFireAndMove(const Director* d) { return d->mayFire && d->mayMove; }
void keepMayMove(Director* d, u32 allowed) { d->mayMove = static_cast<u8>(allowed); }   // the exe stores the low byte as it is (no 0/1)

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
FireTargetMessage* makeFireTargetMessage(FireTargetMessage* message, const Entity* target, bool isPrimary) {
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
bool mayReplace(const Director* d, bool isPrimary) { return isPrimary || !d->fireTargetIsPrimary || !d->fireTarget.entity; }  // the player's target stays
void storeFireTarget(Director* d, Entity* target, u32 isPrimary) {      // the exe keeps the caller's byte as it is (836264: FF stays FF)
    if (!mayReplace(d, (isPrimary & 0xFF) != 0)) return;
    d->fireTargetIsPrimary = static_cast<u8>(isPrimary);
    if (d->fireTarget.entity.get() != target) watchFireTarget(d, target);
}
void storeMayFire(Director* d, bool allowed) {
    d->mayFire = allowed;
    if (!allowed && d->fireTarget.entity) watchFireTarget(d, nullptr);
}
Entity* fireTarget(const Director* d) { return d->fireTarget.entity.get(); }
}  // namespace
bool isPresent(const Entity* e) { return e->isActive && !e->isDead && !e->isHidden && !e->isLeaving; }
void dropInvalidFireTarget(Director* d) {
    const Entity* target = d->fireTarget.entity.get();
    if (!target || isKind(target, kAlwaysATarget)) return;
    if (isPresent(target) && target->side != d->unit->side && (isKind(target, kBase) || call<bool>(exe::fn::entity::isHostileTo, d->unit, {target->side}))) return;
    FireTargetMessage message;
    route(d, makeFireTargetMessage(&message, nullptr, true));
}
void setFireTarget(Director* d, Entity* target, bool isPrimary) {
    if (!mayReplace(d, isPrimary)) return;
    FireTargetMessage message;
    route(d, makeFireTargetMessage(&message, target, isPrimary));
}

namespace {
void copyFrom(Director* d, Director* from) {
    call(exe::fn::director::copyBase, d, {from});
    if (keepsFireTarget(from, 2) && from->fireTargetIsPrimary) storeFireTarget(d, fireTargetOf(from), true);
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
void visitSettings(Director* d, void* visitor) {
    callVirtual(visitor, 1, {kName, "_gameUnit"});
    callVirtual(visitor, 2);
    visit(visitor, "artilleryEnabled", kBool, &d->artilleryEnabled);
    visit(visitor, "aaEnabled", kBool, &d->aaEnabled);
    visit(visitor, "torpedoEnabled", kBool, &d->torpedoEnabled);
    visit(visitor, "depthChargeEnabled", kBool, &d->depthChargeEnabled);
    Ref<Entity> target{0};
    u32 isPrimary = 0;
    visit(visitor, "fireTargetID", kEntity, &target);
    visit(visitor, "fireTargetIsPrimary", kBool, &isPrimary);
    if (target) storeFireTarget(d, target.get(), (isPrimary & 0xFF) != 0);
}
void visitSettingsOfShip(Director* d, void* visitor) {
    visitSettings(d, visitor);
    visit(visitor, "torpedoAvoidance", kBool, &d->torpedoAvoidance);
    visit(visitor, "shipCollisionAvoidance", kBool, &d->shipAvoidance);
    visit(visitor, "landCollisionAvoidance", kBool, &d->landAvoidance);
    visit(visitor, "cruiseIsHeading", kBool, &d->cruiseIsHeading);
    visit(visitor, "cruiseSteerOrHeading", kFloat, &d->cruiseSteerOrHeading);
    visit(visitor, "cruiseThrust", kFloat, &d->cruiseThrust);
}

x32::Rep rows[] = {
    {0x71BED0, "weapon_director", "holdFire", GAME_MEMBER(takeStance<0>)},
    {0x71BF20, "weapon_director", "freeFire", GAME_MEMBER(takeStance<1>)},
    {0x71BF70, "weapon_director", "freeAttack", GAME_MEMBER(takeStance<2>)},
    {0x71C0A0, "weapon_director", "setFlags", GAME_MEMBER(setFlags)},
    {0x71C150, "weapon_director", "isSameOccupant", GAME_MEMBER(isSameOccupant)},
    {0x71C1E0, "weapon_director", "applySetting", GAME_MEMBER(applySetting)},
    {0x71D560, "weapon_director", "firesInStance", GAME_STDCALL(firesInStance)},
    {0x71D580, "weapon_director", "movesInStance", GAME_STDCALL(movesInStance)},
    {0x71D5E0, "weapon_director", "keepMayMove", GAME_MEMBER(keepMayMove)},
    {0x71DA50, "weapon_director", "sendMayFire", GAME_MEMBER(sendMayFire)},
    {0x71DAD0, "weapon_director", "sendMayMove", GAME_MEMBER(sendMayMove)},
    {0x71DD30, "weapon_director", "sendFlags", GAME_MEMBER(sendFlags)},
    {0x71E150, "weapon_director", "sendDepthCharges", GAME_MEMBER(sendDepthCharges)},
    {0x80DC70, "weapon_director", "mayFireAndMove", GAME_MEMBER(mayFireAndMove)},
    {0x835610, "weapon_director", "applySettingToo", GAME_MEMBER(applySetting)},
    {0x835640, "weapon_director", "applySettingOfShip", GAME_MEMBER(applySettingOfShip)},
    {0x835740, "weapon_director", "makeFireTargetMessage", GAME_MEMBER(makeFireTargetMessage)},
    {0x835860, "weapon_director", "setFireTarget", GAME_MEMBER(setFireTarget)},
    {0x835F60, "weapon_director", "dropInvalidFireTarget", GAME_MEMBER(dropInvalidFireTarget)},
    {0x836210, "weapon_director", "storeMayFire", GAME_MEMBER(storeMayFire)},
    {0x836240, "weapon_director", "storeFireTarget", GAME_MEMBER(storeFireTarget)},
    {0x8364B0, "weapon_director", "isCopiedCategory", GAME_STDCALL(isCopiedCategory)},
    {0x8364E0, "weapon_director", "fireTarget", GAME_MEMBER(fireTarget)},
    {0x836510, "weapon_director", "visitSettings", GAME_MEMBER(visitSettings)},
    {0x836680, "weapon_director", "copyFrom", GAME_MEMBER(copyFrom)},
    {0x836790, "weapon_director", "isCopiedCategoryOfShip", GAME_STDCALL(isCopiedCategoryOfShip)},
    {0x8367F0, "weapon_director", "visitSettingsOfShip", GAME_MEMBER(visitSettingsOfShip)},
};
extern "C" const x32::Fn k3a_00835F60 = GAME_MEMBER(dropInvalidFireTarget); extern "C" void k3_00835F60(x32::Cpu& c) { k3a_00835F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071DD30 = GAME_MEMBER(sendFlags); extern "C" void k3_0071DD30(x32::Cpu& c) { k3a_0071DD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00835860 = GAME_MEMBER(setFireTarget); extern "C" void k3_00835860(x32::Cpu& c) { k3a_00835860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00836240 = GAME_MEMBER(storeFireTarget); extern "C" void k3_00836240(x32::Cpu& c) { k3a_00836240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00836510 = GAME_MEMBER(visitSettings); extern "C" void k3_00836510(x32::Cpu& c) { k3a_00836510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008367F0 = GAME_MEMBER(visitSettingsOfShip); extern "C" void k3_008367F0(x32::Cpu& c) { k3a_008367F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071C0A0 = GAME_MEMBER(setFlags); extern "C" void k3_0071C0A0(x32::Cpu& c) { k3a_0071C0A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080DC70 = GAME_MEMBER(mayFireAndMove); extern "C" void k3_0080DC70(x32::Cpu& c) { k3a_0080DC70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace weapons
