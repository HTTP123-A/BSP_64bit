// power_ups.cpp - the advantages that a player can call up: what happens when the building that brings them is lost, and how much they change a value.
#include "../shared/owners.h"
#include "../shared/library_trees.h"
#include "units.h"
#include "own/ships/role_state.h"   // the power-up player of a flight lives in the owner of the role owner layer
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace units {
namespace {
constexpr int kPlayersWithItems = 8, kEffectKinds = 16;
struct PowerUpClass {
    u32 unknown00;
    s32 number;
    enum How : s32 { kOverTime = 2 } how;                                 // ?
    u8 unknown0C[0x70];
    float showAfter, readyAfter;                                          // seconds. ? which is which
};
AT(PowerUpClass, how, 8); AT(PowerUpClass, showAfter, 0x7C);
struct NamedClass { String name; PowerUpClass type; u8 unknown8C[0x60]; };
static_assert(sizeof(NamedClass) == 0xEC);
struct Item {                                                             // a power-up that a player has
    u32 unknown00;
    Ref<PowerUpClass> type;
    Ref<Entity> building;                                                 // that brought it
    s32 usesLeft;
    List<u32> modifiers;
    u32 unknown1C;
};
static_assert(sizeof(Item) == 0x20);
struct Modifier { Ref<Item> from; u8 unknown04[0x10]; float factor; };   // a value of the game is multiplied, for some units
AT(Modifier, factor, 0x14);
struct Binding {                                                          // a building and what it brings again and again
    s32 key;
    u32 unknown04;
    Ref<Entity> building;
    Ref<PowerUpClass> type;
    float showsAt, readyAt;                                               // seconds of the mission
    u8 isReady, unknown19[3];
};
static_assert(sizeof(Binding) == 0x1C);
struct Manager {
    u8 unknown000[0x14];
    Tree<struct NamedClass> classes;
    List<Item> items[kPlayersWithItems];
    List<Modifier> modifiers[kEffectKinds];                               // one list for each value that can change
    u8 unknown140[0xC];
    Tree<Binding> bindings[kPlayersWithItems];
};
AT(Manager, classes, 0x14); AT(Manager, items, 0x20); AT(Manager, modifiers, 0x80); AT(Manager, bindings, 0x14C);

// ---- an item ends
struct PowerUpMessage { u32 words[0x1C / 4]; String unknown1C; u8 rest[0x40]; };                                                         // ? 67: an item begins or ends
void tellOthers(const Item& item, int player) {
    constexpr u32 kEnds = 2;
    PowerUpMessage message;
    const u32 made = call(::game::exe::fn::mission::messagePowerup, &message, {player, &item, kEnds, item.building->key, 0});
    call(::game::exe::fn::mission::sendToAll, addressOf(owners::game<Ref<Game>>().get()) + 0x1EF0, {made, 0});
    message.unknown1C.destroy();
}
struct Hud { u8 unknown00[0xC0]; Ref<struct PowerUpScreen> powerUps; };
struct PowerUpScreen { u8 unknown00[5]; u8 isShown; };
void endItem(Manager* manager, int player, List<Item>::Node* node) {
    Item& item = node->value;
    call(::game::exe::fn::units::endModifiers, &item);
    if (owners::game<Ref<Game>>().get()->sessionMode == 1) tellOthers(item, player);
    if (item.type->how == PowerUpClass::kOverTime)
        for (List<Modifier>& list : manager->modifiers)
            for (Modifier& modifier : list)
                if (modifier.from.get() == &item) modifier.from.address = 0;
    item.modifiers.destroy();
    manager->items[player].erase(node);
    const Hud* hud = owners::view<Ref<Hud>>().get();
    if (hud && hud->powerUps && hud->powerUps->isShown) call(::game::exe::fn::powerups::refresh, hud->powerUps);
}
void buildingLost(Manager* manager, const Entity* building) {             // ends the first item that it brought
    for (int player = 0; player < kPlayersWithItems; ++player) {
        List<Item>& items = manager->items[player];
        for (auto* node = items.begin().node; node && node != items.end().node; node = node->next.get())
            if (node->value.building.get() == building) return endItem(manager, player, node);
    }
}

// ---- what the manager hears of the units that it watches
constexpr int kWatched = 1, kAsHeadquarters = 25;                         // functions: of a link, of a thing
Entity* watchedBy(const void* link) { return callVirtual<Entity*>(link, kWatched); }
Entity* headquarters(const Entity* thing) { return callVirtual<Entity*>(thing, kAsHeadquarters); }
void startAgain(Manager* manager, const Entity* building) {               // its time begins anew
    const u32 player = u32(roleOf(building).powerUpPlayer);              // the player whose power-up called it up (-1 = none: no item)
    if (player >= kPlayersWithItems) return;
    const float now = global<float>(::game::exe::var::gameTime);
    for (Binding& binding : manager->bindings[player]) {
        if (binding.building.get() != building || !binding.isReady) continue;
        binding.isReady = 0;
        binding.readyAt = now + binding.type->readyAfter;
        binding.showsAt = now + binding.type->showAfter;
    }
}
void watchedIsDestroyed(Manager* manager, const void* link) {
    const Entity* thing = watchedBy(link);
    if (!thing) return;
    constexpr Kind kEverything{2};
    if (const Entity* building = headquarters(thing)) buildingLost(manager, building);
    else if (thing->is(kEverything)) startAgain(manager, thing);
}
void watchedHasNews(Manager* manager, const void* link, u32 news, u32) {
    constexpr u32 kNewOwner = 5;
    if (news != kNewOwner) return;
    const Entity* thing = watchedBy(link);
    const Entity* building = thing ? headquarters(thing) : nullptr;
    buildingLost(manager, building);
    call(::game::exe::fn::units::grantPowerUp, manager, {building});
}

// ---- questions
float factorFor(const Manager* manager, u32 value, const Entity* unit) {  // all that change this value for this unit, multiplied
    float factor = 1.0f;
    if (value >= kEffectKinds) return factor;
    const auto& modifiers = manager->modifiers[value];
    for (auto* node = modifiers.head->next.get(); node != modifiers.head.get(); node = node->next.get()) {
        const Modifier& modifier = node->value;
        if (call<bool>(::game::exe::fn::units::isForUnit, manager, {&modifier, unit})) factor *= modifier.factor;
        if (node == modifiers.head.get()) game::library::checkedIteratorFailed();
    }
    return factor;
}
PowerUpClass* classByName(Manager* manager, const String* name) {
    const auto before = [](const auto& a, const auto& b) {
        const auto nameOf = [](const auto& x) -> const String& { if constexpr (std::is_same_v<std::decay_t<decltype(x)>, String>) return x; else return x.name; };
        return compareNames(nameOf(a), nameOf(b)) < 0;
    };
    auto* node = manager->classes.find(*name, before);
    if (node == manager->classes.endNode()) return nullptr;
    call(::game::exe::fn::units::loadPlaneClasses, &node->value.type);
    return &node->value.type;
}
}  // namespace

static x32::Rep rows[] = {
    {0x8E8A30, "units_power_ups", "building_lost", GAME_MEMBER(buildingLost)},
    {0x8E9510, "units_power_ups", "watched_is_destroyed", GAME_MEMBER(watchedIsDestroyed)},
    {0x8ED620, "units_power_ups", "watched_has_news", GAME_MEMBER(watchedHasNews)},
    {0x8E6CB0, "units_power_ups", "class_by_name", GAME_MEMBER(classByName)},
    {0x8E6430, "units_power_ups", "factor_for", GAME_MEMBER(factorFor)},
};
extern "C" const x32::Fn k3a_008E6430 = GAME_MEMBER(factorFor); extern "C" void k3_008E6430(x32::Cpu& c) { k3a_008E6430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E6CB0 = GAME_MEMBER(classByName); extern "C" void k3_008E6CB0(x32::Cpu& c) { k3a_008E6CB0(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_units_power_ups() { return registered; }
}  // namespace units
