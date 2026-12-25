// planes_types.h - planes, their flight model and their squadrons. The memory is the game's, so every field has a fixed place:
//   MORE(0x538, Ref<PlaneClass>, cls);    one line per field, any order; a newly found field is just one more line.  "?" = guessed from its use.
#pragma once
#include "../shared/owners.h"
#include "../ai/units.h"
#include "../shared/geometry.h"
#include "../shared/views.h"
#include "planes_calls.h"
#include "squadron_record.h"
#include "history.h"

namespace game::planes {
using ai::kSquadron; using ai::kPlane; using ai::kShip; using ai::kVehicle; using ai::kKamikaze;
using Unit = ai::Unit;
// FIELD: in an object of its own; MORE: in a class that adds fields behind those of ai::Unit
#define MORE(offset, type, name) struct { u8 before_##name[(offset) - sizeof(Unit)]; type name; }

struct Plane;
struct Squadron;

// ---- what every object of the world has, and ai::Unit does not name
template <class T> T& at(const void* object, u32 offset) { return *reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(object) + offset); }
inline Unit* parentOf(const Unit* u) { return at<Ref<Unit>>(u, 0x3C).get(); }                       // it moves with this one
inline Unit* nextPartOf(const Unit* u) { return at<Ref<Unit>>(u, 0x44).get(); }
inline Unit* firstPartOf(const Unit* u) { return at<Ref<Unit>>(u, 0x48).get(); }
inline bool isSteeredFromElsewhere(const Unit* u) { return at<u8>(u, 0x61) != 0; }                  // ? another machine moves it
inline const Matrix& localPose(const Unit* u) { return at<Matrix>(u, 0x74); }                       // inside its parent
inline s32 pilotRoleOwner(const Unit* u) { return at<s32>(u, 0x1B0); }                              // player who has taken the role, 8 = nobody
constexpr s32 kNobody = 8;
inline bool isKind(const Unit* u, s32 kind) { return callVirtual<bool>(u, 23, {kind}); }
inline const Matrix& worldPose(const Unit* u) {
    if (u->poseIsFresh == 0) call(::game::exe::fn::entity::refreshWorld, u);
    return at<Matrix>(u, 0xCC);
}
inline const Matrix& worldInverse(const Unit* u) {
    if (at<u8>(u, 0x10C) == 0) {
        call(::game::exe::fn::entity::refreshWorld, u);
        at<u8>(u, 0x10C) = 1;
        callRegisters(::game::exe::fn::math::invertAffine, &at<Matrix>(u, 0x110), &at<Matrix>(u, 0xCC));
    }
    return at<Matrix>(u, 0x110);
}
inline Vec3 velocityOf(const Unit* u) { Vec3 room; callVirtual(u, 13, {&room}); return room; }   // the answer is written into room (the exe reads room, not the returned pointer)
inline void watch(const void* observed, const void* observer) { callRegisters(::game::exe::fn::entity::watch, observed, observer); }
inline void unwatch(const void* observed, const void* observer) { callRegisters(::game::exe::fn::entity::watchEnds, observed, observer); }
inline void kill(const Unit* u, s32 how) { call(::game::exe::fn::entity::remove, u, {how}); }

