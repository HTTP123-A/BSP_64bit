// powerups.cpp - supports of the players: their classes, what they change and for whom, and when they are ready again.
#include "../shared/owners.h"
#include "powerups.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission {
namespace {
constexpr float kForever = 1e10f;
float now() { return game::global<float>(exe::var::gameTime); }
bool isHost() { return (*owners::game<Ref<Game>>().get()).sessionMode == kHost; }
void setWhite(float* color) {
    color[0] = color[1] = 0;
    color[2] = color[3] = 1;
}
void refreshMenu() {
    if (owners::view<u32>() && (*owners::view<Ref<Hud>>().get()).powerups->isOpen) call(exe::fn::powerups::refresh, (*owners::view<Ref<Hud>>().get()).powerups.get());
}
}  // namespace

// ---- classes
static void drop(Ref<game::CountedObject>& picture) {
    if (game::CountedObject* shown = picture.get(); shown && _InterlockedDecrement(reinterpret_cast<WinLong*>(&shown->users)) == 0) callVirtual(shown, 0);
    picture = {};
}
void PowerupClass::Party::destroy() {
    drop(picture);
    text8.destroy();
    text0.destroy();
}
void PowerupClass::Party::construct() {
    text0.construct();
    text8.construct();
    picture = {};
    setWhite(color);
}
void PowerupClass::Party::copyFrom(const Party& from) {
    *this = from;
    text0.construct(from.text0.view());
    text8.construct(from.text8.view());
}
PowerupClass* PowerupClass::construct() {
    name.construct();
    for (Party& party : parties) party.construct();
    picture = {};
    setWhite(color);
    return this;
}
void PowerupClass::destruct() {
    drop(picture);
    parties[1].destroy();
    parties[0].destroy();
    name.destroy();
}
PowerupClass* PowerupClass::copyFrom(const PowerupClass& from) {
    *this = from;
    name.construct(from.name.view());
    for (int i = 0; i < 2; ++i) parties[i].copyFrom(from.parties[i]);
    return this;
}
// the units of an air support come from outside of the mission, so their models must be loaded before
void PowerupClass::loadUnits() {
    if (kind != kAirSupport) return;
    for (u32 side = 0; side < 2; ++side) {
        Party& party = parties[side];
        if (party.unitClass || !party.classId) continue;
        game::callRegisters(exe::fn::mission::needUnitClass, party.classId.address, side);
        call(exe::fn::mission::addToStock, owners::unitStock<u32>(), {party.classId.address});
        party.unitClass.address = game::callRegisters(exe::fn::mission::unitClass, party.classId.address, 1);
    }
}
bool PowerupClass::acceptsUnit(Unit* unit) const {
    enum { kShips = 1, kPlanes = 2, kSquadrons = 4, kFixed = 8, kAll = 15 };
    constexpr auto kKind08 = static_cast<UnitKind>(8);                    // ? all planes
    if (target != kOwnUnit && target != kEnemyUnit) return true;
    if (!unit) return false;
    if (unitKinds == kAll) return true;
    if (unit->isA(kKind08)) return unitKinds & kPlanes;
    if (unit->isA(kShip)) return unitKinds & kShips;
    if (unit->isA(kSquadron)) return unitKinds & kSquadrons;
    return call<bool>(exe::fn::mission::isFixed, unit) && unitKinds & kFixed;
}
Unit* PowerupClass::targetNow() const {
    if (target != kOwnUnit && target != kEnemyUnit) return nullptr;
    Unit* selected = (*owners::view<Ref<Hud>>().get()).selection->unit.get();
    if (selected) selected = selected->whole();
    bool isOwn = false;
    if (selected && (*owners::game<Ref<Game>>().get()).hasLocalPlayer()) {                         // guard: 4B54F0 sets the local player to -1. 8E4615: the slot for any index, a 32-bit address
        Ref<Ref<Player>> local;
        local.address = addressOf(&(*owners::game<Ref<Game>>().get()).players[0]) + static_cast<u32>((*owners::game<Ref<Game>>().get()).localPlayer) * static_cast<u32>(sizeof(Ref<Player>));
        isOwn = selected->side == local.get()->get()->side;
    }
    const s32 now = target;                                               // 8E4631: read again after the calls; any other value gives nothing
    if (now == kOwnUnit) return isOwn ? selected : owners::playerObject<Ref<Unit>>().get();
    return now == kEnemyUnit && !isOwn ? selected : nullptr;
}

