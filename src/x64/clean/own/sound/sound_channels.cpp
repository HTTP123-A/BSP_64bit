// sound_channels.cpp - the frame step of the sounds that play on an FMOD channel (engines, guns, explosions, menu clicks), and of the part of an effect
// that sounds. A channel tells FMOD only what has changed since its last step. Class tables: SoundChannel D5ABF8, PlacedChannel D5B510, SoundEvent D5B480.
#include "own/shared/game.h"
#include "own/shared/owners.h"
#include "own/exe/addresses.h"

namespace sound_channels {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace var = ::game::exe::var;

// ---- the FMOD library. A handle is FMOD's channel; every call answers a result
namespace fmod {
constexpr s32 kOutOfMemory = 43;
using Handle = u32;
struct SpeakerMix { float frontLeft, frontRight, centre, subwoofer, backLeft, backRight, sideLeft, sideRight; };

void setFrequency(Handle channel, float perSecond) { call(fn::other::fn_C2DE48, 0, {channel, perSecond}); }
void setVolume(Handle channel, float volume) { call(fn::other::fn_C2DE42, 0, {channel, volume}); }
s32 set3DLevel(Handle channel, float level) { return call<s32>(fn::other::fn_C2DE3C, 0, {channel, level}); }
s32 setSpeakerMix(Handle channel, const SpeakerMix& m) {
    return call<s32>(fn::other::fn_C2DDF4, 0, {channel, m.frontLeft, m.frontRight, m.centre, m.subwoofer, m.backLeft, m.backRight, m.sideLeft, m.sideRight});
}
void set3DAttributes(Handle channel, const Vec3& position, const Vec3& velocity) { call(fn::other::fn_C2DF44, 0, {channel, &position, &velocity}); }
void setGroup(Handle channel, Handle group) { call(fn::other::fn_C2DF4A, 0, {channel, group}); }
void setPaused(Handle channel, u32 paused) { call(fn::other::fn_C2DE36, 0, {channel, paused}); }
void getAudibility(Handle channel, float* audibility) { call(fn::other::fn_C2DE1E, 0, {channel, audibility}); }
void getMemoryUse(s32* now, s32* most) { call(fn::other::fn_C2DDEE, 0, {now, most}); }
}  // namespace fmod

// ---- the game's objects
struct SoundClass { u8 unknown00[0xC]; u8 paused; };                      // volume group: effects, music, speech ...
AT(SoundClass, paused, 0xC);
enum SampleKind : s32 { kPannedSample = 1 };                              // ? the kind whose 3D level and speakers are set
struct SampleOptions { SampleKind kind; };
struct SampleData { u8 unknown00[0x20]; float frequency; };               // samples per second
struct Sample { u8 unknown00[0x78]; Ref<SampleData> data; };
AT(SampleData, frequency, 0x20); AT(Sample, data, 0x78);

struct SoundSystem {
    u32 table;
    float playerSoundBoost;                                               // "PlayerSoundBoost" of sound/soundsetup.lua
    u8 unknown008[0x138];
    fmod::Handle masterGroup;                                             // FMOD's group of all channels
};
AT(SoundSystem, playerSoundBoost, 0x4); AT(SoundSystem, masterGroup, 0x140);
SoundSystem* soundSystem() { return owners::sounds<Ref<SoundSystem>>().get(); }

constexpr float kFull3DLevel = 1.0f;                                      // below it the sound comes partly from the speakers, wherever its place is
struct SoundChannel {
    u32 table;
    u8 unknown04[0x10];
    u8 changed;                                                           // pitch, volume or level: FMOD has to be told
    u8 stopped;
    u8 unknown16[2];
    s32 updates;
    u8 paused;
    u8 unknown1D[3];
    float pitch;
    float volume;
    float groupVolume;                                                    // 0 while no group of listeners hears it, else 1
    u8 unknown2C[0xC];
    u8 held;                                                              // starts when holdTime is over
    u8 unknown39[3];
    float holdTime;                                                       // seconds
    float level;                                                          // 0..1, see kFull3DLevel
    Ref<SoundClass> soundClass;
    s32 type;                                                             // number in the sound system's table of types
    Ref<Sample> sample;
    u8 unknown50[4];
    fmod::Handle handle;                                                  // 0 = no channel yet
    u8 wasSilent, silent;                                                 // in the step before, now
    u8 unknown5A[2];
};
AT(SoundChannel, changed, 0x14); AT(SoundChannel, updates, 0x18); AT(SoundChannel, pitch, 0x20); AT(SoundChannel, groupVolume, 0x28); AT(SoundChannel, held, 0x38);
AT(SoundChannel, holdTime, 0x3C); AT(SoundChannel, soundClass, 0x44); AT(SoundChannel, type, 0x48); AT(SoundChannel, sample, 0x4C); AT(SoundChannel, handle, 0x54);
AT(SoundChannel, wasSilent, 0x58); AT(SoundChannel, silent, 0x59);
struct PlacedChannel : SoundChannel {                                     // a channel with a place in the world
    Vec3 position, velocity;
    u8 moved;                                                             // position or velocity: FMOD has to be told
    u8 unknown75[3];
    s32 distanceBand;                                                     // 0 = nearest .. 4
    fmod::Handle group;                                                   // FMOD's group for its type and the listeners
};
AT(PlacedChannel, position, 0x5C); AT(PlacedChannel, velocity, 0x68); AT(PlacedChannel, moved, 0x74); AT(PlacedChannel, distanceBand, 0x78); AT(PlacedChannel, group, 0x7C);
struct Listener { u8 unknown00[0x50]; Vec3 position; };                   // the camera's ears
AT(Listener, position, 0x50);

constexpr int kIsAudible = 5, kSetPlace = 13;                             // class table of a sound

// ---- what both kinds of channel do
void holdAndFade(SoundChannel* self, float seconds) {
    call(fn::sound::BSP_SoundInstance_AdvanceFade, self, {seconds});
    if (self->holdTime > 0.0f) {
        self->holdTime -= seconds;
        if (self->holdTime <= 0.0f) self->held = 0;
    }
}
float mixedVolume(const SoundChannel* self) { return callFloat(fn::sound::BSP_SoundInstance_GetMixedVolume, self); }
void sendFrequencyAndVolume(const SoundChannel* self) {
    fmod::setFrequency(self->handle, self->sample->data->frequency * self->pitch);
    const float volume = mixedVolume(self);
    fmod::setVolume(self->handle, volume);
}
bool isPanned(const SoundChannel* self) { return call<const SampleOptions*>(fn::sound::BSP_SoundSample_GetOptions, self->sample)->kind == kPannedSample; }
s32 setFrontSpeakers(const SoundChannel* self, float volume) { return fmod::setSpeakerMix(self->handle, {volume, volume, volume, volume, 0.0f, 0.0f, 0.0f, 0.0f}); }
void sendPaused(const SoundChannel* self) {
    const u32 paused = self->paused || self->soundClass->paused;
    fmod::setPaused(self->handle, self->held | paused);
}
// silent = FMOD does not mix the sound at the moment, it is one of the faintest
void noteSilence(SoundChannel* self) {
    self->wasSilent = self->silent;
    self->silent = !callVirtual<bool>(self, kIsAudible);
}

// ---- a channel without a place
void sendChanges(const SoundChannel* self) {
    sendFrequencyAndVolume(self);
    if (!isPanned(self)) return;
    if (fmod::set3DLevel(self->handle, self->level) == fmod::kOutOfMemory) {
        s32 now, most;                                                    // sic: nobody looks at them
        fmod::getMemoryUse(&now, &most);
    }
    if (self->level != kFull3DLevel && setFrontSpeakers(self, mixedVolume(self)) == fmod::kOutOfMemory) {
        call(fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, soundSystem(), {var::text::Out_of_sounjd_memory});
    }
}
// A7AF10
void updateChannel(SoundChannel* self, float seconds, const Listener*) {
    if (self->stopped) return;
    holdAndFade(self, seconds);
    if (!self->handle) call(fn::sound::BSP_SoundChannel_CreatePaused, self);
    ++self->updates;
    if (self->changed) { sendChanges(self); self->changed = 0; }
    sendPaused(self);
    float audibility;                                                     // sic: asked for and not used
    fmod::getAudibility(self->handle, &audibility);
    noteSilence(self);
}

// ---- a channel with a place
// further away the sound may be of another type: that of the same name with "_dist1" .. "_dist4" at its end
void chooseType(PlacedChannel* self, const Listener* listener) {
    const Vec3 &from = self->position, &to = listener->position;
    const Vec3 way = {to.x - from.x, to.y - from.y, to.z - from.z};
    const float distance = callFloat(fn::other::BSP_Vector3f_Length, &way);
    const s32 band = call<s32>(fn::sound::BSP_SoundSystem_SelectDistanceBand, soundSystem(), {distance});
    if (band == self->distanceBand) return;
    self->distanceBand = band;
    self->type = call<s32>(fn::sound::BSP_SoundSystem_FindDistanceType, soundSystem(), {self->type, band});
}
// a type without a group for the present listeners is not heard: the channel stays in its last group
void chooseGroup(PlacedChannel* self) {
    const fmod::Handle group = call<fmod::Handle>(fn::sound::BSP_SoundSystem_GetTypeListenerGroup, soundSystem(), {self->type});
    if (group == self->group) return;
    if (group) fmod::setGroup(self->handle, group);
    const float volume = group ? 1.0f : 0.0f;
    if (self->groupVolume != volume) {
        self->changed = 1;
        self->groupVolume = volume;
    }
    self->group = group;
}
void sendPlacedChanges(const PlacedChannel* self) {
    sendFrequencyAndVolume(self);
    if (!isPanned(self)) return;
    fmod::set3DLevel(self->handle, self->level);
    if (self->level == kFull3DLevel) return;
    const float mixed = mixedVolume(self);
    setFrontSpeakers(self, mixed * soundSystem()->playerSoundBoost);
}
// A8A480
void updatePlacedChannel(PlacedChannel* self, float seconds, const Listener* listener) {
    if (self->stopped) return;
    holdAndFade(self, seconds);
    const SoundSystem* system = soundSystem();
    if (!self->handle) {
        call(fn::sound::BSP_SoundChannel_CreatePaused, self);
        self->group = system->masterGroup;
    }
    ++self->updates;
    chooseType(self, listener);
    chooseGroup(self);
    if (self->changed) { sendPlacedChanges(self); self->changed = 0; }
    if (self->moved) {
        const Vec3 position = self->position, velocity = self->velocity;
        fmod::set3DAttributes(self->handle, position, velocity);
        self->moved = 0;
    }
    sendPaused(self);
    noteSilence(self);
}

// A79990
bool hasSilenceChanged(const SoundChannel* self) { return self->wasSilent != self->silent; }

// ---- a sound of FMOD's event system: FMOD itself looks after silent ones, the game never counts it as audible or as changed
// A89C40
bool isEventAudible(const void*) { return false; }
// A89C70
bool hasEventSilenceChanged(const void*) { return false; }

// ---- the part of an effect that sounds: the sound goes where the effect goes
struct Node {
    enum Flag : u8 { kWorldIsFresh = 0x2 };
    u8 unknown000[0x5C];
    u8 flags;
    u8 unknown05D[0xC3];
    Vec3 worldPosition;
};
AT(Node, flags, 0x5C); AT(Node, worldPosition, 0x120);
struct Effect {
    u8 unknown000[0x5C];
    Vec3 velocity;
    u8 unknown068[0xA8];
    Ref<Node> node;
};
AT(Effect, velocity, 0x5C); AT(Effect, node, 0x110);
struct EffectSound { u8 unknown00[0x10]; Ref<Effect> effect; u8 unknown14[8]; Ref<void> sound; };
AT(EffectSound, effect, 0x10); AT(EffectSound, sound, 0x1C);

// 872F40
void updateEffectSound(EffectSound* self, float /*seconds*/, const void* /*camera*/) {
    const void* sound = self->sound.get();
    if (!sound) return;
    const Vec3 velocity = self->effect->velocity;
    Node* node = self->effect->node.get();
    if (!(node->flags & Node::kWorldIsFresh)) call(fn::node::refreshWorld, node);
    const Vec3& at = node->worldPosition;
    callVirtual(sound, kSetPlace, {at.x, at.y, at.z, velocity.x, velocity.y, velocity.z});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundChannel_Update), "sound_channels", "updateChannel", GAME_MEMBER(updateChannel)},
    {EXE_ROW(fn::sound::BSP_SpatialSoundChannel_Update), "sound_channels", "updatePlacedChannel", GAME_MEMBER(updatePlacedChannel)},
    {EXE_ROW(fn::sound::SoundChannel_DidVirtualStateChange), "sound_channels", "hasSilenceChanged", GAME_MEMBER(hasSilenceChanged)},
    {EXE_ROW(fn::sound::SoundEvent_IsNonvirtual), "sound_channels", "isEventAudible", GAME_MEMBER(isEventAudible)},
    {EXE_ROW(fn::sound::SoundEvent_DidVirtualStateChange), "sound_channels", "hasEventSilenceChanged", GAME_MEMBER(hasEventSilenceChanged)},
    {EXE_ROW(fn::sound::EffectSoundInstance_Update), "sound_channels", "updateEffectSound", GAME_MEMBER(updateEffectSound)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace sound_channels
