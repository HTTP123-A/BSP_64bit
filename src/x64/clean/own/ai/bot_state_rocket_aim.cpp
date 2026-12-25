// bot_state_rocket_aim.cpp - one tick of a plane's rocket attack: the heading to the aim point, the pitch from its height
// above the flat distance, the lead time to the aim point, and when the timer ran out and the aim point is close enough the
// rocket is told its target and released. Then the controls are set from the heading and the pitch.
#include "own/exe/addresses.h"
#include "own/shared/game.h"
#include "own/shared/working_precision.h"
#include "own/shared/attack_trace.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/shared/crt_x87.h"

namespace ai_bot_state_rocket_aim {
namespace {
using namespace ::game;

struct Steering { u8 unknown000[0x2B0]; u8 flag2B0; u8 unknown2B1[3]; float word2B4; u8 unknown2B8[4]; float elevation; u8 unknown2C0[0x10]; u32 word2D0; u8 unknown2D4[4]; u32 word2D8; };
static_assert(offsetof(Steering, flag2B0) == 0x2B0 && offsetof(Steering, word2B4) == 0x2B4 && offsetof(Steering, elevation) == 0x2BC);
static_assert(offsetof(Steering, word2D0) == 0x2D0 && offsetof(Steering, word2D8) == 0x2D8);
struct Controls { u8 unknown00[0x40]; float gain; };
static_assert(offsetof(Controls, gain) == 0x40);
struct Settings { u8 unknown000[0x108]; float homingTurnRate /* radians a second the rocket may turn toward its target: StrikeHomingAngle of robots.lua */; float timerScale; float releaseRatio; };
static_assert(offsetof(Settings, homingTurnRate) == 0x108 && offsetof(Settings, timerScale) == 0x10C && offsetof(Settings, releaseRatio) == 0x110);
struct Plane {
    u8 unknown00[0xC8]; u8 worldFresh; u8 unknownC9[3]; u8 worldMatrix; u8 unknownCD[0x2F]; Vec3 place; u8 unknown108[4];
    u8 inverseFresh; u8 unknown10D[3]; u8 inverseMatrix;
};
static_assert(offsetof(Plane, worldFresh) == 0xC8 && offsetof(Plane, worldMatrix) == 0xCC && offsetof(Plane, place) == 0xFC);
static_assert(offsetof(Plane, inverseFresh) == 0x10C && offsetof(Plane, inverseMatrix) == 0x110);
struct Pilot {
    u32 table; Ref<Plane> plane; u8 unknown08[0xC]; Ref<Settings> settings; Ref<Steering> steering; Ref<Controls> controls;
    u8 unknown20[0x18]; float farthestLead; float nearestLead; u8 unknown40[8]; float word48; u8 unknown4C[0x24]; u32 target;
    u8 unknown74[0x60]; Ref<void> rocket;
};
static_assert(offsetof(Pilot, settings) == 0x14 && offsetof(Pilot, steering) == 0x18 && offsetof(Pilot, controls) == 0x1C);
static_assert(offsetof(Pilot, farthestLead) == 0x38 && offsetof(Pilot, nearestLead) == 0x3C && offsetof(Pilot, word48) == 0x48);
static_assert(offsetof(Pilot, target) == 0x70 && offsetof(Pilot, rocket) == 0xD4);
struct RocketAim { u8 unknown00[4]; Ref<Pilot> pilot; u8 unknown08[0x10]; float timer; u8 rocketMissing; u8 leadTooShort; };
static_assert(offsetof(RocketAim, pilot) == 4 && offsetof(RocketAim, timer) == 0x18 && offsetof(RocketAim, rocketMissing) == 0x1C);

constexpr int kAimPoint = 0;                                    // table slot of the pilot: the aim point, written to the place given
constexpr double kTinyLengthSquared = 1e-10, kLeadPerMetre = 0.75;
constexpr u32 kRocketHomingPart = 1128;                         // where the rocket keeps its homing target (+468h)
constexpr u32 kFrameBytes = 52;                                 // sub esp,36 + ebx, ebp, esi, edi
constexpr s32 kRelativeAt = -24, kAimAt = -12, kDtSlot = 4;

float rounded(double v) { return static_cast<float>(v); }
float lengthOf(float squared) { return double(squared) > kTinyLengthSquared ? crtSqrt(squared) : 0.0f; }

// 7B5430
void tick(RocketAim* self, float dt) {
    const WorkingPrecision kept;                                // the squares, their sums and the ratio as the thread's x87 rounds them
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    Vec3& aim = frameWord<Vec3>(entry, kAimAt);
    Vec3& relative = frameWord<Vec3>(entry, kRelativeAt);       // the aim point first relative to the plane, then in its own space
    float& work = frameWord<float>(entry, kDtSlot);             // dt's argument slot: the exe reuses it
    Pilot* pilot = self->pilot.get();
    Steering* steering = pilot->steering.get();
    steering->word2B4 = x87Copy(pilot->word48);
    steering->flag2B0 = 0;
    steering->word2D8 = 1;
    callVirtual(pilot, kAimPoint, {&aim});
    call(::game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, &self->pilot, {&aim});

    Plane* plane = self->pilot.get()->plane.get();
    if (plane->worldFresh == 0) call(::game::exe::fn::entity::refreshWorld, plane);
    callVirtual(self->pilot.get(), kAimPoint, {&aim});
    relative.x = rounded(double(aim.x) - plane->place.x);
    relative.y = rounded(double(aim.y) - plane->place.y);
    relative.z = rounded(double(aim.z) - plane->place.z);
    const float flatSquared = rounded(kept(kept(double(relative.x) * relative.x) + kept(double(relative.z) * relative.z)));
    const float flatDistance = lengthOf(flatSquared);
    const float pitch = crtAtan2(relative.y, flatDistance);
    steering = self->pilot.get()->steering.get();
    steering->word2D0 = 1;
    steering->elevation = x87Copy(x87Copy(pitch));

    plane = self->pilot.get()->plane.get();
    if (plane->inverseFresh == 0) {
        call(::game::exe::fn::entity::refreshWorld, plane);
        plane->inverseFresh = 1;
        callRegisters(::game::exe::fn::math::invertAffine, &plane->inverseMatrix, &plane->worldMatrix);
    }
    callVirtual(self->pilot.get(), kAimPoint, {&aim});
    call(::game::exe::fn::ship::showImpact, &aim, {&relative, &plane->inverseMatrix});
    aim = relative;
    const float distanceSquared = rounded(kept(kept(kept(double(relative.x) * relative.x) + kept(double(relative.y) * relative.y)) + kept(double(relative.z) * relative.z)));
    const float distance = lengthOf(distanceSquared);
    const float scaled = rounded(double(distance) * kLeadPerMetre);
    const float lead = scaled > relative.z ? scaled : relative.z;
    call(::game::exe::fn::render::BSP_BotApproachRocket_SetLeadFromFlightTime, self->pilot.get(), {lead});

    pilot = self->pilot.get();
    const bool rocketMissing = pilot->rocket.address == 0;
    self->rocketMissing = rocketMissing;
    const bool leadTooShort = 0.0f > relative.z || pilot->nearestLead > lead;
    self->leadTooShort = leadTooShort;
    work = rounded(double(self->timer) - work);
    self->timer = work;
    if (0.0f > work && pilot->farthestLead > lead && !rocketMissing && !leadTooShort) {
        aim.z = 0.0f;
        const double ratio = kept(double(callFloat(::game::exe::fn::math::length, &aim)) / lead);
        Settings* settings = pilot->settings.get();
        if (attack_trace::listener) attack_trace::listener->event(pilot->plane.address,
            "event=gate gate=rocket_aim timer18=%.9g lead=%.9g near=%.9g far=%.9g ratio=%.9g limit=%.9g homingTurnRate=%.9g timerScale=%.9g test.timer=1 test.far=1 test.rocket=1 test.forward=1 test.near=1 test.ratio=%d",
            work, lead, pilot->nearestLead, pilot->farthestLead, ratio, settings->releaseRatio, settings->homingTurnRate, settings->timerScale, settings->releaseRatio > ratio);
        if (settings->releaseRatio > ratio) {
            const u32 rocket = pilot->rocket.address;
            const u32 target = pilot->target;
            *reinterpret_cast<u32*>(&work) = rocket;
            const u32 offset = call(::game::exe::fn::weapons::BSP_BotApproachRocket_GetBodyAimOffset, pilot, {&aim});
            call(::game::exe::fn::weapons::BSP_Rocket_SetHomingTarget, *reinterpret_cast<u32*>(&work) + kRocketHomingPart, {target, offset, settings->homingTurnRate});
            call(::game::exe::fn::planes::releaseOrdnance, self->pilot.get()->plane.get());
            settings = self->pilot.get()->settings.get();
            const float jitter = callFloat(::game::exe::fn::random::between, 1, {global<float>(::game::exe::var::rdata::rdata_CE74F8), global<float>(::game::exe::var::rdata::rdata_CE3814)});
            self->timer = rounded(double(jitter) * settings->timerScale);
        }
    } else if (attack_trace::listener) {
        attack_trace::listener->event(pilot->plane.address,
            "event=gate gate=rocket_aim timer18=%.9g lead=%.9g near=%.9g far=%.9g forward=%.9g test.timer=%d test.far=%d test.rocket=%d test.forward=%d test.near=%d",
            work, lead, pilot->nearestLead, pilot->farthestLead, relative.z, 0.0f > work, pilot->farthestLead > lead,
            !rocketMissing, !(0.0f > relative.z), !(pilot->nearestLead > lead));
    }

    pilot = self->pilot.get();
    pilot->controls.get()->gain = 0.0f;
    Steering* const command = pilot->steering.get();
    Controls* const controls = pilot->controls.get();
    const float heading = callFloat(::game::exe::fn::ai::BSP_BotTask_CommandedHeading, command);
    call(::game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, controls, {heading, pitch});
}

x32::Rep rows[] = {
    {0x7B5430, "ai_bot_state_rocket_aim", "tick", GAME_MEMBER(tick)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_bot_state_rocket_aim