// ---- modifiers
Modifier* Modifier::construct() {
    item = {};
    kind = kNoKind;
    side = kNoSide;
    unit = groupLeader = 0;
    player = kNobody;
    factor = 1;
    until = kForever;
    owner = kNobody;
    name.construct("0");                                                  // sic
    return this;
}
Modifier* Modifier::copyFrom(const Modifier& from) {
    *this = from;
    name.construct(from.name.view());
    return this;
}
bool Modifier::appliesTo(Unit* target) const {
    if (!target) return false;
    if (unit != 0 && target->isSeen() && target->whole()->number == unit) return true;
    if (side < 2 && side == target->side) return true;
    if (player != kNobody && call<s32>(exe::fn::mission::lossSlot, target) == player) return true;
    Unit* leader = groupLeader != 0 ? unitOf(groupLeader) : nullptr;
    if (!leader || !leader->isSeen() || leader->side != target->side) return false;
    constexpr int kFormationSlot = 25;                                    // ? an object whose first function tells the reach, squared
    const float reach = game::callVirtualFloat(callVirtual<void*>(leader, kFormationSlot), 0);
    for (Unit* one : {target, leader}) if (!one->isPlaceFresh) call(exe::fn::entity::refreshWorld, one);
    const float x = leader->place.x - target->place.x, y = leader->place.y - target->place.y, z = leader->place.z - target->place.z;
    return reach > x * x + y * y + z * z;
}

// ---- items and slots
PowerupItem* PowerupItem::construct() {
    changes = 0;
    kind = {};
    group = {};
    count = -1;
    modifiers.construct();
    return this;
}
void PowerupItem::releaseModifiers() {
    Powerups* all = owners::modifiers<Ref<Powerups>>().get();
    if (!all) return;
    for (auto* node = modifiers.head->next.get(); node != modifiers.head.get();) {
        Modifier* modifier = node->value.get();
        node = node->next.get();                                          // the modifier may take itself out of the list
        if (kind->kind == PowerupClass::kWhileUnitsLive) call(exe::fn::mission::expireModifier, all, {modifier});
        else modifier->item = {};
    }
}
void PowerupSlot::start(PowerupClass* used) {
    setRef(kind, used);
    isInstant = used->kind == PowerupClass::kAirSupport;                  // ready again at once
    if (!isInstant) {
        readyAt = used->cooldown + now();
        worksUntil = used->duration + now();
    }
    unknown04 = 0;
    isAnnounced = 0;
}
float PowerupSlot::waiting() const {
    if (isInstant) return 1;
    return now() > readyAt ? 0 : (readyAt - now()) / kind->cooldown;
}

