// aup_sound2.h - audio port, turn 2 (port_audio_1211 luot 2, claude3, 11/12/2026). CHUA THU trong game.
//
// Same rules as aup_sound.h (capstone asm in ..\asm\ and ..\asm2\, template over Env, R = X24 (PC24) | double (PC53)).
// This file: per-frame system update (UpdateBase / RunJob / GetSoundListener), instance life cycle (construct,
// destruct, tracked sound, event create/start), DSP / channel-group configuration helpers, sample cache helpers.
// Every SEH frame of the exe (fs:[0] push/pop) is dropped: it only matters when a child throws, which these never do
// in the game (operator new failure = abort). Interlocked* are called through the exe IAT (e.r32(slot)), so the
// harness can stub them and the hybrid keeps the real kernel32 atomics.
#pragma once
#include "aup_sound.h"

namespace aup {

// ------------------------------------------------------------------ globals / children (turn 2)
constexpr u32 kClockG = ::game::exe::var::timer;            // clock object (vt+14 -> const Timestamp*)
constexpr u32 kFrameHookG = ::game::exe::var::mission::dialogs;        // optional listener of the sound frame (vt+04(dt))
constexpr u32 kInstanceSerialG = ::game::exe::var::data::data_F8BBD4;   // running id of SoundInstance (+08)
constexpr u32 kInterfaceG = ::game::exe::var::view;        // Interface* (RunJob -> GetSoundListener this)
constexpr u32 kCameraHostG = ::game::exe::var::theGame;       // +1ED4 active camera, +19FC transform
constexpr u32 kVelocitySrcG = ::game::exe::var::playerObject;      // optional velocity provider (vt+34)
constexpr u32 kDefaultVelG = ::game::exe::var::nowhere;       // 3 floats
constexpr u32 kEmptyStrG = ::game::exe::var::data::data_F8BBEF;         // "" used when a sample has no event name
constexpr u32 kIatInc = ::game::exe::var::imports::interlockedIncrement;            // IAT InterlockedIncrement
constexpr u32 kIatDec = ::game::exe::var::imports::interlockedDecrement;            // IAT InterlockedDecrement
constexpr u32 kTimestampSubtract = ::game::exe::fn::other::BSP_Timestamp_Subtract; // thiscall(Timestamp*)(out, other) -> eax = out, ret 8
constexpr u32 kSysGetChannelsPlaying = ::game::exe::fn::sound::fn_A4C296; // FMOD::System::getChannelsPlaying(int*) thunk
constexpr u32 kEntryEraseSwapLast = ::game::exe::fn::sound::BSP_SoundEntryArray_EraseSwapLast; // thiscall(array)(iterator*), ret 4
constexpr u32 kEntryAppend = ::game::exe::fn::sound::SoundEntryArray_Append;       // thiscall(array)(SoundInstance**), ret 4
constexpr u32 kRefreshWorld = ::game::exe::fn::node::refreshWorld;      // thiscall(Transform), ret 0
constexpr u32 kEvStart = ::game::exe::fn::other::fn_C2DFA4;           // FMOD::Event::start thunk
constexpr u32 kFree = ::game::exe::fn::ship::deleteSlot;              // cdecl free (operator delete)
constexpr u32 kFree2 = ::game::exe::fn::crt::free;             // cdecl free (vector storage)
constexpr u32 kMemcpy = ::game::exe::fn::other::memcpy;            // cdecl memcpy(dst, src, n)
constexpr u32 kStrResize = ::game::exe::fn::other::BSP_NativeString_Resize;         // thiscall(NativeString)(len, keep), ret 8
constexpr u32 kPoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton;           // SizedStoragePool* GetSingleton() (no args)
constexpr u32 kPoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;        // thiscall(pool)(ptr, size, 1), ret 0x0C
constexpr u32 kRefDestroyBase = ::game::exe::fn::counted::end;    // thiscall(obj), ret 0
constexpr u32 kRetainedSrcDestruct = ::game::exe::fn::sound::BSP_SoundRetainedSourceRecord_Destruct; // thiscall(record), ret 0
constexpr u32 kChannelDestruct = ::game::exe::fn::sound::BSP_SoundChannel_Destruct;   // thiscall(channel), ret 0
constexpr u32 kVtSoundInstance = ::game::exe::var::rdata::soundVtable;
constexpr u32 kVtRefCounted = ::game::exe::vtable::EffectsCounted;
constexpr u32 kVtSoundEvent = ::game::exe::var::rdata::soundEventVtable;

inline double dv(double x) { return x; }
inline double dv(X24 x) { return x.v; }

template <class E> inline u32 iat_inc(E& e, u32 p) { return call_i(e, e.r32(kIatInc), 0, {p}); }
template <class E> inline u32 iat_dec(E& e, u32 p) { return call_i(e, e.r32(kIatDec), 0, {p}); }
// intrusive ref (count at +4): InterlockedDecrement -> 0 -> vt+00 (no stack args)
template <class E> inline void ref_release(E& e, u32 o) {
    if (iat_dec(e, o + 4) == 0) call_v(e, vfn(e, o, 0), o, {});
}
// SizedStoragePool::ReturnBlock(p, n, 1) after GetSingleton() (exe pushes the 3 args before GetSingleton)
template <class E> inline void pool_return(E& e, u32 p, u32 n) {
    const u32 pool = call_i(e, kPoolGet, 0, {});
    call_v(e, kPoolReturn, pool, {p, n, 1});
}
// 004134F0 Matrix_Copy4x4X87 (FLD/FSTP dword x16, inlined)
template <class E> inline void copy4x4_x87(E& e, u32 dst, u32 src) {
    for (u32 i = 0; i < 64; i += 4) e.w32(dst + i, x87copy(e.r32(src + i)));
}
template <class E> inline void identity4x4(E& e, u32 m) {
    for (u32 i = 0; i < 16; ++i) e.w32(m + 4 * i, (i % 5 == 0) ? kOne : 0u);
}

// ================================================================== 00A7E630 SoundSystem_UpdateBase(matrix*, vel x, y, z)
// Frame update: dt from the clock, optional frame hook, FMOD getChannelsPlaying, listener velocity filter
// (|v|1 >= 50/dt or >= 600 -> zero, |v|1 = |x|+|y|+|z| after subtracting the previous |position| sum), listener
// matrix copy, instance Update(dt, listener) loop (+168h counts vt+24 == true), EventSystem set3DListenerAttributes +
// update, then the reap loop: RefreshEnded, IsCompleted, IsNonvirtual -> RequestStop(0) + EraseSwapLast (+164h).
// dt = (float)(int64 A / int64 B): exact when |A|, |B| < 2^53 (QPC deltas / frequency; bigger = threshold rule).
template <class R, class E> void update_base_impl(E& e, u32 s, u32 a0, u32 f0, u32 f1, u32 f2) {
    const u32 clk = e.r32(kClockG);
    const u32 tp = call_i(e, vfn(e, clk, 0x14), clk, {});
    const u32 t0 = e.r32(tp), t1 = e.r32(tp + 4), t2 = e.r32(tp + 8), t3 = e.r32(tp + 12);
    const u32 mk = e.local_mark();
    const u32 T = e.local(16), out = e.local(16);
    e.w32(T, t0); e.w32(T + 4, t1); e.w32(T + 8, t2); e.w32(T + 12, t3);
    const u32 r = call_i(e, kTimestampSubtract, T, {out, s + 0x118});
    const int64_t A = (int64_t)((uint64_t)e.r32(r) | ((uint64_t)e.r32(r + 4) << 32));
    const int64_t B = (int64_t)((uint64_t)e.r32(r + 8) | ((uint64_t)e.r32(r + 12) << 32));
    const double q = (double)A / (double)B;                   // fild, fild, fdivp
    e.w32(s + 0x118, t0); e.w32(s + 0x11c, t1); e.w32(s + 0x120, e.r32(T + 8)); e.w32(s + 0x124, e.r32(T + 12));
    const float dt = st(R(q));
    const u32 dtb = x87copy(bitsf(dt));
    const u32 hk = e.r32(kFrameHookG);
    if (hk) call_v(e, vfn(e, hk, 4), hk, {dtb});
    {
        const u32 cnt = e.local(4);
        e.w32(cnt, 0);
        call_i(e, kSysGetChannelsPlaying, 0, {e.r32(s + 0x44), cnt});
    }
    if (e.r8(s + 0x69)) { e.local_release(mk); return; }
    const u32 L = s + 0xa4;
    const float ax = fbits(f0 & 0x7FFFFFFFu), ay = fbits(f1 & 0x7FFFFFFFu), az = fbits(f2 & 0x7FFFFFFFu);
    const float b0 = fbits(e.r32(s + 0xb8) & 0x7FFFFFFFu), b1 = fbits(e.r32(s + 0xbc) & 0x7FFFFFFFu),
                b2 = fbits(e.r32(s + 0xc0) & 0x7FFFFFFFu);
    const float a1 = st((R(ay) + R(ax)) + R(az));
    const float d1 = st(((R(a1) - R(b0)) + R(b1)) + R(b2));
    const float ad = fbits(bitsf(d1) & 0x7FFFFFFFu);
    const R thr = R(50.0) / R(dt);
    bool zero;
    if (dv(R(ad)) >= dv(thr)) zero = true;                     // fcomi ; jae (unordered -> not taken)
    else zero = dv((R(ay) + R(ax)) + R(az)) >= 600.0;          // jb keeps (unordered keeps)
    e.w32(L + 0x14, zero ? 0u : f0);
    e.w32(L + 0x18, zero ? 0u : f1);
    e.w32(L + 0x1c, zero ? 0u : f2);
    copy4x4_x87(e, L + 0x20, a0);
    for (u32 o = 0x40; o <= 0x48; o += 4) e.w32(L + o, x87copy(e.r32(L + o)));
    u32 pos[3], vel[3], fwd[3], up[3];
    for (u32 i = 0; i < 3; ++i) {
        pos[i] = e.r32(L + 0x50 + 4 * i);
        vel[i] = e.r32(L + 0x14 + 4 * i);
        fwd[i] = e.r32(L + 0x40 + 4 * i);
        up[i] = e.r32(L + 0x30 + 4 * i);
    }
    const u32 arr = s + 0x8c;
    {
        u32 p = e.r32(arr);
        const u32 end = p + e.r32(arr + 4) * 4u;
        for (; p != end; p += 4) {
            u32 in = e.r32(p);
            call_v(e, vfn(e, in, 0x30), in, {dtb, L});                 // Update(dt, listener)
            in = e.r32(p);
            if (call_i(e, vfn(e, in, 0x24), in, {}) & 0xFF) e.w32(s + 0x168, e.r32(s + 0x168) + 1);
        }
    }
    {
        const u32 lp = e.local(12), lv = e.local(12), lf = e.local(12), lu = e.local(12);
        for (u32 i = 0; i < 3; ++i) {
            e.w32(lp + 4 * i, pos[i]); e.w32(lv + 4 * i, vel[i]);
            e.w32(lf + 4 * i, fwd[i]); e.w32(lu + 4 * i, up[i]);
        }
        const u32 es = e.r32(s + 0x48);
        call_i(e, vfn(e, es, 0x7c), es, {es, 0, lp, lv, lf, lu});  // EventSystem::set3DListenerAttributes
        const u32 es2 = e.r32(s + 0x48);
        call_i(e, vfn(e, es2, 8), es2, {es2});                        // EventSystem::update
    }
    const u32 it = e.local(4);
    u32 p = e.r32(arr);
    while (p != e.r32(arr) + e.r32(arr + 4) * 4u) {
        u32 in = e.r32(p);
        call_i(e, vfn(e, in, 0x10), in, {});                          // RefreshEnded
        in = e.r32(p);
        const u32 done = call_i(e, vfn(e, in, 0x0c), in, {}) & 0xFF;  // IsCompleted
        in = e.r32(p);
        const u32 nv = call_i(e, vfn(e, in, 0x14), in, {}) & 0xFF;    // IsNonvirtual
        bool reap;
        if (done) reap = true;
        else if (nv) reap = false;
        else {
            const u32 o = e.r32(p);
            reap = e.r8(o + 0x50) == 0 && (i32)e.r32(o + 0x18) > 5;   // virtual, not retained, updated > 5 times
        }
        if (!reap) { p += 4; continue; }
        in = e.r32(p);
        call_v(e, vfn(e, in, 0x08), in, {0});                         // RequestStop(soft)
        e.w32(it, p);
        call_v(e, kEntryEraseSwapLast, arr, {it});
        e.w32(s + 0x164, e.r32(s + 0x164) + 1);
    }
    e.local_release(mk);
}
template <class E> void update_base_a7e630(E& e, u32 s, u32 a0, u32 f0, u32 f1, u32 f2) {
    pc_mode() == PC53 ? update_base_impl<double>(e, s, a0, f0, f1, f2) : update_base_impl<X24>(e, s, a0, f0, f1, f2);
}

// ================================================================== 0068A670 Interface_GetSoundListener(matrix*, vel*)
// *** exe bug kept: when |v|^2 > 10000 the exe takes sqrt of the COMPARISON RESULT (cvtsi2ss of the bool, = 1.0)
// and scales v by 100 / 1 = 100 instead of clamping |v| to 100.
template <class R, class E> void get_sound_listener_impl(E& e, u32 s, u32 mat, u32 vel) {
    const u32 mk = e.local_mark();
    u32 g = e.r32(kCameraHostG);
    u32 src;
    if (e.r32(g + 0x1ed4)) {
        const u32 cam = e.r32(g + 0x1ed4);
        const u32 loc = e.local(64);
        src = call_i(e, vfn(e, cam, 0x120), cam, {loc});
    } else if (e.r32(g + 0x19fc)) {
        const u32 t = e.r32(g + 0x19fc);
        if (!(e.r8(t + 0x5c) & 2)) call_v(e, kRefreshWorld, t, {});
        src = t + 0xf0;
    } else {
        src = e.local(64);
        identity4x4(e, src);
    }
    copy4x4_x87(e, mat, src);
    const u32 vp = e.r32(kVelocitySrcG);
    if (vp) {
        const u32 t = e.r32(s + 4);
        if (t != 0x29 && t != 0x2b && t != 0x2c && t != 0x2d && t != 0x34) {
            const u32 loc = e.local(12);
            const u32 r = call_i(e, vfn(e, vp, 0x34), vp, {loc});
            e.w32(vel, x87copy(e.r32(r)));
            e.w32(vel + 4, x87copy(e.r32(r + 4)));
            e.w32(vel + 8, x87copy(e.r32(r + 8)));
            e.local_release(mk);
            return;
        }
    }
    g = e.r32(kCameraHostG);
    if (!e.r32(g + 0x1ed4)) {
        e.w32(vel, e.r32(kDefaultVelG));
        e.w32(vel + 4, e.r32(kDefaultVelG + 4));
        e.w32(vel + 8, e.r32(kDefaultVelG + 8));
        e.local_release(mk);
        return;
    }
    const u32 cam = e.r32(g + 0x1ed4);
    const u32 loc = e.local(12);
    const u32 r = call_i(e, vfn(e, cam, 0x34), cam, {loc});
    e.w32(vel, x87copy(e.r32(r)));
    e.w32(vel + 4, x87copy(e.r32(r + 4)));
    const u32 zb = e.r32(r + 8);
    const u32 yb = x87copy(e.r32(vel + 4));
    e.w32(vel + 8, zb);
    const u32 xb = x87copy(e.r32(vel));
    e.local_release(mk);
    const R x = R(fbits(xb)), y = R(fbits(yb)), z = R(fbits(zb));
    const R xx = x * x;
    const R yy = y * y;
    const R s1 = yy + xx;
    const R zz = z * z;
    const float len2 = st(s1 + zz);
    if (!(len2 > 10000.0f)) return;                      // fcomi ; jbe (unordered -> return)
    const R k = R(100.0) / R((float)std::sqrt(1.0));     // sqrt((float)(len2 > 10000)) = 1 -> 100
    const float kf = st(k);
    e.wf(vel, st(R(fbits(xb)) * R(kf)));
    e.wf(vel + 4, st(R(fbits(yb)) * R(kf)));
    e.wf(vel + 8, st(R(kf) * R(e.rf(vel + 8))));
}
template <class E> void get_sound_listener_68a670(E& e, u32 s, u32 mat, u32 vel) {
    pc_mode() == PC53 ? get_sound_listener_impl<double>(e, s, mat, vel) : get_sound_listener_impl<X24>(e, s, mat, vel);
}

// ================================================================== 004BBD00 SoundFrame_RunJob(job) (arg unused)
template <class E> void run_job_4bbd00(E& e, u32 /*self*/, u32 /*job*/) {
    const u32 mk = e.local_mark();
    const u32 vel = e.local(12), mat = e.local(64);
    e.w32(vel, 0); e.w32(vel + 4, 0); e.w32(vel + 8, 0);
    identity4x4(e, mat);
    get_sound_listener_68a670(e, e.r32(kInterfaceG), mat, vel);
    const u32 sys = e.r32(kSoundSys);
    call_v(e, vfn(e, sys, 4), sys, {mat, e.r32(vel), e.r32(vel + 4), e.r32(vel + 8)});   // SoundSystem::Update
    e.local_release(mk);
}

// ================================================================== 00A7BED0 SoundInstance_DefaultGetVector(out) -> out
template <class E> u32 default_get_vector_a7bed0(E& e, u32 /*self*/, u32 out) {
    e.w32(out, 0); e.w32(out + 4, 0); e.w32(out + 8, 0);
    return out;
}

// ================================================================== 00A894E0 SoundEvent_CreateAndStart
template <class E> void event_create_and_start_a894e0(E& e, u32 s) {
    const u32 es = e.r32(e.r32(kSoundSys) + 0x48);
    u32 name = e.r32(e.r32(s + 0x4c) + 0x64);
    if (!name) name = kEmptyStrG;
    u32 r = call_i(e, vfn(e, es, 0x48), es, {es, name, 2, s + 0x54});   // EventSystem::getEvent(name, INFO_ONLY?, &ev)
    if (r == kFmodErrMemory) call_v(e, kMemStats, e.r32(kSoundSys), {kStrOutOfMem});
    r = call_i(e, kEvStart, 0, {e.r32(s + 0x54)});
    if (r == kFmodErrMemory) call_v(e, kMemStats, e.r32(kSoundSys), {kStrOutOfMem});
    e.w32(s + 0x68, e.r32(e.r32(kSoundSys) + 0x140));
}

// ================================================================== 00A7BD90 SoundInstance_Destruct
template <class E> void instance_destruct_a7bd90(E& e, u32 s) {
    e.w32(s, kVtSoundInstance);
    if (const u32 o = e.r32(s + 0x4c)) { ref_release(e, o); e.w32(s + 0x4c, 0); }
    if (const u32 o = e.r32(s + 0x44)) { ref_release(e, o); e.w32(s + 0x44, 0); }
    if (const u32 p = e.r32(s + 0x10)) pool_return(e, p, e.r32(s + 0xc) + 1);   // NativeString storage
    call_v(e, kRefDestroyBase, s, {});
}

// ================================================================== 00A89C80 SoundEvent_Destruct
template <class E> void event_destruct_a89c80(E& e, u32 s) {
    e.w32(s, kVtSoundEvent);
    if (const u32 ev = e.r32(s + 0x54)) call_i(e, kEvStop, 0, {ev, 0});
    call_v(e, kEventParamsResize, s + 0x58, {0});
    call_v(e, kFree2, 0, {e.r32(s + 0x58)});
    instance_destruct_a7bd90(e, s);
}

// ================================================================== 00A89EE0 SpatialSoundEvent scalar deleting dtor(flags)
template <class E> u32 spatial_event_sdd_a89ee0(E& e, u32 s, u32 flags) {
    event_destruct_a89c80(e, s);
    if (flags & 1) call_v(e, kFree, 0, {s});
    return s;
}

// ================================================================== 00A7DC70 RetainedSoundChannel(scaled air) scalar deleting dtor
template <class E> u32 retained_sdd_a7dc70(E& e, u32 s, u32 flags) {
    call_v(e, kRetainedSrcDestruct, s + 0x5c, {});
    call_v(e, kChannelDestruct, s, {});
    if (flags & 1) call_v(e, kFree, 0, {s});
    return s;
}

// ================================================================== 00A7C480 SoundInstance_Construct(sample, &class, type, retained)
template <class E> u32 instance_construct_a7c480(E& e, u32 s, u32 smp, u32 pcls, u32 type, u32 retained) {
    e.w32(s, kVtRefCounted);
    e.w32(s + 4, 1);
    e.w32(s, kVtSoundInstance);
    e.w32(s + 0xc, 0);
    e.w32(s + 0x10, 0);
    e.w32(s + 0x44, 0);
    e.w32(s + 8, e.r32(kInstanceSerialG));
    e.w32(kInstanceSerialG, e.r32(kInstanceSerialG) + 1);
    e.w32(s + 0x4c, smp);
    iat_inc(e, smp + 4);
    const u32 c = e.r32(pcls);
    const u32 old = e.r32(s + 0x44);
    if (old != c) {
        e.w32(s + 0x44, c);
        if (c) iat_inc(e, c + 4);
        if (old) ref_release(e, old);
    }
    const u32 src = smp + 0x50, dst = s + 0xc;                 // NativeString name copy
    if (dst != src) {
        call_v(e, kStrResize, dst, {e.r32(src), 1});
        if (e.r32(src)) call_i(e, kMemcpy, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
    }
    e.w8(s + 0x14, 1);
    e.w8(s + 0x15, 0);
    e.w32(s + 0x18, 0);
    e.w32(s + 0x24, kOne);
    e.w32(s + 0x30, kOne);
    e.w32(s + 0x2c, kOne);
    e.w32(s + 0x28, kOne);
    e.w32(s + 0x20, kOne);
    e.w32(s + 0x3c, 0);
    e.w32(s + 0x40, kOne);
    e.w32(s + 0x34, 0);
    e.w8(s + 0x38, 0);
    e.w8(s + 0x1c, 0);
    e.w32(s + 0x24, x87copy(e.r32(sample_options(e, e.r32(s + 0x4c)) + 4)));
    e.w32(s + 0x48, type);
    e.w8(s + 0x50, (u8)retained);
    e.w8(s + 0x51, 0);
    return s;
}

// ================================================================== 00A7E490 SoundManager_CreateTrackedSound(out, sample, a, b, c)
// options.mode 0 -> vt+0C (2D channel), 1 -> vt+10 (3D), else *out = null. Non-null -> append to +8Ch (tracked list).
template <class E> u32 create_tracked_sound_a7e490(E& e, u32 s, u32 out, u32 smp, u32 a, u32 b, u32 c) {
    const u32 mode = e.r32(sample_options(e, smp));
    u32 slot;
    if (mode == 0) slot = 0x0c;
    else if (e.r32(sample_options(e, smp)) == 1) slot = 0x10;
    else { e.w32(out, 0); return out; }
    const u32 inst = call_i(e, vfn(e, s, slot), s, {smp, a, b, c});
    const u32 mk = e.local_mark();
    const u32 loc = e.local(4);
    e.w32(loc, inst);
    if (inst) call_v(e, kEntryAppend, s + 0x8c, {loc});
    e.local_release(mk);
    e.w32(out, 0);
    if (inst) {
        e.w32(out, inst);
        iat_inc(e, inst + 4);
        ref_release(e, inst);
    }
    return out;
}

}  // namespace aup
