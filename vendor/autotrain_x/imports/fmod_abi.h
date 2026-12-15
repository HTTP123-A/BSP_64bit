// fmod_abi.h - the part of the FMOD Ex 4.18.4 ABI the game (battlestationspacific.exe) uses. Written from the game's
// import names (map\fmod_imports.tsv, mangled names give the exact argument types), the game's call sites
// (map\FMOD_MAP.md) and fmod_event.dll's EventSystem vtable (ret N of every slot, tools\fmod_vtable.py).
// No FMOD header is used or copied. All member functions are __stdcall with `this` as the first stack argument, so a
// plain `extern "C" FMOD_RESULT __stdcall F(void* self, ...)` has the same ABI (x86 only).
#pragma once
#include <cstdint>

namespace fm {

typedef int32_t RESULT;
enum : int32_t {
    OK = 0,
    ERR_CHANNEL_STOLEN = 11,     // 0x0B: game treats as "channel finished" (0xA79A17, 0xA7A68E)
    ERR_FILE_BAD = 19,
    ERR_FILE_NOTFOUND = 23,
    ERR_FORMAT = 25,
    ERR_INVALID_HANDLE = 36,     // 0x24: game treats as "channel finished"
    ERR_INVALID_PARAM = 37,      // 0x25: fmod_event returns it for this == NULL
    ERR_MEMORY = 43,             // 0x2B: game logs FMOD_Memory_GetStats on it (0xA7A460)
    ERR_UNSUPPORTED = 69,
};

// FMOD_MODE bits (4.x). Game: FSB banks 0x802 | 0xA4A (2D) | 0xA52 (3D) [| 0x200000], streams 0x100C0 [| 2]
enum : uint32_t {
    MODE_LOOP_OFF = 0x1, MODE_LOOP_NORMAL = 0x2, MODE_LOOP_BIDI = 0x4, MODE_2D = 0x8, MODE_3D = 0x10,
    MODE_HARDWARE = 0x20, MODE_SOFTWARE = 0x40, MODE_CREATESTREAM = 0x80, MODE_CREATESAMPLE = 0x100,
    MODE_CREATECOMPRESSEDSAMPLE = 0x200, MODE_OPENUSER = 0x400, MODE_OPENMEMORY = 0x800, MODE_OPENRAW = 0x1000,
    MODE_NONBLOCKING = 0x10000, MODE_UNIQUE = 0x20000, MODE_3D_HEADRELATIVE = 0x40000,
    MODE_3D_WORLDRELATIVE = 0x80000, MODE_3D_LOGROLLOFF = 0x100000, MODE_3D_LINEARROLLOFF = 0x200000,
    MODE_3D_CUSTOMROLLOFF = 0x4000000, MODE_OPENMEMORY_POINT = 0x10000000,
};

enum : int32_t { OPENSTATE_READY = 0, OPENSTATE_LOADING = 1, OPENSTATE_ERROR = 2 };
enum : int32_t { CHANNEL_FREE = -1, CHANNEL_REUSE = -2 };
enum : int32_t { SOUND_TYPE_FSB = 6, SOUND_TYPE_MPEG = 12, SOUND_TYPE_UNKNOWN = 0 };   // getFormat (informative)
enum : int32_t { SOUND_FORMAT_PCM16 = 2, SOUND_FORMAT_MPEG = 10, SOUND_FORMAT_IMAADPCM = 7 };
enum : uint32_t { TIMEUNIT_MS = 1, TIMEUNIT_PCM = 2, TIMEUNIT_PCMBYTES = 4 };

// FMOD_DSP_TYPE (4.18): the game creates 5 DSPs from sound\soundsetup.lua (CreateConfiguredDsp 0xA7C740)
enum : int32_t {
    DSP_UNKNOWN = 0, DSP_MIXER = 1, DSP_OSCILLATOR = 2, DSP_LOWPASS = 3, DSP_ITLOWPASS = 4, DSP_HIGHPASS = 5,
    DSP_ECHO = 6, DSP_FLANGE = 7, DSP_DISTORTION = 8, DSP_NORMALIZE = 9, DSP_PARAMEQ = 10, DSP_PITCHSHIFT = 11,
    DSP_CHORUS = 12, DSP_REVERB = 13, DSP_VSTPLUGIN = 14, DSP_WINAMPPLUGIN = 15, DSP_ITECHO = 16, DSP_COMPRESSOR = 17,
    DSP_SFXREVERB = 18, DSP_LOWPASS_SIMPLE = 19,
};

#pragma pack(push, 4)
struct Vector { float x, y, z; };   // FMOD default: left-handed, +X right, +Y up, +Z forward
static_assert(sizeof(Vector) == 12, "Vector");

// FMOD_CREATESOUNDEXINFO: only the first fields are read by the shim (cbsize, length for OPENMEMORY)
struct Legacy32_CreateSoundExInfoHead { int32_t cbsize; uint32_t length; uint32_t fileoffset; int32_t numchannels;
                                        int32_t defaultfrequency; int32_t format; };
static_assert(sizeof(Legacy32_CreateSoundExInfoHead) == 24, "exinfo head");
#pragma pack(pop)

// EventSystem vtable of fmod_event.dll 4.18.4 (vtable 0x1002BDD8 at image base 0x10000000): number of stack
// arguments after `this` for slots 0..36 (from `ret N`). Slots the game uses (FMOD_MAP.md + 0xA8950B, 0xA82755):
//   0 init(maxch, flags, extradriver, eventflags)   1 release()   2 update()   7 getSystemObject(System**)
//   9 load(name, loadinfo, EventProject**)   18 getEvent(name, mode, Event**)   31 set3DListenerAttributes(l, pos, vel, fwd, up)
// EventProject: slot 0 = release() (0xA85835). Unknown slots are trapped and logged by the shim.
constexpr int kEvSysSlots = 37;
constexpr int8_t kEvSysArgs[kEvSysSlots] = {4, 0, 0, 1, 1, 1, 1, 1, 1, 3, 0, 2, 2, 1, 2, 2, 1, 3, 3, 3,
                                            1, 3, 3, 3, 3, 1, 1, 3, 3, 1, 1, 5, 5, 1, 1, 3, 2};
enum : int { EVS_INIT = 0, EVS_RELEASE = 1, EVS_UPDATE = 2, EVS_GETSYSTEM = 7, EVS_LOAD = 9, EVS_GETEVENT = 18,
             EVS_LISTENER = 31 };

// FMOD_EVENT_STATE bits returned by Event::getState
enum : uint32_t { EVENT_STATE_READY = 1, EVENT_STATE_LOADING = 2, EVENT_STATE_ERROR = 4, EVENT_STATE_PLAYING = 8,
                  EVENT_STATE_CHANNELSACTIVE = 16, EVENT_STATE_INFOONLY = 32 };

}  // namespace fm