// ---- all of them
Powerups* Powerups::construct() {
    unknown04 = {};
    unknown10 = 0;
    table = exe::vtable::Powerups;
    classes.construct();
    for (auto& list : items) list.construct();
    for (auto& list : modifiers) list.construct();
    unknown140 = {};
    for (auto& map : slots) map.construct();
    unknown1AC.construct();
    unknown1B8.construct();
    setRef(owners::modifiersPlace<Ref<Powerups>>(), this);
    return this;
}
namespace {
// tells the other PCs that an item is gone, when no group of units belongs to it
struct PowerupMessage {
    enum { kKind = 67, kGone = 2 };
    u32 table, unknown04, unknown08[4];
    s32 player;
    String name;
    s32 count, event;
    u16 unit, unknown2E;
    PowerupMessage(s32 player, const PowerupItem& item) {
        call(exe::fn::message::construct, this, {kKind});
        unknown04 = 1;
        table = exe::vtable::MessagePowerup;
        this->player = player;
        name.construct(item.kind->name.view());
        count = item.count;
        event = kGone;
        unit = unknown2E = 0;
    }
    ~PowerupMessage() { name.destroy(); }
};
AT(PowerupMessage, player, 0x18); AT(PowerupMessage, count, 0x24); AT(PowerupMessage, unit, 0x2C);
}  // namespace
void Powerups::removeItem(PowerupItem* item) {
    for (s32 player = 0; player < kPlayers; ++player) {
        auto& list = items[player];
        auto* node = list.head->next.get();
        while (node != list.head.get() && &node->value != item) node = node->next.get();
        if (node == list.head.get()) continue;
        item->releaseModifiers();
        if (isHost() && item->kind) {                                      // memreview: an item of no class (AddPowerup) was never told to anybody
            const PowerupMessage message(player, *item);
            if (item->group) {
                alignas(8) u8 withUnit[0x30];
                call(exe::fn::mission::messagePowerup, withUnit, {player, item, PowerupMessage::kGone, item->group->unit.address, 0});
                call(exe::fn::mission::sendToAll, (*owners::game<Ref<Game>>().get()).session, {&withUnit[0], 0});
                reinterpret_cast<PowerupMessage*>(withUnit)->name.destroy();
            } else call(exe::fn::mission::sendToAll, (*owners::game<Ref<Game>>().get()).session, {&message, 0});
        }
        item->modifiers.destroy();
        list.erase(node);
        refreshMenu();
        return;
    }
}
void Powerups::listReady(s32 player, Vector<Ref<PowerupItem>>& ready) {
    ready.clear();
    if (!game::global<u8>(exe::var::modifiersOn)) return;
    for (PowerupItem& item : items[player]) {
        const auto* slot = call<const PowerupSlot*>(exe::fn::mission::slotOfClass, &slots[player], {&item.kind});
        if (slot->isInstant || !(now() > slot->readyAt)) continue;
        Ref<PowerupItem> found;
        setRef(found, &item);
        Ref<PowerupItem>* same = nullptr;                                 // one item of each class: the last one
        for (Ref<PowerupItem>& known : ready) if (known->kind.address == item.kind.address) same = &known;
        if (same) *same = found;
        else ready.append(found);
    }
}
void Powerups::addModifier(s32 kind, float factor, const PowerupClass* from, PowerupItem* item, s32 player, const Unit* unit) {
    Modifier made;
    made.construct();
    Modifier& modifier = modifiers[kind].append(made);
    made.name.destroy();
    modifier.kind = kind;
    modifier.factor = factor;
    modifier.owner = player;
    modifier.name.assign(from->name.view());
    modifier.until = from->kind == PowerupClass::kTimed ? from->duration + now() : kForever;
    if (item) {
        if (from->kind == PowerupClass::kWhileUnitsLive) {
            Ref<Modifier> entry;
            setRef(entry, &modifier);
            item->modifiers.append(entry);
        } else ++item->changes;
        setRef(modifier.item, item);
    }
    switch (from->target) {
    case PowerupClass::kOwnUnit: case PowerupClass::kEnemyUnit: modifier.unit = unit->number; break;
    case PowerupClass::kUnitOfItem: if (modifier.item && modifier.item->group) modifier.groupLeader = modifier.item->group->unit->number; break;
    case PowerupClass::kPlayer: modifier.player = player; break;
    case PowerupClass::kSide: modifier.side = (*owners::game<Ref<Game>>().get()).players[player]->side; break;
    default: break;
    }
    if (isHost()) Message(exe::fn::mission::messageModifier, exe::fn::mission::messageModifierEnd, {&modifier, 0}).sendToAll();
}