// ---- the class of a plane: what a modder sets in the Lua tables of the vehicle classes
struct PlaneClass {
    union {
        u32 table;
        FIELD(0x070, s32, number);
        FIELD(0x07C, s32, fireSources);
        FIELD(0x140, s32, engineCount);
        FIELD(0x164, float, thrust);                                         // metres per second, per second
        FIELD(0x170, float, pitchWeathercock);                               // how fast the nose turns into the wind of its flight, up and down / sideways
        FIELD(0x174, float, yawWeathercock);
        FIELD(0x17C, float, stallTurn);                                      // ? how strongly the nose falls in a stall
        FIELD(0x184, float, stallSpeed);
        FIELD(0x188, float, topSpeed);
        FIELD(0x18C, float, cruiseSpeed);
        FIELD(0x15C, float, loadedSpeedFactor);
        FIELD(0x190, float, travelSpeed);
        FIELD(0x1F4, float, releaseInterval);
        FIELD(0x198, float, hookOrWheels);                                   // ? 0 = does not land
        FIELD(0x19C, float, speedInLevelFlight);                             // ?
        FIELD(0x1A8, float, rollRate);                                       // radians per second, at full stick
        FIELD(0x1AC, float, pitchRate);
        FIELD(0x1B0, float, yawRate);
        FIELD(0x1B4, float, rollByYaw);
        FIELD(0x1B8, float, yawByRoll);
        FIELD(0x1BC, float, rollGain);                                       // how fast the turn is reached
        FIELD(0x1C0, float, pitchGain);
        FIELD(0x1C4, float, yawGain);
        FIELD(0x1C8, float, turnByRoll);
        FIELD(0x1D4, float, dragByTurn);
        FIELD(0x1D8, float, pushShare);                                      // stick forward against stick back
        FIELD(0x1DC, float, dragByFlaps);                                    // ?
        FIELD(0x200, float, standingPitch);                                  // nose up while it stands on its wheels
        FIELD(0x208, float, dragByHealth);                                   // ? of lost engines
        FIELD(0x21C, Ref<void>, wreck);
        FIELD(0x260, float, steepestTurn);                                   // roll of the leader in a turn
        FIELD(0x270, float, turnRate);
        FIELD(0x508, float, waterOffset);
        FIELD(0x5B8, Vector<Vec3>, contactPoints);
        FIELD(0x50C, float, dragPerSpeed);                                   // thrust / top speed squared
        FIELD(0x604, float, turboThrust);
        FIELD(0x608, float, turboSpeedFactor);
    };
};

// ---- moving parts of the model that the state of the plane drives
struct Actuator {                                                            // goes from 0 to 1 and back
    u8 exists, isOut;                                                        // isOut: where it goes to
    u8 unknown02[2];
    float place;
    u8 isMoving;
};
struct ActuatorSet {
    union {
        FIELD(0x11, u8, isMoving);                                           // one of them does
        FIELD(0x28, Actuator, gear);
        FIELD(0x44, Actuator, wings);                                        // ? folded wings: 1 = spread
    };
    void move(Actuator& part, bool out) {
        if (part.isOut != static_cast<u8>(out)) { part.isOut = out; part.isMoving = 1; }
        if (part.isMoving) isMoving = 1;
    }
    void put(Actuator& part, bool out) {                                     // at once
        const float end = out ? 1.0f : 0.0f;
        if (part.isOut != static_cast<u8>(out) || part.place != end) { part.place = end; part.isOut = out; part.isMoving = 1; }
        if (part.isMoving) isMoving = 1;
    }
};
AT(ActuatorSet, gear, 0x28); AT(ActuatorSet, wings, 0x44);

// ---- the flight model
struct Dynamics {                                                            // sums what pushes the plane during one step
    u32 table;
    Vec3 brake, brakeInWorld;                                                // slows down, never turns the direction
    Vec3 push, pushInWorld;                                                  // metres per second, per second. x = right, y = up, z = forward
    Vec3 frictionInWorld, friction;                                          // as brake, but only the size counts
    Vec3 worldVelocity, worldAcceleration;
    Vec3 velocity, velocityBefore, acceleration;
    Vec3 kick;                                                               // added to the velocity once
    float groundSeconds;                                                     // > 0: stands on something
    Vec3 groundUp;
    u8 touchesGround, unknownA5[3];
    Vec3 velocityOnGround;                                                   // ?
    Vec3 heldDirection;                                                      // after a push from outside the plane keeps this way for a while
    float heldSeconds;
    u8 slidesAlong, unknownC5[3];                                            // ?
    float catapultSeconds, catapultSpeed;                                    // while they last the plane is not slower than this
};
AT(Dynamics, pushInWorld, 0x28); AT(Dynamics, worldVelocity, 0x4C); AT(Dynamics, velocity, 0x64); AT(Dynamics, kick, 0x88); AT(Dynamics, groundUp, 0x98); AT(Dynamics, velocityOnGround, 0xA8);
AT(Dynamics, heldDirection, 0xB4); AT(Dynamics, slidesAlong, 0xC4);
static_assert(sizeof(Dynamics) == 0xD0);

