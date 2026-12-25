// bot_attack_run_ticks.cpp - one tick of a fighter's attack run, in a dogfight and in a strafing run. Both: the bearing to
// the aim point, now and then a new bank from the near-field avoidance probe, the turn toward the bearing; then the height
// command of each, and the pilot's controls.
#include "ai_calls.h"
#include "units.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/planes/pilot_turn.h"
#include <algorithm>

namespace ai_bot_attack_run_ticks {
namespace {
using namespace ::game;
using namespace ::game::ai;

struct Steering { u8 unknown000[0x278]; float throttle; u8 throttleSet; u8 unknown27D[0x2B]; float brake; u8 brakeSet; u8 unknown2AD[0x13];
                  float heading; u8 unknown2C4[8]; s32 headingMode; u8 unknown2D0[8]; u32 word2D8; };
static_assert(offsetof(Steering, throttle) == 0x278 && offsetof(Steering, throttleSet) == 0x27C && offsetof(Steering, brake) == 0x2A8);
static_assert(offsetof(Steering, brakeSet) == 0x2AC && offsetof(Steering, heading) == 0x2C0 && offsetof(Steering, headingMode) == 0x2CC);
static_assert(offsetof(Steering, word2D8) == 0x2D8);
struct Flight { u8 unknown000[0x394]; float pitchLimit; };
static_assert(offsetof(Flight, pitchLimit) == 0x394);
struct Controls { u8 unknown00[0x40]; float gain; };
static_assert(offsetof(Controls, gain) == 0x40);
struct Pilot {
    u32 table; Ref<Unit> plane; u8 unknown08[4]; Ref<Flight> flight; u8 unknown10[8]; Ref<Steering> steering; Ref<Controls> controls;
    u8 unknown20[0x18]; float cruise38; u8 unknown3C[4]; float cruise40; u8 unknown44[0x94]; float speed; float unknownDC; float unknownE0;
};
static_assert(offsetof(Pilot, flight) == 0xC && offsetof(Pilot, steering) == 0x18 && offsetof(Pilot, controls) == 0x1C);
static_assert(offsetof(Pilot, cruise38) == 0x38 && offsetof(Pilot, cruise40) == 0x40);
static_assert(offsetof(Pilot, speed) == 0xD8 && offsetof(Pilot, unknownDC) == 0xDC && offsetof(Pilot, unknownE0) == 0xE0);
struct AttackRun { u32 table; Ref<Pilot> pilot; u8 unknown08[0x10]; float probePeriod; float probeTimer; float bank; };
static_assert(offsetof(AttackRun, probePeriod) == 0x18 && offsetof(AttackRun, probeTimer) == 0x1C && offsetof(AttackRun, bank) == 0x20);
struct Tuning { u8 unknown000[0x210]; float ceiling; u8 unknown214[0x444]; float strafeSpeed; u8 unknown65C[0x14]; float controlGain; };
static_assert(offsetof(Tuning, ceiling) == 0x210 && offsetof(Tuning, strafeSpeed) == 0x658 && offsetof(Tuning, controlGain) == 0x670);

constexpr int kAimPoint = 0;                                    // table slot of the pilot: the aim point, written to the place given
// the exe's double constants (floats widened where it keeps them so)
constexpr double kQuarterTurn = 1.5707963705062866, kFullTurn = 6.2831854820251465, kFullBankTurn = 0.5235987901687622;
constexpr double kSpeedCap = 2000.0, kUnderCeiling = 100.0, kLowestDrop = 50.0;
constexpr double kStrafeHeightShare = 0.8999999761581421, kHighestDrop = 400.0;
constexpr u32 kFrameBytes = 72;                                 // sub esp,38h + ebx, ebp, esi, edi

// x87 CRT helper (_CIatan2): st(1) = y, st(0) = x, the result in st(0)
float crtAtan2(float y, float x) {
    Cpu& c = cpu();
    c.top = (c.top - 1) & 7;
    c.st[c.top & 7] = y;
    c.top = (c.top - 1) & 7;
    c.st[c.top & 7] = x;
    return callFloat(::game::exe::fn::libcrt::atan2, 0);
}

// the exe's locals the callees see; both ticks keep them at the same places (sub esp,38h + ebx, ebp, esi, edi)
struct Frame {
    float& work;                                                // dt's argument slot: carries the last results, too
    Vec3& aim;
    Vec3& probeOut;
    float* probeRanges;
    Vec3& noOffset;
    explicit Frame(u32 entry)
        : work(frameWord<float>(entry, 4)), aim(frameWord<Vec3>(entry, -12)), probeOut(frameWord<Vec3>(entry, -24)),
          probeRanges(&frameWord<float>(entry, -36)), noOffset(frameWord<Vec3>(entry, -48)) {}
};

// the bearing to the aim point (0 = north, clockwise), a new bank when the probe timer ran out, the heading command
void steerToAim(AttackRun* self, float dt, Frame& f) {
    Pilot* pilot = self->pilot.get();
    Unit* plane = pilot->plane.get();
    positionOf(plane);
    const Vec3* point = callVirtual<const Vec3*>(pilot, kAimPoint, {&f.aim});
    const float dz = point->z - plane->place.z;
    const float dx = point->x - plane->place.x;
    float bearing = crtAtan2(dz, dx);
    bearing = static_cast<float>(kQuarterTurn - bearing);
    if (0.0f > bearing) bearing = static_cast<float>(bearing + kFullTurn);

    const float timer = self->probeTimer;
    if (!(dt >= timer)) {                                       // jb: also when unordered
        self->probeTimer = static_cast<float>(double(timer) - dt);
    } else {
        f.probeRanges[0] = 100.0f;
        f.probeRanges[1] = 60.0f;
        f.probeRanges[2] = 120.0f;
        f.noOffset = {0.0f, 0.0f, 0.0f};
        self->probeTimer = static_cast<float>(double(self->probePeriod) - dt + timer);
        call(::game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, pilot->flight, {pilot->plane, f.probeRanges, &f.aim, &f.probeOut, &f.noOffset, 0});
        f.work = static_cast<float>(-double(f.aim.x) * f.probeOut.y * f.probeOut.z);
        self->bank = static_cast<float>(f.work * kFullBankTurn);
    }
    f.work = callFloat(::game::exe::fn::math::addWrappedAngle, 0, {bearing, self->bank});
    Steering* steering = pilot->steering.get();
    steering->heading = f.work;
    steering->headingMode = 2;
}

// full throttle, no brake, the control gain of the settings, and the direction from the commanded heading and pitch
void finishControls(AttackRun* self) {
    Steering* steering = self->pilot.get()->steering.get();
    steering->throttle = 0.98f;
    steering->throttleSet = 1;
    steering->brake = 0.0f;
    steering->brakeSet = 1;
    steering->word2D8 = 0;
    const Tuning* tuning = call<const Tuning*>(::game::exe::fn::settings::tuning, 0);
    self->pilot.get()->controls.get()->gain = x87Copy(tuning->controlGain);
    Steering* const command = self->pilot.get()->steering.get();
    Controls* const controls = self->pilot.get()->controls.get();
    const float pitchTarget = callFloat(::game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, command);
    // the exe pushes the pitch target as the second argument of the last call before it asks for the heading (no arguments);
    // the heading call may use that slot, so the word is read back from it
    float heading = 0.0f, pitch = 0.0f;
    {
        ExeFrame pending(4);
        float& slot = *x32::gp<float>(cpu().esp);
        slot = pitchTarget;
        heading = callFloat(::game::exe::fn::ai::BSP_BotTask_CommandedHeading, command);
        pitch = slot;
    }
    call(::game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, controls, {heading, pitch});
}

// 9A71E0
// dogfight: the pitch from the height below the pilot's ceiling less 100 m (at least 50) over the speed (at most 2000). The exe had 1400 here, 100 under
// the one ceiling of its settings (1500); the settings hold the ceiling of this fight now (planes/ceilings.cpp), so a fighter climbs to a high bomber
void dogfightTick(AttackRun* self, float dt) {
    Frame f(cpu().esp);
    ExeFrame frame(kFrameBytes);
    steerToAim(self, dt, f);
    Pilot* pilot = self->pilot.get();
    f.work = pilot->speed;
    const float speed = f.work > kSpeedCap ? 2000.0f : f.work;
    const float height = positionOf(pilot->plane.get()).y;
    const Tuning* tuning = call<const Tuning*>(::game::exe::fn::settings::tuning, 0);
    f.work = static_cast<float>(double(tuning->ceiling) - kUnderCeiling - height);
    if (kLowestDrop > f.work) f.work = 50.0f;
    f.work = f.work / speed;
    const float pitch = callFloat(::game::exe::fn::math::rampThroughTwo, 0, {0.1f, 0.35f, 0.4f, 1.0f, f.work});
    call(::game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, &self->pilot, {std::max(pilot->flight.get()->pitchLimit, ceilings::turn.fightHeight), pitch});
    finishControls(self);
    self->pilot.get()->unknownDC = 1.0f;
    self->pilot.get()->unknownE0 = 0.1f;
}

// 9CADB0
// strafing: the cruise height from the drop below 90 % of the ceiling of the settings (0 .. 400) over the distance to the aim
// (at most the strafing speed of the settings)
void strafeTick(AttackRun* self, float dt) {
    Frame f(cpu().esp);
    ExeFrame frame(kFrameBytes);
    steerToAim(self, dt, f);
    const float distance = callFloat(::game::exe::fn::other::BSP_BotApproachStrafe_HorizontalDistanceToAim, self->pilot);
    const Tuning* tuning = call<const Tuning*>(::game::exe::fn::settings::tuning, 0);
    Unit* plane = self->pilot.get()->plane.get();
    const float height = positionOf(plane).y;
    f.work = static_cast<float>(double(tuning->ceiling) * kStrafeHeightShare - height);
    if (0.0f > f.work) f.work = 0.0f;
    else if (f.work > kHighestDrop) f.work = 400.0f;
    const float most = call<const Tuning*>(::game::exe::fn::settings::tuning, 0)->strafeSpeed;
    const float over = most > distance ? distance : most;
    f.work = f.work / over;
    const float climb = callFloat(::game::exe::fn::math::rampThroughTwo, 0, {0.1f, 0.3f, 0.5f, 1.0f, f.work});
    const Pilot* pilot = self->pilot.get();
    call(::game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, &self->pilot, {pilot->cruise40, pilot->cruise38, distance, climb});
    finishControls(self);
}

x32::Rep rows[] = {
    {0x9A71E0, "ai_bot_attack_run_ticks", "dogfightTick", GAME_MEMBER(dogfightTick)},
    {EXE_ROW(fn::ai::BotStateStrafeAttackRun_Tick), "ai_bot_attack_run_ticks", "strafeTick", GAME_MEMBER(strafeTick)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_bot_attack_run_ticks
