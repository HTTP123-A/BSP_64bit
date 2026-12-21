// director_owner.cpp - the 64-bit owners of what a director knows, and of the automatic target of a ship, found by the address of their shells.
#include "director_types.h"
#include "own/native64/marshal_director_orders.h"
#include "own/native64/marshal_director_progress.h"
#include "own/native64/marshal_director_settings.h"
#include "own/native64/marshal_director_target_rule.h"
#include "own/native64/marshal_director_ship_settings.h"
#include "own/native64/marshal_director_squadron.h"
#include "own/native64/marshal_director_target_search.h"
#include "own/shared/handles.h"
#include "own/ai/ship_navigation.h"

namespace weapons::director {
using namespace game;
using namespace game::native64;

namespace {
template <class T> Owners<T>& owners() {
    static Owners<T> all;
    return all;
}

// Rows whose `this` is no director: the pointers that lead to one, each inside a known block.
template <u32... Offsets> bool behind(u32 at, Check& check, std::vector<u32>& found) {
    constexpr u32 path[] = {Offsets...};
    for (const u32 offset : path) {
        if (!at || (at & 3)) return check.fail("holder of a director", at, "is no object address");
        if (!check.pointer(at + offset, sizeof(u32), "holder of a director")) return false;
        at = *reinterpret_cast<const u32*>(static_cast<std::uintptr_t>(at + offset));
    }
    if (!at || (at & 3)) return check.fail("holder of a director", at, "has no director");
    if (!check.pointer(at, sizeof(BaseDirector), "director")) return false;
    found.push_back(at);
    return true;
}
constexpr u32 ofLink = 4, ofTask = 4, ofAutoTarget = 12;
constexpr u32 ofShip = offsetof(ai::Ship, weaponSwitches), shipOfNavigation = offsetof(ai::Navigation, ship), shipOfCaptain = offsetof(ai::ShipBrain, ship);

// A director that the game made before its owner was asked for: the shell still holds what its constructor wrote.
template <class Shell, class Owner, class Marshal> Owner& of(u32 address) {
    return *owners<Owner>().adopt(address, [address](Owner& owner) {
        const auto* shell = reinterpret_cast<const Shell*>(static_cast<std::uintptr_t>(address));
        Check check;
        if (!Marshal::importFrom(*shell, owner, check)) ownerStop(check.why, shell);
    });
}

const bool twins = registerTwin<BaseDirector, Orders, DirectorOrdersMarshal, owners<Orders>>()
    && registerThrough<BaseDirector, Orders, DirectorOrdersMarshal, owners<Orders>, behind<ofAutoTarget>>("autoTarget")
    && registerThrough<BaseDirector, Orders, DirectorOrdersMarshal, owners<Orders>, behind<ofLink>>("link")
    && registerThrough<BaseDirector, Orders, DirectorOrdersMarshal, owners<Orders>, behind<shipOfNavigation, ofShip>>("shipAi")
    && registerThrough<BaseDirector, Orders, DirectorOrdersMarshal, owners<Orders>, behind<ofTask, shipOfCaptain, ofShip>>("attack")
    && registerThrough<BaseDirector, Orders, DirectorOrdersMarshal, owners<Orders>, behind<shipOfCaptain, ofShip>>("captain")
    && registerTwin<BaseDirector, Progress, DirectorProgressMarshal, owners<Progress>>()
    && registerThrough<BaseDirector, Progress, DirectorProgressMarshal, owners<Progress>, behind<ofAutoTarget>>("autoTarget")
    && registerThrough<BaseDirector, Progress, DirectorProgressMarshal, owners<Progress>, behind<ofLink>>("link")
    && registerThrough<BaseDirector, Progress, DirectorProgressMarshal, owners<Progress>, behind<ofTask, shipOfCaptain, ofShip>>("attack")
    && registerTwin<BaseDirector, Settings, DirectorSettingsMarshal, owners<Settings>>()
    && registerThrough<BaseDirector, Settings, DirectorSettingsMarshal, owners<Settings>, behind<ofLink>>("link")
    && registerThrough<BaseDirector, Settings, DirectorSettingsMarshal, owners<Settings>, behind<ofAutoTarget>>("autoTarget")
    && registerThrough<BaseDirector, Settings, DirectorSettingsMarshal, owners<Settings>, behind<0, shipOfCaptain, ofShip>>("approach")
    && registerTwin<GunDirector, TargetRule, DirectorTargetRuleMarshal, owners<TargetRule>>()
    && registerThrough<GunDirector, TargetRule, DirectorTargetRuleMarshal, owners<TargetRule>, behind<ofAutoTarget>>("autoTarget")
    && registerTwin<Director, ShipSettings, DirectorShipSettingsMarshal, owners<ShipSettings>>()
    && registerThrough<Director, ShipSettings, DirectorShipSettingsMarshal, owners<ShipSettings>, behind<shipOfNavigation, ofShip>>("shipAi")
    && registerTwin<SquadronDirector, SquadronState, DirectorSquadronMarshal, owners<SquadronState>>()
    && registerTwin<AutoTarget, TargetSearch, DirectorTargetSearchMarshal, owners<TargetSearch>>();
}  // namespace

Orders& ordersOf(u32 director) { return of<BaseDirector, Orders, DirectorOrdersMarshal>(director); }
Progress& progressOf(u32 director) { return of<BaseDirector, Progress, DirectorProgressMarshal>(director); }
Settings& settingsOf(u32 director) { return of<BaseDirector, Settings, DirectorSettingsMarshal>(director); }
TargetRule& targetRuleOf(u32 director) { return of<GunDirector, TargetRule, DirectorTargetRuleMarshal>(director); }
ShipSettings& shipSettingsOf(u32 director) { return of<Director, ShipSettings, DirectorShipSettingsMarshal>(director); }
SquadronState& squadronOf(u32 director) { return of<SquadronDirector, SquadronState, DirectorSquadronMarshal>(director); }
Orders& ordersOf(const void* director) { return ordersOf(shellAddress(director)); }
Progress& progressOf(const void* director) { return progressOf(shellAddress(director)); }
Settings& settingsOf(const void* director) { return settingsOf(shellAddress(director)); }
TargetRule& targetRuleOf(const void* director) { return targetRuleOf(shellAddress(director)); }
ShipSettings& shipSettingsOf(const void* director) { return shipSettingsOf(shellAddress(director)); }
SquadronState& squadronOf(const void* director) { return squadronOf(shellAddress(director)); }

void beginOrders(const void* director) { owners<Orders>().make(shellAddress(director)); }
void beginProgress(const void* director) { owners<Progress>().make(shellAddress(director)); }
void beginSettings(const void* director) { owners<Settings>().make(shellAddress(director)); }
void beginTargetRule(const void* director) { owners<TargetRule>().make(shellAddress(director)); }
void beginShipSettings(const void* director) { owners<ShipSettings>().make(shellAddress(director)); }
void beginSquadron(const void* director) { owners<SquadronState>().make(shellAddress(director)); }
void endDirector(const void* director) {
    const u32 at = shellAddress(director);
    owners<Orders>().drop(at);
    owners<Progress>().drop(at);
    owners<Settings>().drop(at);
    owners<TargetRule>().drop(at);
    owners<ShipSettings>().drop(at);
    owners<SquadronState>().drop(at);
}

// The automatic target of a ship has an owner of its own, found by the address of its shell.
TargetSearch& targetSearchOf(u32 autoTarget) { return of<AutoTarget, TargetSearch, DirectorTargetSearchMarshal>(autoTarget); }
TargetSearch& targetSearchOf(const void* autoTarget) { return targetSearchOf(shellAddress(autoTarget)); }
TargetSearch& beginTargetSearch(const void* autoTarget) { return *owners<TargetSearch>().make(shellAddress(autoTarget)); }
void endTargetSearch(const void* autoTarget) { owners<TargetSearch>().drop(shellAddress(autoTarget)); }
}  // namespace weapons::director
