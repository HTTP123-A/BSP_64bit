// aup_sound.h - game-side sound logic above FMOD (port_audio_1211, claude3, 11/12/2026). CHUA THU trong game.
//
// Ported from bsp_vanilla.exe with capstone (asm in ..\asm\, one file per function). Every function is a template
// over Env (aup_env.h): exe memory by 32-bit address, unported children / FMOD imports / vcalls through e.call().
// Float rules: x87 code is written step by step in exe order with R = float (PC24) or double (PC53); every FSTP dword
// is st(); FLD+FSTP copies are x87copy() (sNaN comes out quiet); MOVSS copies are exact.
// Object layout (from the code below, names from MOD\migrate\bsp_names.tsv):
//   SoundInstance / SoundChannel (vtable 0xD5AC00..): +0x14 dirty, +0x15 stopped, +0x18 update counter,
//     +0x1c pause flag, +0x20 frequency scale, +0x24 volume, +0x28 group gain, +0x2c fade value (StepTowards),
//     +0x30 fade target, +0x34 fade speed, +0x38 paused, +0x3c pause timer, +0x40 3D pan level, +0x44 class,
//     +0x48 distance type, +0x4c sample, +0x51 stop requested, +0x54 FMOD::Channel* / FMOD::Event*,
//     +0x58/+0x59 virtual state (prev/now), +0x5a ended (channel).
//   SpatialSoundChannel: +0x5c pos, +0x68 vel, +0x74 attr dirty, +0x78 distance band, +0x7c channel group.
//   SpatialSoundEvent: +0x58 param array {f32 value, u8 dirty, FMOD::EventParameter*} x n (+0x5c n), +0x64 params
//     dirty, +0x68 group, +0x6c pos, +0x78 vel, +0x84 attr dirty, +0x88 distance band, +0x8c ended.
//   vtable: +0x08 RequestStop(bool now), +0x0C IsCompleted, +0x10 RefreshEnded, +0x14 IsNonvirtual.
//   SoundSample: +0x08 options (+0x00 mode 1 = 3D, +0x04 volume, +0x15 loop, +0x21 soft-stop = loop count 0,
//     +0x22 soft-stop = loop count 0 + loop points to the end, +0x3c/+0x40 event parameter table), +0x78 data
//     (+0x10 FMOD::Sound*, +0x1c PCM length, +0x20 frequency).
//   SoundSystem global [0x00F8BBD8]: +0x04 3D gain, +0x44 FMOD::System*, +0x4c/+0x6c master volume, +0x50 muted,
//     +0xf8 retained ramp position, +0x140 default channel group.
#pragma once
#include "aup_env.h"