namespace {
bool acceptsUnit(Unit* unit, const PowerupClass* kind) { return kind->acceptsUnit(unit); }
Unit* targetNow(void*, const PowerupClass* kind) { return kind->targetNow(); }
bool appliesTo(const Modifier* modifier, Unit* unit) { return modifier->appliesTo(unit); }
void listReady(Powerups* all, s32 player, Vector<Ref<PowerupItem>>* ready) { all->listReady(player, *ready); }
PowerupClass::Party* constructParty(PowerupClass::Party* party) { party->construct(); return party; }
PowerupClass::Party* copyParty(PowerupClass::Party* to, const PowerupClass::Party* from) { to->copyFrom(*from); return to; }

x32::Rep rows[] = {
    {0x8E34F0, "mission_powerups", "PowerupClass::loadUnits", GAME_METHOD(&PowerupClass::loadUnits)},
    {0x8E35F0, "mission_powerups", "acceptsUnit", GAME_REGISTERS(acceptsUnit)},
    {0x8E45D0, "mission_powerups", "targetNow", GAME_MEMBER(targetNow)},
    {0x8E4680, "mission_powerups", "appliesTo", GAME_STDCALL(appliesTo)},
    {0x8E4B00, "mission_powerups", "PowerupSlot::start", GAME_METHOD(&PowerupSlot::start)},
    {0x8E4BB0, "mission_powerups", "PowerupSlot::waiting", GAME_METHOD(&PowerupSlot::waiting)},
    {0x8E6130, "mission_powerups", "constructParty", GAME_MEMBER(constructParty)},
    {0x8E7120, "mission_powerups", "copyParty", GAME_MEMBER(copyParty)},
    {0x8E6720, "mission_powerups", "PowerupClass::construct", GAME_METHOD(&PowerupClass::construct)},
    {0x8E67B0, "mission_powerups", "PowerupClass::destruct", GAME_METHOD(&PowerupClass::destruct)},
    {0x8E79D0, "mission_powerups", "PowerupClass::copyFrom", GAME_METHOD(&PowerupClass::copyFrom)},
    {0x8E6A80, "mission_powerups", "PowerupItem::construct", GAME_METHOD(&PowerupItem::construct)},
    {0x8E6230, "mission_powerups", "PowerupItem::releaseModifiers", GAME_METHOD(&PowerupItem::releaseModifiers)},
    {0x8E6AC0, "mission_powerups", "Modifier::construct", GAME_METHOD(&Modifier::construct)},
    {0x8E72B0, "mission_powerups", "Modifier::copyFrom", GAME_METHOD(&Modifier::copyFrom)},
    {0x8E87C0, "mission_powerups", "Powerups::removeItem", GAME_METHOD(&Powerups::removeItem)},
    {0x8EA0C0, "mission_powerups", "listReady", GAME_MEMBER(listReady)},
    {0x8EA250, "mission_powerups", "Powerups::addModifier", GAME_METHOD(&Powerups::addModifier)},
    {0x8EDC60, "mission_powerups", "Powerups::construct", GAME_METHOD(&Powerups::construct)},
};
extern "C" const x32::Fn k3a_008E35F0 = GAME_REGISTERS(acceptsUnit); extern "C" void k3_008E35F0(x32::Cpu& c) { k3a_008E35F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E45D0 = GAME_MEMBER(targetNow); extern "C" void k3_008E45D0(x32::Cpu& c) { k3a_008E45D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E6230 = GAME_METHOD(&PowerupItem::releaseModifiers); extern "C" void k3_008E6230(x32::Cpu& c) { k3a_008E6230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E6720 = GAME_METHOD(&PowerupClass::construct); extern "C" void k3_008E6720(x32::Cpu& c) { k3a_008E6720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E67B0 = GAME_METHOD(&PowerupClass::destruct); extern "C" void k3_008E67B0(x32::Cpu& c) { k3a_008E67B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E6A80 = GAME_METHOD(&PowerupItem::construct); extern "C" void k3_008E6A80(x32::Cpu& c) { k3a_008E6A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E6AC0 = GAME_METHOD(&Modifier::construct); extern "C" void k3_008E6AC0(x32::Cpu& c) { k3a_008E6AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E72B0 = GAME_METHOD(&Modifier::copyFrom); extern "C" void k3_008E72B0(x32::Cpu& c) { k3a_008E72B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E79D0 = GAME_METHOD(&PowerupClass::copyFrom); extern "C" void k3_008E79D0(x32::Cpu& c) { k3a_008E79D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E87C0 = GAME_METHOD(&Powerups::removeItem); extern "C" void k3_008E87C0(x32::Cpu& c) { k3a_008E87C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EA0C0 = GAME_MEMBER(listReady); extern "C" void k3_008EA0C0(x32::Cpu& c) { k3a_008EA0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E4B00 = GAME_METHOD(&PowerupSlot::start); extern "C" void k3_008E4B00(x32::Cpu& c) { k3a_008E4B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E4BB0 = GAME_METHOD(&PowerupSlot::waiting); extern "C" void k3_008E4BB0(x32::Cpu& c) { k3a_008E4BB0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
