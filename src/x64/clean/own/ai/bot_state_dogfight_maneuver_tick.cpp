// bot_state_dogfight_maneuver_tick.cpp - one tick of a fighter pilot's dogfight maneuver (9A8B20). The maneuver timer runs down (at
// zero the state expires); now and then (a periodic clock, or when the plane strays off the map) the pilot picks a new aim: the bot's
// target point, or the map centre when outside, with a climb pitch from the game's ceiling when the target is far. Then the plane turns
// toward the aim heading in three phases: 0 = steer by heading and pitch, 1 = roll into the turn (a random bank from the height and the
// speed), 2 = hold the bank until the heading error is small, then back to phase 0. Bank and pitch limits are set at the end.
#include "../shared/owners.h"
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/shared/crt_x87.h"
#include "own/shared/vectors.h"

namespace ai_bot_state_dogfight_maneuver_tick {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace rdata = ::game::exe::var::rdata;

struct Plane {
    u8 unknown00[0xC8]; u8 worldFresh; u8 unknownC9[0x33]; Vec3 place;              // C8 0 = the world matrix is stale; FC
    u8 unknown108[0x8AC]; float groundBelow; u8 unknown9B8[0x2AC]; float pitch; float bank;   // 9B4, C64, C68
};
static_assert(offsetof(Plane, worldFresh) == 0xC8 && offsetof(Plane, place) == 0xFC && offsetof(Plane, groundBelow) == 0x9B4);
static_assert(offsetof(Plane, pitch) == 0xC64 && offsetof(Plane, bank) == 0xC68);
struct Settings { u8 unknown00[0x230]; float closeRange; };                            // 230
static_assert(offsetof(Settings, closeRange) == 0x230);
struct Command {
    u8 unknown00[0x268]; u32 flags; u8 unknown26C[0xC];                                  // 268 bit 2: the timer runs at the slow rate
    float bankMin; u8 bankMinSet; u8 unknown27D[0x1F]; float pitchRate; u8 pitchRateSet; u8 unknown2A1[7];   // 278, 27C, 29C, 2A0
    float bankMax; u8 bankMaxSet; u8 unknown2AD[0xF]; float pitch; float heading; float roll; u8 unknown2C8[4];   // 2A8, 2AC, 2BC, 2C0, 2C4
    s32 headingMode; s32 pitchMode; u8 unknown2D4[4]; s32 word2D8;                      // 2CC, 2D0, 2D8
};
static_assert(offsetof(Command, flags) == 0x268 && offsetof(Command, bankMin) == 0x278 && offsetof(Command, bankMinSet) == 0x27C);
static_assert(offsetof(Command, pitchRate) == 0x29C && offsetof(Command, pitchRateSet) == 0x2A0 && offsetof(Command, bankMax) == 0x2A8);
static_assert(offsetof(Command, bankMaxSet) == 0x2AC && offsetof(Command, pitch) == 0x2BC && offsetof(Command, heading) == 0x2C0);
static_assert(offsetof(Command, roll) == 0x2C4 && offsetof(Command, headingMode) == 0x2CC && offsetof(Command, pitchMode) == 0x2D0);
static_assert(offsetof(Command, word2D8) == 0x2D8);
struct Bot {
    u32 table; Ref<Plane> plane; u32 planeClass; u8 unknown0C[8]; Ref<Settings> settings; Ref<Command> command;   // 4, 8, 14, 18
    u8 unknown1C[0xB8]; float sinceAim; float targetRange; float pitchLimit; float rollLimit;                     // D4, D8, DC, E0
    u8 unknownE4[0x1C]; u32 flags;                                                                               // 100
};
static_assert(offsetof(Bot, plane) == 4 && offsetof(Bot, planeClass) == 8 && offsetof(Bot, settings) == 0x14 && offsetof(Bot, command) == 0x18);
static_assert(offsetof(Bot, sinceAim) == 0xD4 && offsetof(Bot, targetRange) == 0xD8 && offsetof(Bot, pitchLimit) == 0xDC);
static_assert(offsetof(Bot, rollLimit) == 0xE0 && offsetof(Bot, flags) == 0x100);
struct Tuning { u8 unknown00[0x210]; float ceiling; };                                  // 210
static_assert(offsetof(Tuning, ceiling) == 0x210);
struct State {
    u32 table; Ref<Bot> bot; u8 unknown08[0x10]; s32 phase; float roll; float aimX; float aimZ;   // 4, 18, 1C, 20, 24
    float aimPeriod; float aimClock; float pitch; float aimedAt; float timer; u8 aimed; u8 unknown3D[3];   // 28, 2C, 30, 34, 38, 3C
};
static_assert(offsetof(State, bot) == 4 && offsetof(State, phase) == 0x18 && offsetof(State, roll) == 0x1C && offsetof(State, aimX) == 0x20);
static_assert(offsetof(State, aimZ) == 0x24 && offsetof(State, aimPeriod) == 0x28 && offsetof(State, aimClock) == 0x2C);
static_assert(offsetof(State, pitch) == 0x30 && offsetof(State, aimedAt) == 0x34 && offsetof(State, timer) == 0x38 && offsetof(State, aimed) == 0x3C);

constexpr u32 kFrameBytes = 52;                                 // sub esp,24h and four pushed registers
constexpr s32 kTargetBufferAt = -12;                            // the exe's frame place that the target-position call fills
constexpr int kExpireSlot = 1, kTargetSlot = 0, kHeadingSlot = 20, kSpeedSlot = 14;
constexpr s32 kSteer = 0, kRollIn = 1, kHoldBank = 2;           // phases
constexpr u32 kKeepAllButBit2 = 251;                            // the exe's "and dword, 0FBh": clears bit 2 and every bit above 7
constexpr u32 kSlowTimerBit = 2;

float rd(u32 address) { return x87Copy(global<float>(address)); }       // a float the exe loads through the x87 and stores again
float fl(u32 address) { return global<float>(address); }
double dbl(u32 address) { return global<double>(address); }
float rounded(double v) { return static_cast<float>(v); }
float ramp(float a, float b, float c, float d, float e) { return callFloat(fn::math::rampThroughTwo, 0, {a, b, c, d, e}); }
// a callee's st0 as the exe uses it before any store (not rounded to float)
double callRaw(u32 function, Word self, std::initializer_list<Word> arguments = {}) {
    Cpu& c = cpu();
    call(function, self, arguments);
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return result;
}
double callVirtualRaw(const void* object, int slot) { return callRaw(x32::m32(*static_cast<const u32*>(object) + 4 * slot), object); }
Plane* freshPlane(Bot* bot) {
    Plane* plane = bot->plane.get();
    if (plane->worldFresh == 0) call(fn::entity::refreshWorld, plane);
    return plane;
}
// the heading of the direction (x, z): a quarter turn minus atan2, wrapped into 0 .. 2 pi
float headingOf(float z, float x) {
    const float angle = crtAtan2(z, x);
    const float heading = rounded(dbl(rdata::rdata_CE3830) - angle);
    return (0.0 > heading) ? rounded(double(heading) + dbl(rdata::rdata_CE3828)) : heading;
}
float size(float v) { return (v > 0.0f) ? v : fl(rdata::rdata_D7A208) - v; }

// 9A8B20
u32 tick(State* self, float seconds) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);

    // the maneuver timer runs down; below zero the state expires
    const float timer = rounded(double(self->timer) - seconds);
    self->timer = timer;
    if (0.0f > timer) {
        call(fn::other::BSP_BotStateDogfightManeuver_Expire, self);
        callVirtual(self, kExpireSlot);
    }
    Plane* plane = freshPlane(self->bot.get());
    const bool outside = (call(fn::planes::isOutsideMap, owners::game<u32>(), {&plane->place}) & 255) != 0;

    // a new aim: when one was taken before, or the bot's aim age passed the mark, or the plane is off the map
    if (self->aimed != 0 || self->bot.get()->sinceAim > self->aimedAt || outside) {
        // the aim clock counts down and wraps by its period; a wrap (in the hold phase) or straying off the map takes a new aim
        const float clock = x87Copy(self->aimClock);
        bool keepAim;
        if (seconds >= clock) {
            self->aimClock = rounded(double(clock) + (double(self->aimPeriod) - seconds));
            keepAim = self->phase == kHoldBank && self->aimed != 0 && !outside;
        } else {
            self->aimClock = rounded(double(clock) - seconds);
            keepAim = self->aimed != 0 && !outside;
        }
        if (!keepAim) {
            // toward the bot's target point, or toward the map centre (and down to the sea) when off the map
            Bot* bot = self->bot.get();
            plane = freshPlane(bot);
            const Vec3* target = x32::gp<Vec3>(callVirtual(bot, kTargetSlot, {entry + kTargetBufferAt}));
            float dx = rounded(double(target->x) - plane->place.x);
            float dy = rounded(double(target->y) - plane->place.y);
            float dz = rounded(double(target->z) - plane->place.z);
            if (outside) {
                plane = freshPlane(self->bot.get());
                const float down = rounded(-double(plane->place.y));
                dx = fl(rdata::rdata_D7A208) - plane->place.x;
                dz = fl(rdata::rdata_D7A208) - plane->place.z;
                dy = rounded(double(down) * dbl(rdata::rdata_D7A250));
            }
            // the pitch: far targets climb toward the game's ceiling (limited), near ones follow the height difference
            bot = self->bot.get();
            if (double(bot->targetRange) > double(bot->settings.get()->closeRange) * dbl(rdata::rdata_D7A2B0) && !outside) {
                const Tuning* tuning = call<const Tuning*>(fn::settings::tuning, 0);
                plane = freshPlane(self->bot.get());
                const float climb = rounded(double(tuning->ceiling) - (double(plane->place.y) + dbl(rdata::rdata_CE3938)));
                self->aimX = (climb > dbl(rdata::rdata_CE3CA8)) ? fl(rdata::rdata_CE3AE8) : climb;
                self->aimZ = fl(rdata::rdata_CE397C);
            } else {
                self->aimX = dy;
                self->aimZ = x87Copy(bot->targetRange);
            }
            self->pitch = headingOf(self->aimZ, self->aimX);
            self->aimX = dx;
            self->aimZ = dz;
        }
        self->aimed = 1;
        self->aimedAt = 0.0f;
        self->timer = outside ? fl(rdata::rdata_CE6454) : fl(rdata::rdata_CE38B8);
    }
    if (self->aimed == 0 && ((self->bot.get()->command.get()->flags >> kSlowTimerBit) & 1) != 0)
        self->timer = rounded(double(self->timer) * dbl(rdata::rdata_CEFF98));

    // the turn from the plane's heading to the aim heading
    const float heading = headingOf(self->aimZ, self->aimX);
    const float planeHeading = callVirtualFloat(self->bot.get()->plane.get(), kHeadingSlot);
    const float turn = callFloat(fn::math::turnBetween, 0, {planeHeading, heading});
    const float error = size(turn);

    if (self->phase == kSteer) {
        if (dbl(rdata::rdata_D1F998) > double(error)) {
            // small error: steer by heading and pitch
            Command* command = self->bot.get()->command.get();
            command->heading = heading;
            command->headingMode = 2;
            command = self->bot.get()->command.get();
            command->pitch = x87Copy(self->pitch);
            command->pitchMode = 2;
        } else if (fl(rdata::rdata_D1F990) > error) {
            // a middle error: roll in with a fixed bank to the side of the turn
            self->phase = kRollIn;
            self->roll = (turn > fl(rdata::rdata_D7A218)) ? fl(rdata::rdata_CEB4B4) : fl(rdata::rdata_D1F98C);
        } else {
            // a big error: a random bank, at most what the height above the ground and the speed allow, to the side of the turn
            plane = freshPlane(self->bot.get());
            Bot* bot = self->bot.get();
            const float height = rounded(double(plane->place.y) - bot->plane.get()->groundBelow);
            const float byHeight = ramp(rd(rdata::rdata_CFD710), rd(rdata::rdata_CE54A0), rd(rdata::rdata_D1F984), rd(rdata::rdata_D1F988), height);
            const double speed = callVirtualRaw(bot->plane.get(), kSpeedSlot);
            const double level = callRaw(fn::planes::levelSpeed, bot->planeClass);
            const float bySpeed = ramp(1.0f, rd(rdata::rdata_D1F988), rd(rdata::rdata_CF4848), rd(rdata::rdata_CE54A0), rounded(speed / level));
            const float most = (byHeight > bySpeed) ? byHeight : bySpeed;
            self->phase = kRollIn;
            const float least = ramp(rd(rdata::rdata_CE3AE8), rd(rdata::rdata_CE380C), rd(rdata::rdata_D1F980), rd(rdata::rdata_CE3958), height);
            const float bank = callFloat(fn::random::between, 1, {most, least});
            self->roll = bank;
            if (0.0f > turn) self->roll = fl(rdata::rdata_D7A208) - bank;
        }
    }

    if (self->phase == kRollIn) {
        // roll until the plane's bank is near the wanted roll, then hold the bank with a roll rate from the roll's size
        Bot* bot = self->bot.get();
        bot->flags &= kKeepAllButBit2;
        const float bank = x87Copy(self->bot.get()->plane.get()->bank);
        if (dbl(rdata::rdata_D1F6C0) > callRaw(fn::math::turnBetween, 0, {bank, x87Copy(self->roll)})) {
            self->phase = kHoldBank;
            const float wanted = (self->roll > fl(rdata::rdata_D7A218)) ? self->roll : fl(rdata::rdata_D7A208) - self->roll;
            self->roll = (dbl(rdata::rdata_D7A280) > double(wanted) - dbl(rdata::rdata_CE3D78)) ? fl(rdata::rdata_D7A24C) : fl(rdata::rdata_D7A260);
        } else {
            Command* command = self->bot.get()->command.get();
            command->roll = x87Copy(self->roll);
            command->headingMode = 1;
            command = self->bot.get()->command.get();
            command->pitch = x87Copy(self->pitch);
            command->pitchMode = 2;
        }
    }

    if (self->phase == kHoldBank) {
        // hold the bank (level the wings when the bank is past the limit); back to steering once on course
        self->bot.get()->flags &= kKeepAllButBit2;
        Command* command = self->bot.get()->command.get();
        command->pitchRate = fl(rdata::rdata_D7A24C);
        command->pitchRateSet = 1;
        command->pitchMode = 0;
        Bot* bot = self->bot.get();
        if (self->roll >= 0.0f) {
            command = bot->command.get();
            command->headingMode = 1;
            command->roll = (bot->plane.get()->bank > 0.0f) ? fl(rdata::rdata_CE380C) : fl(rdata::rdata_D1F97C);
            if (fl(rdata::rdata_CEC724) > error) self->phase = kSteer;
        } else {
            const float bankSize = size(bot->plane.get()->bank);
            command = bot->command.get();
            command->headingMode = 1;
            command->roll = (dbl(rdata::rdata_CE3830) > double(bankSize)) ? 0.0f : fl(rdata::rdata_D7A264);
            if (fl(rdata::rdata_D05AAC) > error) {
                const float pitchNow = x87Copy(self->bot.get()->plane.get()->pitch);
                const float pitchError = callFloat(fn::math::turnBetween, 0, {pitchNow, x87Copy(self->pitch)});
                if (fl(rdata::rdata_CEC724) > size(pitchError)) self->phase = kSteer;
            }
        }
    }

    // the bank and pitch limits of the maneuver
    Command* command = self->bot.get()->command.get();
    command->bankMin = fl(rdata::rdata_D7A24C);
    command->bankMinSet = 1;
    command->bankMax = 0.0f;
    command->bankMaxSet = 1;
    command->word2D8 = 0;
    self->bot.get()->pitchLimit = fl(rdata::rdata_CE380C);
    self->bot.get()->rollLimit = fl(rdata::rdata_D7A2F0);
    return self->bot.address;                                   // the exe leaves the bot pointer in eax
}

x32::Rep rows[] = {
    {0x9A8B20, "ai_bot_state_dogfight_maneuver_tick", "tick", GAME_MEMBER(tick)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_bot_state_dogfight_maneuver_tick