namespace aup {

// ------------------------------------------------------------------ exe addresses
constexpr u32 kSoundSys = ::game::exe::var::mission::sounds;          // SoundSystem* global
constexpr u32 kStrOutOfMem = ::game::exe::var::text::Out_of_sounjd_memory;       // "Out of sounjd memory:"
constexpr u32 kStrStop = ::game::exe::var::text::Stop;           // "Stop"
constexpr u32 kStrLoop = ::game::exe::var::text::Loop;           // "Loop"
// unported game children (called through the exe)
constexpr u32 kStepTowards = ::game::exe::fn::math::stepTowards;       // thiscall(float* v)(target, step), ret 8
constexpr u32 kVec3Length = ::game::exe::fn::other::BSP_Vector3f_Length;        // thiscall(vec3*) -> ST0
constexpr u32 kMemStats = ::game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats;          // thiscall(sys)(const char*), ret 4 (logs FMOD_Memory_GetStats)
constexpr u32 kSamplePtrResize = ::game::exe::fn::sound::BSP_SoundSamplePointers_Resize;   // thiscall(vector*)(n), ret 4
constexpr u32 kListenerSelectByName = ::game::exe::fn::sound::BSP_SoundListenerTable_SelectByName; // thiscall(table*)(name), ret 4
constexpr u32 kFindDistanceType = ::game::exe::fn::sound::BSP_SoundSystem_FindDistanceType;  // thiscall(sys)(type, band) -> eax, ret 8
constexpr u32 kEventParamsResize = ::game::exe::fn::sound::SoundEventParameters_Resize; // thiscall(vector*)(n), ret 4
constexpr u32 kClassTableResize = ::game::exe::fn::sound::BSP_SoundClassTable_Resize;  // thiscall(vector*)(n), ret 4
constexpr u32 kEventCreateAndStart = ::game::exe::fn::sound::BSP_SoundEvent_CreateAndStart; // thiscall(event), ret 0
constexpr u32 kSoundUpdateBase = ::game::exe::fn::sound::BSP_SoundSystem_UpdateBase;   // thiscall(sys)(a0, vec3 by value), ret 0x10
constexpr u32 kStricmp = ::game::exe::fn::other::stricmp;           // cdecl
// FMOD import thunks (jmp [IAT]); __stdcall, `this` = first stack argument
constexpr u32 kFmMemGetStats = ::game::exe::fn::other::fn_C2DDEE;     // FMOD_Memory_GetStats(int*, int*)
constexpr u32 kChSetSpeakerMix = ::game::exe::fn::other::fn_C2DDF4;   // Channel::setSpeakerMix(8 x float)
constexpr u32 kChSetLoopCount = ::game::exe::fn::other::fn_C2DDFA;
constexpr u32 kSysPlaySound = ::game::exe::fn::other::fn_C2DE00;      // System::playSound(index, sound, paused, Channel**)
constexpr u32 kChSetLoopPoints = ::game::exe::fn::other::fn_C2DE06;
constexpr u32 kChStop = ::game::exe::fn::other::fn_C2DE0C;
constexpr u32 kChIsVirtual = ::game::exe::fn::other::fn_C2DE12;
constexpr u32 kChGetAudibility = ::game::exe::fn::other::fn_C2DE1E;
constexpr u32 kChSetPaused = ::game::exe::fn::other::fn_C2DE36;
constexpr u32 kChSet3DPanLevel = ::game::exe::fn::other::fn_C2DE3C;
constexpr u32 kChSetVolume = ::game::exe::fn::other::fn_C2DE42;
constexpr u32 kChSetFrequency = ::game::exe::fn::other::fn_C2DE48;
constexpr u32 kChIsPlaying = ::game::exe::fn::other::fn_C2DDE8;
constexpr u32 kCgAddGroup = ::game::exe::fn::other::fn_C2DF3E;
constexpr u32 kChSet3DAttributes = ::game::exe::fn::other::fn_C2DF44;
constexpr u32 kChSetChannelGroup = ::game::exe::fn::other::fn_C2DF4A;
constexpr u32 kEvGetParameterByIndex = ::game::exe::fn::other::fn_C2DF74;
constexpr u32 kEvStop = ::game::exe::fn::other::fn_C2DF86;
constexpr u32 kEpKeyOff = ::game::exe::fn::other::fn_C2DF8C;
constexpr u32 kEvGetParameter = ::game::exe::fn::other::fn_C2DF92;
constexpr u32 kEvSetPaused = ::game::exe::fn::other::fn_C2DF98;
constexpr u32 kEvGetState = ::game::exe::fn::other::fn_C2DF9E;
constexpr u32 kEpSetValue = ::game::exe::fn::other::fn_C2DFAA;
constexpr u32 kEvSetVolume = ::game::exe::fn::other::fn_C2DFB0;
constexpr u32 kEvSetPitch = ::game::exe::fn::other::fn_C2DFB6;
constexpr u32 kEvSet3DAttributes = ::game::exe::fn::other::fn_C2DFBC;
constexpr u32 kEvGetChannelGroup = ::game::exe::fn::other::fn_C2DFC2;
constexpr u32 kFmodErrMemory = 0x2B;
constexpr u32 kFmodErrInvalidHandle = 0x24;
constexpr u32 kFmodErrChannelStolen = 0x0B;

constexpr u32 kOne = 0x3F800000u;

// x87 register at PC24: 24-bit significand, 15-bit exponent. Emulated as a double rounded to 24 significant bits after
// every operation (no float overflow/underflow inside the register: e.g. inf * tiny stays inf, SSE float gives
// inf * 0 = NaN). Double first then 24 bits is still correctly rounded for + - * / (53 >= 2*24 + 2). st() = FSTP dword
// (second rounding to the float format, subnormals included) exactly like the exe. PC53 uses plain double.
inline double r24(double d) {
    if (d == 0.0 || !(d - d == 0.0)) return d;     // 0, inf, NaN
    if (const double a = std::fabs(d); a >= 0x1p-126 && a < 0x1p127) return static_cast<double>(static_cast<float>(d));   // L 12/12: same 24-bit rounding for every normal float, ~20x cheaper
    int ex;
    const double m = std::frexp(d, &ex);           // |m| in [0.5, 1)
    return std::ldexp(std::nearbyint(std::ldexp(m, 24)), ex - 24);
}
struct X24 {
    double v;
    X24() : v(0.0) {}
    X24(double d) : v(r24(d)) {}
    explicit operator float() const { return (float)v; }
    explicit operator double() const { return v; }
};
inline X24 operator+(X24 a, X24 b) { return X24(a.v + b.v); }
inline X24 operator-(X24 a, X24 b) { return X24(a.v - b.v); }
inline X24 operator*(X24 a, X24 b) { return X24(a.v * b.v); }
inline X24 operator/(X24 a, X24 b) { return X24(a.v / b.v); }

template <class R, class E> inline R rd(E& e, u32 a) { return (R)e.rf(a); }

// sample helpers (exe getters 00A81860 / 00A81870 / 00A818E0, 1-2 instructions, inlined)
template <class E> inline u32 sample_options(E& e, u32 smp) { return smp + 8; }
template <class E> inline u32 sample_pcm_length(E& e, u32 smp) { return e.r32(e.r32(smp + 0x78) + 0x1c); }
template <class E> inline u32 sample_fmod_sound(E& e, u32 smp) { return e.r32(e.r32(smp + 0x78) + 0x10); }

template <class E> inline void fm_check_mem(E& e, u32 r) {
    if (r == kFmodErrMemory) call_v(e, kMemStats, e.r32(kSoundSys), {kStrOutOfMem});
}
template <class E> inline void fm_check_stats(E& e, u32 r) {
    if (r == kFmodErrMemory) {
        u32 m = e.local_mark();
        u32 a = e.local(4), b = e.local(4);
        call_i(e, kFmMemGetStats, 0, {a, b});
        e.local_release(m);
    }
}

// fucomip + lahf/test ah,44h/jp|jnp: "equal and ordered"
inline bool feq(float a, float b) { return a == b; }

// ================================================================== 00A799B0 SoundChannel_IsCompleted (vt +0C)
template <class E> u32 channel_is_completed_a799b0(E& e, u32 s) {
    if (e.r8(s + 0x51)) call_v(e, vfn(e, s, 0x10), s, {});      // RefreshEnded
    if (e.r32(s + 0x54)) {
        if (e.r8(s + 0x15) || e.r8(s + 0x5a)) return 1;
        return 0;
    }
    return e.r8(s + 0x51) ? 1u : 0u;
}

// ================================================================== 00A88BA0 SpatialSoundEvent_IsComplete (vt +0C)
template <class E> u32 spatial_event_is_complete_a88ba0(E& e, u32 s) {
    if (e.r8(s + 0x51)) call_v(e, vfn(e, s, 0x10), s, {});
    if (e.r32(s + 0x54)) {
        if (e.r8(s + 0x15) || e.r8(s + 0x8c)) return 1;
        return 0;
    }
    return e.r8(s + 0x51) ? 1u : 0u;
}

// ================================================================== 00A7A630 SoundChannel_IsNonvirtual (vt +14)
template <class E> u32 channel_is_nonvirtual_a7a630(E& e, u32 s) {
    const u32 ch = e.r32(s + 0x54);
    if (!ch) return 0;
    u32 m = e.local_mark();
    u32 b = e.local(4);
    call_i(e, kChIsVirtual, 0, {ch, b});
    u32 r = e.r8(b) == 0 ? 1u : 0u;
    e.local_release(m);
    return r;
}

// ================================================================== 00A7A660 SoundChannel_RefreshEnded (vt +10)
template <class E> u32 channel_refresh_ended_a7a660(E& e, u32 s) {
    if (e.r8(s + 0x15)) { e.w8(s + 0x5a, 1); return 1; }
    const u32 ch = e.r32(s + 0x54);
    if (!ch) { e.w8(s + 0x5a, 0); return 0; }
    u32 m = e.local_mark();
    u32 b = e.local(4);
    e.w8(b, 0);
    u32 r = call_i(e, kChIsPlaying, 0, {ch, b});
    u8 al;
    if (r == kFmodErrInvalidHandle || r == kFmodErrChannelStolen) al = 1;   // FMOD: channel gone = ended
    else al = e.r8(b) == 0 ? 1 : 0;
    e.local_release(m);
    e.w8(s + 0x5a, al);
    return al;
}

// ================================================================== 00A89340 SpatialSoundEvent_RefreshEnded (vt +10)
template <class E> u32 spatial_event_refresh_ended_a89340(E& e, u32 s) {
    if (e.r8(s + 0x15)) { e.w8(s + 0x8c, 1); return 1; }
    const u32 ev = e.r32(s + 0x54);
    if (!ev) { e.w8(s + 0x8c, 0); return 0; }
    u32 m = e.local_mark();
    u32 st_ = e.local(4);
    e.w32(st_, 0);
    call_i(e, kEvGetState, 0, {ev, st_});
    u8 al = (u8)((~(e.r32(st_) >> 3)) & 1u);      // !(state & FMOD_EVENT_STATE_PLAYING)
    e.local_release(m);
    e.w8(s + 0x8c, al);
    return al;
}

// ================================================================== 00A79880 SoundInstance_ScaleVolume(f)
template <class R, class E> void scale_volume_impl(E& e, u32 s, u32 f) {
    const u32 opt = sample_options(e, e.r32(s + 0x4c));
    R v = rd<R>(e, opt + 4) * (R)fbits(f);
    e.w8(s + 0x14, 1);
    e.wf(s + 0x24, st(v));
}
template <class E> void scale_volume_a79880(E& e, u32 s, u32 f) {
    pc_mode() == PC53 ? scale_volume_impl<double>(e, s, f) : scale_volume_impl<X24>(e, s, f);
}

// ================================================================== 00A7AAA0 SoundInstance_GetMixedVolume -> ST0
template <class R, class E> float mixed_volume_impl(E& e, u32 s) {
    const u32 sys = e.r32(kSoundSys);
    const u32 cls = e.r32(s + 0x44);
    R t = e.r8(sys + 0x50) ? (R)0 : rd<R>(e, sys + 0x6c) * rd<R>(e, sys + 0x4c);
    R u = rd<R>(e, cls + 0x14) * rd<R>(e, cls + 0x10);
    float t1 = st(t);
    float t2 = st(u * (R)t1);
    R w = rd<R>(e, s + 0x2c) * rd<R>(e, s + 0x28);
    w = w * rd<R>(e, s + 0x24);
    return st((R)t2 * w);
}
template <class E> float mixed_volume_a7aaa0(E& e, u32 s) {
    return pc_mode() == PC53 ? mixed_volume_impl<double>(e, s) : mixed_volume_impl<X24>(e, s);
}

// ================================================================== 00A7A2E0 SoundInstance_AdvanceFade(dt)
template <class R, class E> void advance_fade_impl(E& e, u32 s, u32 dt) {
    const float x = e.rf(s + 0x34);
    if (!(x > 0.0f)) return;
    const float step = st((R)x * (R)fbits(dt));
    const u32 tgt = x87copy(e.r32(s + 0x30));
    call_v(e, kStepTowards, s + 0x2c, {tgt, bitsf(step)});
    if (feq(e.rf(s + 0x30), e.rf(s + 0x2c))) e.w32(s + 0x34, 0);
    e.w8(s + 0x14, 1);
}
template <class E> void advance_fade_a7a2e0(E& e, u32 s, u32 dt) {
    pc_mode() == PC53 ? advance_fade_impl<double>(e, s, dt) : advance_fade_impl<X24>(e, s, dt);
}

// ================================================================== 00A79A40 SoundSystem_SelectDistanceBand(d)
template <class E> u32 select_distance_band_a79a40(E& e, u32 s, u32 d) {
    const float x = fbits(d);
    if (e.rf(s + 0x20) > x) return 0;
    if (e.rf(s + 0x24) > x) return 1;
    if (e.rf(s + 0x28) > x) return 2;
    return e.rf(s + 0x2c) > x ? 3u : 4u;
}

// ================================================================== 00A7BA40 SoundSystem_GetTypeListenerGroup(type)
template <class E> u32 type_listener_group_a7ba40(E& e, u32 s, u32 type) {
    const u32 n = e.r32(s + 0x108);
    const u32 base = e.r32(s + 0x38) + type * 20u;
    if (!((i32)n < (i32)e.r32(base + 0xc))) call_v(e, kSamplePtrResize, base + 8, {n + 1});
    return e.r32(e.r32(base + 8) + n * 4u);
}

// ================================================================== 00A7AE00 SoundListenerTable_FindIndexOrZero(name)
// entry: +8 length, +0C char* (NativeString)
template <class E> u32 listener_find_index_a7ae00(E& e, u32 s, u32 name) {
    u32 p = e.r32(s + 8);
    const u32 end = p + e.r32(s + 0xc) * 4u;
    for (u32 i = 0; p != end; p += 4, ++i) {
        const u32 ent = e.r32(p);
        const u32 str = e.r32(ent + 0xc);
        if (str == 0) {
            if (name == 0) return i;
            if (e.r8(name) == 0) return i;           // strlen(name) == 0
        } else if (name == 0) {
            if (e.r32(ent + 8) == 0) return i;
        } else if (call_i(e, kStricmp, 0, {str, name}) == 0) {
            return i;
        }
    }
    return 0;
}

// ================================================================== 00A7B710 SoundManager_SetListenerEnvironment(name)
template <class E> void set_listener_environment_a7b710(E& e, u32 s, u32 name) {
    const u32 tbl = s + 0xa4;
    const u32 idx = listener_find_index_a7ae00(e, tbl, name);
    const u32 cur = e.r32(s + 0x10c);
    if (cur != idx) {
        e.w32(s + 0x110, cur);
        e.w32(s + 0x10c, idx);
        call_v(e, kListenerSelectByName, tbl, {name});
    }
}

// ================================================================== 00A7A4C0 SoundChannel_CreatePaused
template <class E> void channel_create_paused_a7a4c0(E& e, u32 s) {
    const u32 sys = e.r32(kSoundSys);
    const u32 snd = sample_fmod_sound(e, e.r32(s + 0x4c));
    u32 r = call_i(e, kSysPlaySound, 0, {e.r32(sys + 0x44), 0xFFFFFFFFu, snd, 1, s + 0x54});
    fm_check_stats(e, r);
    if (e.r8(sample_options(e, e.r32(s + 0x4c)) + 0x15) == 0) {     // not a looping sample: loop count 0
        r = call_i(e, kChSetLoopCount, 0, {e.r32(s + 0x54), 0});
        fm_check_stats(e, r);
    }
    r = call_i(e, kChSetSpeakerMix, 0, {e.r32(s + 0x54), kOne, kOne, kOne, kOne, kOne, kOne, kOne, kOne});
    fm_check_stats(e, r);
}

// ================================================================== 00A7A570 SoundChannel_RequestStop(now) (vt +08)
// *** Gun / loop stop logic of the exe (Yorktown AA loop, see HOOK_NOTES.md):
//   now != 0, channel virtual, or neither soft-stop flag -> Channel::stop + stopped(+15) = 1.
//   options+21h -> ONLY setLoopCount(0): the channel keeps playing until the current loop pass ends; +15 stays 0,
//   the instance completes when Channel::isPlaying turns false (RefreshEnded). A mixer that keeps looping after
//   setLoopCount(0) (or keeps isPlaying = true) makes the sound loop forever.
//   options+22h -> setLoopCount(0) + setLoopPoints(0, PCM, length - 1, PCM): play to the end of the sample.
template <class E> void channel_request_stop_a7a570(E& e, u32 s, u32 now) {
    const u32 ch = e.r32(s + 0x54);
    e.w8(s + 0x51, 1);
    if (!ch) { e.w8(s + 0x15, 1); return; }
    const u32 nv = call_i(e, vfn(e, s, 0x14), s, {});              // IsNonvirtual
    if ((nv & 0xFF) == 0 || (now & 0xFF) != 0) {
        call_i(e, kChStop, 0, {e.r32(s + 0x54)});
        e.w8(s + 0x15, 1);
        return;
    }
    if (e.r8(sample_options(e, e.r32(s + 0x4c)) + 0x21)) {
        call_i(e, kChSetLoopCount, 0, {e.r32(s + 0x54), 0});
        return;
    }
    if (e.r8(sample_options(e, e.r32(s + 0x4c)) + 0x22)) {
        call_i(e, kChSetLoopCount, 0, {e.r32(s + 0x54), 0});
        const u32 len = sample_pcm_length(e, e.r32(s + 0x4c));
        call_i(e, kChSetLoopPoints, 0, {e.r32(s + 0x54), 0, 2, len - 1, 2});
        return;
    }
    call_i(e, kChStop, 0, {e.r32(s + 0x54)});
    e.w8(s + 0x15, 1);
}

// shared tail: pause state + virtual-state edge
template <class E> inline u32 pause_arg(E& e, u32 s) {
    const u32 a = (e.r8(s + 0x1c) || e.r8(e.r32(s + 0x44) + 0xc)) ? 1u : 0u;
    return (u32)(u8)(e.r8(s + 0x38) | (u8)a);
}

// "pause timer" (+3C) shared by the three Update functions; returns nothing, writes +3C / +38
template <class R, class E> inline void pause_timer(E& e, u32 s, u32 dt) {
    const float x = e.rf(s + 0x3c);
    if (x > 0.0f) {
        const float t = st((R)x - (R)fbits(dt));
        e.wf(s + 0x3c, t);
        if (!(0.0f < t) && t == t) e.w8(s + 0x38, 0);   // fcomip 0,t ; jb (CF also set when unordered)
    }
}

// ================================================================== 00A7AF10 SoundChannel_Update(dt, listener)
template <class R, class E> void channel_update_impl(E& e, u32 s, u32 dt) {
    if (e.r8(s + 0x15)) return;
    advance_fade_impl<R>(e, s, x87copy(dt));
    pause_timer<R>(e, s, dt);
    if (e.r32(s + 0x54) == 0) channel_create_paused_a7a4c0(e, s);
    e.w32(s + 0x18, e.r32(s + 0x18) + 1);
    if (e.r8(s + 0x14)) {
        const u32 smp = e.r32(s + 0x4c);
        const u32 ch0 = e.r32(s + 0x54);
        const float f = st(rd<R>(e, e.r32(smp + 0x78) + 0x20) * rd<R>(e, s + 0x20));
        call_i(e, kChSetFrequency, 0, {ch0, bitsf(f)});
        const float v = mixed_volume_impl<R>(e, s);
        call_i(e, kChSetVolume, 0, {e.r32(s + 0x54), bitsf(v)});
        if (e.r32(sample_options(e, e.r32(s + 0x4c))) == 1) {
            u32 r = call_i(e, kChSet3DPanLevel, 0, {e.r32(s + 0x54), x87copy(e.r32(s + 0x40))});
            fm_check_stats(e, r);
            if (!feq(e.rf(s + 0x40), 1.0f)) {
                const u32 m = bitsf(mixed_volume_impl<R>(e, s));
                r = call_i(e, kChSetSpeakerMix, 0, {e.r32(s + 0x54), m, m, m, m, 0, 0, 0, 0});
                fm_check_mem(e, r);
            }
        }
        e.w8(s + 0x14, 0);
    }
    call_i(e, kChSetPaused, 0, {e.r32(s + 0x54), pause_arg(e, s)});
    {
        u32 mk = e.local_mark();
        u32 aud = e.local(4);
        call_i(e, kChGetAudibility, 0, {e.r32(s + 0x54), aud});    // result unused by the exe
        e.local_release(mk);
    }
    e.w8(s + 0x58, e.r8(s + 0x59));
    const u32 nv = call_i(e, vfn(e, s, 0x14), s, {});              // IsNonvirtual
    e.w8(s + 0x59, (nv & 0xFF) == 0 ? 1 : 0);
}
template <class E> void channel_update_a7af10(E& e, u32 s, u32 dt, u32 /*listener: unused*/) {
    pc_mode() == PC53 ? channel_update_impl<double>(e, s, dt) : channel_update_impl<X24>(e, s, dt);
}

// ================================================================== 00A7B520 / 00A7B5D0 / 00A7B690 RetainedSoundChannel
// ramp position from SoundSystem+F8h between +68h and +6Ch, clamped to [0,1] (NaN passes), volume = options.vol * ramp
template <class R, class E> float retained_ramp(E& e, u32 s) {
    const float x = e.rf(e.r32(kSoundSys) + 0xf8);
    float v = 0.0f;
    if (x > 0.0f) {
        const float lo = fbits(x87copy(e.r32(s + 0x68)));
        const float q = st(((R)x - (R)lo) / (rd<R>(e, s + 0x6c) - (R)lo));
        const float l = st((R)0 + (R)1 * (R)q);
        if (0.0f > l) v = 0.0f;
        else v = (l > 1.0f) ? 1.0f : l;
    }
    return v;
}
template <class R, class E> void retained_update_ramp_impl(E& e, u32 s, u32 dt, u32 lis, int kind) {
    float v;
    if (kind == 2) {   // 00A7B690: 0 when the global ramp is > 0, else 1
        v = e.rf(e.r32(kSoundSys) + 0xf8) > 0.0f ? 0.0f : 1.0f;
    } else {
        v = retained_ramp<R>(e, s);
        if (kind == 1) v = st(rd<R>(e, s + 0x70) * (R)v);         // 00A7B5D0: * scale +70h
    }
    const u32 opt = sample_options(e, e.r32(s + 0x4c));
    e.wf(s + 0x24, st(rd<R>(e, opt + 4) * (R)v));
    e.w8(s + 0x14, 1);
    channel_update_impl<R>(e, s, x87copy(dt));
    (void)lis;
}
template <class E> void retained_update_ramp_a7b520(E& e, u32 s, u32 dt, u32 lis) {
    pc_mode() == PC53 ? retained_update_ramp_impl<double>(e, s, dt, lis, 0) : retained_update_ramp_impl<X24>(e, s, dt, lis, 0);
}
template <class E> void retained_update_scaled_ramp_a7b5d0(E& e, u32 s, u32 dt, u32 lis) {
    pc_mode() == PC53 ? retained_update_ramp_impl<double>(e, s, dt, lis, 1) : retained_update_ramp_impl<X24>(e, s, dt, lis, 1);
}
template <class E> void retained_update_nonpositive_a7b690(E& e, u32 s, u32 dt, u32 lis) {
    pc_mode() == PC53 ? retained_update_ramp_impl<double>(e, s, dt, lis, 2) : retained_update_ramp_impl<X24>(e, s, dt, lis, 2);
}

// ================================================================== 00A8A290 / 00A89120 SetAttributes(pos, vel) (MOVSS copies)
template <class E> void spatial_channel_set_attributes_a8a290(E& e, u32 s, const u32* a) {
    e.w32(s + 0x68, a[3]); e.w32(s + 0x6c, a[4]); e.w32(s + 0x70, a[5]);
    e.w32(s + 0x5c, a[0]); e.w32(s + 0x60, a[1]); e.w32(s + 0x64, a[2]);
    e.w8(s + 0x74, 1);
}
template <class E> void spatial_event_set_attributes_a89120(E& e, u32 s, const u32* a) {
    e.w32(s + 0x78, a[3]); e.w32(s + 0x7c, a[4]); e.w32(s + 0x80, a[5]);
    e.w32(s + 0x6c, a[0]); e.w32(s + 0x70, a[1]); e.w32(s + 0x74, a[2]);
    e.w8(s + 0x84, 1);
}

// distance band + listener group, shared by the spatial channel / event updates.
// pos = s+posOff (x87 copies), listener position at lis+50h; band stored at s+bandOff.
template <class R, class E> u32 spatial_band_group(E& e, u32 s, u32 lis, u32 posOff, u32 bandOff) {
    const float p0 = fbits(x87copy(e.r32(s + posOff))), p1 = fbits(x87copy(e.r32(s + posOff + 4))),
                p2 = fbits(x87copy(e.r32(s + posOff + 8)));
    u32 mk = e.local_mark();
    const u32 d = e.local(12);
    e.wf(d, st(rd<R>(e, lis + 0x50) - (R)p0));
    e.wf(d + 4, st(rd<R>(e, lis + 0x54) - (R)p1));
    e.wf(d + 8, st(rd<R>(e, lis + 0x58) - (R)p2));
    const double len = call_d(e, kVec3Length, d, {});
    e.local_release(mk);
    const u32 band = select_distance_band_a79a40(e, e.r32(kSoundSys), bitsf((float)len));
    if (band != e.r32(s + bandOff)) {
        const u32 old = e.r32(s + 0x48);
        e.w32(s + bandOff, band);
        e.w32(s + 0x48, call_i(e, kFindDistanceType, e.r32(kSoundSys), {old, band}));
    }
    return type_listener_group_a7ba40(e, e.r32(kSoundSys), e.r32(s + 0x48));
}
// group gain +28h: 1 when a group exists, 0 when not (dirty +14h only when it changes; NaN always rewritten)
template <class E> inline void group_gain(E& e, u32 s, bool has) {
    const float y = e.rf(s + 0x28);
    const float want = has ? 1.0f : 0.0f;
    if (!feq(want, y)) {
        e.w8(s + 0x14, 1);
        e.wf(s + 0x28, want);
    }
}

// ================================================================== 00A8A480 SpatialSoundChannel_Update(dt, listener)
template <class R, class E> void spatial_channel_update_impl(E& e, u32 s, u32 dt, u32 lis) {
    if (e.r8(s + 0x15)) return;
    advance_fade_impl<R>(e, s, x87copy(dt));
    pause_timer<R>(e, s, dt);
    const u32 sys = e.r32(kSoundSys);
    if (e.r32(s + 0x54) == 0) {
        channel_create_paused_a7a4c0(e, s);
        e.w32(s + 0x7c, e.r32(sys + 0x140));
    }
    e.w32(s + 0x18, e.r32(s + 0x18) + 1);
    const u32 g = spatial_band_group<R>(e, s, lis, 0x5c, 0x78);
    if (g != e.r32(s + 0x7c)) {
        if (g) call_i(e, kChSetChannelGroup, 0, {e.r32(s + 0x54), g});
        e.w32(s + 0x7c, g);
        group_gain(e, s, g != 0);
        e.w32(s + 0x7c, g);
    }
    if (e.r8(s + 0x14)) {
        const u32 smp = e.r32(s + 0x4c);
        const u32 ch0 = e.r32(s + 0x54);
        const float f = st(rd<R>(e, e.r32(smp + 0x78) + 0x20) * rd<R>(e, s + 0x20));
        call_i(e, kChSetFrequency, 0, {ch0, bitsf(f)});
        const float v = mixed_volume_impl<R>(e, s);
        call_i(e, kChSetVolume, 0, {e.r32(s + 0x54), bitsf(v)});
        if (e.r32(sample_options(e, e.r32(s + 0x4c))) == 1) {
            call_i(e, kChSet3DPanLevel, 0, {e.r32(s + 0x54), x87copy(e.r32(s + 0x40))});
            if (!feq(e.rf(s + 0x40), 1.0f)) {
                const float m0 = mixed_volume_impl<R>(e, s);
                const u32 m = bitsf(st((R)m0 * rd<R>(e, e.r32(kSoundSys) + 4)));
                call_i(e, kChSetSpeakerMix, 0, {e.r32(s + 0x54), m, m, m, m, 0, 0, 0, 0});
            }
        }
        e.w8(s + 0x14, 0);
    }
    if (e.r8(s + 0x74)) {
        u32 mk = e.local_mark();
        const u32 pos = e.local(12), vel = e.local(12);
        for (u32 i = 0; i < 12; i += 4) {
            e.w32(vel + i, e.r32(s + 0x68 + i));
            e.w32(pos + i, e.r32(s + 0x5c + i));
        }
        call_i(e, kChSet3DAttributes, 0, {e.r32(s + 0x54), pos, vel});
        e.local_release(mk);
        e.w8(s + 0x74, 0);
    }
    call_i(e, kChSetPaused, 0, {e.r32(s + 0x54), pause_arg(e, s)});
    e.w8(s + 0x58, e.r8(s + 0x59));
    const u32 nv = call_i(e, vfn(e, s, 0x14), s, {});
    e.w8(s + 0x59, (nv & 0xFF) == 0 ? 1 : 0);
}
template <class E> void spatial_channel_update_a8a480(E& e, u32 s, u32 dt, u32 lis) {
    pc_mode() == PC53 ? spatial_channel_update_impl<double>(e, s, dt, lis) : spatial_channel_update_impl<X24>(e, s, dt, lis);
}

// ================================================================== 00A88FF0 SoundVector_NormalizeVelocity(out) -> eax = out
template <class R, class E> u32 normalize_velocity_impl(E& e, u32 s, u32 out) {
    const R x = (R)fbits(x87copy(e.r32(s)));
    const R y = rd<R>(e, s + 4);
    const R z = rd<R>(e, s + 8);
    const R xx = x * x;
    const R yy = y * y;
    const R s1 = yy + xx;
    const R zz = z * z;
    const float sum = st(s1 + zz);
    const float len = (float)std::sqrt((double)sum);       // CRT sqrt (double) + FSTP dword
    if ((double)len < 9.9999997473787516e-05) {             // fld qword 1e-4f ; fcomip ; jbe
        e.w32(out + 8, 0);
        e.w32(out + 4, 0);
        e.w32(out, 0);
        return out;
    }
    e.wf(out, st(x / (R)len));
    e.wf(out + 4, st(rd<R>(e, s + 4) / (R)len));
    e.wf(out + 8, st(rd<R>(e, s + 8) / (R)len));
    return out;
}
template <class E> u32 normalize_velocity_a88ff0(E& e, u32 s, u32 out) {
    return pc_mode() == PC53 ? normalize_velocity_impl<double>(e, s, out) : normalize_velocity_impl<X24>(e, s, out);
}

// ================================================================== 00A896E0 SoundEvent_FindParameter(out, name) -> eax = out
template <class E> u32 event_find_parameter_a896e0(E& e, u32 s, u32 out, u32 name) {
    const u32 opt = sample_options(e, e.r32(s + 0x4c));
    u32 src = 0;
    bool found = false;
    for (i32 i = 0; i < (i32)e.r32(opt + 0x40); ++i) {
        const u32 ent = e.r32(opt + 0x3c) + (u32)i * 16u;
        if (call_i(e, kStricmp, 0, {e.r32(ent + 0xc), name}) == 0) {
            src = (u32)i * 16u + e.r32(opt + 0x3c);
            found = true;
            break;
        }
    }
    if (!found) src = e.r32(opt + 0x3c);
    const u32 a = e.r32(src), b = e.r32(src + 4);
    e.w32(out, a);
    const u32 c = e.r32(src + 8);
    e.w32(out + 4, b);
    const u32 d = e.r32(src + 0xc);
    e.w32(out + 8, c);
    e.w32(out + 0xc, d);
    return out;
}

// ================================================================== 00A89B80 SoundEvent_SetParameter(idx, value)
template <class E> void event_set_parameter_a89b80(E& e, u32 s, u32 idx, u32 value) {
    if (!((i32)e.r32(s + 0x5c) > (i32)idx)) {
        e.w8(s + 0x64, 1);
        call_v(e, kEventParamsResize, s + 0x58, {idx + 1});
    }
    const u32 ent = e.r32(s + 0x58) + idx * 12u;
    if (!feq(fbits(value), e.rf(ent))) {
        e.w8(ent + 4, 1);
        e.w32(ent, value);
        e.w8(s + 0x64, 1);
    }
}

// ================================================================== 00A89560 SoundEvent_UpdateParameters
template <class E> void event_update_parameters_a89560(E& e, u32 s) {
    if (!e.r8(s + 0x64)) return;
    const bool any = (i32)e.r32(s + 0x5c) > 0;
    e.w8(s + 0x64, 0);
    if (!any) return;
    for (i32 i = 0; i < (i32)e.r32(s + 0x5c); ++i) {
        const u32 off = (u32)i * 12u;
        const u32 flag = e.r32(s + 0x58) + off + 4;
        if (!e.r8(flag)) continue;
        e.w8(flag, 0);
        u32 ent = e.r32(s + 0x58) + off;
        if (e.r32(ent + 8) == 0) {
            const u32 r = call_i(e, kEvGetParameterByIndex, 0, {e.r32(s + 0x54), (u32)i, ent + 8});
            fm_check_mem(e, r);
        }
        ent = e.r32(s + 0x58) + off;
        const u32 r = call_i(e, kEpSetValue, 0, {e.r32(ent + 8), x87copy(e.r32(ent))});
        fm_check_mem(e, r);
    }
}

// ================================================================== 00A89170 SoundEvent_Stop(now) (vt +08)
// *** FMOD Event stop logic: soft stop of an event with neither a "Stop" nor a "Loop" parameter does NOTHING
// (only +51h = 1, +15h stays 0): the event keeps playing until FMOD ends it.
template <class E> void event_stop_a89170(E& e, u32 s, u32 now) {
    const u32 ev = e.r32(s + 0x54);
    e.w8(s + 0x51, 1);
    if (!ev) { e.w8(s + 0x15, 1); return; }
    u32 mk = e.local_mark();
    const u32 p = e.local(4);
    e.w32(p, 0);
    call_i(e, kEvGetParameter, 0, {ev, kStrStop, p});
    if ((now & 0xFF) != 0 || e.r32(p) != 0) {
        call_i(e, kEvStop, 0, {e.r32(s + 0x54), 1});
        e.local_release(mk);
        return;
    }
    const u32 q = e.local(4);
    e.w32(q, 0);
    call_i(e, kEvGetParameter, 0, {e.r32(s + 0x54), kStrLoop, q});
    const u32 lp = e.r32(q);
    e.local_release(mk);
    if (lp) call_i(e, kEpKeyOff, 0, {lp});
}

// ================================================================== 00A89770 SpatialSoundEvent_Update(dt, listener)
template <class R, class E> void spatial_event_update_impl(E& e, u32 s, u32 dt, u32 lis) {
    if (e.r8(s + 0x15)) return;
    advance_fade_impl<R>(e, s, x87copy(dt));
    pause_timer<R>(e, s, dt);
    if (e.r32(s + 0x54) == 0) call_v(e, kEventCreateAndStart, s, {});
    e.w32(s + 0x18, e.r32(s + 0x18) + 1);
    const u32 g = spatial_band_group<R>(e, s, lis, 0x6c, 0x88);
    if (g != e.r32(s + 0x68)) {
        if (g) {
            u32 mk = e.local_mark();
            const u32 cg = e.local(4);
            const u32 r = call_i(e, kEvGetChannelGroup, 0, {e.r32(s + 0x54), cg});
            fm_check_mem(e, r);
            call_i(e, kCgAddGroup, 0, {g, e.r32(cg)});
            e.local_release(mk);
        }
        e.w32(s + 0x68, g);
        group_gain(e, s, g != 0);
        e.w32(s + 0x68, g);
    }
    if (e.r8(s + 0x14)) {
        const u32 ev0 = e.r32(s + 0x54);
        const float pitch = st(rd<R>(e, s + 0x20) - (R)1.0);
        call_i(e, kEvSetPitch, 0, {ev0, bitsf(pitch), 0});
        float v = mixed_volume_impl<R>(e, s);
        if (!feq(e.rf(s + 0x40), 1.0f)) v = st(rd<R>(e, e.r32(kSoundSys) + 4) * (R)v);
        call_i(e, kEvSetVolume, 0, {e.r32(s + 0x54), x87copy(bitsf(v))});
        e.w8(s + 0x14, 0);
    }
    if (e.r8(s + 0x84)) {
        u32 mk = e.local_mark();
        const u32 n = e.local(12), pos = e.local(12), vel = e.local(12), ori = e.local(12);
        const u32 r = normalize_velocity_impl<R>(e, s + 0x78, n);
        for (u32 i = 0; i < 12; i += 4) e.w32(ori + i, e.r32(r + i));
        for (u32 i = 0; i < 12; i += 4) e.w32(vel + i, e.r32(s + 0x78 + i));
        for (u32 i = 0; i < 12; i += 4) e.w32(pos + i, e.r32(s + 0x6c + i));
        call_i(e, kEvSet3DAttributes, 0, {e.r32(s + 0x54), pos, vel, ori});
        e.local_release(mk);
        e.w8(s + 0x84, 0);
    }
    event_update_parameters_a89560(e, s);
    call_i(e, kEvSetPaused, 0, {e.r32(s + 0x54), pause_arg(e, s)});
}
template <class E> void spatial_event_update_a89770(E& e, u32 s, u32 dt, u32 lis) {
    pc_mode() == PC53 ? spatial_event_update_impl<double>(e, s, dt, lis) : spatial_event_update_impl<X24>(e, s, dt, lis);
}

// ================================================================== 00A87BF0 SoundSystem_Update(a0, vec3 by value)
template <class E> void sound_system_update_a87bf0(E& e, u32 s, u32 a0, u32 f0, u32 f1, u32 f2) {
    const u32 v = e.r32(s + 0x10c);
    if (v != e.r32(s + 0x110)) e.w32(s + 0x110, v);
    call_v(e, kSoundUpdateBase, s, {a0, f0, f1, f2});
}

// ================================================================== 00A7F890 SoundManager_SetClassPaused(idx, paused)
template <class E> void set_class_paused_a7f890(E& e, u32 s, u32 idx, u32 paused) {
    const u32 tbl = s + 0x98;
    if (!((i32)idx < (i32)e.r32(s + 0x9c))) call_v(e, kClassTableResize, tbl, {idx + 1});
    const u8 bl = (u8)paused;
    if (e.r8(e.r32(e.r32(tbl) + idx * 4u) + 0xc) == bl) return;
    if (!((i32)idx < (i32)e.r32(tbl + 4))) call_v(e, kClassTableResize, tbl, {idx + 1});
    e.w8(e.r32(e.r32(tbl) + idx * 4u) + 0xc, bl);
}

}  // namespace aup
