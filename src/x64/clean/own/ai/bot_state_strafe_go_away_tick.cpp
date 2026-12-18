// bot_state_strafe_go_away_tick.cpp - a bot flies away after a strafing run (9CBB30). Two timers make it change its bank and its pitch
// now and then; the steering is held at full throttle without brake; every check period it tells whether the aim is still near.
// Now and then (not in some plane kinds, and only after the pilot's own wait) it starts a manoeuvre: a flick-flak until it is a
// share of the aim distance away, or a tight turn until the aim is off its nose.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/hot_node.h"

namespace ai_bot_state_strafe_go_away_tick {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace rdata = ::game::exe::var::rdata;

struct Steering {
    u8 unknown000[0x278]; float throttle; u8 throttleSet;                // 278, 27C
    u8 unknown27D[0x2B]; float brake; u8 brakeSet;                        // 2A8, 2AC
    u8 unknown2AD[0xF]; float pitch;                                      // 2BC
    u8 unknown2C0[4]; float heading;                                      // 2C4
    u8 unknown2C8[4]; s32 headingMode; s32 pitchMode;                     // 2CC, 2D0
    u8 unknown2D4[4]; u32 word2D8;                                        // 2D8
};
static_assert(offsetof(Steering, throttle) == 0x278 && offsetof(Steering, throttleSet) == 0x27C && offsetof(Steering, brake) == 0x2A8);
static_assert(offsetof(Steering, brakeSet) == 0x2AC && offsetof(Steering, pitch) == 0x2BC && offsetof(Steering, heading) == 0x2C4);
static_assert(offsetof(Steering, headingMode) == 0x2CC && offsetof(Steering, pitchMode) == 0x2D0 && offsetof(Steering, word2D8) == 0x2D8);
struct Controls { u8 unknown00[0x40]; float gain; };                      // 40
static_assert(offsetof(Controls, gain) == 0x40);
struct Unit;                                                              // the plane; virtual slot 23: is of a kind
struct Tasks;                                                             // the pilot's task list
struct Pilot {                                                            // virtual slot 0: the aim point, written to the place given
    u32 table; Ref<Unit> plane; u8 unknown08[8]; Ref<Tasks> tasks;        // 4, 10
    u8 unknown14[4]; Ref<Steering> steering; Ref<Controls> controls;      // 18, 1C
    u8 unknown20[0x14]; float aimDistance;                                // 34
    u8 unknown38[0xC]; float manoeuvreWait;                               // 44 seconds before the next manoeuvre
};
static_assert(offsetof(Pilot, plane) == 4 && offsetof(Pilot, tasks) == 0x10 && offsetof(Pilot, steering) == 0x18);
static_assert(offsetof(Pilot, controls) == 0x1C && offsetof(Pilot, aimDistance) == 0x34 && offsetof(Pilot, manoeuvreWait) == 0x44);
struct Tuning { u8 unknown000[0x674]; float controlGain; };               // 674
static_assert(offsetof(Tuning, controlGain) == 0x674);

struct GoAway {
    u32 table; Ref<Pilot> pilot; u8 unknown08[0x10];
    float flickChance;                                                    // 18 a flick-flak when a random share is below it
    float heading, pitch;                                                 // 1C, 20 what the steering is given
    u8 aimNear; u8 unknown25[3];                                          // 24
    float bankLow, bankHigh, bankTimer;                                   // 28, 2C, 30
    float pitchLow, pitchHigh, pitchTimer;                                // 34, 38, 3C
    float checkPeriod, checkTimer;                                        // 40, 44
};
static_assert(offsetof(GoAway, pilot) == 4 && offsetof(GoAway, flickChance) == 0x18 && offsetof(GoAway, heading) == 0x1C);
static_assert(offsetof(GoAway, pitch) == 0x20 && offsetof(GoAway, aimNear) == 0x24 && offsetof(GoAway, bankLow) == 0x28);
static_assert(offsetof(GoAway, bankTimer) == 0x30 && offsetof(GoAway, pitchLow) == 0x34 && offsetof(GoAway, pitchTimer) == 0x3C);
static_assert(offsetof(GoAway, checkPeriod) == 0x40 && offsetof(GoAway, checkTimer) == 0x44);

// ---- the exe's frame, from its esp between calls (entry - 44) up to the return address; the argument slot above it is used as a
// scratch word. A Vec3 by value for the turn condition lies just below.
struct ExceptionRecord { u32 next; u32 handler; s32 state; };
struct Frame {
    u32 savedEdi, savedEsi, savedEbx;
    union { float roll; u32 made; };                                      // a random share, then the condition made
    u32 pointAt;                                                          // the address of the Vec3 by value, kept by the exe
    Vec3 aim;                                                             // the aim point for the distance condition
    ExceptionRecord record;
};
static_assert(offsetof(Frame, made) == 12 && offsetof(Frame, aim) == 20 && offsetof(Frame, record) == 32 && sizeof(Frame) == 44);
constexpr u32 kFrameBytes = 44;
constexpr s32 kFrameAt = -44, kArgumentSlot = 4;
constexpr u32 kVec3Bytes = 12;
constexpr s32 kNoState = -1;
constexpr int kAimPointSlot = 0, kIsKindSlot = 23;
constexpr u32 kKindNoFlick = 16, kKindNoFlick2 = 22;                      // ? plane kinds that make no manoeuvre here
constexpr u32 kDistanceConditionBytes = 44, kOffNoseConditionBytes = 40;
constexpr u32 kPrecisionBits = 768;                                      // the precision field of the x87 control word; 0 = 24 bits

// every x87 result rounded as the exe's control word says: 24 bits or 53 bits
struct X87 {
    bool bits24;
    double operator()(double x) const { return bits24 ? hot::roundTo24Bits(x) : x; }
};
float rounded(double v) { return static_cast<float>(v); }
float fl(u32 address) { return global<float>(address); }
// a random number between low and high, as the callee leaves it on the x87 (not rounded)
double randomBetween(float low, float high) {
    Cpu& c = cpu();
    call(fn::random::between, 1, {low, high});
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return result;
}
double callRaw(u32 function, Word self) {
    Cpu& c = cpu();
    call(function, self);
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return result;
}

// a timer runs down by seconds; at its end it starts again with a random time between low and high (what is left added) and
// the plan is made anew. The answer: the seconds as the exe holds them afterwards (read again from the argument slot)
float runTimer(const X87& r, GoAway* self, float& timer, const float& low, const float& high, u32 replan, Frame& f, float seconds,
               u32 entry) {
    f.roll = rounded(r(double(timer) - seconds));
    timer = f.roll;
    if (!(0.0 > f.roll)) return seconds;
    const double next = randomBetween(x87Copy(low), x87Copy(high));
    timer = rounded(r(next + timer));
    call(replan, self);
    return frameWord<float>(entry, kArgumentSlot);
}

// the steering flies straight on at full throttle, without brake, at the heading and pitch of the plan
void holdSteering(GoAway* self) {
    Steering* steering = self->pilot->steering.get();
    steering->heading = self->heading;
    steering->headingMode = 1;
    steering = self->pilot->steering.get();
    steering->pitch = self->pitch;
    steering->pitchMode = 1;
    steering = self->pilot->steering.get();
    steering->throttle = fl(rdata::rdata_D7A24C);                         // 1
    steering->throttleSet = 1;
    steering->brake = 0.0f;
    steering->brakeSet = 1;
    steering->word2D8 = 0;
}

// every check period: is the aim nearer (horizontally) than the pilot's aim distance?
void checkAim(const X87& r, GoAway* self, float seconds, float& slot) {
    slot = x87Copy(self->checkTimer);
    const double timer = slot;
    if (!(seconds >= timer)) {                                             // also when one is not a number
        self->checkTimer = rounded(r(timer - seconds));
        return;
    }
    self->checkTimer = rounded(r(timer + r(double(self->checkPeriod) - seconds)));
    slot = x87Copy(self->pilot->aimDistance);
    const double distance = callRaw(fn::other::BSP_BotApproachStrafe_HorizontalDistanceToAim, self->pilot);
    self->aimNear = distance > double(slot) ? 1 : 0;
}

// a flick-flak until the plane is 0.5 .. 0.7 times the aim distance away from the aim point
u32 flickFlak(const X87& r, GoAway* self, Frame& f, float& slot) {
    const double share = randomBetween(fl(rdata::rdata_CE3800), fl(rdata::rdata_CE3E18));
    slot = rounded(r(share * double(slot)));
    f.made = call(fn::crt::newMemory, 0, {kDistanceConditionBytes});
    f.record.state = 0;
    u32 condition = 0;
    if (f.made != 0) {
        Pilot* pilot = self->pilot.get();
        call(x32::m32(pilot->table), pilot, {&f.aim});
        condition = call(fn::other::BSP_BotCondition_PointDistance_Construct, f.made, {self->pilot->plane, &f.aim, x87Copy(slot)});
    }
    f.record.state = kNoState;
    return callRegisters(fn::weapons::BSP_BotTask_MakeFlikFlak, self->pilot->tasks, condition);
}

// a tight turn until the aim point is off the plane's nose; the turn's side word: the slot's word with its low byte 1 when a
// random share is below one half
u32 tightTurn(GoAway* self, Frame& f, u32 entry) {
    const double share = randomBetween(0.0f, 1.0f);
    u8& side = *x32::gp<u8>(entry + static_cast<u32>(kArgumentSlot));
    side = 1;
    if (!(double(fl(rdata::rdata_CE3800)) > share)) side = 0;
    f.made = call(fn::crt::newMemory, 0, {kOffNoseConditionBytes});
    f.record.state = 1;
    u32 condition = 0;
    if (f.made != 0) {
        Cpu& c = cpu();
        const u32 base = c.esp;
        c.esp = base - kVec3Bytes;                                         // the aim point is made in place as an argument
        f.pointAt = c.esp;
        Pilot* pilot = self->pilot.get();
        call(x32::m32(pilot->table), pilot, {c.esp});
        condition = call(fn::other::BSP_BotCondition_PointOffNose_Construct, f.made, {self->pilot->plane});
        c.esp = base;                                                     // the constructor took the point
    }
    f.record.state = kNoState;
    return callRegisters(fn::ai::BSP_BotTask_MakeTightTurn, self->pilot->tasks, condition, {frameWord<u32>(entry, kArgumentSlot)});
}

// a manoeuvre now and then: not for some plane kinds, only when the pilot's wait is below 1 second; a flick-flak when a random
// share is below the chance, else a tight turn. A task made waits 25 seconds before the next and goes first in the list
void maybeManoeuvre(const X87& r, GoAway* self, Frame& f, u32 entry) {
    Unit* plane = self->pilot->plane.get();
    if (callVirtual(plane, kIsKindSlot, {kKindNoFlick}) & 255) return;
    if (callVirtual(plane, kIsKindSlot, {kKindNoFlick2}) & 255) return;
    if (!(fl(rdata::rdata_D7A24C) > self->pilot->manoeuvreWait)) return;
    f.roll = callFloat(fn::random::between, 1, {0.0f, 1.0f});
    float& slot = frameWord<float>(entry, kArgumentSlot);
    const double roll = f.roll;
    const float chance = self->flickChance;
    slot = self->pilot->aimDistance;
    const u32 task = chance > roll ? flickFlak(r, self, f, slot) : tightTurn(self, f, entry);
    if (task == 0) return;
    self->pilot->manoeuvreWait = fl(rdata::rdata_CE89CC);                // 25
    call(fn::planes::BSP_PilotBot_PrependActiveTask, self->pilot->tasks, {task});
}

// 9CBB30
// one step of seconds. The answer is the eax the exe has at its end.
u32 tick(GoAway* self, float seconds) {
    Cpu& c = cpu();
    const u32 entry = c.esp;
    const X87 r{(c.cw & kPrecisionBits) == 0};
    Frame& f = frameWord<Frame>(entry, kFrameAt);
    f.record.state = kNoState;
    f.record.handler = fn::eh::BotStateStrafeGoAway_Tick;
    f.record.next = x32::m32(x32::g_fs);
    x32::m32(x32::g_fs) = addressOf(&f.record);
    f.savedEbx = c.ebx;
    f.savedEsi = c.esi;
    f.savedEdi = c.edi;
    ExeFrame frame(kFrameBytes);

    seconds = runTimer(r, self, self->bankTimer, self->bankLow, self->bankHigh, fn::other::BSP_BotStateStrafeGoAway_ReplanBank, f,
                       seconds, entry);
    seconds = runTimer(r, self, self->pitchTimer, self->pitchLow, self->pitchHigh, fn::other::BSP_BotStateStrafeGoAway_ReplanPitch,
                       f, seconds, entry);
    holdSteering(self);
    checkAim(r, self, seconds, frameWord<float>(entry, kArgumentSlot));
    maybeManoeuvre(r, self, f, entry);

    const Tuning* tuning = call<const Tuning*>(fn::settings::tuning, 0);
    self->pilot->controls->gain = x87Copy(tuning->controlGain);
    Steering* steering = self->pilot->steering.get();
    Controls* controls = self->pilot->controls.get();
    // the pitch is pushed as the second argument before the heading is asked for (no arguments); it is read back from its slot
    float heading = 0.0f, pitch = 0.0f;
    {
        ExeFrame pending(4);
        float& pitchSlot = *x32::gp<float>(cpu().esp);
        pitchSlot = x87Copy(self->pitch);
        heading = callFloat(fn::ai::BSP_BotTask_CommandedHeading, steering);
        pitch = pitchSlot;
    }
    const u32 answer = call(fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, controls, {heading, pitch});
    x32::m32(x32::g_fs) = f.record.next;
    return answer;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateStrafeGoAway_Tick), "ai_bot_state_strafe_go_away_tick", "BotStateStrafeGoAway_Tick", GAME_MEMBER(tick)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_bot_state_strafe_go_away_tick
