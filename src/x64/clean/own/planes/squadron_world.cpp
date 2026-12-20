// squadron_world.cpp - a squadron in the world: where its planes are put, how it loses them, orders that come by message, its way home.
#include "../shared/owners.h"
#include "air_base.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <span>

namespace game::planes {
namespace {
bool isGuestNow() { return owners::game<Ref<ai::Game>>().get()->sessionMode == 2; }
bool missionRuns() { return at<u8>(at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x19CC).get(), 0x4AC) != 0; }
std::span<const Ref<Plane>> planesOf(const Squadron* s) { return {s->planes.begin(), s->planes.end()}; }
struct Order { Ref<void> kind; ai::Target target; };                         // an order and what it is about
static_assert(sizeof(Order) == 0x1C);

// ---- places
void putPlane(Plane* p, float speed) {                                       // after its matrix was set
    call(::game::exe::fn::planes::chooseFirstState, p);
    callVirtual(p, 15, {speed});
    call(::game::exe::fn::planes::updateAngles, p, {0.0f});
    callVirtual(p, 54);
    callVirtual(&at<u32>(p, 0x310), 3);
    void* body = at<Ref<void>>(p, 0x804).get();                              // ? in the physics engine
    if (!body) return;
    u8 room[0x40];                                                           // a turn and a place for the physics engine
    call(::game::exe::fn::planes::makePhysicsPose, room, {&worldPose(p)});
    call(::game::exe::fn::planes::setPhysicsPose, body, {room});
}
void placePlanes(Squadron* s) {                                              // the leader on the place of the squadron, the others in formation behind him
    if (s->planes.count == 0) return;
    s->isStowed = 0;
    Plane* leader = s->leader();
    const float speed = callVirtualFloat(leader, 14);
    if (!call<Unit*>(::game::exe::fn::entity::ancestor, leader, {1})) {
        callVirtual(leader, 34, {&worldPose(s)});
        call(::game::exe::fn::entity::forgetWorld, leader);
    }
    putPlane(leader, speed);
    for (s32 i = 1; i < s->planes.count; ++i) {
        Plane* p = s->planes.items[i].get();
        Matrix pose = at<Matrix>(leader, 0x74);
        Vec3 place;
        call(::game::exe::fn::planes::placeInFormation, s, {at<s32>(p, 0x9D0), &place});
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
        call(::game::exe::fn::unit::sendToOthers, s, {call<void*>(::game::exe::fn::message::constructPlace, room, {place, 0}), 0});
    }
    call(::game::exe::fn::planes::setPlace, s, {place});
    call(::game::exe::fn::planes::placePlanes, s);
}
void turnTo(Squadron* s, float heading) {
    if (isHost()) {
        Message m(0x97, ::game::exe::var::planes::turnMessage);
        m.bytes[0] = 1;
        m.numbers[1] = heading;
        call(::game::exe::fn::unit::sendToOthers, s, {&m, 0});
    }
    call(::game::exe::fn::place::turnTo, s, {heading});
    call(::game::exe::fn::entity::forgetWorld, s);
    call(::game::exe::fn::planes::placePlanes, s);
}
void setPose(Squadron* s, const Matrix* pose) {
    at<Matrix>(s, 0x74) = *pose;
    call(::game::exe::fn::entity::forgetWorld, s);
    call(::game::exe::fn::planes::placePlanes, s);
}
void setInvincible(Squadron* s, float share) {
    call(::game::exe::fn::planes::setInvincible, s, {share});
    for (const auto& p : planesOf(s)) callVirtual(p.get(), 61, {share});
}
void appendPlanes(Squadron* s, Vector<Ref<Unit>>* list) { for (const auto& p : planesOf(s)) list->append({p.address}); }

// ---- names: the name of the squadron + what stands from the bar on in the name of the plane
void setName(Squadron* s, const String* name, u32 how) {
    at<u8>(s, 0x358) = static_cast<u8>(how);
    call(::game::exe::fn::planes::setNameOfUnit, s, {name, how});
    if (isGuestNow()) return;
    for (const auto& p : planesOf(s)) {
        const std::string_view old = at<String>(p.get(), 0x154).view();
        const size_t bar = old.find('|');
        OwnedString whole(name->view());
        whole.append(bar != old.npos ? old.substr(bar) : old);
        callVirtual(p.get(), 3, {&whole, how});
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
    u32 room[5];
    LuaValue() = default;
    LuaValue(const LuaValue&) = delete;
    ~LuaValue() { call(::game::exe::fn::lua::end, room); }
};
void countLoss(const Unit* s, s32 reason, s32 planes) {
    constexpr const char* kTable = "PlaneKillReasons";
    const Guard lock(at<Ref<void>>(call<void*>(::game::exe::fn::unitLife::unitsLock, 0), 4).get());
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
    call(::game::exe::fn::planes::countLoss, s, {isHome ? kReturned : reasonOf(p), 1});
    PlaneList& list = s->planes;
    s32 i = 0;
    while (i < list.count - 1 && list.items[i].get() != p) ++i;
    for (; i < list.count - 1; ++i) list.items[i] = list.items[i + 1];
    list.items[--list.count].address = 0;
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
    call(::game::exe::fn::planes::countLoss, s, {reasonOf(s), s->planes.count});
    for (s32 i = s->planes.count - 1; i >= 0; --i) kill(s->planes.items[i].get(), reasonOf(s));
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
    if (toAll) call(::game::exe::fn::unit::sendToOthers, u, {message, 0});
    else call(::game::exe::fn::message::sendToHost, u, {message, kEverybody, 0});
}
void onPlaneLeftMap(Squadron* s, Plane* p, u32 zone) {                       // the last one ends the squadron; when the leader goes, the others follow
    constexpr s32 kNoExit = 9;                                               // ? kind of game
    if (call<s32>(::game::exe::fn::session::gameMode, owners::game<Ref<ai::Game>>().get()) == kNoExit) return;
    if (!s->isLeaving) call(::game::exe::fn::events::reportBorder, owners::missionEvents<Ref<void>>().get(), {p, 1});
    if (isGuestNow()) return;
    if (s->planes.count <= 1) {
        {
            const Guard lock(at<Ref<void>>(call<void*>(::game::exe::fn::unitLife::unitsLock, 0), 4).get());
            setLuaNumber(s, "ExitZoneParty", zone);
        }
        kill(s, kLeftTheMap);
        return;
    }
    s32 rest = s->planes.count - 1;
    if (p == s->leader()) {
        for (s32 i = 1; i < s->planes.count; ++i) {
            Plane* other = s->planes.items[i].get();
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
    if (at<u8>(s, 0x369)) {                                                  // may land
        const AirBase* base = callRegisters<AirBase*>(::game::exe::fn::planes::airBaseOf, s->home.get(), 1);
        if (base && call<bool>(::game::exe::fn::planes::notRefused, base, {s}) && !call<bool>(::game::exe::fn::planes::takesNobodyBack, base)) {
            call(::game::exe::fn::planes::makeOrderForUnit, order, {::game::exe::var::ship::moveCommand, s->home.get()});
            return order;
        }
        const Site* site = callRegisters<Site*>(::game::exe::fn::planes::nearestSite, s->side, leader, {0, call<u32>(::game::exe::fn::planes::isParkBomber, leader), 1});
        const AirBase* near = site ? site->base.get() : nullptr;
        if (near && !call<bool>(::game::exe::fn::planes::isGone, near)) {
            ai::Target target;
            call(::game::exe::fn::planes::makeOrder, order, {::game::exe::var::ship::moveCommand, call<void*>(::game::exe::fn::planes::targetOfUnit, &target, {near->owner.get(), 0.0f})});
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
    at<float>(director, 0x40) = 3.0f;
    if (at<u32>(director, 0x188) != 0) { call(::game::exe::fn::planes::raiseStage, director, {2}); return; }
    const s32 last = call<s32>(::game::exe::fn::planes::countOrders, director) - 1;
    if (last < 0) return;
    const u32 kind = at<u32>(director, 0x54 + 0x1C * static_cast<u32>(last));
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
    if (kind == ::game::exe::var::orders || kind == ::game::exe::var::attackMoveOrder) kind = call(::game::exe::fn::planes::chooseAttack, s, {call<void*>(::game::exe::fn::crew::orderedTarget, &target), 1, 1});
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
    float& calm = at<float>(s, 0x3E8);                                       // ? goes to 1
    calm += (1.0f - calm) * seconds * 0.25f;
    float& untilCount = at<float>(s, 0x3C4);
    if (seconds >= untilCount) {
        untilCount += at<float>(s, 0x3C0) - seconds;
        call(::game::exe::fn::planes::countReady, s);
    } else untilCount -= seconds;
    s->isLanding = s->unknown3B8;
    for (s32 i = 0; i < s->planes.count; ++i) {
        Plane* p = s->planes.items[i].get();
        at<s32>(p, 0x2EC) = std::max(at<s32>(p, 0x2EC), at<s32>(s, 0x2EC));
        if (!p->isLanding) continue;
        s->isLanding |= call<bool>(::game::exe::fn::plane::isLeader, p);
        if (s->isLanding && p->site) at<Ref<Unit>>(s, 0x3B4) = p->site->base->owner;
        if (p->state != kStowed || !p->isLanding) continue;
        kill(p, kReturned);                                                  // below deck: it is no plane any more
        call(::game::exe::fn::planes::removePlane, s, {p, 0});
        --i;
    }
    if (at<float>(s, 0x308) != 0.0f) call(::game::exe::fn::unitInstance::expireAtScheduledTime, s);
}

x32::Rep rows[] = {
    {0x7F16D0, "planes_flock", "findWayHome", GAME_MEMBER(findWayHome)}, {0x7F1940, "planes_flock", "obey", GAME_MEMBER(obey)}, {0x7F2290, "planes_flock", "setInvincible", GAME_MEMBER(setInvincible)},
    {0x7F2920, "planes_flock", "placePlanes", GAME_MEMBER(placePlanes)}, {0x7F2E20, "planes_flock", "moveTo", GAME_MEMBER(moveTo)}, {0x7F2EB0, "planes_flock", "turnTo", GAME_MEMBER(turnTo)},
    {0x7F2F90, "planes_flock", "setPose", GAME_MEMBER(setPose)}, {0x7F2FD0, "planes_flock", "countLoss", GAME_MEMBER(countLoss)}, {0x7F31A0, "planes_flock", "onPlaneLeftMap", GAME_MEMBER(onPlaneLeftMap)},
    {0x7F3500, "planes_flock", "makeOneLike", GAME_MEMBER(makeOneLike)}, {0x7F3820, "planes_flock", "setName", GAME_MEMBER(setName)}, {0x7F3970, "planes_flock", "removePlane", GAME_MEMBER(removePlane)},
    {0x7F3A60, "planes_flock", "endControl", GAME_MEMBER(endControl)}, {0x7F3B10, "planes_flock", "onKilled", GAME_MEMBER(onKilled)}, {0x7F3BA0, "planes_flock", "step", GAME_MEMBER(step)},
    {0x7F44E0, "planes_flock", "appendPlanes", GAME_MEMBER(appendPlanes)},
};
extern "C" const x32::Fn k3a_007F16D0 = GAME_MEMBER(findWayHome); extern "C" void k3_007F16D0(x32::Cpu& c) { k3a_007F16D0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
