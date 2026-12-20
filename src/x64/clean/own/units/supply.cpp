// supply.cpp - places where reinforcements come from: what they have in stock by the mission file, and what of it can be ordered now.
#include "../shared/owners.h"
#include "units.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cstdio>
#include "../exe/addresses.h"

namespace units { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace units {
namespace {
struct Stock { s32 type, count, squadSize; };                             // type: number of the unit class; count -1 = without end
struct PlayerFlag { s32 player; u8 isOn, unknown05[3]; };
struct SupplySite : Entity {
    u8 unknown178[0x198];
    Tree<PlayerFlag> states;                                              // ? per player
    List<Stock> japan, allies;
    s32 maxPlanes, maxShips, angle;
    u8 isOpen, unknown341[3];
    Ref<void> headquarters;                                               // it belongs to
};
AT(SupplySite, states, 0x310); AT(SupplySite, japan, 0x31C); AT(SupplySite, allies, 0x328); AT(SupplySite, maxPlanes, 0x334); AT(SupplySite, isOpen, 0x340);
AT(SupplySite, headquarters, 0x344);

// ---- from the mission file
constexpr s32 kUsualPlanes = 4, kUsualShips = 2, kUsualSquad = 3, kUsualAngle = 230;
constexpr s32 kMenuScene = 4;                                             // ? its units are not loaded ahead
// "Stock 1", "Stock 2" ... up to the first that is missing. The game goes on counting from the Japanese list to the Allied one, which is kept
void readStock(List<Stock>& stock, const Properties* list, int& i) {
    for (; list; ++i) {
        char name[32];
        std::snprintf(name, sizeof name, "Stock %d", i);
        const Properties* one = list->list(name);
        if (!one) return;
        const Stock item{one->number("Type", 0), one->number("Count", 0), one->number("SquadSize", kUsualSquad)};
        if (item.count == 0 || item.type == 0) continue;
        if (call<s32>(exe::fn::session::gameMode, owners::game<Ref<Game>>().get()) != kMenuScene) classOf(item.type);
        stock.append(item);
    }
}
void activate(SupplySite* site) {
    call(exe::fn::unitOwnerEntity::activateAndRegister, site);
    const Properties* said = site->scene->properties.get();
    site->maxPlanes = said->number("maxPlanes", kUsualPlanes);
    site->maxShips = said->number("maxShips", kUsualShips);
    site->isOpen = said->yesNo("SPActive", true);
    site->angle = said->number("Angle", kUsualAngle);
    int number = 1;
    readStock(site->japan, said->list("JapanList"), number);
    readStock(site->allies, said->list("AlliedList"), number);
    site->headquarters.address = 0;
}

// ---- what can be ordered
bool isOutOfWork(const SupplySite* site, Kind building) { return site->headquarters && call<bool>(exe::fn::units::hasFailedPart, site->headquarters, {building}); }
// The player's own choice of ship stands first, without end, if the site has any of its kind
UnitClass* chosenClass(bool isAsked) {
    const Game& game = *owners::game<Ref<Game>>().get();
    return game.sessionMode != 0 && isAsked && game.localSlot >= 0 && game.localSlot < kPlayers ? game.chosenClasses[game.localSlot].get() : nullptr;
}
s32 numberOf(const UnitClass* type) { return static_cast<s32>(x32::m32(addressOf(type) + 0x70)); }
List<Stock>* available(const SupplySite* site, List<Stock>* to, bool isJapan, bool withChoice) {
    to->construct();
    if (const auto* owner = call<const Entity*>(exe::fn::entity::ancestor, site, {1}); owner && !owner->isActive()) return to;
    const UnitClass* chosen = chosenClass(withChoice);
    const bool noShips = isOutOfWork(site, Kind::Shipyard), noPlanes = isOutOfWork(site, Kind::Airfield);
    bool hasChosenKind = false;
    for (const Stock& item : isJapan ? site->japan : site->allies) {
        const UnitClass* type = classOf(item.type);
        if (!type || (noShips && type->is(Kind::Ship)) || (noPlanes && type->is(Kind::Plane))) continue;
        hasChosenKind |= chosen && type->exactKind() == chosen->exactKind();
        to->append(item);
    }
    if (hasChosenKind) to->insert(to->begin().node, {numberOf(chosen), -1, kUsualSquad});
    return to;
}
List<Stock>* copyStock(List<Stock>* to, const List<Stock>* from) {
    to->construct();
    for (const Stock& item : *from) to->append(item);
    return to;
}

// ---- a message says whether a player can use the site
struct StateMessage { u8 unknown00[0x10], kind, unknown11[0xB]; s32 player; u8 isOn; };
AT(StateMessage, kind, 0x10); AT(StateMessage, player, 0x1C); AT(StateMessage, isOn, 0x20);
constexpr u8 kStateMessage = 0xBF;
bool receive(SupplySite* site, const StateMessage* message) {
    if (message->kind != kStateMessage) return false;
    const auto before = [](const PlayerFlag& a, const PlayerFlag& b) { return a.player < b.player; };
    const PlayerFlag key{message->player, 0, {}};
    site->states.findOrInsert(key, before, [&key] { return key; })->value.isOn = message->isOn;     // map[player] (lower_bound + insert 5C4800 with the hint)
    return true;
}
}  // namespace

static x32::Rep rows[] = {
    {0x84D170, "units_supply", "activate", GAME_MEMBER(activate)},
    {0x84D560, "units_supply", "available", GAME_MEMBER(available)},
    {0x84D480, "units_supply", "copy_stock", GAME_MEMBER(copyStock)},
    {0x84D520, "units_supply", "receive", GAME_MEMBER(receive)},
};
extern "C" const x32::Fn k3a_0084D560 = GAME_MEMBER(available); extern "C" void k3_0084D560(x32::Cpu& c) { k3a_0084D560(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_units_supply() { return registered; }
}  // namespace units
