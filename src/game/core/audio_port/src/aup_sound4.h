// aup_sound4.h - audio port turn 3, part A: SoundSystem / sample loading / small sound helpers (port_audio_1211 luot 3).
// CHUA THU trong game. Read from capstone (asm/*.asm), same Env model as aup_sound*.h. Strings are the exe NativeString
// {+0 length, +4 char*} (storage from SizedStoragePool, freed with ReturnBlock(ptr, len + 1, 1)); every string / Lua /
// FMOD / GUI child stays in the exe and is called through e.call() on locals of the exe size.
#pragma once
#include "aup_sound3.h"

namespace aup {

constexpr u32 kStrAssign = 0x0041E870;        // thiscall(str)(const char*) -> eax, ret 4
constexpr u32 kStrDestroyStorage = 0x0041DD20; // thiscall(str)
constexpr u32 kStrSubstring = 0x00469840;     // thiscall(str)(out, pos, count) -> eax = out, ret 0xC
constexpr u32 kStrConcat = 0x004261A0;        // thiscall(str)(out, const NativeString*) -> eax, ret 8
constexpr u32 kStrCopyConstruct = 0x00426060; // thiscall(str)(const NativeString*), ret 4
constexpr u32 kStrEqualsCI = 0x00425850;      // thiscall(str)(const char*) -> al, ret 4
constexpr u32 kStrAppend = 0x00425E10;        // thiscall(str)(const NativeString*), ret 4
constexpr u32 kStrAssignHeader = 0x00425F40;  // thiscall(str)(const NativeString*), ret 4
constexpr u32 kStrNotEqualCI = 0x00449AF0;    // thiscall(str)(const NativeString*) -> al, ret 4
constexpr u32 kStrAssignCStr = 0x0041E350;    // thiscall(str)(const char*), ret 4
constexpr u32 kStrRFindHeader = 0x00467CF0;   // thiscall(str)(const NativeString*, pos) -> eax, ret 8
constexpr u32 kStrMatchesAt = 0x0043E9A0;     // thiscall(str)(const NativeString*, off) -> al, ret 8
constexpr u32 kStrstr = 0x00BF9440;           // cdecl strstr
constexpr u32 kStrcspn = 0x00BF9A50;          // cdecl strcspn
constexpr u32 kMemmove = 0x00BF87E0;          // cdecl memmove
constexpr u32 kFindClassByName = 0x00A7ACF0;  // thiscall(mgr)(const NativeString*) -> eax, ret 4
constexpr u32 kFindTypeByName = 0x00A7B0A0;   // thiscall(mgr)(const NativeString*) -> eax, ret 4
constexpr u32 kSetClassDuckLevels = 0x00A7AC70; // thiscall(mgr)(mask, float), ret 8
constexpr u32 kStopRetainedPointers = 0x00A7B9C0;
constexpr u32 kClassArrayGrowingSlot = 0x00A7F0F0; // thiscall(array)(class) -> eax, ret 4
constexpr u32 kRetainedCtorAir = 0x00A7DA40;  // thiscall(obj)(sampleRef*, slot) -> eax, ret 8
constexpr u32 kRetainedCtorScaledAir = 0x00A7DB80;
constexpr u32 kRetainedCtorUnderwater = 0x00A7DCD0;
constexpr u32 kSoundRefAdopt = 0x0054D510;    // thiscall(ref*)(SoundInstance*), ret 4
constexpr u32 kVoiceSoundRefAssign = 0x0054D4C0; // thiscall(ref*)(const ref*), ret 4
constexpr u32 kSampleRefAssign = 0x004E7BB0;  // thiscall(ref*)(const ref*), ret 4
constexpr u32 kDescriptorCopy = 0x00A82AE0;   // thiscall(opts)(const desc*), ret 4
constexpr u32 kSndSet3DMinMax = 0x00C2DE9C;   // FMOD::Sound::set3DMinMaxDistance(min, max)
constexpr u32 kSndSetDefaults4 = 0x00C2DE96;  // FMOD::Sound (3 floats)
constexpr u32 kSndGetMode = 0x00C2DEA8;
constexpr u32 kSndSetMode = 0x00C2DE8A;
constexpr u32 kVfsG = 0x0109CEEC;             // VFS / file system object
constexpr u32 kVfsResolve = 0x00BDF4C0;       // thiscall(vfs)(NativeString*) -> al, ret 4
constexpr u32 kSbConstruct = 0x00426500;      // StringBuilder
constexpr u32 kSbAppendCStr = 0x00BD1A60;     // thiscall(sb)(const char*) -> eax = sb, ret 4
constexpr u32 kSbAppendFloat = 0x00BD1D90;    // thiscall(sb)(float) -> eax, ret 4
constexpr u32 kSbAppendInt = 0x00BD1BB0;      // thiscall(sb)(int) -> eax, ret 4
constexpr u32 kSbDestroy = 0x00425F80;
constexpr u32 kTreeIncChecked = 0x00A81AD0;   // thiscall(iterator)
constexpr u32 kTreeInsertUnique = 0x00A83EB0; // thiscall(tree)(out pair*, const value*), ret 8
constexpr u32 kGetResourceOwner = 0x00A79910; // thiscall(sys) -> eax
constexpr u32 kLoadOrClone = 0x00A84740;      // thiscall(owner)(name*, opts*, 0, 1) -> eax, ret 0x10
constexpr u32 kLoadEventGroup = 0x00A83850;
constexpr u32 kReadEventParameters = 0x00A828B0;
constexpr u32 kTsConstructForFile = 0x00BEF2E0; // thiscall(scanner)(NativeString by value, 0) -> eax, ret 0xC
constexpr u32 kTsPeek = 0x00BEE8E0;           // -> const char*
constexpr u32 kTsAccept = 0x00BEE800;
constexpr u32 kTsAcceptKeyword = 0x008D4390;  // thiscall(scanner)(const char*) -> al, ret 4
constexpr u32 kTsReadFloat = 0x00BEF170;      // thiscall(scanner)(bool* ok) -> ST0, ret 4
constexpr u32 kTsReadInt = 0x00BEF100;        // thiscall(scanner)(bool* ok) -> eax, ret 4
constexpr u32 kTsUnknown = 0x008D5B20;
constexpr u32 kTsDestruct = 0x00BEF220;
constexpr u32 kLuaGetString = 0x00B662B0;     // thiscall(ref) -> const char*
constexpr u32 kSysCreateDspByType = 0x00C2DE54; // FMOD::System::createDSPByType(type, DSP**)
constexpr u32 kDspSetParameter = 0x00C2DE4E;  // FMOD::DSP::setParameter(index, float)
constexpr u32 kIatEnterCs = 0x00CE2218;       // IAT EnterCriticalSection
constexpr u32 kIatLeaveCs = 0x00CE2210;       // IAT LeaveCriticalSection
constexpr u32 kFtolSse2G = 0x0109EEA4;
constexpr u32 kSampleParamsResize = 0x0093F950;   // thiscall(vector)(n), ret 4 (exe child; ported as 93f950 too)        // CRT __sse2_available (read by _ftol2 0xBF7420)

// ---------------------------------------------------------------- NativeString helpers (inlined exe sequences)
// copy-assign: if (dst != src) { Resize(dst, src.len, 1); if (src.len) memcpy(dst.ptr, src.ptr, dst.len); }
template <class E> inline void str_copy(E& e, u32 dst, u32 src) {
    if (dst == src) return;
    call_v(e, kStrResize, dst, {e.r32(src), 1});
    if (e.r32(src)) call_i(e, kMemcpy, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
}
template <class E> inline void str_zero(E& e, u32 s) { e.w32(s, 0); e.w32(s + 4, 0); }
template <class E> inline void str_destroy(E& e, u32 s) {
    if (const u32 p = e.r32(s + 4)) pool_return(e, p, e.r32(s) + 1);
}
// zero + Resize(n) + memcpy(cstr, len + 1): the exe "NativeString s(literal)" inline sequence
template <class E> inline void str_literal(E& e, u32 s, u32 n, u32 cstr) {
    str_zero(e, s);
    call_v(e, kStrResize, s, {n, 1});
    if (const u32 p = e.r32(s + 4)) call_i(e, kMemcpy, 0, {p, cstr, e.r32(s) + 1});
}
template <class E> inline bool al_of(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return (call_i(e, target, ecx, a) & 0xFF) != 0;
}
// _ftol2 (0xBF7420) with __sse2_available = 1 (game): fstp qword + cvttsd2si -> int32, 0x80000000 if NaN / out of range
inline u32 ftol2_sse(double d) {
    if (!(d > -2147483649.0 && d < 2147483648.0)) return 0x80000000u;
    return (u32)(i32)d;
}

// ================================================================== 00A7E240 SoundSystem_Close
template <class E> void close_a7e240(E& e, u32 s) {
    call_v(e, kStopRetainedPointers, s, {});
    const u32 dec = e.r32(kIatDec);
    while (e.r32(s + 0x90) != 0) {
        const u32 n = e.r32(s + 0x90);
        const u32 slot = e.r32(s + 0x8c) + n * 4u - 4u;
        if (const u32 o = e.r32(slot)) {
            if (call_i(e, dec, 0, {o + 4}) == 0) call_v(e, vfn(e, o, 0), o, {});
            e.w32(slot, 0);
        }
        e.w32(s + 0x90, e.r32(s + 0x90) - 1u);
    }
    const u32 mk = e.local_mark();
    const u32 mat = e.local(64);
    for (int k = 0; k < 2; ++k) {     // two identity listener updates (vt+04 Update(matrix*, vec3 0))
        identity4x4(e, mat);
        call_v(e, vfn(e, s, 4), s, {mat, 0, 0, 0});
    }
    e.local_release(mk);
    if (const u32 o = e.r32(s + 0x54)) call_v(e, vfn(e, o, 0), o, {1});
    const u32 es = e.r32(s + 0x48);
    const u32 f = vfn(e, es, 4);
    fm_check_stats(e, call_i(e, f, f, {es}));        // EventSystem::release
}

// ================================================================== 00A7F2F0 SoundSystem_SetRetainedChannel(sampleRef*, kind)
// kind 0 = air (0x70 bytes, ctor A7DA40), 1 = scaled air (0x74, A7DB80), 2 = underwater (0x70, A7DCD0); class
// "ce7860" looked up by name, slot from the class array +98h, the new channel appended to +8Ch and kept in +74h[kind].
template <class E> void set_retained_channel_a7f2f0(E& e, u32 s, u32 smpref, u32 kind) {
    if (e.r8(s + 0x70) == 0) return;
    const u32 slot80 = s + 0x80 + kind * 4u;
    if (e.r32(slot80) == e.r32(smpref)) return;
    const u32 slot74 = s + 0x74 + kind * 4u;
    if (const u32 ch = e.r32(slot74)) call_v(e, vfn(e, ch, 8), ch, {0});
    const u32 mk = e.local_mark();
    const u32 ref = e.local(4), str = e.local(8);
    e.w32(ref, 0);
    if (kind <= 2) {
        const u32 size = kind == 1 ? 0x74u : 0x70u;
        const u32 ctor = kind == 0 ? kRetainedCtorAir : (kind == 1 ? kRetainedCtorScaledAir : kRetainedCtorUnderwater);
        const u32 obj = call_i(e, kOpNew, 0, {size});
        u32 r = 0;
        if (obj) {
            call_i(e, kStrAssign, str, {0xCE7860});
            const u32 cls = call_i(e, kFindClassByName, e.r32(kSoundSys), {str});
            const u32 slot = call_i(e, kClassArrayGrowingSlot, s + 0x98, {cls});
            r = call_i(e, ctor, obj, {smpref, slot});
        }
        call_v(e, kSoundRefAdopt, ref, {r});
        if (obj) call_v(e, kStrDestroyStorage, str, {});
    }
    call_v(e, kEntryAppend, s + 0x8c, {ref});
    call_v(e, kVoiceSoundRefAssign, slot74, {ref});
    call_v(e, kSampleRefAssign, slot80, {smpref});
    if (const u32 o = e.r32(ref)) ref_release(e, o);
    e.local_release(mk);
}

// ================================================================== 00A7D120 SoundManager_PushPopSpeechDuck(bool push)
// counter +16Ch; on 0 -> 1 (push) duck level 0.5, on 1 -> 0 (pop) level 1.0, for every class except the three named
// ones: mask = (-1 << Y) - (1 << A) - (1 << C) + 0xFFFF (shift counts mod 32 as x86 SHL).
template <class E> void push_pop_speech_duck_a7d120(E& e, u32 s, u32 push) {
    u32 level;
    if (push & 0xFF) {
        const u32 c = e.r32(s + 0x16c);
        e.w32(s + 0x16c, c + 1);
        if (c) return;
        level = 0x3F000000u;
    } else {
        const u32 c = e.r32(s + 0x16c) - 1u;
        e.w32(s + 0x16c, c);
        if (c) return;
        level = kOne;
    }
    const u32 mk = e.local_mark();
    const u32 A = e.local(8), Y = e.local(8), C = e.local(8);
    call_i(e, kStrAssign, A, {0xCE7848});
    call_i(e, kStrAssign, Y, {0xCEF890});
    call_i(e, kStrAssign, C, {0xD15B08});
    const u32 sys = e.r32(kSoundSys);
    u32 m = 0xFFFFFFFFu << (call_i(e, kFindClassByName, sys, {Y}) & 31);
    m -= 1u << (call_i(e, kFindClassByName, sys, {A}) & 31);
    m -= 1u << (call_i(e, kFindClassByName, sys, {C}) & 31);
    m += 0xFFFF;
    call_v(e, kSetClassDuckLevels, sys, {m, level});
    str_destroy(e, C);
    str_destroy(e, Y);
    str_destroy(e, A);
    e.local_release(mk);
}

// ================================================================== 00A83120 SoundSample_ApplySettings(descriptor by value, 0x48 bytes)
// desc = address of the by-value descriptor (the caller's stack in the game). The callee owns it: its parameter vector
// (+3Ch) is resized to 0 and freed at the end, like the exe.
template <class E> void apply_settings_a83120(E& e, u32 s, u32 desc) {
    const u32 opt = s + 8;
    call_v(e, kDescriptorCopy, opt, {desc});
    u32 r = call_i(e, kSndSet3DMinMax, 0, {sample_fmod_sound(e, s), x87copy(e.r32(s + 0x14)), x87copy(e.r32(s + 0x18))});
    fm_check_mem(e, r);
    r = call_i(e, kSndSetDefaults4, 0, {sample_fmod_sound(e, s), x87copy(e.r32(s + 0x38)), x87copy(e.r32(s + 0x3c)), 0});
    fm_check_mem(e, r);
    const u32 mk = e.local_mark();
    const u32 mode = e.local(4);
    r = call_i(e, kSndGetMode, 0, {sample_fmod_sound(e, s), mode});
    fm_check_mem(e, r);
    u32 m = e.r32(mode);
    m = e.r8(s + 0x28) ? ((m & 0xFFEFFFFFu) | 0x200000u) : ((m & 0xFFDFFFFFu) | 0x100000u);
    m = e.r8(s + 0x1c) ? ((m & 0xFFFFFDFFu) | 0x100u) : ((m & 0xFFFFFEFFu) | 0x200u);
    e.w32(mode, m);
    r = call_i(e, kSndSetMode, 0, {sample_fmod_sound(e, s), m});
    fm_check_mem(e, r);
    const u32 nm = s + 0x50;
    if (const u32 p = e.r32(s + 0x54)) {
        const u32 q = call_i(e, kStrstr, 0, {p, 0xCF779C});
        if (q && q - e.r32(nm + 4) != 0xFFFFFFFFu) {
            const u32 fs = e.r32(kVfsG);
            const u32 file = call_i(e, vfn(e, fs, 4), fs, {nm, 0x35});
            if (file) {
                const u32 sb = e.local(0x20);
                call_v(e, kSbConstruct, sb, {});
                const u32 sEbp = e.r8(s + 0x28) ? 0xD5B108u : 0xCE3A0Cu;
                const u32 sEdx = e.r8(s + 0x40) ? 0xD5B0FCu : 0xCE3A0Cu;
                const u32 sEcx = e.r8(s + 0x1d) ? 0xD5B0F4u : 0xCE3A0Cu;
                const u32 sEax = e.r32(opt) == 1 ? 0xD5B0F0u : 0xD5B0ECu;
                // operands are pushed (FLD/FSTP copies) before the chain runs: read in push order
                const u32 f3c = x87copy(e.r32(s + 0x3c)), f38 = x87copy(e.r32(s + 0x38)), f18 = x87copy(e.r32(s + 0x18));
                const u32 b1c = e.r8(s + 0x1c);
                const u32 f14 = x87copy(e.r32(s + 0x14)), f10 = x87copy(e.r32(s + 0x10)), f0c = x87copy(e.r32(s + 0xc));
                struct Op { u32 fn, v; };
                const Op ops[18] = {{kSbAppendCStr, sEax}, {kSbAppendCStr, 0xD5B094}, {kSbAppendFloat, f0c},
                                    {kSbAppendCStr, 0xD5B09C}, {kSbAppendFloat, f10}, {kSbAppendCStr, sEcx},
                                    {kSbAppendCStr, 0xD5B0A4}, {kSbAppendFloat, f14}, {kSbAppendCStr, 0xD5B0B4},
                                    {kSbAppendFloat, f18}, {kSbAppendCStr, 0xD5B0C4}, {kSbAppendInt, b1c},
                                    {kSbAppendCStr, sEdx}, {kSbAppendCStr, sEbp}, {kSbAppendCStr, 0xD5B0D4},
                                    {kSbAppendFloat, f38}, {kSbAppendCStr, 0xD5B0E0}, {kSbAppendFloat, f3c}};
                u32 c = sb;
                for (const Op& o : ops) c = call_i(e, o.fn, c, {o.v});
                if (e.r8(s + 0x1e)) {
                    const u32 f24 = x87copy(e.r32(s + 0x24)), f20 = x87copy(e.r32(s + 0x20));
                    c = call_i(e, kSbAppendCStr, sb, {0xD5B07C});
                    c = call_i(e, kSbAppendFloat, c, {f20});
                    c = call_i(e, kSbAppendCStr, c, {0xCE3A90});
                    call_i(e, kSbAppendFloat, c, {f24});
                }
                call_v(e, vfn(e, file, 0x5c), file, {sb, 0});
                call_v(e, kSbDestroy, sb, {});
                call_v(e, vfn(e, file, 4), file, {1});
            }
        }
    }
    e.local_release(mk);
    call_v(e, kSampleParamsResize, desc + 0x3c, {0});
    call_v(e, kFree2, 0, {e.r32(desc + 0x3c)});
}

// ================================================================== 00A83FD0 SoundSampleCache_AcquireByName(out ref*, name) -> out
// Tree walk (checked iterators, IncrementChecked in the exe): key == name (len + _stricmp) or one is a path suffix of
// the other at a '/' or '\' boundary (MatchesAtOffset). Found -> InterlockedIncrement + *out = sample; else vt+04
// creates the sample and InsertUnique({name, sample}).
template <class E> u32 acquire_by_name_a83fd0(E& e, u32 c, u32 out, u32 name) {
    const u32 mk = e.local_mark();
    const u32 K = e.local(8), it = e.local(8);
    str_zero(e, K);
    str_copy(e, K, name);
    e.w32(it, c + 4);
    e.w32(it + 4, e.r32(e.r32(c + 8)));
    for (;;) {
        const u32 end = e.r32(c + 8);
        const u32 cont = e.r32(it), node = e.r32(it + 4);
        if (cont == 0 || cont != c + 4) invalid_param(e);
        if (node == end) {
            // ---- not found: create + insert
            const u32 smp = call_i(e, vfn(e, c, 4), c, {K});
            const u32 L = e.local(12), M = e.local(12), res = e.local(8);
            str_zero(e, L);
            call_v(e, kStrResize, L, {e.r32(name), 1});
            const u32 lsz = e.r32(L);
            if (e.r32(name)) call_i(e, kMemcpy, 0, {e.r32(L + 4), e.r32(name + 4), lsz});
            e.w32(L + 8, smp);
            str_zero(e, M);
            call_v(e, kStrResize, M, {lsz, 1});
            const u32 mptr = e.r32(M + 4);
            if (lsz) call_i(e, kMemcpy, 0, {mptr, e.r32(L + 4), e.r32(M)});
            e.w32(M + 8, smp);
            call_v(e, kTreeInsertUnique, c + 4, {res, M});   // ecx = edi = this + 4 (tree object)
            if (mptr) pool_return(e, mptr, e.r32(M) + 1);
            if (const u32 lp = e.r32(L + 4)) pool_return(e, lp, lsz + 1);
            e.w32(out, smp);
            break;
        }
        if (cont == 0) invalid_param(e);
        if (node == e.r32(cont + 4)) invalid_param(e);
        const u32 key = node + 0xc;
        const u32 kl = e.r32(key), nl = e.r32(name);
        bool match = false;
        if (kl == nl) {
            i32 cmp;
            if (kl == 0) cmp = nl != 0 ? -1 : 0;
            else if (nl == 0) cmp = 1;
            else cmp = (i32)call_i(e, kStricmp, 0, {e.r32(key + 4), e.r32(name + 4)});
            match = cmp == 0;
        }
        if (!match && kl != nl) {
            const u32 Lg = kl > nl ? key : name, Sh = kl > nl ? name : key;
            u32 lp = e.r32(Lg + 4);
            if (!lp) lp = kEmptyStrC;
            const u32 ll = e.r32(Lg), sl = e.r32(Sh);
            const u8 ch = e.r8(lp + (ll - sl) - 1u);
            if ((ch == '/' || ch == '\\') && al_of(e, kStrMatchesAt, Lg, {Sh, ll - sl})) match = true;
        }
        if (match) {
            const u32 n2 = e.r32(it + 4), cont2 = e.r32(it);
            if (n2 == e.r32(cont2 + 4)) invalid_param(e);
            iat_inc(e, e.r32(n2 + 0x14) + 4);
            if (n2 == e.r32(cont2 + 4)) invalid_param(e);
            e.w32(out, e.r32(n2 + 0x14));
            break;
        }
        call_v(e, kTreeIncChecked, it, {});
    }
    str_destroy(e, K);
    e.local_release(mk);
    return out;
}

// ================================================================== 00A7EC60 SoundSystem_FindDistanceType(type, band) -> type index
// name = type row +38h[type] (20-byte rows); the part after the last "ce7890" header (rfind) is checked against four
// names (stricmp / EqualsCI); on a match the name is cut at that position; band 1..4 appends a suffix; then
// FindTypeByName.
template <class E> u32 find_distance_type_a7ec60(E& e, u32 s, u32 type, u32 band) {
    const u32 mk = e.local_mark();
    const u32 S = e.local(8), T = e.local(8), U = e.local(8), V = e.local(8), W = e.local(8), X = e.local(8);
    const u32 row = e.r32(s + 0x38) + type * 20u;
    str_zero(e, S);
    str_copy(e, S, row);
    str_zero(e, T);
    call_v(e, kStrResize, T, {1, 1});
    const u32 tp = e.r32(T + 4);
    if (tp) call_i(e, kMemcpy, 0, {tp, 0xCE7890, e.r32(T) + 1});
    const u32 pos = call_i(e, kStrRFindHeader, S, {T, 0x7FFFFFFF});
    if (tp) pool_return(e, tp, e.r32(T) + 1);
    u32 src, flag;
    if (pos != 0xFFFFFFFFu) { src = call_i(e, kStrSubstring, S, {U, pos + 1, 0x7FFFFFFF}); flag = 1; }
    else { src = call_i(e, kStrAssign, V, {0xCE3A0C}); flag = 2; }
    if (W != src) {
        str_zero(e, W);
        call_v(e, kStrResize, W, {e.r32(src), 1});
        if (e.r32(src)) call_i(e, kMemcpy, 0, {e.r32(W + 4), e.r32(src + 4), e.r32(W)});
    } else {
        str_zero(e, W);
    }
    if (flag & 2) str_destroy(e, V);
    if (flag & 1) str_destroy(e, U);
    bool m = false;
    if (const u32 wp = e.r32(W + 4)) m = call_i(e, kStricmp, 0, {wp, 0xD5AEBC}) == 0;
    if (!m) m = al_of(e, kStrEqualsCI, W, {0xD1EAA0});
    if (!m) m = al_of(e, kStrEqualsCI, W, {0xD5AEB4});
    if (!m) m = al_of(e, kStrEqualsCI, W, {0xD5AEAC});
    if (m) {
        const u32 sl = e.r32(S);
        if (pos < sl) {
            u32 ax = 0x7FFFFFFFu;
            if (pos + 0x7FFFFFFFu > sl) ax = sl - pos;
            const u32 nl = sl - ax;
            const u32 sp = e.r32(S + 4);
            call_i(e, kMemmove, 0, {sp + pos, sp + ax + pos, nl - pos});
            call_v(e, kStrResize, S, {nl, 1});
        }
    }
    if (band == 1 || band == 2) {
        call_i(e, kStrAssign, X, {band == 1 ? 0xD5AEA4u : 0xD5AE9Cu});
        const u32 xl = e.r32(X), xp = e.r32(X + 4);
        if (xl) {
            const u32 sl = e.r32(S);
            call_v(e, kStrResize, S, {xl + sl, 1});
            call_i(e, kMemcpy, 0, {e.r32(S + 4) + sl, xp, xl});
        }
        if (xp) pool_return(e, xp, xl + 1);
    } else if (band == 3 || band == 4) {
        call_i(e, kStrAssign, X, {band == 3 ? 0xD5AE94u : 0xD5AE8Cu});
        call_v(e, kStrAppend, S, {X});
        str_destroy(e, X);
    }
    const u32 res = call_i(e, kFindTypeByName, s, {S});
    str_destroy(e, W);
    str_destroy(e, S);
    e.local_release(mk);
    return res;
}

// ================================================================== 00A84D70 SoundSample_Construct(name) -> this
// Defaults, then: name with "cf00b0" (archive form "pak:entry") -> split, resolve, LoadOrClone + event group +
// parameters; otherwise "<name minus 4 chars>" + "cf779c" (settings file next to the sound): if it exists it is
// parsed with the exe TextScanner (keywords below), then LoadOrClone(name); else DebugPrintf + LoadOrClone(name).
template <class E> u32 sample_construct_a84d70(E& e, u32 s, u32 name) {
    e.w32(s, kVtRefCounted);
    e.w32(s + 4, 1);
    e.w32(s, 0xD5B074);
    const u32 opt = s + 8;
    e.w32(opt + 0x3c, 0); e.w32(opt + 0x40, 0); e.w32(opt + 0x44, 0);
    e.w32(opt + 4, kOne); e.w32(opt + 8, kOne);
    e.w32(opt + 0xc, 0x41200000u);   // 10
    e.w32(opt + 0x10, 0x4E6E6B28u);  // 1e9
    e.w32(opt, 0);
    e.w8(opt + 0x15, 0); e.w8(opt + 0x16, 0); e.w8(opt + 0x14, 0);
    e.w32(opt + 0x1c, 0); e.w32(opt + 0x18, 0);
    e.w32(opt + 0x24, 0xFFFFFFFFu);
    e.w8(opt + 0x38, 0); e.w8(opt + 0x21, 0); e.w8(opt + 0x22, 0); e.w8(opt + 0x20, 0);
    e.w32(opt + 0x30, 0); e.w32(opt + 0x34, 0);
    str_zero(e, s + 0x50); str_zero(e, s + 0x58); str_zero(e, s + 0x60);
    e.w32(s + 0x6c, 0); e.w32(s + 0x70, 0); e.w32(s + 0x74, 0);
    str_copy(e, s + 0x58, name);
    e.w32(s + 0x68, 0);
    const u32 mk = e.local_mark();
    if (const u32 p = e.r32(s + 0x5c)) {
        const u32 q = call_i(e, kStrstr, 0, {p, 0xCF00B0});
        if (q) {
            const u32 pos = q - e.r32(s + 0x5c);
            if ((i32)pos > -1) {
                str_copy(e, s + 0x50, s + 0x58);
                const u32 P = e.local(8), Q = e.local(8);
                call_i(e, kStrSubstring, s + 0x58, {P, 0, pos});
                call_i(e, kVfsResolve, e.r32(kVfsG), {P});
                const u32 q2 = call_i(e, kStrSubstring, s + 0x58, {Q, pos + 1, 0x7FFFFFFF});
                str_copy(e, s + 0x60, q2);
                str_destroy(e, Q);
                const u32 owner = call_i(e, kGetResourceOwner, e.r32(kSoundSys), {});
                e.w32(s + 0x78, call_i(e, kLoadOrClone, owner, {P, opt, 0, 1}));
                call_v(e, kLoadEventGroup, s, {});
                e.w32(opt, 1);
                call_v(e, kReadEventParameters, s, {});
                str_destroy(e, P);
                e.local_release(mk);
                return s;
            }
        }
    }
    call_i(e, kVfsResolve, e.r32(kVfsG), {s + 0x58});
    const u32 R = e.local(8), T = e.local(8), U = e.local(8);
    call_i(e, kStrAssign, R, {0xCF779C});
    const u32 t = call_i(e, kStrSubstring, s + 0x58, {T, 0, e.r32(s + 0x58) - 4u});
    const u32 u = call_i(e, kStrConcat, t, {U, R});
    str_copy(e, s + 0x50, u);
    str_destroy(e, U);
    str_destroy(e, T);
    str_destroy(e, R);
    u32 res;
    if (!al_of(e, kVfsResolve, e.r32(kVfsG), {s + 0x50})) {
        u32 np = e.r32(name + 4);
        if (!np) np = kEmptyStrC;
        call_v(e, kDebugPrintf, 0, {0xD5B1CC, np});
        const u32 owner = call_i(e, kGetResourceOwner, e.r32(kSoundSys), {});
        res = call_i(e, kLoadOrClone, owner, {name, opt, 0, 1});
        e.w32(s + 0x78, res);
        e.w32(opt + 0x28, e.r32(res + 0x1c));
    } else {
        const u32 obj = call_i(e, kOpNew, 0, {0x828});
        u32 sc = 0;
        if (obj) {
            const u32 tmp = e.local(8);
            call_v(e, kStrCopyConstruct, tmp, {s + 0x50});
            sc = call_i(e, kTsConstructForFile, obj, {e.r32(tmp), e.r32(tmp + 4), 0});
        }
        const u32 ok = e.local(4);
        auto tok = [&](u32 kw) { return call_i(e, kStricmp, 0, {call_i(e, kTsPeek, sc, {}), kw}) == 0; };
        auto rf = [&]() { return bitsf((float)call_d(e, kTsReadFloat, sc, {ok})); };
        auto kw = [&](u32 k) { return al_of(e, kTsAcceptKeyword, sc, {k}); };
        for (;;) {
            call_i(e, kTsPeek, sc, {});
            if (e.r8(sc + 0x806)) break;
            if (e.r8(sc + 1) == 0 && e.r8(sc) == 0) break;
            e.w8(ok, 1);
            if (tok(0xD5B0F0)) { call_v(e, kTsAccept, sc, {}); e.w32(opt, 1); continue; }
            if (tok(0xD5B0EC)) { call_v(e, kTsAccept, sc, {}); e.w32(opt, 0); continue; }
            if (tok(0xD5B1C8) || tok(0xD5AE30)) { call_v(e, kTsAccept, sc, {}); e.w32(s + 0xc, rf()); continue; }
            if (tok(0xD059C4)) { call_v(e, kTsAccept, sc, {}); e.w32(s + 0x10, rf()); continue; }
            if (kw(0xD5B1BC)) e.w32(s + 0x38, rf());
            else if (kw(0xD5B1B4)) e.w32(s + 0x3c, rf());
            else if (kw(0xD5B1AC)) e.w8(s + 0x28, 1);
            else if (kw(0xD5B1A4)) e.w8(s + 0x1d, 1);
            else if (kw(0xD5B190)) { e.w8(s + 0x1d, 1); e.w8(s + 0x1e, 1); e.w32(s + 0x20, rf()); e.w32(s + 0x24, rf()); }
            else if (kw(0xD5B180)) e.w8(s + 0x29, 1);
            else if (kw(0xD5B170)) e.w8(s + 0x2a, 1);
            else if (kw(0xCE66BC)) e.w32(s + 0x14, rf());
            else if (kw(0xCE66B0)) e.w32(s + 0x18, rf());
            else if (kw(0xD5B164)) e.w8(s + 0x1c, 1);
            else if (kw(0xD5B154)) e.w32(s + 0x2c, call_i(e, kTsReadInt, sc, {ok}));
            else if (kw(0xCE60DC)) { e.w8(s + 0x1d, 1); e.w8(s + 0x40, 1); e.w32(opt, 0); }
            else call_v(e, kTsUnknown, sc, {});
        }
        call_v(e, kTsDestruct, sc, {});
        call_v(e, kFree, 0, {sc});
        const u32 owner = call_i(e, kGetResourceOwner, e.r32(kSoundSys), {});
        res = call_i(e, kLoadOrClone, owner, {s + 0x58, opt, 0, 1});
        e.w32(s + 0x78, res);
        e.w32(opt + 0x28, e.r32(res + 0x1c));
    }
    e.w32(opt + 0x2c, x87copy(e.r32(res + 0x24)));
    e.local_release(mk);
    return s;
}

// ================================================================== 00A7C740 SoundSystem_CreateConfiguredDsp(LuaObject* cfg) -> FMOD::DSP*
// cfg.Type (string, "ce4780") selects the FMOD DSP type; each parameter = cfg[name] or default -> DSP::setParameter.
// Result codes: 'S' = FMOD_Memory_GetStats on 0x2B, 'M' = SoundSystem memory log on 0x2B (both as in the exe).
struct DspParam { u32 name, def, idx; };
struct DspKind { u32 type; char ccheck, pcheck; int n; const DspParam* p; };
constexpr DspParam kDsp0[] = {{0xD5AD48, 0x459C4000u, 0}, {0xD5AD3C, kOne, 1}};
constexpr DspParam kDsp1[] = {{0xD5AD48, 0x459C4000u, 0}};
constexpr DspParam kDsp2[] = {{0xCFAE70, 0x3F000000u, 0}};
constexpr DspParam kDsp3[] = {{0xD5AD08, 0, 0}, {0xD22D8C, 0x42480000u, 1}, {0xD5AD00, 0x42480000u, 2}, {0xD08F54, 0, 3}};
constexpr DspParam kDsp4[] = {{0xD5ACE8, 0, 0}, {0xD5ACE0, 0, 1}, {0xD5ACD8, 0, 2}, {0xD5ACCC, 0x41200000u, 3},
                              {0xD5ACC0, kOne, 4}, {0xD5ACB0, 0x3F000000u, 5}, {0xD5AC9C, 0x461C4000u, 6},
                              {0xD5AC88, 0x3CA3D70Au, 7}, {0xD5AC7C, 0, 8}, {0xD5AC70, 0x3D23D70Au, 9},
                              {0xD5AC64, 0x42C80000u, 10}, {0xCE60C0, 0x42C80000u, 11}, {0xD5AC58, 0x459C4000u, 12},
                              {0xD5AC50, 0, 13}, {0xD5AC44, 0x437A0000u, 14}};
constexpr DspKind kDspKinds[5] = {{3, 'S', 'S', 2, kDsp0}, {0x13, 'S', 'S', 1, kDsp1}, {8, 'S', 'M', 1, kDsp2},
                                  {0x11, 'M', 'M', 4, kDsp3}, {0x12, 'M', 'M', 15, kDsp4}};
template <class E> inline void fm_check(E& e, char kind, u32 r) {
    if (kind == 'S') fm_check_stats(e, r);
    else fm_check_mem(e, r);
}
template <class E> u32 create_configured_dsp_a7c740(E& e, u32 sys, u32 cfg) {
    const u32 mk = e.local_mark();
    const u32 dsp = e.local(4), N = e.local(8), tmp = e.local(kLuaObjSize), pt = e.local(kLuaObjSize);
    e.w32(dsp, 0);
    const u32 ref = call_i(e, kLuaGetByName, cfg, {tmp, 0xCE4780});
    call_i(e, kStrAssign, N, {call_i(e, kLuaGetString, ref, {})});
    call_v(e, kLuaDestruct, tmp, {});
    int k = -1;
    const u32 np = e.r32(N + 4);
    if (np && call_i(e, kStricmp, 0, {np, 0xD5AD50}) == 0) k = 0;
    else if (al_of(e, kStrEqualsCI, N, {0xD5AD2C})) k = 1;
    else if (al_of(e, kStrEqualsCI, N, {0xD5AD20})) k = 2;
    else if (al_of(e, kStrEqualsCI, N, {0xD5AD14})) k = 3;
    else if (al_of(e, kStrEqualsCI, N, {0xD5ACF4})) k = 4;
    if (k >= 0) {
        const DspKind& d = kDspKinds[k];
        fm_check(e, d.ccheck, call_i(e, kSysCreateDspByType, 0, {e.r32(sys + 0x44), d.type, dsp}));
        if (e.r32(dsp)) {
            for (int i = 0; i < d.n; ++i) {
                const u32 r1 = call_i(e, kLuaGetByName, cfg, {pt, d.p[i].name});
                const float v = (float)call_d(e, kLuaGetFloat, r1, {d.p[i].def});
                const u32 r = call_i(e, kDspSetParameter, 0, {e.r32(dsp), d.p[i].idx, bitsf(v)});
                call_v(e, kLuaDestruct, pt, {});
                fm_check(e, d.pcheck, r);
            }
        }
    }
    const u32 res = e.r32(dsp);
    str_destroy(e, N);
    e.local_release(mk);
    return res;
}

// ================================================================== 004C7FA0 SoundRetainedSourceRecord_Destruct
template <class E> void retained_src_destruct_4c7fa0(E& e, u32 s) {
    if (const u32 p = e.r32(s + 8)) pool_return(e, p, e.r32(s + 4) + 1);
    if (const u32 o = e.r32(s)) {
        ref_release(e, o);
        e.w32(s, 0);
    }
}

// ================================================================== 004C9870 SoundRecordSet_Destruct (4 pointer arrays)
template <class E> void record_set_destruct_4c9870(E& e, u32 s) {
    for (u32 off : {0x28u, 0x1cu, 0x10u, 4u}) {
        call_v(e, 0x00468050, s + off, {0});      // PodPointerArray_Resize(0)
        call_v(e, kFree2, 0, {e.r32(s + off)});
    }
}

// ================================================================== 004C1B90 SoundRequestQueue_GetSingleton -> queue*
template <class E> u32 request_queue_singleton_4c1b90(E& e, u32 /*ecx*/) {
    constexpr u32 kG = 0x00F89B34;
    if (const u32 g = e.r32(kG)) return g;
    const u32 lk = e.r32(call_i(e, 0x00415350, 0, {}) + 0x10);   // SingletonLifetime manager lock
    if (lk) {
        call_i(e, e.r32(kIatEnterCs), 0, {lk});
        e.w32(lk + 0x18, e.r32(lk + 0x18) + 1);
    }
    if (e.r32(kG) == 0) {
        const u32 p = call_i(e, kOpNew, 0, {0x28});
        e.w32(kG, p ? call_i(e, 0x00940DD0, p, {}) : 0u);       // GuiSoundSet_Construct
        const u32 mgr = call_i(e, 0x00415350, 0, {});
        call_v(e, 0x00BD0C30, mgr, {e.r32(kG)});                  // SingletonLifetime_Register
    }
    if (lk) {
        e.w32(lk + 0x18, e.r32(lk + 0x18) - 1u);
        call_i(e, e.r32(kIatLeaveCs), 0, {lk});
    }
    return e.r32(kG);
}

// ================================================================== 0093F4B0 SoundOverlay_CompareByVfunc1C(cdecl: ?, a**, b**) -> -1/0/1
// d = (float)(b->vt1C() - (float)a->vt1C()) at the caller precision; NaN -> 0.
template <class R, class E> u32 overlay_compare_impl(E& e, u32 pa, u32 pb) {
    const u32 oa = e.r32(pa);
    const u32 ob = e.r32(pb);
    const float fa = (float)call_d(e, vfn(e, oa, 0x1c), oa, {});
    const double vb = call_d(e, vfn(e, ob, 0x1c), ob, {});
    const float d = st(R(vb) - R((double)fa));
    if (0.0f > d) return 0xFFFFFFFFu;
    return d > 0.0f ? 1u : 0u;
}
template <class E> u32 overlay_compare_93f4b0(E& e, u32 /*a0*/, u32 pa, u32 pb) {
    return pc_mode() == PC53 ? overlay_compare_impl<double>(e, pa, pb) : overlay_compare_impl<X24>(e, pa, pb);
}

// ================================================================== 0098D360 HardwareInfo_DirectSoundEnumFirst (stdcall callback, 4 args)
// first enumerated device: DirectSoundCreate probe (A4C29C), copy its description to 0xF8A0E8, count +1.
template <class E> u32 ds_enum_first_98d360(E& e, u32 /*guid*/, u32 desc, u32 /*module*/, u32 /*ctx*/) {
    constexpr u32 kCount = 0x00F8A0E0, kName = 0x00F8A0E8;
    if (e.r32(kCount) == 0) {
        const u32 mk = e.local_mark();
        const u32 ds = e.local(4);
        e.w32(ds, 0);
        const u32 r = call_i(e, 0x00A4C29C, 0, {0, ds, 0});
        if ((i32)r < 0) {
            if (const u32 o = e.r32(ds)) { const u32 f = vfn(e, o, 8); call_i(e, f, e.r32(o), {o}); }
            e.local_release(mk);
            return 0;
        }
        for (u32 i = 0;; ++i) {
            const u8 c = e.r8(desc + i);
            e.w8(kName + i, c);
            if (!c) break;
        }
        if (const u32 o = e.r32(ds)) { const u32 f = vfn(e, o, 8); call_i(e, f, e.r32(o), {o}); }
        e.local_release(mk);
    }
    e.w32(kCount, e.r32(kCount) + 1);
    return 1;
}

// ================================================================== 00941140 SoundRequestQueue_ApplyPending
// pending slot +20h (6 = none) -> PlaySlot; else the highest set flag byte +18h..+1Dh; slot 1 only when one of the two
// managers' first entry (vt+2C) is still active (else 0). Then flags cleared, +20h = 6.
template <class E> void request_queue_apply_941140(E& e, u32 q) {
    constexpr u32 kPlaySlot = 0x00941070;
    const u32 k = e.r32(q + 0x20);
    auto clear = [&]() { e.w32(q + 0x18, 0); e.w16(q + 0x1c, 0); e.w32(q + 0x20, 6); };
    if (k != 6) { call_v(e, kPlaySlot, q, {k}); clear(); return; }
    i32 slot = 5;
    while (slot >= 0 && e.r8(q + 0x18 + (u32)slot) == 0) --slot;
    if (slot < 0) { clear(); return; }
    if (slot == 1) {
        auto first = [&](u32 off) -> u32 {
            const u32 v = e.r32(0x00F8BBF4) + off;
            const u32 b = e.r32(v + 4);
            if (b == 0 || ((i32)(e.r32(v + 8) - b) >> 2) == 0) return 0;
            if (b == 0 || ((i32)(e.r32(v + 8) - b) >> 2) == 0) invalid_param(e);
            return e.r32(e.r32(v + 4));
        };
        const u32 a = first(0x6c);
        const u32 b = first(0xb4);
        bool on = false;
        if (a && al_of(e, vfn(e, a, 0x2c), a, {})) on = true;
        if (!on && b && al_of(e, vfn(e, b, 0x2c), b, {})) on = true;
        if (!on) slot = 0;
    }
    call_v(e, kPlaySlot, q, {(u32)slot});
    clear();
}

}  // namespace aup
