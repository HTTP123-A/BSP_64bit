// sound_system_step.cpp - one step of the sound system: the time since the last step, the listener (place and speed of the camera), the step of every sound,
// FMOD's events, and the end of the sounds that are over.
#include "own/shared/containers.h"
#include "own/shared/owners.h"
#include "own/exe/addresses.h"

namespace sound_system_step {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace var = ::game::exe::var;

struct Time { int64_t ticks, ticksPerSecond; };
struct Matrix { float right[3], rightW; Vec3 up; float upW; Vec3 ahead; float aheadW; Vec3 position; float w; };
static_assert(sizeof(Matrix) == 0x40);
struct Listener {                                                         // the camera, as the sounds hear it
    u8 unknown00[0x14];
    Vec3 speed;                                                           // m/s
    Matrix place;
};
AT(Listener, speed, 0x14); AT(Listener, place, 0x20);
struct Sound {
    u32 table;
    s32 users;
    u8 unknown08[0x10];
    s32 updates;                                                          // steps since its start
    u8 unknown1C[0x34];
    u8 staysUnheard;                                                      // goes on although FMOD has no voice for it
};
AT(Sound, updates, 0x18); AT(Sound, staysUnheard, 0x50);
struct SoundSystem {
    u8 unknown000[0x44];
    Ref<void> fmodSystem, eventSystem;
    u8 unknown04C[0x1D];
    u8 isSuspended;                                                       // ? only the time goes on; the music streams look at it, too
    u8 unknown06A[0x22];
    Array<Ref<Sound>> sounds;
    u8 unknown098[0xC];
    Listener listener;
    u8 unknown104[0x14];
    Time lastStep;
    u8 unknown128[0x3C];
    s32 endedSounds, voiceChanges;                                        // counted since the start of the game
};
AT(SoundSystem, fmodSystem, 0x44); AT(SoundSystem, eventSystem, 0x48); AT(SoundSystem, isSuspended, 0x69); AT(SoundSystem, sounds, 0x8C); AT(SoundSystem, listener, 0xA4);
AT(SoundSystem, lastStep, 0x118); AT(SoundSystem, endedSounds, 0x164); AT(SoundSystem, voiceChanges, 0x168);

// ---- class tables
enum TimerSlot { kNow = 5 };
enum DialogsSlot { kStepDialogs = 1 };
enum SoundSlot { kStop = 2, kIsOver = 3, kAskFmodWhetherOver = 4, kHasVoice = 5, kVoiceChanged = 9, kStepSound = 12 };
enum EventSystemSlot { kUpdateEvents = 2, kSetListener = 31 };            // FMOD::EventSystem: stdcall, the object is the first argument

constexpr double kLongestMoveM = 50.0;                                    // in one step; more is a cut to another camera, not a flight
constexpr double kHighestSpeedMps = 600.0;
constexpr s32 kUnheardUpdates = 5;                                        // so many steps a sound may be without a voice

float secondsSinceLastStep(SoundSystem* self) {
    const Time now = *callVirtual<const Time*>(global<Ref<void>>(owners::timerPlace()).get(), kNow);
    Time difference;
    const Time* const passed = call<const Time*>(fn::other::BSP_Timestamp_Subtract, &now, {&difference, &self->lastStep});
    const double seconds = x32::xdiv(cpu().cw, static_cast<double>(passed->ticks), static_cast<double>(passed->ticksPerSecond));
    self->lastStep = now;
    return static_cast<float>(seconds);
}

// Speeds are measured as |x| + |y| + |z|. The sums are rounded as the exe does (24 bits in the main thread): both limits are sharp.
// The change of speed was surely meant as "now less before", but the exe takes away only the x of the speed before and adds its y and z
bool isCut(const Vec3& speed, const Vec3& before, float seconds) {
    const auto plus = [cw = cpu().cw](double a, double b) { return x32::xadd(cw, a, b); };
    const double now = plus(plus(std::fabs(speed.x), std::fabs(speed.y)), std::fabs(speed.z));
    const float change = static_cast<float>(plus(plus(plus(static_cast<float>(now), -std::fabs(before.x)), std::fabs(before.y)), std::fabs(before.z)));
    return std::fabs(change) >= x32::xdiv(cpu().cw, kLongestMoveM, seconds) || now >= kHighestSpeedMps;
}

void stepEvents(SoundSystem* self, const Vec3& position, const Vec3& speed, const Vec3& ahead, const Vec3& up) {
    constexpr s32 kFirstListener = 0;
    void* const events = self->eventSystem.get();
    callVirtual(events, kSetListener, {events, kFirstListener, &position, &speed, &ahead, &up});
    void* const sameEvents = self->eventSystem.get();
    callVirtual(sameEvents, kUpdateEvents, {sameEvents});
}

// every question goes to the class of the sound anew, as in the exe: the place may hold another sound after each of them
bool isToEnd(const Ref<Sound>& sound) {
    callVirtual(sound.get(), kAskFmodWhetherOver);
    const bool isOver = callVirtual<bool>(sound.get(), kIsOver);
    const bool hasVoice = callVirtual<bool>(sound.get(), kHasVoice);
    return isOver || (!hasVoice && !sound->staysUnheard && sound->updates > kUnheardUpdates);
}

// A7E630
void step(SoundSystem* self, const Matrix* camera, float speedX, float speedY, float speedZ) {
    const float seconds = secondsSinceLastStep(self);
    if (void* const dialogs = owners::dialogs<Ref<void>>().get()) callVirtual(dialogs, kStepDialogs, {seconds});
    s32 playing = 0;                                                      // asked for, but nobody looks at it
    call(fn::sound::fn_A4C296, 0, {self->fmodSystem, &playing});
    if (self->isSuspended) return;

    Listener& listener = self->listener;
    Vec3 speed{speedX, speedY, speedZ};
    if (isCut(speed, listener.speed, seconds)) speed = {0, 0, 0};
    listener.speed = speed;
    call(fn::other::BSP_Matrix_Copy4x4X87, &listener.place, {camera});
    const Matrix place = listener.place;

    Array<Ref<Sound>>& sounds = self->sounds;
    Ref<Sound>* const end = sounds.items.get() + sounds.count;
    for (Ref<Sound>* sound = sounds.items.get(); sound != end; ++sound) {
        callVirtual(sound->get(), kStepSound, {seconds, &listener});
        if (callVirtual<bool>(sound->get(), kVoiceChanged)) ++self->voiceChanges;
    }
    stepEvents(self, place.position, speed, place.ahead, place.up);

    for (Ref<Sound>* sound = sounds.items.get(); sound != sounds.items.get() + sounds.count;) {
        if (!isToEnd(*sound)) {
            ++sound;
            continue;
        }
        constexpr u32 kMayRunOut = 0;                                     // 1 = at once; 0 = a repeated sound may finish its round, if its sample says so
        callVirtual(sound->get(), kStop, {kMayRunOut});
        const Ref<Ref<Sound>> gone{addressOf(sound)};
        call(fn::sound::BSP_SoundEntryArray_EraseSwapLast, &sounds, {&gone});       // the last sound takes its place and is asked next
        ++self->endedSounds;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundSystem_UpdateBase), "sound_system_step", "step", GAME_MEMBER(step)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace sound_system_step
