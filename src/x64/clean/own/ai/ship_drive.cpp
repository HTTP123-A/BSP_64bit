// ship_drive.cpp - the last step of the computer's captain in each tick (0x9F3F80): from the wanted heading, the neighbours and the
// ways they block to the levers of the helm.
//   1. the heading error gives the rudder, the rules of the game give a throttle (less of it while it turns hard or others are near);
//   2. the throttle is moved to the nearest one that the neighbours leave free (prices, ship_steering.cpp);
//   3. a blocked sector (the way that this rudder would take) sends it along the next free one, and a neighbour that is in the way
//      and slow makes it wait; waiting long enough (blockage above 10) or every way blocked turns it between ahead and astern;
//   4. the levers follow at 1.5 per second and go into the newest helm order.
// Only caller: 0x9F50C6, with the navigation 8 bytes into the ShipBrain. Proof: tests/ai/drive_test.cpp against the exe.
#include "own/ai/driver_state.h"
#include "own/ships/lever_rates.h"
#include "ship_navigation.h"
#include "helm_law.h"
#include "neighbour.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/geometry.h"

namespace game::ai {
namespace {
constexpr float kStill = 0.4f;                                               // metres per second: slower counts as standing
constexpr float kAlertSeconds = 3.0f;                                        // the neighbours are watched closely at least so long when one is in the way
constexpr float kCrowdBand = 0.05f, kCrowdLeast = 0.01f;                     // the crowding follows its target only outside this band
constexpr float kRiseRate = 2.0f;                                            // the crowding rises twice as fast as it falls
constexpr float kAssistMost = 1.5f, kAssistShort = 0.5f;                     // seconds of help from the crew in turning and speeding up
constexpr float kCrowdedGapFrom = 1.0f, kCrowdedGapTo = 4.0f;                // the nearest gap in the ship's own size: crowded 1 .. 0
constexpr float kMostThrottle = 1.5f, kStuckThrottle = 0.5f;
constexpr float kMostReverse = 0.625f;                                       // astern it never gets more throttle than this
constexpr float kSlowClosing = 0.75f;                                        // share of its top speed: a neighbour closing faster blocks
constexpr float kBlockingSpeed = 2.0f;                                       // metres per second: a slower neighbour in the way adds to the blockage
constexpr float kStuck = 10.0f;                                              // blockage at which it changes the way
constexpr float kIdleThrottle = 0.05f, kIdleSpeed = 1.0f;                    // below both the rudder rests
constexpr float kLeverSpeed = 1.5f;                                          // per second
constexpr float kHardRudder = 0.65f, kHalfRudder = 0.25f;
enum ReverseReason : s32 { kNoReverse = 0, kWayBlocked = 1, kOtherWayFree = 2, kStandsStuck = 3, kMustGetFree = 4 };
enum LastReverse : s32 { kNotReversed = 0, kWentAstern = 1, kWentAhead = 2 };

// The rules of the game for the throttle while the ship turns: full below errorFrom, atLargeError beyond errorTo (radians)
struct ThrottleCurve { float errorFrom, errorTo, atLargeError; };
struct DriveRules {
    u8 unknown000[0x6CC];
    ThrottleCurve least;                                                     // it keeps at least this throttle
    u8 unknown6D8[8];
    ThrottleCurve most;                                                      // and at most this
    float crowdedError;                                                      // the heading error counts so much when others are near
};
AT(DriveRules, least, 0x6CC); AT(DriveRules, most, 0x6E0); AT(DriveRules, crowdedError, 0x6EC);
const DriveRules& rules() { return *call<const DriveRules*>(::game::exe::fn::settings::get, 0); }

struct DrivenShip : Ship {
    u8 unknown101C[0x10];
    float turnAssistSeconds, unknown1030, accelerationAssistSeconds;        // the crew helps so long
};
AT(DrivenShip, turnAssistSeconds, 0x102C); AT(DrivenShip, accelerationAssistSeconds, 0x1034);

ShipBrain* brainOf(Navigation* navigation) { return reinterpret_cast<ShipBrain*>(reinterpret_cast<u8*>(navigation) - offsetof(ShipBrain, navigation)); }
float wrapped(float angle) { return angleBetween(angle, 0.0f); }
float keepWithin(float value, float lowest, float highest) { return lowest > value ? lowest : std::min(value, highest); }      // as the game: lowest wins
void atLeast(float& value, float least) { value = std::max(value, least); }

// 0x9EC7C0: the throttle that the rules allow at this heading error, near the lever where it is now. Astern: negative
float allowedThrottle(const Navigation* navigation, float error, float crowding, float full) {
    const DriveRules& r = rules();
    const float weighted = std::fabs(interpolateClamped(0.0f, 1.0f, 1.0f, r.crowdedError, crowding) * error);
    const auto byError = [&](const ThrottleCurve& curve) { return interpolateClamped(1.0f, full, 0.0f, curve.atLargeError, interpolateClamped(curve.errorFrom, 1.0f, curve.errorTo, 0.0f, weighted)); };
    const float least = byError(r.least), most = byError(r.most);
    const Ship* ship = navigation->ship.get();
    const float lever = std::fabs(::ships::controlsOf(ship).throttle);
    float throttle = least > lever ? least : std::min(lever, most);
    if (const SpeedOrder* order = ship->speedOrder.get(); order->isSet >= 0.0f) throttle = std::min(throttle, order->speed / navigation->topSpeed);
    return navigation->goesAhead ? throttle : std::max(-throttle, -kMostReverse);
}

bool allBlocked(const DriveSector (&sectors)[kRudderSectors]) {               // the four in the middle
    for (s32 i = 1; i <= 4; ++i) if (!sectors[i].isBlocked) return false;
    return true;
}
s32 sectorOf(float rudder) {                                                 // 0 = hard to the one side .. 4 = hard to the other
    if (rudder > kHardRudder) return 0;
    if (rudder > kHalfRudder) return 1;
    if (rudder > -kHalfRudder) return 2;
    if (rudder > -kHardRudder) return 3;
    return 4;
}

void drive(Navigation* navigation, float seconds) {
    if (navigation->blockedSeconds >= 0.0f) {                                // the wait behind a neighbour runs out
        atLeast(navigation->alertSeconds, kAlertSeconds);
        navigation->blockedSeconds -= seconds;
        if (navigation->blockedSeconds < 0.0f) {
            navigation->blockedSeconds = -1.0f;
            navigation->blockage = 0.0f;
        }
    }
    helm::watchBefore(navigation, seconds);                                  // ours [helm]: counts and traces (helm_law.cpp)
    if (navigation->isSteeredByPlayer) return;
    helm::keepOrder(navigation);                                             // ours [helm] test=turns: the harness's order holds
    helm::keepWayInTurn(navigation);                                         // ours [helm]: a big turn to a far point is sailed round, not backed and filled
    helm::keepStation(navigation);                                           // ours [helm]: a follower waits for its place ahead, not astern

    ShipBrain* brain = brainOf(navigation);
    auto* ship = static_cast<DrivenShip*>(navigation->ship.get());
    const auto& order = ::ships::controlsOf(ship).pending();
    float rudderLever = order.rudder, throttleLever = order.throttle;
    const float speed = speedAhead(ship);
    const bool movesAstern = !(speed > -kStill), movesAhead = !(kStill > speed);
    const s32 gear = navigation->gear;
    const bool goesAhead = navigation->goesAhead != 0;
    float heading = headingOf(ship);
    if (gear == kAstern) heading = wrapped(heading + kPi);
    float error = angleBetween(navigation->wantedHeading, heading);
    const bool movesAsGeared = gear == 0 || (gear == kAhead && !movesAstern) || (gear == kAstern && !movesAhead);
    const bool meansAsGeared = gear == 0 || (gear == kAhead && goesAhead) || (gear == kAstern && !goesAhead);
    const bool mayMoveAsMeant = gear == 0 || (goesAhead ? !movesAstern : !movesAhead);
    const bool plannedOtherWay = (gear == kAhead && navigation->plannedAhead != navigation->goesAhead) || (gear == kAstern && navigation->plannedAhead == navigation->goesAhead);

    // how crowded it is: follows the nearness of the others, upwards after half a second, downwards after a second
    const float crowded = interpolateClamped(kCrowdedGapFrom, 1.0f, kCrowdedGapTo, 0.0f, navigation->nearestGap / ship->beam);
    auto& history = crowdingOf(navigation);
    float& crowding = history.level;
    if (crowded > crowding + kCrowdBand) {
        if (history.rises < 1.0f) history.rises = seconds * kRiseRate + history.rises;
        if (history.falls > 0.0f) history.falls -= seconds;
        if (history.rises >= 1.0f) crowding = stepTowards(crowding, crowded, kRiseRate * seconds);
    } else if (crowding - kCrowdBand > crowded) {
        if (history.falls < 1.0f) history.falls += seconds;
        if (history.rises > 0.0f) history.rises -= seconds;
        if (history.falls >= 1.0f) crowding = stepTowards(crowding, crowded, seconds);
    } else {
        crowding = stepTowards(crowding, crowded, kRiseRate * seconds);
        if (history.falls > 0.0f) history.falls -= seconds;
        if (history.rises > 0.0f) history.rises -= seconds;
    }
    if (crowding > kCrowdLeast) atLeast(ship->turnAssistSeconds, std::min(crowding + crowding, kAssistMost));

    // throttle and rudder that it wants
    const float sectorHeading = movesAsGeared ? heading : wrapped(heading + kPi);
    Steering& steering = steeringOf(navigation);
    if (gear == 0) {
        steering.throttle = 0.0f;
    } else if (steering.throttleMode != 0) {
        // ours [helm]: ships of the human side keep their throttle in turns (the rules slow the computer's own ships at large errors)
        steering.throttle = allowedThrottle(navigation, helm::keepsThrottle(navigation) ? 0.0f : error, crowding, std::max(1.0f, navigation->throttleLimit));
        if (plannedOtherWay) steering.throttle = goesAhead ? std::min(steering.throttle, navigation->throttleLimit) : std::max(steering.throttle, -navigation->throttleLimit);
    }
    chooseThrottle(&navigation->prices, &steering.throttle, -kMostThrottle, kMostThrottle);
    const s32 side = movesAstern ? kSideAstern : movesAhead ? kSideAhead : goesAhead ? kSideAhead : kSideAstern;
    const float classicRudder = rudderFor(navigation, error);
    if (steering.mode != 0) steering.rudder = helm::rudder(navigation, error, classicRudder);   // ours [helm]: the side of a large turn
    if (movesAsGeared && meansAsGeared && navigation->unknown33C < 0.0f) steering.rudder = keepWithin(steering.rudder, -navigation->rudderLimit, navigation->rudderLimit);

    // the way that this rudder takes is blocked: take the next one
    s32 sector = sectorOf(steering.rudder);
    if (movesAstern) sector = 4 - sector;
    const DriveSectors& ways = sectorsOf(navigation);
    const DriveSector (&sectors)[kRudderSectors] = ways.ways[side];
    const bool sectorBlocked = sectors[sector].isBlocked || sectors[sector + 1].isBlocked;
    if (sectorBlocked) {
        atLeast(navigation->alertSeconds, kAlertSeconds);
        atLeast(ship->accelerationAssistSeconds, kAssistMost);
        atLeast(ship->turnAssistSeconds, kAssistMost);
        if (sector <= 2 ? !sectors[sector].isBlocked : sectors[sector + 1].isBlocked) ++sector;
        const DriveSector& way = sectors[sector];
        error = angleBetween(way.heading, sectorHeading);
        steering.rudder = helm::sectorRudder(navigation, error, rudderFor(navigation, error));   // ours [helm]: the same band as the law
        if (gear == 0) {
            if (!movesAstern && movesAhead) steering.throttle = keepWithin(steering.throttle, -1.0f, 0.0f);
            if (movesAstern && !movesAhead) steering.throttle = keepWithin(steering.throttle, 0.0f, 1.0f);
        } else {
            const Neighbour* other = neighbourOwners().get(way.neighbour);  // null also when it has ended since
            if (movesAsGeared && meansAsGeared && other) {                  // a neighbour in the way that is slow or will not let it pass: wait
                const Ship* otherShip = shipOf(*other);
                if (otherShip && !otherShip->removed) {
                    const bool blocks = other->passSide != way.passSide || (otherShip->unknown184 && speedPast(*other, navigation->place, way.passSide) > navigation->topSpeed * kSlowClosing);
                    if (blocks) {
                        navigation->blockedSeconds = 1.0f;
                        const float otherSpeed = std::fabs(speedAhead(otherShip));
                        if (otherSpeed < kBlockingSpeed) navigation->blockage = (kBlockingSpeed - otherSpeed) + navigation->blockage;
                    }
                }
            }
            if (navigation->blockedSeconds > 0.0f) {
                chooseThrottle(&navigation->prices, &steering.throttle, -1.0f, 0.0f);
            } else {
                steering.throttle = allowedThrottle(navigation, error, 1.0f, 1.0f);
                if (steering.throttle >= 0.0f) chooseThrottle(&navigation->prices, &steering.throttle, -kStuckThrottle, steering.throttle);
                else chooseThrottle(&navigation->prices, &steering.throttle, steering.throttle, kStuckThrottle);
            }
        }
    }

    // getting free: change between ahead and astern
    if (gear != 0 && (navigation->blockedSeconds < 0.0f || navigation->blockage > kStuck)) {
        s32 reason = kNoReverse;
        const bool aheadBlocked = allBlocked(ways.ways[kSideAhead]), asternBlocked = allBlocked(ways.ways[kSideAstern]);
        const bool wayBlocked = side == kSideAhead ? aheadBlocked : asternBlocked;
        if (wayBlocked) {
            atLeast(ship->accelerationAssistSeconds, kAssistMost);
            if (side == kSideAhead) {
                steering.throttle = std::min(steering.throttle, 0.0f);
                if (goesAhead && kStill > speed) reason = kWayBlocked;
            } else {
                steering.throttle = std::max(steering.throttle, 0.0f);
                if (!goesAhead && speed > -kStill) reason = kWayBlocked;
            }
        }
        if (!meansAsGeared) {
            const bool otherWayBlocked = goesAhead ? asternBlocked : aheadBlocked;
            if (!navigation->plannedAhead && navigation->blockReason == 0 && steering.throttleMode != 0 && !otherWayBlocked) reason = kOtherWayFree;
        } else if (movesAsGeared && navigation->blockage >= kStuck) {
            if (!movesAstern && !movesAhead) reason = kStandsStuck;
        } else if (mayMoveAsMeant) {
            if (navigation->blockReason == 0) {
                if (reason == kNoReverse) navigation->lastReverse = kNotReversed;
            } else if (navigation->lastReverse == kNotReversed && (navigation->blockReason == 1 || navigation->blockReason == 3 || navigation->blockage > kStuck)) {
                reason = kMustGetFree;
                atLeast(ship->turnAssistSeconds, kAssistShort);
            }
        }
        const bool reverses = navigation->plannedAhead && meansAsGeared && !wayBlocked && reason == kNoReverse ? navigation->lastReverse != (goesAhead ? kWentAhead : kWentAstern) : reason != kNoReverse;
        if (reverses) {
            atLeast(ship->accelerationAssistSeconds, kAssistShort);
            const bool canChange = goesAhead ? kStill > speed : speed > -kStill;
            steering.throttle = goesAhead ? std::min(steering.throttle, 0.0f) : std::max(steering.throttle, 0.0f);
            if (canChange) {
                if (navigation->reversePause < 0.0f) {
                    navigation->blockage = 0.0f;
                    navigation->goesAhead = !goesAhead;
                    navigation->untilLook = -1.0f;
                    navigation->reversePause = 1.0f;
                }
                navigation->lastReverse = goesAhead ? kWentAstern : kWentAhead;
            }
        }
    }

    // ours [helm]: a follower keeps clear of its own formation
    helm::keepClear(navigation, steering.rudder, steering.throttle);

    // ours [helm]: land on the arc ahead turns it away and slows it (helm_law.cpp). Whatever moves ahead is looked after, not what means to:
    // torpedo boats on an attack run have goesAhead 0 from their start on and ran ashore at 20 m/s; a ship without an order still runs on
    if (gear != kAstern) helm::lookAhead(navigation, steering.rudder, steering.throttle, seconds, allBlocked(ways.ways[kSideAstern]));

    // the levers follow
    if (std::fabs(steering.throttle) < kIdleThrottle && std::fabs(speedAhead(ship)) < kIdleSpeed) steering.rudder = 0.0f;
    const float step = seconds * kLeverSpeed;
    throttleLever = stepTowards(throttleLever, steering.throttle, step);
    rudderLever = stepTowards(rudderLever, steering.rudder, step);
    // into the newest helm order through the ring's own setters: they look up the newest slot again (a callee above may have moved it)
    call(::game::exe::fn::other::BSP_UnitOrderRing_SetWriteSlotParamB, navigation->ship.get(), {rudderLever});
    call(::game::exe::fn::other::BSP_UnitOrderRing_SetWriteSlotParamA, navigation->ship.get(), {throttleLever});
    helm::watchAfter(navigation, error, classicRudder, steering.rudder, steering.throttle, rudderLever, throttleLever, sectorBlocked ? sector : -1);
}

x32::Rep rows[] = {
    {0x9F3F80, "ai_ship_drive", "drive", GAME_MEMBER(drive)},
};
extern "C" const x32::Fn k3a_009F3F80 = GAME_MEMBER(drive); extern "C" void k3_009F3F80(x32::Cpu& c) { k3a_009F3F80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