enum class FlightMode : s32 { kInAir = 0, kOnGround = 1, kOnWater = 2 };     // ? the third
struct FlightRecord {                                                        // what another machine or a saved game needs
    Vec3 velocity, localVelocity, spin;
    u8 brakes, turbo, velocityIsLocal, unknown27;
    float wire, heldSeconds;
    Vec3 heldDirection;
};
static_assert(sizeof(FlightRecord) == 0x3C);
struct FlightController {
    u32 table;
    u8 turbo, brakes, unknown06[2];
    Ref<Plane> plane;
    Ref<PlaneClass> cls;
    Ref<Dynamics> dynamics;
    u8 isReset, unknown15[3];
    Vec3 velocity, spin, velocityBefore;                                     // in the world (of the carrier, when it stands on one)
    Vec3 localVelocity, localSpin;
    Vec3 acceleration, localAcceleration;                                    // ?
    float speed, sideShare, upShare;                                         // share of the speed that does not go forward
    float forwardAcceleration, forwardBefore;
    Vec3 groundUp;                                                           // axes of the plane
    float groundSeconds;
    float unknown90;
    u8 fallsDown, unknown95[3];                                              // torn down by an impact ?
    float unknown98, unknown9C;
    float rollRate, pitchRate, turnRate;                                     // ? shown by the instruments
    float wire;                                                              // how far the arrestor wire is pulled out
    Matrix toLocal;
    Vec3 tumble;                                                             // of a destroyed plane
    FlightMode mode;
};
AT(FlightController, velocity, 0x18); AT(FlightController, localVelocity, 0x3C); AT(FlightController, speed, 0x6C); AT(FlightController, groundUp, 0x80); AT(FlightController, wire, 0xAC);
AT(FlightController, toLocal, 0xB0); AT(FlightController, tumble, 0xF0); AT(FlightController, mode, 0xFC);

// ---- a plane that another machine flies: places come in with gaps, the stick is guessed back from them
struct PoseHistory {
    Matrix pose;
    u8 isNew, unknown41[3];
    float speed;
    Follower yaw, pitch, roll, power;
    float time;                                                              // < 0: nothing came yet
    Ref<Plane> plane;
};
AT(PoseHistory, yaw, 0x48); AT(PoseHistory, power, 0x90); AT(PoseHistory, time, 0xA8);

