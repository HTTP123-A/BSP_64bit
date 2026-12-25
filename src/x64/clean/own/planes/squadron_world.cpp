#include "own/scene/world_state.h"
// squadron_world.cpp - a squadron in the world: where its planes are put, how it loses them, orders that come by message, its way home.
#include "own/ships/role_state.h"   // the sell time lives in the owner of the role owner layer
#include "../shared/owners.h"
#include "airframe.h"
#include "air_base.h"
#include "squadron_record.h"
#include "own/native64/marshal_squadron_record.h"
#include "own/weapons/director/state/orders.h"
#include "own/weapons/director/state/progress.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <span>

namespace game::planes {
namespace {
Owners<SquadronRecord>& squadrons() {
    static Owners<SquadronRecord> all;
    return all;
}
bool squadronFromTick(u32 tick, native64::Check& check, std::vector<u32>& found) {
    constexpr u32 offset = 0x310;
    if (tick <= offset || !check.pointer(tick - offset, sizeof(Squadron), "Squadron")) return false;
    found.push_back(tick - offset);
    return true;
}
struct RecordMap : native64::SquadronRecordMarshal {
    static bool importFrom(const Squadron& s, SquadronRecord& record, native64::Check& check) {
        if (s.planes.count < 0 || s.planes.count > Roster::capacity)
            return check.fail("roster count", s.planes.count, "outside the fixed list");
        for (int i = 0; i < s.planes.count; ++i)
            if (!check.pointer(s.planes.items[i].address, sizeof(Plane), "member")) return false;
        return SquadronRecordMarshal::importFrom(s, record, check);
    }
};
const bool squadronTwins = native64::registerTwin<Squadron, SquadronRecord, RecordMap, squadrons>()
    && native64::registerThrough<Squadron, SquadronRecord, RecordMap, squadrons, squadronFromTick>("tick");
}
SquadronRecord& recordOf(const Squadron* s) {
    return *squadrons().adopt(native64::shellAddress(s), [s](SquadronRecord& record) {
        native64::Check check;
        if (!RecordMap::importFrom(*s, record, check)) ownerStop(check.why, s);
    });
}

void homeEnded(const void* watcher) {
    // Other units use the same watcher. Only a live squadron owns this link.
    constexpr u32 offset = offsetof(Squadron, home) - 20;
    const auto address = native64::shellAddress(watcher);
    if (address >= offset)
        if (auto* record = squadrons().of(address - offset)) record->home = nullptr;
}
void publishRoster(Squadron* s) {
    s->planes = static_cast<PlaneList>(rosterOf(s));
}
void appendMember(Squadron* s, Plane* plane) {
    auto& list = recordOf(s).roster;
    if (list.count == Roster::capacity) ownerStop("squadron full", s);
    list.items[list.count++] = plane;
    publishRoster(s);
}
void setInitialSize(Squadron* s, s32 count) {
    recordOf(s).fullCount = s->fullCount = count;
}
void setFormation(Squadron* s, u32 shape) {
    recordOf(s).roster.setWord(5, shape);
    publishRoster(s);
}

namespace {
// The unit and tick bases keep their own tables.
struct SquadronBases {
    u32 body; u8 gap04[12]; u32 first; u8 gap14[16]; u32 second;
    u8 gap28[0x9C]; u32 kind; u8 gapC8[0xA8]; u32 observer;
    u8 gap174[0x70]; u32 commands; u8 gap1E8[0x128]; u32 tick;
};
static_assert(offsetof(SquadronBases, tick) == 0x310);
void bindSquadron(SquadronBases& base) {
    namespace tables = ::game::exe::var::rdata;
    base.body = tables::rdata_D087C0;
    base.first = tables::rdata_D087A8;
    base.second = tables::rdata_D087A0;
    base.observer = tables::rdata_D0879C;
    base.commands = tables::rdata_D08794;
    base.tick = tables::rdata_D0877C;
}
struct SquadronStart {
    SquadronBases base;
    u8 gap314[0x38];
    u32 first, last, category;
    u8 enabled, gap359[3];
    u32 type;
    u8 active, leaving, gap362[2];
    s32 index;
    u8 flags[3], gap36B;
    float delay;
    s32 releaseMode;
    float armedShare;
    u8 leaderDrops, pending, gap37A[2];
    u8 settings[0x34];
    u8 landing, gap3B1[3];
    u32 destination;
    u8 gap3B8[4];
    s32 ready;
    u8 gap3C0[8];
    s32 fullCount, count;
    u32 initialSlots[5], formation;
    float blend;
    u32 gap3EC;
    u32 watcher, links[3];
    u8 watching, gap401[3];
    u32 home;
};
static_assert(offsetof(SquadronStart, ready) == offsetof(Squadron, readyWingmen));
static_assert(offsetof(SquadronStart, count) == offsetof(Squadron, planes));
static_assert(offsetof(SquadronStart, home) == offsetof(Squadron, home));

SquadronStart* beginSquadron(SquadronStart* s, s32 id) {
    call(::game::exe::fn::ordnance::construct, s, {id});
    call(::game::exe::fn::step::construct, &s->base.tick, {s, 3});
    bindSquadron(s->base);
    s->first = s->last = s->type = 0;
    s->active = s->leaving = 0;
    s->index = -1;
    s->flags[0] = s->flags[2] = 0;
    s->flags[1] = 1;
    s->delay = 0;
    s->leaderDrops = 1;
    s->pending = 0;
    call(::game::exe::fn::planes::BSP_PilotBotSettings_Init, s->settings);
    s->ready = 0;
    auto& record = *squadrons().make(native64::shellAddress(s));
    record.interval = 1;
    record.untilCount = -randomBetween(1, 0.0f, 1.0f);
    for (auto& link : s->links) link = 0;
    s->home = 0;
    s->watching = 1;
    s->watcher = ::game::exe::vtable::TargetWatcher;
    s->releaseMode = 1;
    s->fullCount = s->landing = s->destination = 0;
    record.leaderReturned = 0;
    s->enabled = 0;
    s->base.kind = 24;
    s->category = 19;
    // The roster starts in the owner (no plane, formation 1, tightness 1) and goes to the shell from there: reading it back from the shell
    // took the words before the owner had them (word watch: Roster constructor, 74 of 74 behind).
    record.roster = Roster{};
    record.roster.setWord(5, 1);
    record.roster.setWord(6, std::bit_cast<u32>(1.0f));
    publishRoster(reinterpret_cast<Squadron*>(s));
    record.fullCount = 0;
    record.home = nullptr;
    return s;
}
void endSquadron(SquadronStart* s) {
    bindSquadron(s->base);
    call(::game::exe::fn::director::destructTargetWatcher, &s->watcher);
    call(::game::exe::fn::other::BSP_UnitTickElement_Destruct, &s->base.tick);
    squadrons().drop(native64::shellAddress(s));
    call(::game::exe::fn::other::BSP_UnitOwnerEntity_Destruct, s);
}

bool isGuestNow() { return owners::game<Ref<ai::Game>>().get()->sessionMode == 2; }
bool missionRuns() { return ::world::stateOf(owners::game<Ref<ai::Game>>().get()->world.get()).active != 0; }
std::span<Plane* const> planesOf(const Squadron* s) { return {rosterOf(s).begin(), rosterOf(s).end()}; }
struct Order { Ref<void> kind; ai::Target target; };                         // an order and what it is about
static_assert(sizeof(Order) == 0x1C);

// ---- places
void putPlane(Plane* p, float speed) {                                       // after its matrix was set
    call(::game::exe::fn::planes::chooseFirstState, p);
    callVirtual(p, 15, {speed});
    call(::game::exe::fn::planes::updateAngles, p, {0.0f});
    callVirtual(p, 54);
    refreshSearch(p);
    void* body = at<Ref<void>>(p, 0x804).get();                              // ? in the physics engine
    if (!body) return;
    u8 room[0x40];                                                           // a turn and a place for the physics engine
    call(::game::exe::fn::planes::makePhysicsPose, room, {&worldPose(p)});
    call(::game::exe::fn::planes::setPhysicsPose, body, {room});
}
void placePlanes(Squadron* s) {                                              // the leader on the place of the squadron, the others in formation behind him
    if (rosterOf(s).count == 0) return;
    s->isStowed = 0;
    Plane* leader = s->leader();
    const float speed = unitSpeed(leader);
    if (!carrierOf(leader)) {
        callVirtual(leader, 34, {&worldPose(s)});
        invalidatePose(leader);
    }
    putPlane(leader, speed);
    for (s32 i = 1; i < rosterOf(s).count; ++i) {
        Plane* p = rosterOf(s).items[i];
        Matrix pose = at<Matrix>(leader, 0x74);
        struct { Vec3 place; float heading, pitch; } station{};             // 7F23A0 writes the whole station: place, heading, pitch (20 bytes; a Vec3 alone took 8 bytes past it, memguard ASan 24.12)
        call(::game::exe::fn::planes::placeInFormation, s, {p->formationIndex, &station});
        Vec3& place = station.place;
        constexpr float kLowest = 10.0f;                                     // nobody starts in the water, unless the leader flies there
        if (place.y < kLowest) place.y = std::max(place.y, std::min(placeOf(leader).y, kLowest));
        pose.place.v = place;
        callVirtual(p, 34, {&pose});
        putPlane(p, speed);
    }
}
bool isHost() { return owners::game<Ref<ai::Game>>().get()->sessionMode == 1 && at<u8>(owners::game<Ref<ai::Game>>().get(), 0x218C) == 0; }
void moveTo(Squadron* s, const Vec3* place) {
    if (isHost()) {
        u32 room[16];
        notifyOthers(s, call<void*>(::game::exe::fn::message::constructPlace, room, {place, 0}));
    }
    call(::game::exe::fn::planes::setPlace, s, {place});
    placePlanes(s);
}
void turnTo(Squadron* s, float heading) {
    if (isHost()) {
        Message m(0x97, ::game::exe::var::planes::turnMessage);
        m.bytes[0] = 1;
        m.numbers[1] = heading;
        notifyOthers(s, &m);
    }
    call(::game::exe::fn::place::turnTo, s, {heading});
    invalidatePose(s);
    placePlanes(s);
}
void updateLocalPose(Squadron* s, const Matrix& pose) {
    at<Matrix>(s, 0x74) = pose;
    invalidatePose(s);
}
void followLeaderPose(Squadron* s, float) {
    if (!rosterOf(s).count) return;
    updateLocalPose(s, worldPose(s->leader()));
    const float expiry = ::units::roleOf(s).sellTime;
    if (expiry == 0.0f) return;
    const double now = missionSeconds();
    const double cutoff = (cpu().cw & 0x300) == 0 ? static_cast<float>(now + 2.0) : now + 2.0;
    if (cutoff > expiry)
        for (Plane* p : rosterOf(s)) ::units::roleOf(p).visibility = 0.0f;   // a sold squadron fades out (the planes are role owners)
}
void setPose(Squadron* s, const Matrix* pose) {
    updateLocalPose(s, *pose);
    placePlanes(s);
}
void setInvincible(Squadron* s, float share) {
    call(::game::exe::fn::planes::setInvincible, s, {share});
    for (const auto& p : planesOf(s)) callVirtual(p, 61, {share});
}
void appendPlanes(Squadron* s, Vector<Ref<Unit>>* list) { for (const auto& p : planesOf(s)) list->append({native64::shellAddress(p)}); }

// ---- names: the name of the squadron + what stands from the bar on in the name of the plane
void setName(Squadron* s, const String* name, u32 how) {
    at<u8>(s, 0x358) = static_cast<u8>(how);
    call(::game::exe::fn::planes::setNameOfUnit, s, {name, how});
    if (isGuestNow()) return;
    for (const auto& p : planesOf(s)) {
        const std::string_view old = at<String>(p, 0x154).view();
        const size_t bar = old.find('|');
        OwnedString whole(name->view());
        whole.append(bar != old.npos ? old.substr(bar) : old);
        callVirtual(p, 3, {&whole, how});
    }
}
Squadron* makeOneLike(const u8* description) {                               // for a squadron out of the mission file or the hangar
    constexpr u32 kSize = 0x414;
    auto* s = static_cast<Squadron*>(std::memset(allocate(kSize), 0, kSize));
    s = call<Squadron*>(::game::exe::fn::planes::makeSquadron, s, {at<u16>(description, 0x1C)});
    const char* name = at<Ref<char>>(description, 0xC0).get();
    at<String>(s, 0x154).assign(name ? std::string_view(name) : std::string_view());
    at<u8>(s, 0x369) = at<u8>(description, 0x124);
    return s;
}

// ---- losses. The mission scripts find the reasons in the table PlaneKillReasons of the squadron
struct LuaValue {                                                            // a value of the script language; held until it is destroyed
    u32 room[5] = {};                                                     // empty until filled: ending an unfilled one does nothing
    LuaValue() = default;
    LuaValue(const LuaValue&) = delete;
    ~LuaValue() { call(::game::exe::fn::lua::end, room); }
};
void countLoss(const Unit* s, s32 reason, s32 planes) {
    constexpr const char* kTable = "PlaneKillReasons";
    const Guard lock(unitLock());
    LuaValue self, reasons, before;
    call(::game::exe::fn::scriptArgs::thisTableOf, s, {&self});
    const OwnedString tableName(kTable);
    call(::game::exe::fn::lua::byName, &self, {&reasons, tableName.text()});
    if (call<bool>(::game::exe::fn::planes::luaIsNil, &reasons)) {
        LuaValue made;
        call(::game::exe::fn::mission::setTableAtName, &self, {&tableName});
        call(::game::exe::fn::mission::valueAssign, &reasons, {call<void*>(::game::exe::fn::lua::byName, &self, {&made, tableName.text()})});
    }
    const char* name = global<Ref<char>>(::game::exe::var::planes::namesOfReasons + 4 * static_cast<u32>(reason)).get();
    call(::game::exe::fn::lua::byName, &reasons, {&before, name});
    const s32 number = call<bool>(::game::exe::fn::planes::luaIsNil, &before) ? 0 : call<s32>(::game::exe::fn::scriptArgs::toInteger, &before);
    const OwnedString text(name);
    call(::game::exe::fn::scriptArgs::setField, &reasons, {&text, number + planes});
}
s32& reasonOf(const Unit* u) { return at<s32>(u, 0x70); }                    // why it died
constexpr s32 kLeftTheMap = 4, kReturned = 5;
void removePlane(Squadron* s, Plane* p, u32 hasReturned) {
    if (!p->squadron) return;
    const bool isHome = (hasReturned & 0xFF) != 0;
    countLoss(s, isHome ? kReturned : reasonOf(p), 1);
    auto& list = recordOf(s).roster;
    if (!list.count) return;
    s32 i = 0;
    while (i < list.count - 1 && list.items[i] != p) ++i;
    list.erase(i);
    publishRoster(s);
    p->squadron.address = 0;
    call(::game::exe::fn::planes::numberPlanes, s);
    s->racksHaveChanged = 1;
    if (list.count != 0) return;
    kill(s, reasonOf(p));
    at<u8>(s, 0x36A) = !isHome && at<u8>(p, 0xC41) != 0;                // ? a kamikaze that has hit: no loss is reported
}
void onKilled(Squadron* s) {
    call(::game::exe::fn::planes::onKilledUnit, s);
    constexpr s32 kShotDown = 1, kKamikazeClass = 0x17;                      // ?
    if (reasonOf(s) == kShotDown && missionRuns() && (!callVirtual<bool>(s->type.get(), 6, {kKamikazeClass}) || at<u8>(s, 0x36A) == 0)) call(::game::exe::fn::planes::warnOfLoss, owners::missionEvents<Ref<void>>().get(), {s});
    countLoss(s, reasonOf(s), rosterOf(s).count);
    for (s32 i = rosterOf(s).count - 1; i >= 0; --i) kill(rosterOf(s).items[i], reasonOf(s));
}
void endControl(Squadron* s) {                                               // the player loses the squadron he flies
    if (owners::playerObject<Ref<Squadron>>().get() == s) {
        struct Hud { u32 table; s32 screen; u32 unknown08[5]; s32 page, wantedScreen; u32 unknown24[5]; s32 wantedPage; bool isChanging() const { return screen != wantedScreen || page != wantedPage; } };
        Hud* hud = owners::view<Ref<Hud>>().get();
        const s32 screen = hud->wantedScreen;                                // ? screens of menus, which stay
        if (missionRuns() && screen != 0x2B && screen != 0x2C && screen != 0x2D && screen != 0x29) {
            constexpr s32 kLostScreen = 0x34;
            call(::game::exe::fn::planes::showLostScreen, at<Ref<void>>(hud, 0xE8).get(), {reasonOf(s)});
            if (!hud->isChanging()) call(::game::exe::fn::screen::open, hud, {kLostScreen, 0});
            if (hud->isChanging()) callVirtual(hud, 4, {hud->wantedScreen, hud->wantedPage});
        }
        call(::game::exe::fn::planes::setControlledUnit, 0);
    }
    call(::game::exe::fn::planes::onKilledInScript, s);
}
void sendExit(Unit* u, u32 zone, bool toAll) {
    u32 room[16];
    void* message = call<void*>(::game::exe::fn::planes::exitMessage, room, {zone});
    if (toAll) notifyOthers(u, message);
    else routeMessage(u, message, kEverybody);
}
void onPlaneLeftMap(Squadron* s, Plane* p, u32 zone) {                       // the last one ends the squadron; when the leader goes, the others follow
    constexpr s32 kNoExit = 9;                                               // ? kind of game
    if (call<s32>(::game::exe::fn::session::gameMode, owners::game<Ref<ai::Game>>().get()) == kNoExit) return;
    if (!s->isLeaving) call(::game::exe::fn::events::reportBorder, owners::missionEvents<Ref<void>>().get(), {p, 1});
    if (isGuestNow()) return;
    if (rosterOf(s).count <= 1) {
        {
            const Guard lock(unitLock());
            setLuaNumber(s, "ExitZoneParty", zone);
        }
        kill(s, kLeftTheMap);
        return;
    }
    s32 rest = rosterOf(s).count - 1;
    if (p == s->leader()) {
        for (s32 i = 1; i < rosterOf(s).count; ++i) {
            Plane* other = rosterOf(s).items[i];
            if (!other) continue;
            const Vec3 place = placeOf(other);
            if (!call<bool>(::game::exe::fn::planes::isOutsideMap, owners::game<Ref<ai::Game>>().get(), {&place})) continue;
            sendExit(other, zone, false);
            --rest;
        }
    }
    if (rest > 0 && !s->isLeaving && call<bool>(::game::exe::fn::planes::leavesOnPurpose, s, {0})) {
        s->isLeaving = 1;
        call(::game::exe::fn::planes::setFireStance, s->director.get(), {0});
        s->releaseMode = 0;
        sendExit(s, zone, true);
        Vec3 middle;
        call(::game::exe::fn::planes::middleOfMap, owners::game<Ref<ai::Game>>().get(), {&middle});
        const Vec3 place = placeOf(p);
        const Vec3 outside{middle.x + (place.x - middle.x) * 1.1f, place.y, middle.z + (place.z - middle.z) * 1.1f};
        ai::Target target;
        call(::game::exe::fn::unit::orderGiven, s, {::game::exe::var::ai::moveOrder, call<void*>(::game::exe::fn::planes::targetOfPlace, &target, {&outside, 0.0f}), 1});
    }
    kill(p, kLeftTheMap);
}

// ---- orders
Order* findWayHome(const Squadron* s, Order* order) {                        // its own base, the nearest one, the border of the map - or nothing
    const auto none = [order] { *order = {{}, {0, 0, 0, {}, kNoVector, 0.0f}}; return order; };
    const Plane* leader = s->leader();
    constexpr s32 kCarrierPlane = 0x17;                                      // ?
    if (!s->type || s->type->hookOrWheels == 0.0f || (leader && isKind(leader, kCarrierPlane) && !leader->isCommitted)) return none();
    namespace ship = ::game::exe::var::ship;
    if (at<u8>(s, 0x369)) {                                                  // may land
        const AirBase* base = callRegisters<AirBase*>(::game::exe::fn::planes::airBaseOf, recordOf(s).home, 1);
        if (base && call<bool>(::game::exe::fn::planes::notRefused, base, {s}) && !call<bool>(::game::exe::fn::planes::takesNobodyBack, base)) {
            call(::game::exe::fn::planes::makeOrderForUnit, order, {ship::moveCommand, recordOf(s).home});
            return order;
        }
        const Site* site = callRegisters<Site*>(::game::exe::fn::planes::nearestSite, s->side, leader, {0, call<u32>(::game::exe::fn::planes::isParkBomber, leader), 1});
        const AirBase* nearbyBase = site ? site->base.get() : nullptr;
        if (nearbyBase && !call<bool>(::game::exe::fn::planes::isGone, nearbyBase)) {
            ai::Target target;
            call(::game::exe::fn::planes::makeOrder, order, {ship::moveCommand, call<void*>(::game::exe::fn::planes::targetOfUnit, &target, {nearbyBase->owner.get(), 0.0f})});
            return order;
        }
    }
    const Vec3 place = placeOf(s);
    const auto* zone = call<const u8*>(::game::exe::fn::planes::nearestExit, owners::game<Ref<ai::Game>>().get(), {&place, s->side, 0, 0});
    if (!zone) return none();
    Vec3 middle = kNoVector;
    for (u32 corner = 0; corner < 4; ++corner) middle += at<Vec3>(zone, 0x10 + 12 * corner) * 0.25f;
    middle.y = 0.0f;
    *order = {{::game::exe::var::ai::returnToMap}, ai::Target::at(middle)};
    return order;
}
struct OrderMessage {                                                        // as it comes from the player or another machine
    u8 unknown00[0x21], replaces, unknown22[2];
    ai::Target target;
};
void dropLastOrder(Squadron* s) {                                            // "cancel": the newest order goes, a path is followed to its next point
    void* director = s->director.get();
    ::weapons::director::progressOf(director).overrideLock = 3.0f;
    const auto& orders = ::weapons::director::ordersOf(director);
    if (orders.override.order) { call(::game::exe::fn::planes::raiseStage, director, {2}); return; }
    const s32 last = call<s32>(::game::exe::fn::planes::countOrders, director) - 1;
    if (last < 0) return;
    const u32 kind = orders.slots[last].order.address;
    const s32 sort = callVirtual<s32>(x32::gp<void>(kind), 3);
    if (sort != 1 && sort != 2 && kind != ::game::exe::var::ai::moveOrder) {
        if (kind != ::game::exe::var::ai::followPath) return;
        if (void* path = call<void*>(::game::exe::fn::planes::pathOfSlot, director, {last})) {
            const s32 points = call<s32>(::game::exe::fn::planes::countPoints, callVirtual<void*>(path, 2));
            if (points - callVirtual<s32>(path, 5) > 1) { callVirtual(path, 7); return; }
        }
    }
    if (last == 0) call(::game::exe::fn::planes::clearOrders, director);
    else call(::game::exe::fn::planes::clearOrder, director, {last});
}
void obey(Squadron* s, const OrderMessage* m) {
    if (s->dead) return;
    u32 kind = call(::game::exe::fn::planes::orderOfMessage, m);
    void* director = s->director.get();
    ai::Target target = m->target;
    if (kind == ::game::exe::var::planes::orderCancel) return dropLastOrder(s);
    if (kind == ::game::exe::var::ai::stopOrder) {
        call(::game::exe::fn::planes::clearOrders, director);
        if (target.isUnit) call(::game::exe::fn::message::sendRole, s->leader(), {2, 1});
        return;
    }
    if (kind == ::game::exe::var::orders || kind == ::game::exe::var::attackMoveOrder) kind = call(::game::exe::fn::planes::chooseAttack, s, {targetUnit(&target), 1, 1});
    else if (!s->leader()) return;
    else if (kind == ::game::exe::var::returnToBaseOrder) {
        Order home;
        call(::game::exe::fn::planes::findWayHome, s, {&home});
        kind = home.kind.address;
        call(::game::exe::fn::planes::copyTarget, &target, {&home.target});
    }
    if (kind == 0) return;
    if (m->replaces) call(::game::exe::fn::planes::clearOrders, director);
    else if (!callVirtual<bool>(director, 13, {kind})) return;
    call(::game::exe::fn::planes::issueOrder, director, {kind, &target});
}

// ---- once per step
void step(u8* second, float seconds) {                                       // second: the part of the object the clock of the world knows
    auto* s = reinterpret_cast<Squadron*>(second - 0x310);
    if (seconds > 0.0f) {                                                    // four clocks, each with its own brake
        static constexpr u32 clocks[][2] = {{0x380, 0x38D}, {0x37C, 0x38C}, {0x384, 0x38E}, {0x388, 0x38F}};
        for (const auto& [clock, stands] : clocks) if (at<u8>(s, stands) == 0) at<float>(s, clock) -= seconds;
        if (s->racksHaveChanged) call(::game::exe::fn::planes::armedShare, s, {0});
    }
    auto& record = recordOf(s);
    if ((cpu().cw & 0x300) == 0) record.roster.relax<float>(seconds);
    else record.roster.relax<double>(seconds);
    publishRoster(s);
    const bool due = (cpu().cw & 0x300) == 0 ? record.countDue<float>(seconds) : record.countDue<double>(seconds);
    if (due) call(::game::exe::fn::planes::countReady, s);
    s->isLanding = record.leaderReturned;
    for (s32 i = 0; i < rosterOf(s).count; ++i) {
        Plane* p = rosterOf(s).items[i];
        ::units::roleOf(p).quickSyncUntil = std::max(::units::roleOf(p).quickSyncUntil, ::units::roleOf(s).quickSyncUntil);
        if (!statusOf(p).isLanding) continue;
        s->isLanding |= call<bool>(::game::exe::fn::plane::isLeader, p);
        if (s->isLanding && p->site) at<Ref<Unit>>(s, 0x3B4) = p->site->base->owner;
        if (statusOf(p).state != kStowed || !statusOf(p).isLanding) continue;
        kill(p, kReturned);                                                  // below deck: it is no plane any more
        removePlane(s, p, 0);
        --i;
    }
    if (::units::roleOf(s).sellTime != 0.0f) call(::game::exe::fn::unitInstance::expireAtScheduledTime, s);
}

extern "C" const x32::Fn k3a_007F2C60 = GAME_MEMBER(beginSquadron);
extern "C" void k3_007F2C60(x32::Cpu& c) { k3a_007F2C60(c); }
extern "C" const x32::Fn k3a_007EF9D0 = GAME_MEMBER(endSquadron);
extern "C" void k3_007EF9D0(x32::Cpu& c) { k3a_007EF9D0(c); }

extern "C" const x32::Fn k3a_007F16D0 = GAME_MEMBER(findWayHome); extern "C" void k3_007F16D0(x32::Cpu& c) { k3a_007F16D0(c); }   // K3 direct target

// 7F0280 (the near-field probe of a bot) stays the exe's code, and it reads the roster in the shell (+3CC count, +3D0 planes): the owner's roster is put
// there first, so the probe sees what our rows changed (owned_fields: a row of the owner needs a body of ours). K3 calls come here, too.
void keepApartFromShell(x32::Cpu& c) {
    if (SquadronRecord* const record = squadrons().of(c.ecx)) x32::gp<Squadron>(c.ecx)->planes = static_cast<PlaneList>(record->roster);
    x32::core_fn(::game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe)(c);
}
extern "C" const x32::Fn k3a_007F0280 = keepApartFromShell; extern "C" void k3_007F0280(x32::Cpu& c) { k3a_007F0280(c); }   // K3 direct target

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_plane_squadron_follow_leader_pose_007f22e0), "planes_flock", "followLeaderPose", GAME_MEMBER(followLeaderPose)},
    {EXE_ROW(fn::planes::makeSquadron), "planes_flock", "beginSquadron", k3a_007F2C60},
    {EXE_ROW(fn::planes::BSP_PlaneSquadron_Destruct), "planes_flock", "endSquadron", k3a_007EF9D0},
    {0x7F16D0, "planes_flock", "findWayHome", k3a_007F16D0}, {0x7F1940, "planes_flock", "obey", GAME_MEMBER(obey)}, {0x7F2290, "planes_flock", "setInvincible", GAME_MEMBER(setInvincible)},
    {0x7F2920, "planes_flock", "placePlanes", GAME_MEMBER(placePlanes)}, {0x7F2E20, "planes_flock", "moveTo", GAME_MEMBER(moveTo)}, {0x7F2EB0, "planes_flock", "turnTo", GAME_MEMBER(turnTo)},
    {0x7F2F90, "planes_flock", "setPose", GAME_MEMBER(setPose)}, {0x7F2FD0, "planes_flock", "countLoss", GAME_MEMBER(countLoss)}, {0x7F31A0, "planes_flock", "onPlaneLeftMap", GAME_MEMBER(onPlaneLeftMap)},
    {0x7F3500, "planes_flock", "makeOneLike", GAME_MEMBER(makeOneLike)}, {0x7F3820, "planes_flock", "setName", GAME_MEMBER(setName)}, {0x7F3970, "planes_flock", "removePlane", GAME_MEMBER(removePlane)},
    {0x7F3A60, "planes_flock", "endControl", GAME_MEMBER(endControl)}, {0x7F3B10, "planes_flock", "onKilled", GAME_MEMBER(onKilled)}, {0x7F3BA0, "planes_flock", "step", GAME_MEMBER(step)},
    {0x7F44E0, "planes_flock", "appendPlanes", GAME_MEMBER(appendPlanes)},
    {EXE_ROW(fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe), "planes_flock", "keepApart", keepApartFromShell},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes

#include "own/generated_planes/xplanes7ec490e_calls.h"

namespace game::planes {
namespace {
void sendSquadronToPeer(Squadron* squadron, s32 peer) {
    namespace net = game::xplanes7ec490e;
    Plane* leader = squadron->leader();
    if (!leader) return;
    struct { net::SessionMessage header; u8 payload[12]; } message{};
    net::exe::SessionMessage_PLANESQUADRON_CREATE_Construct(&message.header, leader->cls->number, squadron,
        recordOf(squadron).home, squadron->isStowed);
    net::exe::Entity_SendMessageToPeer(squadron, peer, &message.header);
    message.header.vtable = net::kTable_SessionMessage;
    net::exe::free(message.header.field_118);
    net::exe::NetEntityCreateMessage_Destruct(&message.header);
}
x32::Rep createRows[] = {
    {EXE_ROW(fn::planes::PlaneSquadron_SendCreateMessage), "planes_squadron", "sendSquadronToPeer", GAME_MEMBER(sendSquadronToPeer)},
};
const bool createInstalled = game::install(createRows);
}
}
