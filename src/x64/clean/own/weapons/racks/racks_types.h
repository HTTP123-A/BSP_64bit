// racks_types.h - guns that do not shoot: racks with bombs, torpedoes and rockets below planes, depth charge racks, catapults.
#pragma once
#include "../shots/shots_types.h"

namespace weapons::racks {
using namespace weapons::shots;
namespace calls {
using namespace weapons::guns::calls;
using namespace weapons::shots::calls;
// messages: every order goes through the session, also when he plays alone
constexpr u32 kBaseMessage = 0x75B430, kRouteMessage = 0x77C2A0, kBroadcast = 0x77C7B0;
constexpr u32 kReloadMessage = 0x6E3A60, kFireMessage = 0x6E47E0, kGunFireMessage = 0x6E3940, kPlaneAddedMessage = 0x6EB9C0, kTakeOffMessage = 0x6EBA90;
constexpr u32 kReloadRoundTable = 0xCF963C, kMakeRoundTable = 0xCF9650;
// guns
constexpr u32 kInitGun = 0x72D7E0, kGunCanFire = 0x729A80, kGunFires = 0x727E30, kGunHandlesMessage = 0x72D830, kStepGun = 0x72D130;
// racks
constexpr u32 kLoadoutOf = 0x9552E0, kHasRound = 0x6E3FE0, kLoadedClass = 0x6E4060, kStepRack = 0x6E56F0, kMakeRounds = 0x6E5D70, kBombClass = 0x472520;
constexpr u32 kEntityOfHandle = 0x521E30, kKill = 0x926D90, kNormalize = 0x42B260;
constexpr u32 kEnterWorld = 0x928560, kLeaveWorld = 0x928570, kAppendToList = 0x484540, kEraseFromList = 0x4837D0;
constexpr u32 kReloadSpeed = 0xE08178;
// catapults
constexpr u32 kLaunchHeading = 0x6ED000, kPlaneClass = 0x7B8A80, kCreateSquadron = 0x4F0AD0, kIntoWorld = 0x42D0D0;
constexpr u32 kMakeBag = 0x8F41A0, kAddInt = 0x8F3710, kAddFloat = 0x8F3770, kEndBag = 0x8F5410, kKeepBag = 0x922E20;
constexpr u32 kGameMode = 0x4BCA50, kSupportPoints = 0x946F00;
}  // namespace calls

enum SessionMode : s32 { kAlone = 0, kHost = 1, kGuest = 2 };
inline s32 sessionMode() { return global<s32>(global<u32>(calls::kGame) + 0x1FE4); }
inline bool decidesHere() { const s32 mode = sessionMode(); return mode == kAlone || mode == kHost; }
enum Receiver : s32 { kEverybody = 1, kTheHost = 2 };                     // ?
struct Message { u32 words[24]; };                                        // longer than the longest one
inline void route(void* to, u32 message, s32 receiver) { call(calls::kRouteMessage, to, {message, receiver, 0}); }

constexpr int kPlaces = 40;                                               // rounds on one rack, the saved games know no more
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
constexpr s32 kCatapultKind = 0x28;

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
