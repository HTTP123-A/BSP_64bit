// racks_types.h - guns that do not shoot: racks with bombs, torpedoes and rockets below planes, depth charge racks, catapults.
#pragma once
#include "../shots/shots_types.h"

namespace weapons::racks {
using namespace weapons::shots;
namespace calls {
using namespace weapons::guns::calls;
using namespace weapons::shots::calls;
// messages: every order goes through the session, also when he plays alone
constexpr u32 kBaseMessage = game::exe::fn::message::construct, kRouteMessage = game::exe::fn::message::sendToHost, kBroadcast = game::exe::fn::unit::sendToOthers;
constexpr u32 kReloadMessage = game::exe::fn::rack::reloadMessage, kFireMessage = game::exe::fn::rack::fireMessage, kGunFireMessage = game::exe::fn::rack::gunFireMessage, kPlaneAddedMessage = game::exe::fn::rack::planeAddedMessage, kTakeOffMessage = game::exe::fn::rack::takeOffMessage;
constexpr u32 kReloadRoundTable = game::exe::vtable::ReloadRoundMessage, kMakeRoundTable = game::exe::vtable::MakeRoundMessage;
// guns
constexpr u32 kInitGun = game::exe::fn::gun::init, kGunCanFire = game::exe::fn::gun::baseCanFire, kGunFires = game::exe::fn::gun::fires, kGunHandlesMessage = game::exe::fn::gun::handleMessage, kStepGun = game::exe::fn::gun::fixedStep;
// racks
constexpr u32 kLoadoutOf = game::exe::fn::rack::loadoutOf, kHasRound = game::exe::fn::rack::hasRound, kLoadedClass = game::exe::fn::rack::loadedClass, kStepRack = game::exe::fn::rack::step, kMakeRounds = game::exe::fn::rack::makeRounds, kBombClass = game::exe::fn::rack::bombClass;
constexpr u32 kEntityOfHandle = game::exe::fn::entity::ofHandle, kKill = game::exe::fn::entity::remove, kNormalize = game::exe::fn::math::normalize;
constexpr u32 kEnterWorld = game::exe::fn::entity::enterWorld, kLeaveWorld = game::exe::fn::entity::leaveWorld, kAppendToList = game::exe::fn::list::append, kEraseFromList = game::exe::fn::list::erase;
constexpr u32 kReloadSpeed = game::exe::var::reloadSpeed;
// catapults
constexpr u32 kLaunchHeading = game::exe::fn::launch::heading, kPlaneClass = game::exe::fn::plane::classOf, kCreateSquadron = game::exe::fn::squadron::create, kIntoWorld = game::exe::fn::entity::intoWorld;
constexpr u32 kMakeBag = game::exe::fn::bag::make, kAddInt = game::exe::fn::bag::addInt, kAddFloat = game::exe::fn::bag::addFloat, kEndBag = game::exe::fn::bag::end, kKeepBag = game::exe::fn::bag::keep;
constexpr u32 kGameMode = game::exe::fn::session::gameMode, kSupportPoints = game::exe::fn::mission::supportPoints;
}  // namespace calls

enum SessionMode : s32 { kAlone = 0, kHost = 1, kGuest = 2 };
inline s32 sessionMode() { return global<s32>(global<u32>(calls::kGame) + 0x1FE4); }
inline bool decidesHere() { const s32 mode = sessionMode(); return mode == kAlone || mode == kHost; }
enum Receiver : s32 { kEverybody = 1, kTheHost = 2 };                     // ?
struct Message { u32 words[24]; };                                        // longer than the longest one
inline void route(void* to, u32 message, s32 receiver) { call(calls::kRouteMessage, to, {message, receiver, 0}); }

constexpr int kPlaces = game::limits::kRoundsPerRack;                    // rounds on one rack
constexpr s32 kAnyOrdnance = 0x2A;
struct RackState {                                                        // of a Gun, behind its common part
    float unknown480;
    s32 ammo, fullAmmo;                                                   // not counting the rounds that hang there as objects
    float reloadTime, reloadLeft;
    float untilNextDrop;                                                  // below 0: nothing to drop
    u8 drops, unknown499;
    game::u16 bomb;                                                             // handle of the one that fell last
    u32 player;                                                           // ?
    Matrix start;
    Vec3 velocity, push;
    u8 hasTarget, unknown4F9[3];
    Vec3 target, target2;                                                 // ?
    // only racks for several rounds:
    Ref<Entity> rounds[kPlaces];
    float reloads[kPlaces];                                               // seconds, below 0: not loading
    u8 isOrdered[kPlaces];                                                // loaded, the object comes with the next message
    s32 hanging;                                                          // how many rounds
    float untilOrder;
    s32 rackAmmo;
};
static_assert(offsetof(RackState, target) == 0x4FC - 0x480 && offsetof(RackState, rounds) == 0x514 - 0x480 && offsetof(RackState, hanging) == 0x67C - 0x480);
inline RackState& stateOf(Gun* rack) { return *reinterpret_cast<RackState*>(reinterpret_cast<u8*>(rack) + 0x480); }

struct CatapultState {
    s32 stock, unknown484;
    u8 isOrdered, isAnnounced, unknown48A[2];
    float orderedYaw;
    s32 launchStep;                                                       // fixed step in which the launch began, -1 = none
    Watcher squadron;                                                     // the one that is on the catapult
    Angles rest, now, settled, wanted;
    float sledge, settledSledge, sledgeSpeed;
};
static_assert(offsetof(CatapultState, rest) == 0x4AC - 0x480 && offsetof(CatapultState, sledgeSpeed) == 0x4D4 - 0x480);
inline CatapultState& catapultOf(Gun* gun) { return *reinterpret_cast<CatapultState*>(reinterpret_cast<u8*>(gun) + 0x480); }
constexpr s32 kCatapultKind = kinds::kCatapult;

struct RackClass {                                                        // the fields of the gun class that racks and catapults use
    u8 unknown00[0x6C];
    s32 id;
    u8 unknown70[0x88 - 0x70];
    float yawSpeed, pitchSpeed;
    u8 unknown90[0xDC - 0x90];
    float launchPitch, reloadSeconds, sledgeStart;
};
FIELD_AT(RackClass, id, 0x6C); FIELD_AT(RackClass, launchPitch, 0xDC);
inline const RackClass* classOf(const Gun* gun) { return reinterpret_cast<const RackClass*>(gun->cls.get()); }
inline Gun* gunOfStep(void* step) { return reinterpret_cast<Gun*>(static_cast<u8*>(step) - 0x310); }                                  // the fixed steps call with the address of that part
}  // namespace weapons::racks
