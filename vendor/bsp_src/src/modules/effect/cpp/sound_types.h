// sound_types.h - the game's sound objects: samples, sounds (an FMOD channel or an FMOD event each), the sound system, the parts of effects that sound.
#pragma once
#include "game_types.h"

namespace effect {
struct SoundClass {                                                          // volume group: effects, music, speech ...
    uint32_t vtable;
    int32_t references;
    uint32_t unknown08;
    uint8_t paused;
    uint8_t unknown0D[3];
    float volume, fade;
};
struct ParameterRange { uint32_t index; float lowest, highest; Ptr32<const char> name; };
static_assert(sizeof(ParameterRange) == 16);
struct SoundOptions {                                                        // settings of a sample
    uint32_t kind;                                                           // ? 1 = plays in the two speakers without a place
    float volume;
    uint8_t unknown08[0xD];
    uint8_t repeats;
    uint8_t unknown16[0xB];
    uint8_t endAfterRound;                                                   // a stop lets the running round end
    uint8_t endWithTail;                                                     // a stop plays on to the end of the file
    uint8_t unknown23[0x19];
    Ptr32<ParameterRange> parameters;
    int32_t parameterCount;
};
AT(SoundOptions, repeats, 0x15); AT(SoundOptions, endAfterRound, 0x21); AT(SoundOptions, parameters, 0x3C);
struct SampleData { uint8_t unknown00[0x20]; float frequency; };
struct SoundSample {
    uint32_t vtable;
    int32_t references;
    uint8_t unknown08[0x48];
    NativeString name;
    uint8_t unknown58[8];
    NativeString eventPath;
    uint8_t unknown68[0x10];
    Ptr32<SampleData> data;
};
AT(SoundSample, name, 0x50); AT(SoundSample, eventPath, 0x60); AT(SoundSample, data, 0x78); static_assert(sizeof(SoundSample) == 0x7C);

struct Sound {                                                               // what every kind of sound begins with
    uint32_t vtable;
    int32_t references;
    uint32_t number;                                                         // counts up
    NativeString name;
    uint8_t changed;                                                         // volume or pitch has to be sent to FMOD
    uint8_t stopped;
    uint8_t unknown16[2];
    int32_t updates;
    uint8_t paused;
    uint8_t unknown1D[3];
    float pitch;
    float volume, volume28, fade;
    float fadeTarget, fadeSpeed;                                             // speed 0 = no fade is running
    uint8_t held;                                                            // waits for holdTime
    uint8_t unknown39[3];
    float holdTime;
    float level;
    Ptr32<SoundClass> soundClass;
    uint32_t value48;
    Ptr32<SoundSample> sample;
    uint8_t value50;
    uint8_t stopRequested;
    uint8_t unknown52[2];
    uint32_t handle;                                                         // FMOD's channel or event, 0 = none
};
AT(Sound, pitch, 0x20); AT(Sound, fadeSpeed, 0x34); AT(Sound, holdTime, 0x3C); AT(Sound, sample, 0x4C); static_assert(sizeof(Sound) == 0x58);
struct SoundChannel : Sound { uint8_t wasSilent, silent, ended, unknown5B; };
struct PlacedChannel : SoundChannel { Vec3 speed, position; uint8_t moved; };
AT(PlacedChannel, speed, 0x5C); AT(PlacedChannel, moved, 0x74);
struct RetainedSource { Ptr32<RefCounted> source; NativeString name; };
struct AirChannel : SoundChannel {                                           // sound of the air: as loud as the camera is between two distances
    RetainedSource source;
    float from, to;
    float scale;                                                             // only the scaled kind has it
};
AT(AirChannel, source, 0x5C); AT(AirChannel, from, 0x68); AT(AirChannel, scale, 0x70);
struct EventParameter { float value; uint8_t changed; uint8_t unknown05[3]; uint32_t handle; };
static_assert(sizeof(EventParameter) == 12);
struct SoundEvent : Sound {                                                  // a sound with parameters: engines, wind ...
    Array<EventParameter> parameters;
    uint8_t parametersChanged;
    uint8_t unknown65[3];
    uint32_t value68;
    Vec3 speed, position;
    uint8_t moved;
    uint8_t unknown85[7];
    uint8_t ended;
};
AT(SoundEvent, parametersChanged, 0x64); AT(SoundEvent, position, 0x78); AT(SoundEvent, ended, 0x8C);

struct SoundType { uint8_t unknown00[8]; Array<uint32_t> groups; };          // one group per group of listeners
static_assert(sizeof(SoundType) == 20);
struct Listener { uint8_t unknown00[8]; NativeString name; };
struct ListenerTable { uint32_t unknown00[2]; Array<Ptr32<Listener>> listeners; };
struct EventGroups { uint32_t vtable; };                                     // an FMOD object
struct SoundSystem {
    uint32_t vtable;
    uint8_t unknown004[0x1C];
    float distanceBands[4];
    uint8_t unknown030[8];
    Ptr32<SoundType> types;
    uint8_t unknown03C[8];
    uint32_t fmodSystem;
    Ptr32<EventGroups> eventGroups;
    float volume04C;
    uint8_t silent;
    uint8_t unknown051[0x1B];
    float volume06C;
    uint8_t unknown070[0x28];
    Array<Ptr32<SoundClass>> classes;
    ListenerTable listeners;
    uint8_t unknown0B8[0x40];
    float airDistance;                                                       // ? distance of the camera from the surface, for the sounds of the air
    uint8_t unknown0FC[0xC];
    int32_t listenerGroup;
    int32_t environment, previousEnvironment;
    uint8_t unknown114[0x2C];
    uint32_t value140;
};
AT(SoundSystem, types, 0x38); AT(SoundSystem, volume06C, 0x6C); AT(SoundSystem, classes, 0x98); AT(SoundSystem, listeners, 0xA4);
AT(SoundSystem, airDistance, 0xF8); AT(SoundSystem, environment, 0x10C); AT(SoundSystem, value140, 0x140);

struct SoundInstance : EffectInstance { Ptr32<Sound> sound; };               // the sound of an effect
struct SoundDefinition {
    EffectComponent base;
    Ptr32<Ptr32<SoundSample>> samples;
    uint32_t sampleCount;
    uint32_t unknown28;
    uint8_t flag2C;
    uint8_t unknown2D[3];
    uint32_t value30, value34;
    float pitchVariation;                                                    // part of the normal pitch, up and down
};
AT(SoundDefinition, samples, 0x20); AT(SoundDefinition, flag2C, 0x2C); AT(SoundDefinition, pitchVariation, 0x38);

struct SampleTreeNode {                                                      // std::map of the loaded samples
    Ptr32<SampleTreeNode> left, parent, right;
    NativeString name;
    uint32_t sample;
    uint8_t colour, isEnd;
};
AT(SampleTreeNode, colour, 0x18);
struct SampleTree { uint32_t unknown00; Ptr32<SampleTreeNode> head; };
struct NamedSample { NativeString name; uint32_t sample; };

// ---- speech
struct VoiceLine { uint8_t unknown00[0xC]; float duration; uint8_t unknown10[0x2C]; uint32_t line; };
AT(VoiceLine, line, 0x3C);
struct VoiceSlot { uint32_t words[6]; };
struct VoiceManager {
    uint8_t unknown00[8];
    VoiceSlot slots[1];
    uint8_t unknown20[0x50];
    int32_t playing;                                                         // -1 = nobody speaks
    uint32_t waiting;                                                        // the line to speak next
};
AT(VoiceManager, playing, 0x70); AT(VoiceManager, waiting, 0x74);
struct GameScreens { uint8_t unknown00[0xA4]; Ptr32<VoiceManager> voices; };
}  // namespace effect
