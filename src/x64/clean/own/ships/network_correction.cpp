// network_correction.cpp - in a game over the network another machine moves some of the ships and only now and then tells where they are. Here such a ship is led
// back to where it is over there: not by a jump but by a little more or less speed and turn, so that the player sees no jerk.
#include "../physics/physics_types.h"
#include "../exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cmath>

namespace game {
namespace {
using physics::Body;
constexpr float kStep = 0.05f;                                             // seconds, one step of the simulation
constexpr float kShareOfWay = 0.8f, kShareOfTurn = 0.5f;                   // of the gap, taken back per second

struct OnMap { float x, z; };                                              // metres, or metres per second; the height is left to the water
struct UnitController {
    u8 unknown00[0x2C];
    Ref<Body> body;
    u8 unknown30[0x10];
    // the ship as the other machine told it; between two messages guessed on from step to step
    OnMap toldSpeed, toldPlace;
    float toldHeading, toldSpin;                                           // radians, radians per second
    OnMap correction;                                                      // what was added to the speed here; a message brings a pair of its own (?)
    u8 isTold, unknown61[3];                                               // 0: no message yet, the ship is moved by this machine alone
};
static_assert(offsetof(UnitController, body) == 0x2C && offsetof(UnitController, toldSpeed) == 0x40 && offsetof(UnitController, correction) == 0x58 && sizeof(UnitController) == 0x64);

// sum and difference of angles, brought back to -pi ... pi
float turnedBy(float angle, float turn) { return callFloatVia(k3_00438AA0, exe::fn::math::addWrappedAngle, 0, {angle, turn}); }
float turnBetween(float to, float from) { return callFloatVia(k3_00438B10, exe::fn::math::turnBetween, 0, {to, from}); }
// these also wake the body if it sleeps
void setSpeed(Body* body, const Vec3& speed) { callVia(k3_00C37E50, exe::fn::physics::setSpeed, body, {&speed}); }
void setSpin(Body* body, const Vec3& spin) { callVia(k3_00C37E20, exe::fn::physics::setSpin, body, {&spin}); }

// 92E5B0, every step and at once when a message has come (92F2E0). Compared is not where both ships are but where they will be in one second if they go on like this:
// a ship that is behind but faster needs no push
void followOtherMachine(UnitController* self, u8 isNewMessage) {
    if (!self->isTold) return;
    Body* const body = self->body.get();
    const physics::Motion& motion = *body->motion.get();
    const Vec3 &place = body->pose.place, &front = body->pose.turn.front;
    OnMap ownSpeed{motion.speed.x, motion.speed.z};
    const float heading = static_cast<float>(std::atan2(double{front.x}, double{front.z}));
    if (isNewMessage) {                                                    // the push of the last correction is not the ship's own speed
        ownSpeed = {ownSpeed.x - self->correction.x, ownSpeed.z - self->correction.z};
    } else {
        self->toldPlace = {self->toldPlace.x + self->toldSpeed.x * kStep, self->toldPlace.z + self->toldSpeed.z * kStep};
        self->toldHeading = turnedBy(self->toldHeading, self->toldSpin * kStep);
    }
    const OnMap here{place.x + ownSpeed.x, place.z + ownSpeed.z}, there{self->toldPlace.x + self->toldSpeed.x, self->toldPlace.z + self->toldSpeed.z};
    const float headingHere = turnedBy(heading, motion.spin.y), headingThere = turnedBy(self->toldHeading, self->toldSpin);

    self->correction = {(there.x - here.x) * kShareOfWay, (there.z - here.z) * kShareOfWay};
    setSpeed(body, motion.speed + Vec3{self->correction.x, 0.0f, self->correction.z});
    const float turn = turnBetween(headingThere, headingHere) * kShareOfTurn;
    setSpin(body, {motion.spin.x, turnedBy(motion.spin.y, turn), motion.spin.z});          // the exe brings the spin to -pi ... pi as well, like an angle
}
}  // namespace

static x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_UnitController_ApplyNetworkCorrection), "ship_network_correction", "follow_other_machine", GAME_MEMBER(followOtherMachine)},
};
extern "C" const x32::Fn k3a_0092E5B0 = GAME_MEMBER(followOtherMachine); extern "C" void k3_0092E5B0(x32::Cpu& c) { k3a_0092E5B0(c); }   // K3 direct target
static const bool installed = install(rows);
}  // namespace game