// ---- planes
enum FlightState : s32 { kInside = 0, kStowed = 1, kShown = 2, kLaunching = 3, kTakingOffOrLanding = 4, kBraking = 5, kUnderPlayer = 6, kFlying = 7 };        // ? most names
inline bool isOutside(s32 state) { return state >= kTakingOffOrLanding && state <= kFlying; }       // moves by itself
struct PilotInput {                                                          // -1 .. 1
    float yaw, pitch, roll, power, unknown10;
    u8 brakes, turbo, fires, unknown17;
};
struct KeptInput { float yaw, pitch, roll, power, unknown10, yawShare; u8 brakes, fires, turbo, unknown1B; };         // yawShare goes back to 1 by itself
struct PilotCommand { float yaw, pitch, roll, power, unknown10, unknown14; };
struct ControlShares { float roll, pitch, power, engine[4]; };               // what damage has left
struct Wingman { u8 canDrop, doorsAreOpen, unknown2, isReady; float share; };  // ? one per simulation step
struct Site { union { FIELD(0x04, Ref<struct AirBase>, base); FIELD(0x48, Matrix, toLocal); }; };     // place on a ship or an airfield where a plane stands
struct TaskStack { union { FIELD(0x58, Ref<Ref<void>>, tasks); FIELD(0x5C, s32, count); }; void* current() const { return count != 0 ? tasks[0].get() : nullptr; } };       // the computer pilot
using FailureFlags = u8[4];
struct RackSlots { Ref<Unit> items[8]; };
using StepRecords = Wingman[2];
struct Plane : Unit {
    union {
        MORE(0x310, u32, simulation);
        MORE(0x4E0, Matrix, receivedPose);                                  // a copy of the pose (9580E0): no message of another machine moves it since N1
        MORE(0x6E8, u8, resetCorrection);
        MORE(0x9E0, u8, replayingInput);
        MORE(0x9E1, u8, localInputSeen);
        MORE(0xC49, u8, applyingMessage);
        MORE(0x4A4, Ref<void>, sceneNode);                                   // ?
        MORE(0x520, u8, unknown520);
        MORE(0x538, Ref<PlaneClass>, cls);
        MORE(0x674, Matrix, pose);                                           // after the last step
        MORE(0x6DC, Ref<void>, unknown6DC);
        MORE(0x72C, u32, controlMode);                                       // second base of the object; see isFlying()
        MORE(0x770, u8, checkWaterPoints);
        MORE(0x730, Ref<u8>, modeClass);                                     // ? effects and collision points hang there
        MORE(0x748, s32, lastOwner);
        MORE(0x800, u32, lastHitPart);
        MORE(0x808, Ref<void>, cockpitNode);
        MORE(0x80C, Ref<void>, cockpitParts);
        MORE(0x810, Vec3, drift);                                            // speed that does not come from the engine
        MORE(0x838, float, rollTrim);
        MORE(0x84C, PoseHistory, history);
        MORE(0x8FC, u8, isSwept);                                            // ?
        MORE(0x8FD, u8, wasReEquipped);
        MORE(0x900, s32, state);
        MORE(0x904, u8, isLanding);
        MORE(0x908, float, stateSeconds);
        MORE(0x90C, float, unknown90C);
        MORE(0x911, u8, hasSplashed);
        MORE(0x910, u8, unknown910);
        MORE(0x974, RackSlots, racks);
        MORE(0x994, s32, rackCount);
        MORE(0x9C0, StepRecords, wingman);
        MORE(0x9D0, s32, formationIndex);
        MORE(0x9D4, Ref<Squadron>, squadron);
        MORE(0x9D8, s32, index);                                             // in the squadron, 0 = leader
        MORE(0x9DC, float, noContactSeconds);
        MORE(0x9E2, u8, isDownElsewhere);
        MORE(0x9E4, PilotInput, input);
        MORE(0x9FC, PilotCommand, command);
        MORE(0xA14, u8, commandIsNew);
        MORE(0xA1C, float, headTurn);                                        // of the pilot in his seat
        MORE(0xA28, float, headTilt);
        MORE(0xA68, Ref<void>, skill);
        MORE(0xA9D, u8, isCockpitShown);
        MORE(0xAA0, float, launchDelay);
        MORE(0xACC, float, verticalMotion);
        MORE(0xAB0, FlightController, flight);
        MORE(0xBB0, KeptInput, kept);                                        // the input of the step that runs
        MORE(0xBC8, u8, turboActive);
        MORE(0xBCC, ControlShares, shares);
        MORE(0xBE8, Vec3, unknownBE8);
        MORE(0xBF4, Ref<Site>, site);
        MORE(0xBF8, u8, isOnSite);
        MORE(0xC00, u8, isInHangar);
        MORE(0xC01, u8, deathCause);
        MORE(0xC04, float, unknownC04);
        MORE(0xC08, s32, gearMode);
        MORE(0xC0C, u8, engineIsOn);
        MORE(0xC10, float, unknownC10);
        MORE(0xC14, float, wreckSeconds);                                    // ?
        MORE(0xC18, s32, landingTries);
        MORE(0xC1C, u8, gearIsOut);
        MORE(0xC20, s32, bombsTriggered);
        MORE(0xC24, u8, isCommitted);                                        // a kamikaze on its last way
        MORE(0xC25, u8, bombing);
        MORE(0xC28, float, bombDelay);
        MORE(0xC35, u8, lastGunState);
        MORE(0xC36, FailureFlags, failures);
        MORE(0xC40, u8, firingListed);
        MORE(0xC44, float, groundWreckTime);
        MORE(0xC36, u8, spinsDown);                                          // of a wreck
        MORE(0xC37, u8, spinsRight);
        MORE(0xC38, u8, spinsFlat);                                          // ?
        MORE(0xC3A, u8, hidesHits);                                          // ?
        MORE(0xC3C, float, deadSeconds);
        MORE(0xC50, Ref<void>, neighbours);
        MORE(0xC54, u32, loadout);
        MORE(0xC58, s32, roundsToDrop);
        MORE(0xC64, float, pitch);
        MORE(0xC68, float, roll);
        MORE(0xC6C, float, heading);                                         // rates: per second
        MORE(0xC70, float, headingRate);
        MORE(0xC74, float, pitchRate);
        MORE(0xC78, float, rollRate);
        MORE(0xC7C, float, climb);                                           // angle of the way it flies
        MORE(0xC80, float, climbRate);
        MORE(0xC84, float, climbBefore);
        MORE(0xC88, float, climbBeforeRate);
        MORE(0xC98, u8, engines);                                            // the list of engines starts here
        MORE(0xDEC, Ref<ActuatorSet>, actuators);
        MORE(0xDF0, u8, isSelected);                                         // ?
        MORE(0xDF4, Ref<TaskStack>, pilot);                                  // computer pilot
        MORE(0xDF8, s32, aiBayDoorState);
        MORE(0xDFC, u8, rammed);
        MORE(0xE00, Matrix, cockpitPose);
        MORE(0xE40, Matrix, cockpitInverse);
        MORE(0xE8C, float, commandTime);
        MORE(0xE90, u32, commandKind);
    };
    bool isFlying() const { return callVirtual<bool>(&controlMode, 14); }    // not on its wheels, not in the hangar
    s32 taskOf(int step) const;
};
AT(Plane, cls, 0x538); AT(Plane, state, 0x900); AT(Plane, flight, 0xAB0); AT(Plane, shares, 0xBCC); AT(Plane, pilot, 0xDF4);

