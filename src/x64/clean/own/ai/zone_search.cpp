// zone_search.cpp - which forbidden zones are near a ship. The list is made for a larger box than asked, so that it lasts for some time.
#include "zone_search.h"
#include "own/native64/embedded.h"
#include "own/native64/marshal_zone_search.h"
#include "own/weapons/director/state/settings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
constexpr u32 kFirstSearch = offsetof(ShipBrain, shellZones) - offsetof(ShipBrain, navigation);
using Searches = native64::Embedded<ZoneSearchShell, ZoneSearch, native64::ZoneSearchMarshal, 0>;
bool searchesOfNavigation(u32 navigation, native64::Check& check, std::vector<u32>& found) {
    if (!check.pointer(navigation, kFirstSearch + kZoneUses * sizeof(ZoneSearchShell), "navigation")) return false;
    for (u32 i = 0; i < kZoneUses; ++i) found.push_back(navigation + kFirstSearch + i * sizeof(ZoneSearchShell));
    return true;
}
const bool twinned = native64::registerTwin<ZoneSearchShell, ZoneSearch, native64::ZoneSearchMarshal, Searches::owners>()
    && native64::registerThrough<ZoneSearchShell, ZoneSearch, native64::ZoneSearchMarshal, Searches::owners, searchesOfNavigation>("navigation");

void mirror(const ZoneSearch& search, ZoneSearchShell* shell) { native64::ZoneSearchMarshal::exportTo(search, *shell); }   // the zones' own code reads the list there
// The zones work on a list of their own while they change it: the owner holds the old one until they are done.
ZoneLines freed(const ZoneLines& old) {
    OnGameStack<ZoneLines> lines;
    *lines.operator->() = old;
    callVia<u32>(k3_004158A0, ::game::exe::fn::ai::BSP_AvoidZoneSegmentList_Clear, lines.operator->());
    return *lines.operator->();
}
bool isInside(const Box& box, const Point& point) { return point.x >= box.least.x && point.x < box.most.x && point.y >= box.least.y && point.y < box.most.y; }

void refreshZones(ZoneSearchShell* shell, const ZoneQuery* query) {
    constexpr float kLarger = 1.2f, kLeastHalf = 500.0f;
    ZoneSearch& search = zoneSearchOf(shell);
    if (!search.isOn) return;
    Box& box = search.box;
    if (search.depth == query->depth && isInside(box, query->centre + query->half) && isInside(box, query->centre - query->half)) return;
    const Point old = (box.most - box.least) * 0.5f;                         // it never gets smaller
    const Point half{std::max({query->half.x * kLarger, old.x, kLeastHalf}), std::max({query->half.y * kLarger, old.y, kLeastHalf})};
    box = {query->centre - half, query->centre + half};
    search.depth = query->depth;
    OnGameStack<ZoneLines> lines;
    *lines.operator->() = search.lines;
    mirror(search, shell);
    callVia<u32>(k3_00419FA0, ::game::exe::fn::avoidZoneSegmentList::setLayerAndClear, lines.operator->(), {query->depth});
    callVia<u32>(k3_004224C0, ::game::exe::fn::avoidZoneSegmentList::refillFromManager, lines.operator->(), {&shell->box});
    search.lines = *lines.operator->();
    mirror(search, shell);
}
bool crossesZone(ZoneSearchShell* shell, const void* arc, float from, float to, u32 unknown) {
    return zoneSearchOf(shell).isOn && call(::game::exe::fn::shipAi::refreshZones, &shell->lines, {arc, from, to, unknown}) != 0;
}

bool avoidsZones(const Navigation* navigation) {
    return navigation->avoidsShips && ::weapons::director::shipSettingsOf(callVia<const void*>(k3_0080E160, ::game::exe::fn::unitInstance::weaponDirectorDirect, navigation->ship)).avoidsLand;
}
void switchSearches(Navigation* navigation, float) {                         // on or off as the orders are; then the zones round the ship
    for (s32 use = 0; use < kZoneUses; ++use) {
        ZoneSearchShell* shell = zoneShellOf(navigation, static_cast<ZoneUse>(use));
        ZoneSearch& search = zoneSearchOf(shell);
        const u8 isOn = avoidsZones(navigation);
        if (search.isOn == isOn) continue;
        search.isOn = isOn;
        if (!isOn) {
            search.lines = freed(search.lines);
            search.depth = -1;
        }
        mirror(search, shell);
    }
    if (!avoidsZones(navigation)) return;
    constexpr float kLeastReach = 300.0f;
    const float circles = navigation->fullTurnRadius * 3.0f, reach = kLeastReach > circles ? kLeastReach : circles;
    OnGameStack<ZoneQuery> query;
    *query.operator->() = {navigation->place, {reach, reach}, navigation->zoneDepth};
    callVia<u32>(k3_009D7050, ::game::exe::fn::ships::BSP_ShipAiAvoidZoneSearcher_RefreshCachedQuery, zoneShellOf(navigation, kZonesNear), {query.operator->()});
}
}  // namespace

ZoneSearchShell* zoneShellOf(const void* navigation, ZoneUse use) {
    return reinterpret_cast<ZoneSearchShell*>(std::uintptr_t(native64::shellAddress(navigation) + kFirstSearch + static_cast<u32>(use) * sizeof(ZoneSearchShell)));
}
ZoneSearch& zoneSearchOf(const void* shell) { return Searches::read(Searches::key(shell)); }
void startZones(void* navigation) {
    for (s32 use = 0; use < kZoneUses; ++use) {
        ZoneSearchShell* shell = zoneShellOf(navigation, static_cast<ZoneUse>(use));
        Searches::owners().drop(Searches::key(shell));
        shell->lines = {};                                                   // before the first read: the new memory holds any word. The box stays as it is
        ZoneSearch& search = zoneSearchOf(shell);
        search.depth = -1;
        search.isOn = 1;
        mirror(search, shell);
    }
}
void endZones(void* navigation) {
    for (s32 use = kZoneUses; use-- > 0;) {
        ZoneSearchShell* shell = zoneShellOf(navigation, static_cast<ZoneUse>(use));
        Searches::owners().drop(Searches::key(shell));
        callVia<u32>(k3_004158A0, ::game::exe::fn::ai::BSP_AvoidZoneSegmentList_Clear, &shell->lines);
    }
}

extern "C" const x32::Fn k3a_009D7050 = GAME_MEMBER(refreshZones); extern "C" void k3_009D7050(x32::Cpu& c) { k3a_009D7050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA6E0 = GAME_MEMBER(switchSearches); extern "C" void k3_009DA6E0(x32::Cpu& c) { k3a_009DA6E0(c); }   // K3 direct target
namespace {
x32::Rep rows[] = {
    {0x9D57E0, "ai_ships", "crossesZone", GAME_MEMBER(crossesZone)},
    {0x9D7050, "ai_ships", "refreshZones", k3a_009D7050},
    {0x9DA6E0, "ai_ships", "switchSearches", k3a_009DA6E0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