void beginGroundRun(Plane* p);
void issueReleaseOrders(Squadron* s, const Plane* first);

inline float randomBetween(u32 stream, float low, float high) {
    return callFloat(::game::exe::fn::random::between, stream, {low, high});
}
inline float turnBetween(float to, float from) { return callFloat(::game::exe::fn::math::turnBetween, 0, {to, from}); }
inline void* flightSettings() { return call<void*>(::game::exe::fn::settings::tuning, 0); }
inline void* unitLock() { return at<Ref<void>>(call<void*>(::game::exe::fn::unitLife::unitsLock, 0), 4).get(); }
inline void refreshSearch(Plane* p) { callVirtual(&p->simulation, 3); }
inline float unitSpeed(const Unit* unit) { return callVirtualFloat(unit, 14); }
inline void startFall(Plane* p) { call(::game::exe::fn::planes::tearDown, &p->flight, {0}); }
inline void invalidatePose(Unit* unit) { call(::game::exe::fn::entity::forgetWorld, unit); }
inline Unit* carrierOf(const Unit* unit) { return call<Unit*>(::game::exe::fn::entity::ancestor, unit, {1}); }
inline void attachToElevator(Plane* p, bool attached) {
    call(::game::exe::fn::plane::setElevatorAttachment, p, {attached});
}
inline void syncElevatorPosition(Plane* p) { call(::game::exe::fn::planes::syncElevator, p); }
inline const Vec3* fromTouchdown(const void* site, Vec3& local, const Vec3& place) {
    return call<const Vec3*>(::game::exe::fn::planes::fromTouchdown, site, {&local, &place});
}

// ---- squadrons
constexpr s32 kMostPlanes = 7;                                               // words of the list as the game lays it out: five planes, the formation, the tightness
struct PlaneList {
    s32 count;
    Ref<Plane> items[kMostPlanes];
    const Ref<Plane>* begin() const { return items; }
    const Ref<Plane>* end() const { return items + std::clamp(count, 0, kMostPlanes); }
};
enum ReleaseMode : s32 { kReleaseAlone = 2 };                                // ?
struct Squadron : Unit {
    union {
        MORE(0x348, Ref<void>, director);
        MORE(0x35C, Ref<PlaneClass>, type);
        MORE(0x360, u8, keepEngineOn);
        MORE(0x361, u8, isLeaving);                                          // flies off the map
        MORE(0x370, s32, releaseMode);
        MORE(0x374, float, armedShare);                                      // share of the planes that can still drop something
        MORE(0x378, u8, leaderDropsToo);                                     // ?
        MORE(0x388, float, travelSpeedRoom);                                 // < 0: no speed was given
        MORE(0x38F, u8, travelSpeedIsFixed);
        MORE(0x390, float, releaseAllBelow);
        MORE(0x3A0, float, travelSpeed);
        MORE(0x3AC, u8, hasTravelSpeed);
        MORE(0x3B0, u8, isLanding);
        MORE(0x3B8, u8, leaderReturned);
        MORE(0x3BC, s32, readyWingmen);
        MORE(0x3C0, float, interval);
        MORE(0x3C4, float, untilCount);
        MORE(0x3C8, s32, fullCount);                                         // planes it began with
        MORE(0x3CC, PlaneList, planes);                                      // the first one leads
        MORE(0x3EC, u8, racksHaveChanged);
        MORE(0x404, Ref<Unit>, home);                                        // ship or airfield
        MORE(0x408, u8, isStowed);
    };
    // The exe reads the first place (+3D0) whatever the count says: with no plane it still holds the word left there.
    Plane* leader() const { return reinterpret_cast<Plane*>(static_cast<std::uintptr_t>(rosterOf(this).wordAt(0))); }
};
AT(Squadron, type, 0x35C); AT(Squadron, planes, 0x3CC); AT(Squadron, racksHaveChanged, 0x3EC);

// ---- the game

inline u32 ownedByGame(u32 offset) { return x32::m32(owners::game<u32>() + offset); }                // an object the game holds that has no type here yet
inline bool isGuest() { return owners::game<Ref<ai::Game>>().get() && owners::game<Ref<ai::Game>>().get()->sessionMode == 2; }                         // another machine decides
inline Unit* targetUnit(const ai::Target* target) {
    return call<Unit*>(::game::exe::fn::crew::orderedTarget, target);
}
inline float missionSeconds() { return global<float>(::game::exe::var::gameTime); }
inline u32 currentStep() { return global<u16>(::game::exe::var::pictureParity); }                               // 0 or 1: which half of the double fields is valid ?
inline bool isComputer(const Unit* unit, s32 player) { return call<bool>(::game::exe::fn::entity::isComputerPlayer, unit, {player}); }
struct NoVector { operator Vec3() const { return global<Vec3>(::game::exe::var::nowhere); } };   // the game's zero vector (F87574): the exe reads it each time
inline constexpr NoVector kNoVector{};

// ---- messages: what changes goes through them, so that a replay or another machine can follow. The receiver does the work
enum Receivers : s32 { kEverybody = 7, kHost = 2, kOthers = 5 };             // ?
struct Message {
    u32 table, isReliable;
    u8 unknown08[0x10];
    u16 unknown18;
    u8 unknown1A, unknown1B, unknown1C, unknown1D[3];
    union { u32 words[7]; u8 bytes[28]; float numbers[7]; };
    Message(u8 kind, u32 ofTable) {
        std::memset(words, 0, sizeof words);
        call(::game::exe::fn::message::construct, this, {kind});
        table = ofTable;
        isReliable = 1;
        unknown18 = 0;
        unknown1A = unknown1C = 0;
    }
};
AT(Message, words, 0x20);
inline void notifyOthers(const Unit* unit, const void* message) { call(::game::exe::fn::unit::sendToOthers, unit, {message, 0}); }
inline void routeMessage(const Unit* unit, const void* message, s32 to) { call(::game::exe::fn::message::sendToHost, unit, {message, to, 0}); }
inline void route(const Unit* unit, const Message& m, s32 to) { routeMessage(unit, &m, to); }
void sendFlightState(const Plane* p, s32 before, s32 next);
}  // namespace game::planes
