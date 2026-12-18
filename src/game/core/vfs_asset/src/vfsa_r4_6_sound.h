// vfsa_r4_6_sound.h - vfs/asset port luot 4, worker 6 (tag sound), 11/12/2026. CHUA THU trong game.
// Read with capstone (tools/fdis.py, bsp_vanilla.exe == bsp_hybrid.exe for every function here). Same rules as rounds
// 1-3: every exe child stays in the exe (Env::call), same order and arguments; exe stack locals handed to children
// are Env locals. FMOD calls go through the fmodex import thunks of the exe (0C2Dxxx, stdcall, like A86B40 fn 111).
// Siblings that are ported elsewhere (A86150 fn 79, A86B40 fn 111, A86BF0 / A83450 / A823F0 of this file) are called
// through their exe address, so the installed hook (if any) runs them, exactly like the exe call.
#pragma once
#include "vfsa_r3.h"

namespace vfsa {
namespace w6 {

// ---- exe children
constexpr u32 kSbCtor = ::game::exe::fn::other::BSP_StringBuilder_Construct;      // BSP_StringBuilder_Construct thiscall(sb) -> EAX builder
constexpr u32 kSbCStr = ::game::exe::fn::other::BSP_StringBuilder_AppendCString;      // BSP_StringBuilder_AppendCString thiscall(b, cstr) ret 4 -> EAX
constexpr u32 kSbHdr = ::game::exe::fn::other::BSP_StringBuilder_AppendHeader;       // BSP_StringBuilder_AppendHeader thiscall(b, NativeString*) ret 4 -> EAX
constexpr u32 kSbInt = ::game::exe::fn::other::BSP_StringBuilder_AppendInt;       // BSP_StringBuilder_AppendInt thiscall(b, int) ret 4 -> EAX
constexpr u32 kSbUBits = ::game::exe::fn::other::BSP_StringBuilder_AppendUnsignedBits;     // BSP_StringBuilder_AppendUnsignedBits thiscall(b, u32) ret 4 -> EAX
constexpr u32 kSbDtor = ::game::exe::fn::other::BSP_StringBuilder_Destroy;      // BSP_StringBuilder_Destroy thiscall(sb)
constexpr u32 kQueryOpen = ::game::exe::fn::files::BSP_SoundStream_QueryOpenState;   // BSP_SoundStream_QueryOpenState (fn 111) thiscall -> EAX
constexpr u32 kStop = ::game::exe::fn::files::BSP_SoundStream_Stop;        // BSP_SoundStream_Stop (fn 148 here) thiscall
constexpr u32 kUpdLevels = ::game::exe::fn::files::BSP_SoundStream_UpdateLevels;   // BSP_SoundStream_UpdateLevels (fn 79) thiscall(dt) ret 4
constexpr u32 kOnReady = ::game::exe::fn::sound::SoundStream_OnReady;     // BSP_SoundStream_OnReady thiscall
constexpr u32 kMinRef = ::game::exe::fn::other::BSP_Math_MinFloatByRef;      // BSP_Math_MinFloatByRef(ECX float*, EDX float*) -> ST0
constexpr u32 kMemStats = ::game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats;    // BSP_SoundSystem_SampleFmodMemoryStats thiscall(sys, tag) ret 4
constexpr u32 kFmodErrMem = 0x2B;      // FMOD_ERR_MEMORY
constexpr u32 kStricmp = ::game::exe::fn::other::stricmp;     // __stricmp cdecl(a, b)
constexpr u32 kEhVecDtor = ::game::exe::fn::other::fn_BF7C6E;   // `eh vector destructor iterator'(p, size, n, dtor) stdcall 10h
constexpr u32 kIatSleep = ::game::exe::var::import::kernel32_Sleep;    // kernel32 Sleep
constexpr u32 kSoundSys = ::game::exe::var::mission::sounds;    // SoundSystem*
constexpr u32 kVfs = ::game::exe::var::mission::fileSystem;        // VFS manager*
constexpr u32 kEmptyName = ::game::exe::var::data::data_F8BBEC;   // "" used when a NativeString ptr is 0
// fmodex import thunks (stdcall)
constexpr u32 kFmChanSetPaused = ::game::exe::fn::other::fn_C2DE36;   // Channel::setPaused(ch, bool)
constexpr u32 kFmChanIsPlaying = ::game::exe::fn::other::fn_C2DDE8;   // Channel::isPlaying(ch, bool*)
constexpr u32 kFmGetLength = ::game::exe::fn::other::fn_C2DEBA;       // Sound::getLength(snd, u32*, unit)
constexpr u32 kFmChanGetPos = ::game::exe::fn::other::fn_C2DE18;      // Channel::getPosition(ch, u32*, unit)
constexpr u32 kFmChanStop = ::game::exe::fn::other::fn_C2DE0C;        // Channel::stop(ch)
constexpr u32 kFmSoundRelease = ::game::exe::fn::other::fn_C2DEC6;    // Sound::release(snd)

template <class R> inline R x87_add(R a, R b) { return (a != a && b != b) ? x87_nan2(a, b) : a + b; }
template <class R> inline R x87_sub(R a, R b) { return (a != a && b != b) ? x87_nan2(a, b) : a - b; }

// FMOD result == FMOD_ERR_MEMORY -> SoundSystem_SampleFmodMemoryStats([F8BBD8], "D5AB94") (pattern after every call)
template <class E>
inline void fmod_check(E& e, u32 r) {
    if (r == kFmodErrMem) call_v(e, kMemStats, e.r32(kSoundSys), {::game::exe::var::text::Out_of_sounjd_memory});
}
// pool return of a NativeString buffer with values the exe holds in registers (ptr, len)
template <class E>
inline void pool_ret(E& e, u32 p, u32 n) {
    const u32 pool = call_i(e, kPoolGet, 0, {});
    call_v(e, kPoolReturn, pool, {p, n + 1, 1});
}
// string builder log: Construct(sb), then AppendCString / AppendHeader chain, Destroy(sb). Each op = (fn, arg).
template <class E>
inline void sb_log(E& e, u32 sb, std::initializer_list<u32> ops) {
    u32 b = call_i(e, kSbCtor, sb, {});
    const u32* p = ops.begin();
    for (size_t i = 0; i + 1 < ops.size(); i += 2) b = call_i(e, p[i], b, {p[i + 1]});
    call_v(e, kSbDtor, sb, {});
}

// ------------------------------------------------------------------ 00A874D0 SoundStream_Update(dt) ret 4 (x87)
// [[F8BBD8]+69h] -> nothing. UpdateLevels(dt). Fade: [+0Ah] (fading out): v = [+0Ch]; v == 0 (ucomiss ordered) ->
// [+0Ah] = 0, [+9] = 1; else x = st(v - dt) -> dt SLOT; [+0Ch] = x > 0 ? x : 0 (fcomip, NaN -> 0). Else [+0Bh] (fading
// in): v == 1 -> [+0Bh] = 0; else x = st(dt * 0.3 + v) -> dt SLOT; [+0Ch] = MinFloatByRef(&slot, &1.0f) (ST0 -> fstp).
// State [+20h]: 1 (opening): QueryOpenState() != 0 -> done; log, [+20h] = 2, Sound::getLength([+40h], &[+1Ch], MS);
// [+9] == 0 -> OnReady, UpdateLevels(0), Channel::setPaused([+44h], [+8]); else log + Stop. 2 (playing):
// QueryOpenState, setPaused([+44h], [+8]), isPlaying([+44h], &SLOT); [[+3Ch]+1Ch] == 0 and !byte SLOT -> [+20h] = 3,
// log; else [+9] -> log + Stop. The exe reuses its dt ARGUMENT SLOT as the fade temp and the isPlaying bool*:
// here one Env local holding dt.
template <class R, class E>
void sound_stream_update_a874d0(E& e, u32 s, u32 dt) {
    if (e.r8(e.r32(kSoundSys) + 0x69)) return;
    const u32 m = e.local_mark();
    const u32 slot = e.local(4), one = e.local(4), sb = e.local(0x20);
    e.w32(slot, dt);
    call_v(e, kUpdLevels, s, {x87copy(dt)});
    if (e.r8(s + 0xA)) {
        const u32 vb = e.r32(s + 0xC);
        if (fbits(vb) == 0.0f) {
            e.w8(s + 0xA, 0);
            e.w8(s + 9, 1);
        } else {
            const float x = st<R>(x87_sub((R)fbits(x87copy(vb)), (R)fbits(x87copy(e.r32(slot)))));
            e.w32(slot, bitsf(x));
            e.w32(s + 0xC, x > 0.0f ? bitsf(x) : 0u);
        }
    } else if (e.r8(s + 0xB)) {
        const u32 vb = e.r32(s + 0xC);
        if (fbits(vb) == 1.0f) {
            e.w8(s + 0xB, 0);
        } else {
            R x = x87_mul((R)fbits(x87copy(e.r32(slot))), (R)0.30000001192092896);
            x = x87_add(x, (R)fbits(x87copy(vb)));
            e.w32(slot, bitsf(st<R>(x)));
            e.w32(one, 0x3F800000u);
            const u32 none[1] = {0};
            const CallRet r = e.call(kMinRef, slot, none, 0, RET_ST0, one);
            e.wf(s + 0xC, (float)r.st0);
        }
    }
    const u32 state = e.r32(s + 0x20);
    if (state == 1) {
        if (call_i(e, kQueryOpen, s, {}) == 0) {
            const u32 b8 = e.r8(s + 8), b9 = e.r8(s + 9);
            u32 b = call_i(e, kSbCtor, sb, {});
            b = call_i(e, kSbCStr, b, {::game::exe::var::text::Stream_D5B2DC});
            b = call_i(e, kSbHdr, b, {s + 0x24});
            b = call_i(e, kSbCStr, b, {::game::exe::var::text::Starting_tostop});
            b = call_i(e, kSbInt, b, {b9});
            b = call_i(e, kSbCStr, b, {::game::exe::var::text::topause});
            call_i(e, kSbInt, b, {b8});
            call_v(e, kSbDtor, sb, {});
            const u32 snd = e.r32(s + 0x40);
            e.w32(s + 0x20, 2);
            call_i(e, kFmGetLength, 0, {snd, s + 0x1C, 1});
            if (e.r8(s + 9) == 0) {
                call_v(e, kOnReady, s, {});
                call_v(e, kUpdLevels, s, {0});
                const u32 p = e.r8(s + 8);
                call_i(e, kFmChanSetPaused, 0, {e.r32(s + 0x44), p});
            } else {
                sb_log(e, sb, {kSbCStr, ::game::exe::var::text::cStreamAudio_Update_STARTING_state_accep, kSbHdr, s + 0x24});
                call_v(e, kStop, s, {});
            }
        }
    } else if (state == 2) {
        call_i(e, kQueryOpen, s, {});
        const u32 p = e.r8(s + 8);
        call_i(e, kFmChanSetPaused, 0, {e.r32(s + 0x44), p});
        call_i(e, kFmChanIsPlaying, 0, {e.r32(s + 0x44), slot});
        if (e.r8(e.r32(s + 0x3C) + 0x1C) == 0 && e.r8(slot) == 0) {
            e.w32(s + 0x20, 3);
            sb_log(e, sb, {kSbCStr, ::game::exe::var::text::Stream, kSbHdr, s + 0x24, kSbCStr, ::game::exe::var::text::Over});
        } else if (e.r8(s + 9)) {
            sb_log(e, sb, {kSbCStr, ::game::exe::var::text::cStreamAudio_Update_NORMAL_state_accepts, kSbHdr, s + 0x24});
            call_v(e, kStop, s, {});
        }
    }
    e.local_release(m);
}

// ------------------------------------------------------------------ 00A86BF0 SoundStream_Stop() ret
// state 1: r = QueryOpenState(); r == 0 -> state 2; else loop { r == 2 -> state 3, break; Sleep(0) (IAT read once);
// r = QueryOpenState(); r == 0 -> state 2, break }. State 2: log; ch [+44h] ? Channel::getPosition(ch, &[+18h], MS)
// + log : [+18h] = 0; pos = [+18h] in [1000, [+1Ch]] ? pos - 1000 : 0; log; ch -> Channel::stop; snd = [+40h],
// [+44h] = 0, snd -> Sound::release (== ERR_MEMORY -> memory stats); [+40h] = 0. Else log. Then state 0, flags
// [+8..+0Bh] = 0, [+0Ch] = 1.0f.
template <class E>
void sound_stream_stop_a86bf0(E& e, u32 s) {
    const u32 m = e.local_mark();
    const u32 sb = e.local(0x20), sb2 = e.local(0x20);
    if (e.r32(s + 0x20) == 1) {
        u32 r = call_i(e, kQueryOpen, s, {});
        if (r == 0) {
            e.w32(s + 0x20, 2);
        } else {
            const u32 sleep = e.r32(kIatSleep);
            for (;;) {
                if (r == 2) {
                    e.w32(s + 0x20, 3);
                    break;
                }
                call_i(e, sleep, 0, {0});
                r = call_i(e, kQueryOpen, s, {});
                if (r == 0) {
                    e.w32(s + 0x20, 2);
                    break;
                }
            }
        }
    }
    if (e.r32(s + 0x20) == 2) {
        sb_log(e, sb, {kSbCStr, ::game::exe::var::text::Stream_D5B2DC, kSbHdr, s + 0x24, kSbCStr, ::game::exe::var::text::stops_FMOD_streaming});
        const u32 ch = e.r32(s + 0x44);
        if (ch) {
            call_i(e, kFmChanGetPos, 0, {ch, s + 0x18, 1});
            u32 b = call_i(e, kSbCtor, sb, {});
            b = call_i(e, kSbCStr, b, {::game::exe::var::text::Raw_savedpos});
            call_i(e, kSbUBits, b, {e.r32(s + 0x18)});
            call_v(e, kSbDtor, sb, {});
        } else {
            e.w32(s + 0x18, 0);
        }
        const u32 pos = e.r32(s + 0x18);
        e.w32(s + 0x18, (pos >= 1000 && pos <= e.r32(s + 0x1C)) ? pos - 1000 : 0);
        u32 b = call_i(e, kSbCtor, sb, {});
        b = call_i(e, kSbCStr, b, {::game::exe::var::text::New_savedpos});
        call_i(e, kSbUBits, b, {e.r32(s + 0x18)});
        call_v(e, kSbDtor, sb, {});
        const u32 ch2 = e.r32(s + 0x44);
        if (ch2) call_i(e, kFmChanStop, 0, {ch2});
        const u32 snd = e.r32(s + 0x40);
        e.w32(s + 0x44, 0);
        if (snd) fmod_check(e, call_i(e, kFmSoundRelease, 0, {snd}));
        e.w32(s + 0x40, 0);
    } else {
        sb_log(e, sb2, {kSbCStr, ::game::exe::var::text::Stream, kSbHdr, s + 0x24, kSbCStr, ::game::exe::var::text::already_stopped});
    }
    e.w32(s + 0x20, 0);
    e.w8(s + 0xA, 0);
    e.w8(s + 0xB, 0);
    e.w8(s + 8, 0);
    e.w8(s + 9, 0);
    e.w32(s + 0xC, 0x3F800000u);
    e.local_release(m);
}

// ------------------------------------------------------------------ 00A87390 SoundStream_Destroy() ret
// vt = D5B360; log; Stop(); Controls_Resize(this+48h, 0) x2; free_b([+48h]); res [+3Ch]: InterlockedDecrement(res+4)
// == 0 -> res->vt[0](); [+3Ch] = 0; free strings +34h, +2Ch, +24h (pool return); RefCounted_DestroyBase.
template <class E>
void sound_stream_destroy_a87390(E& e, u32 s) {
    const u32 m = e.local_mark();
    const u32 sb = e.local(0x20);
    e.w32(s, ::game::exe::var::rdata::rdata_D5B360);
    sb_log(e, sb, {kSbCStr, ::game::exe::var::text::cStreamAudio_cStreamAudio, kSbHdr, s + 0x24});
    call_v(e, kStop, s, {});
    call_v(e, ::game::exe::fn::files::BSP_SoundStreamControls_Resize, s + 0x48, {0});
    call_v(e, ::game::exe::fn::files::BSP_SoundStreamControls_Resize, s + 0x48, {0});
    call_v(e, kFreeB, 0, {e.r32(s + 0x48)});
    const u32 res = e.r32(s + 0x3C);
    if (res) {
        if (iat_call(e, kIatInterlockedDec, {res + 4}) == 0) call_v(e, vfn(e, res, 0), res, {});
        e.w32(s + 0x3C, 0);
    }
    str_free(e, s + 0x34);
    str_free(e, s + 0x2C);
    str_free(e, s + 0x24);
    call_v(e, kRefDestroyBase, s, {});
    e.local_release(m);
}

// ------------------------------------------------------------------ 00A78FB0 StreamedDialogManager_Destroy() ret
// vt = D58F78; ClearChannels; [+4] (array new[] of 8-byte items, count at [p-4]) -> eh vector dtor(p, 8, n, A77D10),
// free_b(p-4), [+4] = 0; [+8], [+0Ch]: LogicalDialog_Destroy + free, = 0; [+22Ch]: InterlockedDecrement(+4) == 0 ->
// vt[0](); = 0; eh vector dtor(this+1C0h, 4, 12h, 52E020), (this+10h, 18h, 12h, 4C87F0); DestroyBase.
template <class E>
void dialog_manager_destroy_a78fb0(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D58F78);
    call_v(e, ::game::exe::fn::files::BSP_StreamedDialogManager_ClearChannels, s, {});
    const u32 arr = e.r32(s + 4);
    if (arr) {
        call_v(e, kEhVecDtor, 0, {arr, 8, e.r32(arr - 4), ::game::exe::fn::files::BSP_StreamedDialogPhysicalPair_Destroy});
        call_v(e, kFreeB, 0, {arr - 4});
        e.w32(s + 4, 0);
    }
    for (u32 off = 8; off <= 0xC; off += 4) {
        const u32 d = e.r32(s + off);
        if (!d) continue;
        call_v(e, ::game::exe::fn::sound::StreamedDialogLogical_Destroy, d, {});
        call_v(e, kFree, 0, {d});
        e.w32(s + off, 0);
    }
    const u32 cb = e.r32(s + 0x22C);
    if (cb) {
        if (iat_call(e, kIatInterlockedDec, {cb + 4}) == 0) call_v(e, vfn(e, cb, 0), cb, {});
        e.w32(s + 0x22C, 0);
    }
    call_v(e, kEhVecDtor, 0, {s + 0x1C0, 4, 0x12, ::game::exe::fn::other::fn_52E020});
    call_v(e, kEhVecDtor, 0, {s + 0x10, 0x18, 0x12, ::game::exe::fn::files::BSP_StreamedDialogRecord_Destroy});
    call_v(e, ::game::exe::fn::files::BSP_StreamedDialogManager_DestroyBase, s, {});
}

// ------------------------------------------------------------------ 00A82EA0 SoundResource_ResolveName(out, name, -)
// ret 0Ch, ECX unused, 3rd argument unused. tmp = copy(name); VFS_ResolveExistingName([109CEEC], &tmp) ? sel = &tmp :
// sel = Assign(&t2, "sound/gui/error.fsb"); *out = {0,0}, copy(sel); free t2 (if built), free tmp. EAX = out.
template <class E>
u32 sound_resolve_name_a82ea0(E& e, u32 out, u32 name) {
    const u32 m = e.local_mark();
    const u32 tmp = e.local(8), t2 = e.local(8);
    e.w32(tmp, 0);
    e.w32(tmp + 4, 0);
    str_copy(e, tmp, name);
    u32 sel = tmp;
    bool built = false;
    if (!(call_i(e, ::game::exe::fn::effects::resolveName, e.r32(kVfs), {tmp}) & 0xFF)) {
        sel = call_i(e, kStrCtor, t2, {::game::exe::var::text::sound_gui_error_fsb});
        built = true;
    }
    e.w32(out, 0);
    e.w32(out + 4, 0);
    str_copy(e, out, sel);
    if (built) str_free(e, t2);
    str_free(e, tmp);
    e.local_release(m);
    return out;
}

// ------------------------------------------------------------------ 00A83450 SoundResource_Construct(name, cfg) ret 8
// vt CEB130 -> D5B118, [+4] = 1, name copy at +14h, [+28h] = 0, [+8/+0Ch/+10h] = 0; ext = Substring(len - 4, MAX):
// ptr && !_stricmp(ptr, ".fsb") -> LoadFsbBank(cfg); else Substring again, EqualsCStringInsensitive(".fev") ->
// LoadEventProject(). Two substring temporaries (different exe locals), pool-freed. EAX = this.
template <class E>
u32 sound_resource_construct_a83450(E& e, u32 s, u32 name, u32 cfg) {
    const u32 m = e.local_mark();
    const u32 sub1 = e.local(8), sub2 = e.local(8);
    e.w32(s, ::game::exe::vtable::EffectsCounted);
    e.w32(s + 4, 1);
    const u32 str = s + 0x14;
    e.w32(s, ::game::exe::var::rdata::rdata_D5B118);
    e.w32(str, 0);
    e.w32(str + 4, 0);
    e.w32(s + 0x28, 0);
    str_copy(e, str, name);
    const u32 n1 = e.r32(str) - 4;
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    e.w32(s + 8, 0);
    const u32 r1 = call_i(e, kStrSubstring, str, {sub1, n1, 0x7FFFFFFF});
    const u32 p = e.r32(r1 + 4);
    const bool fsb = p != 0 && call_i(e, kStricmp, 0, {p, ::game::exe::var::text::fsb}) == 0;
    str_free(e, sub1);
    if (fsb) {
        call_v(e, ::game::exe::fn::files::BSP_SoundResource_LoadFsbBank_Provisional, s, {cfg});
    } else {
        const u32 r2 = call_i(e, kStrSubstring, str, {sub2, e.r32(str) - 4, 0x7FFFFFFF});
        const u32 fev = call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, r2, {::game::exe::var::text::fev_D5B110}) & 0xFF;
        str_free(e, sub2);
        if (fev) call_v(e, ::game::exe::fn::sound::SoundResource_LoadEventProject_Provisional, s, {});
    }
    e.local_release(m);
    return s;
}

// ------------------------------------------------------------------ 00A835B0 SoundResource_Create(name, cfg) ret 8
// ECX unused. tmp = copy(name) (len/ptr kept in registers after Resize); VFS vt[8](name) (exists): no -> printf
// "Missing sound:%s" (ptr or ""), 0; yes -> p = new(2Ch), obj = p ? Construct(p, name, cfg) : 0; obj && ([obj+10h] ||
// [obj+8]) -> obj; obj without bank -> obj->vt[4](1) (deleting dtor), 0. tmp freed with the register copies.
template <class E>
u32 sound_resource_create_a835b0(E& e, u32 name, u32 cfg) {
    const u32 m = e.local_mark();
    const u32 tmp = e.local(8);
    e.w32(tmp, 0);
    e.w32(tmp + 4, 0);
    u32 tl = 0, tp = 0;
    if (tmp != name) {
        call_v(e, kStrResize, tmp, {e.r32(name), 1});
        const bool any = e.r32(name) != 0;
        tl = e.r32(tmp);
        tp = e.r32(tmp + 4);
        if (any) crt_memcpy(e, tp, e.r32(name + 4), tl);
    }
    u32 ret = 0;
    const u32 vfs = e.r32(kVfs);
    if (!(call_i(e, vfn(e, vfs, 8), vfs, {name}) & 0xFF)) {
        const u32 nm = e.r32(name + 4);
        call_v(e, kLogPrintf, 0, {::game::exe::var::text::Missing_sound_s, nm ? nm : kEmptyName});
    } else {
        const u32 p = call_i(e, kNew, 0, {0x2C});
        const u32 obj = p ? call_i(e, ::game::exe::fn::files::BSP_SoundResource_Construct_Provisional, p, {name, cfg}) : 0;
        if (obj) {
            if (e.r32(obj + 0x10) != 0 || e.r32(obj + 8) != 0) ret = obj;
            else call_i(e, vfn(e, obj, 4), obj, {1});
        }
    }
    if (tp) pool_ret(e, tp, tl);
    e.local_release(m);
    return ret;
}

// ------------------------------------------------------------------ 00A823F0 SoundResource_LoadFsbBank(cfg) ret 4 (x87)
// exinfo (cbsize 6Ch) zeroed; data = VFS vt[10h](this+14h, &exinfo.length) (map file); mode from [cfg] (0: A4Ah,
// 1: A52h, else 802h) | 200000h if [cfg+20h]; Memory_GetStats before/after System::createSound([sys+44h], data, mode,
// &exinfo, &[+0Ch]); printf "+SOUND <%s> mem %d"; getLength(PCMBYTES) -> [+28h]; VFS vt[14h](data) (unmap);
// getNumSubSounds, getSubSound(0, &[+10h]), getMode, getLength(PCM) -> [+1Ch], getDefaults(&[+20h], 0, 0, 0);
// x87: f = st([cfg+8] * [+20h]) -> [+20h]; [+24h] = st(u32 [+1Ch] / f) (fild + 2^32 when negative); 3D -> set3D
// MinMaxDistance([cfg+0Ch], [cfg+10h]); setVariations([cfg+30h], [cfg+34h], 0); [cfg+16h] -> setLoopPoints(trunc
// [cfg+18h], MS, trunc [cfg+1Ch], MS) (fistp qword, chop); setMode(mode & ~LOOP_* | NORMAL/OFF by [cfg+14h]).
// Every FMOD call whose result is ERR_MEMORY (2Bh) samples the memory stats, like the exe.
inline u32 fist_trunc_lo(float f) {
    if (f >= -9223372036854775808.0f && f < 9223372036854775808.0f) return (u32)(uint64_t)(int64_t)f;
    return 0;   // NaN / out of range: integer indefinite 8000000000000000h, low dword 0
}
template <class R, class E>
void sound_load_fsb_bank_a823f0(E& e, u32 s, u32 cfg) {
    const u32 m = e.local_mark();
    const u32 ex = e.local(0x70), st20 = e.local(4), st24 = e.local(4), len28 = e.local(4), nsub = e.local(4),
              mode14 = e.local(4);
    crt_memset(e, ex + 4, 0, 0x6C);
    e.w32(ex, 0x6C);
    u32 vfs = e.r32(kVfs);
    const u32 data = call_i(e, vfn(e, vfs, 0x10), vfs, {s + 0x14, ex + 4});
    const u32 k = e.r32(cfg);
    u32 mode = k == 0 ? 0xA4Au : k == 1 ? 0xA52u : 0x802u;
    if (e.r8(cfg + 0x20)) mode |= 0x200000u;
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    call_i(e, ::game::exe::fn::other::fn_C2DDEE, 0, {st20, 0});
    const u32 fsys = e.r32(e.r32(kSoundSys) + 0x44);
    fmod_check(e, call_i(e, 0xC2DEC0, 0, {fsys, data, mode, ex, s + 0xC}));
    call_i(e, ::game::exe::fn::other::fn_C2DDEE, 0, {st24, 0});
    const u32 nm = e.r32(s + 0x18);
    call_v(e, kLogPrintf, 0, {::game::exe::var::text::SOUND_s_mem_d_D5B02C, nm ? nm : kEmptyName, e.r32(st24) - e.r32(st20)});
    fmod_check(e, call_i(e, kFmGetLength, 0, {e.r32(s + 0xC), len28, 8}));
    e.w32(s + 0x28, e.r32(len28));
    vfs = e.r32(kVfs);
    call_v(e, vfn(e, vfs, 0x14), vfs, {data});
    fmod_check(e, call_i(e, 0xC2DEB4, 0, {e.r32(s + 0xC), nsub}));
    fmod_check(e, call_i(e, 0xC2DEAE, 0, {e.r32(s + 0xC), 0, s + 0x10}));
    fmod_check(e, call_i(e, ::game::exe::fn::other::fn_C2DEA8, 0, {e.r32(s + 0x10), mode14}));
    fmod_check(e, call_i(e, kFmGetLength, 0, {e.r32(s + 0x10), s + 0x1C, 2}));
    fmod_check(e, call_i(e, 0xC2DEA2, 0, {e.r32(s + 0x10), s + 0x20, 0, 0, 0}));
    // fld [cfg+8]; fmul [+20h]; fstp tmp; fld tmp; fst [+20h]; fild [+1Ch] (+2^32 if < 0); fdivrp -> [+24h]
    const float f = st<R>(x87_mul((R)fbits(x87copy(e.r32(cfg + 8))), (R)fbits(x87copy(e.r32(s + 0x20)))));
    e.wf(s + 0x20, f);
    const i32 len = (i32)e.r32(s + 0x1C);
    double L = (double)len;
    if (len < 0) L = (double)(R)(L + 4294967296.0);
    e.wf(s + 0x24, st<R>((R)(L / (double)f)));
    if (e.r8(mode14) & 0x10)
        fmod_check(e, call_i(e, ::game::exe::fn::other::fn_C2DE9C, 0, {e.r32(s + 0x10), x87copy(e.r32(cfg + 0xC)), x87copy(e.r32(cfg + 0x10))}));
    fmod_check(e, call_i(e, ::game::exe::fn::other::fn_C2DE96, 0, {e.r32(s + 0x10), x87copy(e.r32(cfg + 0x30)), x87copy(e.r32(cfg + 0x34)), 0}));
    if (e.r8(cfg + 0x16)) {
        const u32 a = fist_trunc_lo(fbits(x87copy(e.r32(cfg + 0x18))));
        const u32 b = fist_trunc_lo(fbits(x87copy(e.r32(cfg + 0x1C))));
        fmod_check(e, call_i(e, 0xC2DE90, 0, {e.r32(s + 0x10), a, 1, b, 1}));
    }
    u32 md = e.r32(mode14);
    md = e.r8(cfg + 0x14) ? ((md & ~0x200u) | 0x100u) : ((md & ~0x100u) | 0x200u);
    e.w32(mode14, md);
    fmod_check(e, call_i(e, ::game::exe::fn::other::fn_C2DE8A, 0, {e.r32(s + 0x10), md}));
    e.local_release(m);
}

// ------------------------------------------------------------------ 00A87060 DialogStreamTable_Parse(path) ret 4
// sc = new(828h) ? TextScanner_ConstructForFile(sc, path BY VALUE (copy), 0) : 0. Loop on PeekToken (token text at
// sc+1, EOF byte sc+806h; empty token with [sc] == 0 also ends): "Channels" -> accept, records until "end": rec =
// {name (ReadString, pool copy), type/value from "mono"/"stereo"/"51" ([E12EF4/8/C])}, push into vector this+8
// (grow x2, min 1; Copy ctor A77EF0), record +0Ch = [this+18h], [this+18h] += value; "Volume" -> [this+14h] =
// ReadFloat; "Loop" -> [this+1Ch] = 1; other tokens are NOT accepted (exe loops on PeekToken). TextScanner_Destruct
// + free. ReadString/ReadFloat get the exe's ARG SLOT as out pointer (Env local here). Record +0Ch is uninitialised
// in the exe before the copy (overwritten right after), same here.
template <class E>
void dialog_table_parse_a87060(E& e, u32 s, u32 path) {
    const u32 m = e.local_mark();
    const u32 arg = e.local(8), slot = e.local(4), rec = e.local(0x14);
    const u32 sc0 = call_i(e, kNew, 0, {0x828});
    u32 sc = 0;
    if (sc0) {
        e.w32(arg, 0);
        e.w32(arg + 4, 0);
        str_copy(e, arg, path);
        sc = call_i(e, ::game::exe::fn::mission::openScanner, sc0, {e.r32(arg), e.r32(arg + 4), 0});
    }
    auto peek_is = [&](u32 lit) { return call_i(e, kStricmp, 0, {call_i(e, ::game::exe::fn::mission::peekWord, sc, {}), lit}) == 0; };
    auto accept = [&]() { call_v(e, ::game::exe::fn::mission::takeWord, sc, {}); };
    for (;;) {
        call_i(e, ::game::exe::fn::mission::peekWord, sc, {});
        if (e.r8(sc + 0x806)) break;
        u32 n = 0;
        while (e.r8(sc + 1 + n)) ++n;
        if (n == 0 && e.r8(sc) == 0) break;
        if (peek_is(::game::exe::var::text::Channels)) {   // "Channels"
            accept();
            for (;;) {
                if (peek_is(::game::exe::var::text::end)) {   // "end"
                    accept();
                    break;
                }
                e.w32(rec, 0);
                e.w32(rec + 4, 0);
                e.w32(rec + 0x10, 0);
                e.w32(rec + 8, 0);
                const u32 p = call_i(e, ::game::exe::fn::mission::scanText, sc, {slot});
                if (p) {
                    u32 k = 0;
                    while (e.r8(p + k)) ++k;
                    if (k) {
                        const u32 pool = call_i(e, kPoolGet, 0, {});
                        const u32 blk = call_i(e, ::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, pool, {k + 1, 1});
                        e.w32(rec + 4, blk);
                        e.w32(rec, k);
                        e.w8(k + blk, 0);
                        if (blk) crt_memcpy(e, blk, p, k);
                    }
                }
                if (peek_is(::game::exe::var::text::mono)) {          // "mono"
                    accept();
                    e.w32(rec + 0x10, 1);
                    e.w32(rec + 8, e.r32(::game::exe::var::data::data_E12EF4));
                } else if (peek_is(::game::exe::var::text::stereo)) {   // "stereo"
                    accept();
                    e.w32(rec + 0x10, 2);
                    e.w32(rec + 8, e.r32(::game::exe::var::data::data_E12EF8));
                } else if (peek_is(::game::exe::var::rdata::rdata_D5B330)) {   // "51"
                    accept();
                    e.w32(rec + 0x10, 3);
                    e.w32(rec + 8, e.r32(::game::exe::var::data::data_E12EFC));
                }
                const u32 vec = s + 8;
                if (e.r32(s + 0xC) == e.r32(s + 0x10)) {
                    i32 n2 = (i32)(e.r32(s + 0x10) * 2);
                    if (n2 <= 1) n2 = 1;
                    call_v(e, ::game::exe::fn::other::BSP_DialogChannelRecords_Reserve, vec, {(u32)n2});
                }
                const u32 dst = e.r32(vec) + e.r32(vec + 4) * 0x14;
                if (dst) call_v(e, ::game::exe::fn::other::BSP_DialogChannelRecord_Copy, dst, {rec});
                e.w32(vec + 4, e.r32(vec + 4) + 1);
                e.w32(e.r32(vec) + e.r32(vec + 4) * 0x14 - 8, e.r32(s + 0x18));
                e.w32(s + 0x18, e.r32(s + 0x18) + e.r32(rec + 8));
                const u32 rp = e.r32(rec + 4);
                if (rp) pool_ret(e, rp, e.r32(rec));
            }
        } else if (peek_is(::game::exe::var::text::Volume)) {   // "Volume"
            accept();
            e.wf(s + 0x14, (float)call_d(e, ::game::exe::fn::menu::TextScanner_ReadFloat, sc, {slot}));
        } else if (peek_is(::game::exe::var::text::Loop)) {   // "Loop"
            accept();
            e.w8(s + 0x1C, 1);
        }
    }
    call_v(e, ::game::exe::fn::mission::endScanner, sc, {});
    call_v(e, kFree, 0, {sc});
    e.local_release(m);
}

// ------------------------------------------------------------------ 007FC9F0 PlayerProfile_GrantBonusValue(name, a, b, v)
// ret 10h. Checked scan of the NativeString vector this+0ACh ({?, first, last}) for name (length equal, then
// _stricmp; both empty = equal): found -> nothing. Else vector Append(name) and record = ProfileBonusRecord_Construct(
// a copy, b copy, "" (CE3A0C), v) (3 NativeStrings BY VALUE + u32, callee pops 1Ch) -> ProfileBonusVector_PushBack(
// this+0BCh, rec) -> DestroyStrings(rec). Checked-iterator _invalid_parameter_noinfo calls kept.
template <class E>
void profile_grant_bonus_7fc9f0(E& e, u32 s, u32 name, u32 a, u32 b, u32 v) {
    const u32 vec = s + 0xAC;
    u32 it = e.r32(s + 0xB0);
    bool found = false;
    if (it > e.r32(s + 0xB4)) invalid_param(e);
    for (;;) {
        const u32 last = e.r32(vec + 8);
        if (e.r32(vec + 4) > last) invalid_param(e);
        if (it == last) break;
        if (found) return;
        if (it >= e.r32(vec + 8)) invalid_param(e);
        const u32 nl = e.r32(name), il = e.r32(it);
        if (il == nl) {
            const u32 r = il == 0 ? 0u : call_i(e, kStricmp, 0, {e.r32(it + 4), e.r32(name + 4)});
            if (r == 0) found = true;
        }
        if (it >= e.r32(vec + 8)) invalid_param(e);
        it += 8;
    }
    if (found) return;
    call_v(e, ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, vec, {name});
    const u32 m = e.local_mark();
    const u32 s1 = e.local(8), s2 = e.local(8), s3 = e.local(8), rec = e.local(0x20);
    e.w32(s1, 0);
    e.w32(s1 + 4, 0);
    str_lit(e, s1, ::game::exe::var::strings::empty, 0);
    e.w32(s2, 0);
    e.w32(s2 + 4, 0);
    str_copy(e, s2, b);
    e.w32(s3, 0);
    e.w32(s3 + 4, 0);
    str_copy(e, s3, a);
    const u32 r = call_i(e, ::game::exe::fn::save::ProfileBonusRecord_Construct, rec, {e.r32(s3), e.r32(s3 + 4), e.r32(s2), e.r32(s2 + 4), e.r32(s1), e.r32(s1 + 4), v});
    call_v(e, ::game::exe::fn::save::ProfileBonusVector_PushBack, s + 0xBC, {r});
    call_v(e, ::game::exe::fn::other::BSP_ProfileBonusRecord_DestroyStrings, rec, {});
    e.local_release(m);
}

// ------------------------------------------------------------------ 007FAE70 PlayerProfile_CommitContentState() ret
// Settings_RefreshDownloadedContent(F88980); LuaStateOwner (local 4C8h+) Construct/Open(4); RunScriptWithOverrides(
// "SCRIPTS/datatables/DLC.lua", 0); tbl = globals.GetByName("DLCTable"); clear alias list this+0CCh, mask [+0D8h:+0DCh]
// = 0; for each (key, val): val string '1' at char i -> bit 63-i (64 chars read, _allshl inline), OR into the mask;
// key copied to a NativeString, list node AllocateCopy(head, head->prev, &str) + GrowCount(1) + link; next. Then
// Game_SelectSceneRecord([E188A8], 0), LuaObject destructors, LuaStateOwner_Close. Locals ~570h -> Game32EnvLua.
template <class E>
void profile_commit_content_7fae70(E& e, u32 s) {
    call_v(e, ::game::exe::fn::other::BSP_Settings_RefreshDownloadedContent, ::game::exe::var::settingsObject, {});
    const u32 m = e.local_mark();
    const u32 lst = e.local(0x4D0), str = e.local(8), ks = e.local(8), g = e.local(0x14), tbl = e.local(0x14),
              key = e.local(0x14), val = e.local(0x14);
    call_v(e, ::game::exe::fn::mission::constructScripts, lst, {});
    call_v(e, ::game::exe::fn::mission::openScripts, lst, {4});
    e.w32(str, 0);
    e.w32(str + 4, 0);
    str_lit(e, str, ::game::exe::var::text::SCRIPTS_datatables_DLC_lua, 0x1A);
    call_v(e, ::game::exe::fn::mission::runFile, lst, {str, 0});
    str_free(e, str);
    const u32 gg = call_i(e, ::game::exe::fn::lua::globals, lst, {g});
    call_v(e, ::game::exe::fn::lua::byName, gg, {tbl, ::game::exe::var::text::DLCTable});
    call_v(e, ::game::exe::fn::lua::end, g, {});
    call_v(e, ::game::exe::fn::luaObject::construct, key, {});
    call_v(e, ::game::exe::fn::luaObject::construct, val, {});
    call_v(e, ::game::exe::fn::other::BSP_PooledStringList_ClearStorage, s + 0xCC, {});
    e.w32(s + 0xD8, 0);
    e.w32(s + 0xDC, 0);
    call_v(e, ::game::exe::fn::mission::firstPair, tbl, {key, val});
    while (!(call_i(e, ::game::exe::fn::mission::pairsOver, tbl, {key}) & 0xFF)) {
        const u32 vs = call_i(e, ::game::exe::fn::lua::text, val, {});
        uint64_t acc = 0;
        for (u32 i = 0; i < 64; ++i)
            if (e.r8(vs + i) == 0x31) acc += 1ull << (63 - i);
        e.w32(s + 0xD8, e.r32(s + 0xD8) | (u32)acc);
        e.w32(s + 0xDC, e.r32(s + 0xDC) | (u32)(acc >> 32));
        const u32 kp = call_i(e, ::game::exe::fn::lua::text, key, {});
        e.w32(ks, 0);
        e.w32(ks + 4, 0);
        u32 n = 0;
        while (e.r8(kp + n)) ++n;
        call_v(e, kStrResize, ks, {n, 1});
        const u32 bp = e.r32(ks + 4);
        if (bp) crt_memcpy(e, bp, kp, e.r32(ks) + 1);
        const u32 lst2 = s + 0xCC;
        const u32 head = e.r32(lst2 + 4);
        const u32 node = call_i(e, ::game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, lst2, {head, e.r32(head + 4), ks});
        call_v(e, ::game::exe::fn::other::BSP_NativeAliasList_GrowCount, lst2, {1});
        e.w32(head + 4, node);
        e.w32(e.r32(node + 4), node);
        if (bp) pool_ret(e, bp, e.r32(ks));
        call_v(e, ::game::exe::fn::mission::nextPair, tbl, {key, val});
    }
    call_v(e, ::game::exe::fn::other::BSP_Game_SelectSceneRecord, e.r32(::game::exe::var::theGame), {0});
    call_v(e, ::game::exe::fn::lua::end, val, {});
    call_v(e, ::game::exe::fn::lua::end, key, {});
    call_v(e, ::game::exe::fn::lua::end, tbl, {});
    call_v(e, ::game::exe::fn::mission::endScripts, lst, {});
    e.local_release(m);
}

// ------------------------------------------------------------------ 00AA5E20 GuiManager_LoadResources() ret
// Straight line: S0 = "<D5C084>" (24h chars, kept to the end): VFS_ResolveExistingName(S0) -> [+28h] = renderer
// vt[64h](&S0, 0); [+2Ch] = renderer vt[64h]("<D5C058>", 0) (old [+2Ch] released: InterlockedDecrement(+4) == 0 ->
// vt[0]()); [+4Ch] = LoadPage("<D5C050>", 1, 0), vt[34h](1); [+50h] = [+54h] = FindChild([+4Ch], .., 1); [+58h] =
// FindChild; vt[34h](0) on [+58h], [+50h]; page2 = LoadPage("<D5C020>"), vt[34h](1); [+74h..+80h] = FindChild(page2)
// each followed by vt[34h](0); [+84h] = 0; free S0. Each literal is a pooled NativeString temp (exe locals T1 up to
// page2, T2 after - kept distinct here).
template <class E>
void gui_load_resources_aa5e20(E& e, u32 s) {
    const u32 m = e.local_mark();
    const u32 s0 = e.local(8), t1 = e.local(8), t2 = e.local(8);
    auto lit = [&](u32 t, u32 a, u32 n) { e.w32(t, 0); e.w32(t + 4, 0); str_lit(e, t, a, n); };
    auto rend64 = [&](u32 str) { const u32 r = e.r32(kRenderer); return call_i(e, vfn(e, r, 0x64), r, {str, 0}); };
    auto show = [&](u32 w, u32 on) { call_v(e, vfn(e, w, 0x34), w, {on}); };
    lit(s0, ::game::exe::var::text::data_interface_textures_whiteGui_tga, 0x24);
    if (call_i(e, ::game::exe::fn::effects::resolveName, e.r32(kVfs), {s0}) & 0xFF) e.w32(s + 0x28, rend64(s0));
    lit(t1, ::game::exe::var::text::interface_textures_common_transparent_tg, 0x29);
    const u32 tex = rend64(t1);
    const u32 old = e.r32(s + 0x2C);
    if (old) {
        if (iat_call(e, kIatInterlockedDec, {old + 4}) == 0) call_v(e, vfn(e, old, 0), old, {});
        e.w32(s + 0x2C, 0);
    }
    e.w32(s + 0x2C, tex);
    str_free(e, t1);
    lit(t1, ::game::exe::var::text::Mouse_D5C050, 6);
    e.w32(s + 0x4C, call_i(e, ::game::exe::fn::weaponGroups::loadPage, s, {t1, 1, 0}));
    str_free(e, t1);
    show(e.r32(s + 0x4C), 1);
    lit(t1, ::game::exe::var::text::MousePtrFE_Icon, 0xF);
    const u32 w = call_i(e, ::game::exe::fn::widget::findChild, e.r32(s + 0x4C), {t1, 1});
    e.w32(s + 0x54, w);
    e.w32(s + 0x50, w);
    str_free(e, t1);
    lit(t1, ::game::exe::var::text::MousePtrGUI_Icon, 0x10);
    e.w32(s + 0x58, call_i(e, ::game::exe::fn::widget::findChild, e.r32(s + 0x4C), {t1, 1}));
    str_free(e, t1);
    show(e.r32(s + 0x58), 0);
    show(e.r32(s + 0x50), 0);
    lit(t1, ::game::exe::var::text::Highlight, 0xA);
    const u32 pg = call_i(e, ::game::exe::fn::weaponGroups::loadPage, s, {t1, 1, 0});
    str_free(e, t1);
    show(pg, 1);
    const u32 lits[4][3] = {{::game::exe::var::text::hl_FrameBox, 0xB, 0x74}, {::game::exe::var::text::hlCircle_FrameBox, 0x11, 0x78}, {::game::exe::var::text::safezone_43_FrameBox, 0x14, 0x7C}, {::game::exe::var::text::safezone_169_FrameBox, 0x15, 0x80}};
    for (const auto& l : lits) {
        lit(t2, l[0], l[1]);
        e.w32(s + l[2], call_i(e, ::game::exe::fn::widget::findChild, pg, {t2, 1}));
        str_free(e, t2);
        show(e.r32(s + l[2]), 0);
    }
    e.w8(s + 0x84, 0);
    str_free(e, s0);
    e.local_release(m);
}

// _CIlog 0BFA910 (ST0 in/out) and _ftol2 0BF7420 (ST0 in, EAX out): Env::call_st0in (HarnessEnv computes them natively)
template <class E>
inline double call_st0_log(E& e, double v) { return e.call_st0in(::game::exe::fn::other::LIBCRT_unmatched_00bfa910, 0, v, nullptr, 0, RET_ST0).st0; }
template <class E>
inline u32 ftol_f(E& e, float f) { return e.call_st0in(::game::exe::fn::other::LIBCRT_unmatched_00bf7420, 0, (double)f, nullptr, 0, RET_EAX).eax; }

// ================================================================== lot 2 (gop luot 4): fn 154-156
// By-value object built IN PLACE in the argument slots of `target` by a ctor that takes the block as its STACK
// argument (ECX = cecx), unlike Env::call_inplace (ctor ECX = block): exe 7FEFE0 `sub esp,14h; push esp;
// GetGlobals(ECX = state)` then LuaReader_Construct(ECX = reader) pops the 14h bytes. LuaObject links itself into the
// state's list by address, so the block must be the real argument area (Game32Env asm below).
inline void inplace_out(HarnessEnv& e, u32 ctor, u32 cecx, u32 nbytes, u32 target, u32 tecx) {
    const u32 blk = e.local(nbytes);
    call_i(e, ctor, cecx, {blk});
    u32 a[8] = {};
    const int n = (int)(nbytes / 4u) < 8 ? (int)(nbytes / 4u) : 8;
    for (int i = 0; i < n; ++i) a[i] = e.r32(blk + 4u * (u32)i);
    e.call(target, tecx, a, n, RET_EAX);
}
#if defined(_M_IX86)
template <u32 K>
inline void inplace_out(Game32EnvT<K>&, u32 ctor, u32 cecx, u32 nbytes, u32 target, u32 tecx) {
    __asm {
        push esi
        push edi
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        mov esi, esp
        sub esp, nbytes
        mov edi, esp
        push edi
        mov ecx, cecx
        mov eax, ctor
        call eax
        mov esp, edi
        mov ecx, tecx
        mov eax, target
        call eax
        mov esp, esi
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 128
        pop edi
        pop esi
    }
}
#endif

// CRT children with an x87 argument that HarnessEnv::crt_native does not know: 0BFEEEC _CIexp (ST0 in/out) and
// 0BF85B0 floor (double on the stack, ST0 out). Game: the exe CRT; harness C++ side: native (threshold), exe side
// runs the real CRT in Unicorn.
inline double crt_exp(HarnessEnv&, double v) { return std::exp(v); }
inline double crt_floor(HarnessEnv&, double v) { return std::floor(v); }
#if defined(_M_IX86)
template <u32 K>
inline double crt_exp(Game32EnvT<K>& e, double v) { return e.call_st0in(::game::exe::fn::other::LIBCRT_unmatched_00bfeeec, 0, v, nullptr, 0, RET_ST0).st0; }
template <u32 K>
inline double crt_floor(Game32EnvT<K>& e, double v) {
    u32 a[2];
    std::memcpy(a, &v, 8);
    return e.call_crt(::game::exe::fn::other::LIBCRT_unmatched_00bf85b0, a, 2).st0;
}
#endif

// ------------------------------------------------------------------ 007FEFE0 PlayerProfile_CompleteRead() ret
// prof = [E188A8]+650h, st = [109CECC]: [st+8] == 1 -> ResetToDefaults(prof); cb = [F87458], [F87458] = 0, cb(); else
// LuaReader_Construct(reader, globals BY VALUE built in place by GetGlobals(st+38h)); ReadArchive(prof, &reader);
// [st+30h] -> free_b, = 0; LuaStateOwner_Close(st+38h); [F8A2FC] -> vt[0A0h](); cb = [F87458], [F87458] = 0,
// Settings_RestoreFromProfile(F88980, cb); ApplyAll(F88980); CommitContentState(prof) (7FAE70, fn 145 hook);
// LuaReader_DestroyStackInstance(&reader).
template <class E>
void profile_complete_read_7fefe0(E& e) {
    const u32 prof = e.r32(::game::exe::var::theGame) + 0x650;
    const u32 st = e.r32(::game::exe::var::mission::storage);
    if (e.r32(st + 8) == 1) {
        call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_ResetToDefaults, prof, {});
        const u32 cb = e.r32(::game::exe::var::mission::whenDone);
        e.w32(::game::exe::var::mission::whenDone, 0);
        if (cb) call_i(e, cb, 0, {});
        return;
    }
    const u32 m = e.local_mark();
    const u32 reader = e.local(0x14);
    const u32 lso = st + 0x38;
    inplace_out(e, ::game::exe::fn::lua::globals, lso, 0x14, ::game::exe::fn::script::BSP_LuaReader_Construct, reader);
    call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_ReadArchive, prof, {reader});
    const u32 p = e.r32(st + 0x30);
    if (p) {
        call_v(e, kFreeB, 0, {p});
        e.w32(st + 0x30, 0);
    }
    call_v(e, ::game::exe::fn::mission::closeScripts, lso, {});
    const u32 o = e.r32(::game::exe::var::networkSession);
    if (o) call_v(e, vfn(e, o, 0xA0), o, {});
    const u32 cb = e.r32(::game::exe::var::mission::whenDone);
    e.w32(::game::exe::var::mission::whenDone, 0);
    call_v(e, ::game::exe::fn::other::BSP_Settings_RestoreFromProfile, ::game::exe::var::settingsObject, {cb});
    call_v(e, ::game::exe::fn::menu::applySettings, ::game::exe::var::settingsObject, {});
    call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_CommitContentState, prof, {});
    call_v(e, ::game::exe::fn::saved::endReader, reader, {});
    e.local_release(m);
}

// ------------------------------------------------------------------ 007FB520 PlayerProfile_CollectContentIds(out) ret 4
// P = "<CEB49C>" (0Bh chars). Two checked walks (tree iterators {cont, node}, Increment 4BE730) over string sets
// this+70h and this+7Ch (head [+4], first = [head]); key = node+0Ch copied into W; Substring(W, 0, P.len) equal to P
// (length, then _stricmp; both empty = equal) -> W copied again, id = atoi-like 0BF8417(Substring(W, P.len, W.len -
// P.len).ptr or ""), pushed into vector `out` (set 1: 442190 push_back; set 2: inline push_back, full -> 441F30
// insert(&tmp, out, end, &id)). All _invalid_parameter_noinfo of the checked iterators kept. Locals: W, P, IT, S1, S2.
template <class E>
void profile_collect_ids_7fb520(E& e, u32 s, u32 out) {
    const u32 m = e.local_mark();
    const u32 W = e.local(8), P = e.local(8), IT = e.local(8), S1 = e.local(8), S2 = e.local(8), V = e.local(4),
              T = e.local(8);
    e.w32(W, 0);
    e.w32(W + 4, 0);
    e.w32(P, 0);
    e.w32(P + 4, 0);
    str_lit(e, P, ::game::exe::var::text::DL_Content, 0xB);
    auto copy_key = [&](u32 key) {
        if (W == key) return;
        call_v(e, kStrResize, W, {e.r32(key), 1});
        if (e.r32(key) != 0) crt_memcpy(e, e.r32(W + 4), e.r32(key + 4), e.r32(W));
    };
    auto prefix_eq = [&](u32 sub) {
        const u32 pl = e.r32(P);
        const u32 r = call_i(e, kStrSubstring, W, {sub, 0, pl});
        const u32 rl = e.r32(r);
        bool eq;
        if (rl != pl) eq = false;
        else if (rl == 0) eq = true;
        else eq = call_i(e, kStricmp, 0, {e.r32(r + 4), e.r32(P + 4)}) == 0;
        str_free(e, sub);
        return eq;
    };
    auto id_of = [&](u32 sub) {
        const u32 pl = e.r32(P);
        const u32 r = call_i(e, kStrSubstring, W, {sub, pl, e.r32(W) - pl});
        const u32 p = e.r32(r + 4);
        return call_i(e, ::game::exe::fn::other::fn_BF8417, 0, {p ? p : ::game::exe::var::data::data_F8745C});
    };
    for (int set = 0; set < 2; ++set) {
        const u32 cont = s + (set ? 0x7C : 0x70);
        e.w32(IT, cont);
        e.w32(IT + 4, e.r32(e.r32(cont + 4)));
        for (;;) {
            const u32 c = e.r32(IT), node = e.r32(IT + 4);
            const u32 head = e.r32(cont + 4);
            if (c == 0 || c != cont) invalid_param(e);
            if (node == head) break;
            if (e.r32(IT) == 0) invalid_param(e);
            if (e.r32(IT + 4) == e.r32(e.r32(IT) + 4)) invalid_param(e);
            const u32 key = e.r32(IT + 4) + 0xC;
            copy_key(key);
            if (prefix_eq(set ? S2 : S1)) {
                if (e.r32(IT + 4) == e.r32(e.r32(IT) + 4)) invalid_param(e);
                copy_key(key);
                const u32 sub = set ? S1 : S2;
                const u32 id = id_of(sub);
                e.w32(V, id);
                if (!set) {
                    call_v(e, ::game::exe::fn::other::fn_442190, out, {V});
                } else {
                    const u32 b = e.r32(out + 4);
                    const u32 size = b ? (u32)((i32)(e.r32(out + 8) - b) >> 2) : 0u;
                    if (b && size < (u32)((i32)(e.r32(out + 0xC) - b) >> 2)) {
                        e.w32(e.r32(out + 8), id);
                        e.w32(out + 8, e.r32(out + 8) + 4);
                    } else {
                        const u32 end = e.r32(out + 8);
                        if (b > end) invalid_param(e);
                        call_v(e, ::game::exe::fn::other::fn_441F30, out, {T, out, end, V});
                    }
                }
                str_free(e, sub);
            }
            call_v(e, ::game::exe::fn::other::BSP_RawStringTree_Increment_004be730, IT, {});
        }
    }
    str_free(e, P);
    str_free(e, W);
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BADC70 WaterTracerResource_Initialize(17 args)
// ret 44h (x87). a[i] = [ebp+8+4i]. vt CEB130 -> D63F94, [+4] = 1, [+8] = a13, [+14h] = 0, pod arrays +18h, +24h = {},
// [+48h] = a3, [+4Ch] = a14; [+14h] = renderer vt[48h](Assign(a2 ? "<D6407C>" : "<D64064>")) (temp freed);
// [+10h] = a0; Resize(+18h, a0), Resize(+24h, [+10h]); zero both arrays up to count [+1Ch]; M = 2*[+10h] - 2, local
// pod array V Resize(M), [+30h] = 0; inv = R(1 / u32(M - 1)) (double slot); for i < M: x = st(i * inv); a9 == 0 ->
// V[i] = a8; else w = st((1 - st(exp(st(st(log x) * a9)))) * u32 a8); c = max(w, 3) (NaN -> 3); f = st(floor c);
// d = |st(c - f)|; d > 0.5 -> f = st(f + 1); V[i] = _ftol2(f); [+30h] += V[i]. a2 ? BuildStaticMesh(M, a7, 1, &V, a3,
// a4, a5, a10..a16) : BuildSkinnedMesh(M, a7, 1, &V, a4, a5); section = AllocateStaticSlot ? DrawSection_Construct :
// 0; [+8] = 5, [+0Ch..+18h] = 0, RebuildVertexLayout([+0Ch]), Geometry_AppendDrawSection([+0Ch], sec), release sec;
// V destroyed with the exe's inline pod-array code (cap < 0 shrink branch, count < 0 fill) + free_b. EAX = this.
template <class R, class E>
u32 water_tracer_init_badc70(E& e, u32 s, const u32* a) {
    const u32 m = e.local_mark();
    const u32 tA = e.local(8), tB = e.local(8), V = e.local(0x10);
    e.w32(s, ::game::exe::vtable::EffectsCounted);
    e.w32(s + 4, 1);
    e.w32(s, ::game::exe::vtable::DestructTrailResourceTable);
    e.w32(s + 8, a[13]);
    e.w32(s + 0x14, 0);
    for (u32 o = 0x18; o < 0x30; o += 4) e.w32(s + o, 0);
    e.w32(s + 0x48, a[3]);
    e.w32(s + 0x4C, a[14]);
    {
        const bool st_ = (a[2] & 0xFF) != 0;
        const u32 t = st_ ? tA : tB;
        call_i(e, kStrCtor, t, {st_ ? ::game::exe::var::text::watertracerstatic_mshd : ::game::exe::var::text::watertracerskined_mshd});
        const u32 r = e.r32(kRenderer);
        e.w32(s + 0x14, call_i(e, vfn(e, r, 0x48), r, {t}));
        str_free(e, t);
    }
    e.w32(s + 0x10, a[0]);
    call_v(e, ::game::exe::fn::other::BSP_PodPointerArray_Resize, s + 0x18, {a[0]});
    call_v(e, ::game::exe::fn::other::BSP_PodPointerArray_Resize, s + 0x24, {e.r32(s + 0x10)});
    for (u32 i = 0; i < e.r32(s + 0x1C); ++i) {
        e.w32(e.r32(s + 0x18) + i * 4, 0);
        e.w32(e.r32(s + 0x24) + i * 4, 0);
    }
    const u32 M = e.r32(s + 0x10) * 2 - 2;
    e.w32(V, 0);
    e.w32(V + 4, 0);
    e.w32(V + 8, 0);
    call_v(e, ::game::exe::fn::other::BSP_PodPointerArray_Resize, V, {M});
    e.w32(s + 0x30, 0);
    if (M != 0) {
        const i32 l1 = (i32)(M - 1);
        double L = (double)l1;
        if (l1 < 0) L = (double)(R)(L + 4294967296.0);
        const double inv = (double)(R)(1.0 / L);
        const float av = fbits(a[9]);
        for (u32 i = 0; i < M; ++i) {
            const float x = st<R>(x87_mul((R)(double)(i32)i, (R)inv));
            u32 vi;
            if (av == 0.0f) {
                vi = a[8];
            } else {
                const float y1 = (float)call_st0_log(e, (double)x);
                const float y2 = st<R>(x87_mul((R)y1, (R)fbits(x87copy(a[9]))));
                const float z = (float)crt_exp(e, (double)y2);
                const R omz = x87_sub((R)1.0, (R)z);
                const i32 ki = (i32)a[8];
                double K = (double)ki;
                if (ki < 0) K = (double)(R)(K + 4294967296.0);
                const float w = st<R>((R)((double)omz * K));
                const float c = w > 3.0f ? w : 3.0f;
                float f = (float)crt_floor(e, (double)c);
                const float d = st<R>(x87_sub((R)c, (R)f));
                if (fbits(bitsf(d) & 0x7FFFFFFFu) > 0.5f) f = st<R>(x87_add((R)f, (R)1.0));
                vi = ftol_f(e, f);
            }
            e.w32(e.r32(V) + i * 4, vi);
            e.w32(s + 0x30, e.r32(s + 0x30) + e.r32(e.r32(V) + i * 4));
        }
    }
    if (a[2] & 0xFF) {
        call_v(e, ::game::exe::fn::ocean::WaterTracerResource_BuildStaticMesh, s, {M, x87copy(a[7]), 1, V, a[3], a[4], a[5], x87copy(a[10]), x87copy(a[11]),
                                x87copy(a[12]), x87copy(a[13]), x87copy(a[14]), x87copy(a[15]), x87copy(a[16])});
    } else {
        call_v(e, ::game::exe::fn::ocean::WaterTracerResource_BuildSkinnedMesh, s, {M, x87copy(a[7]), 1, V, a[4], a[5]});
    }
    const u32 slot = call_i(e, ::game::exe::fn::section::take, 0x60, {});
    const u32 sec = slot ? call_i(e, ::game::exe::fn::render::startSection, slot, {}) : 0;
    e.w32(sec + 8, 5);
    e.w32(sec + 0xC, 0);
    e.w32(sec + 0x10, 0);
    e.w32(sec + 0x14, 0);
    e.w32(sec + 0x18, 0);
    call_v(e, ::game::exe::fn::menu::rebuildLayout, sec, {e.r32(s + 0xC)});
    call_v(e, ::game::exe::fn::menu::appendSection, e.r32(s + 0xC), {sec});
    if (iat_call(e, kIatInterlockedDec, {sec + 4}) == 0) call_v(e, vfn(e, sec, 0), sec, {});
    const u32 cap = e.r32(V + 8), cnt = e.r32(V + 4), data = e.r32(V);
    u32 buf = data;
    if ((i32)cap < 0) {
        const u32 nb = call_i(e, kNewB, 0, {4});
        if ((i32)cnt > 0)
            for (u32 k = 0; k < cnt; ++k)
                if (nb + 4 * k) e.w32(nb + 4 * k, e.r32(data + 4 * k));
        call_v(e, kFreeB, 0, {data});
        buf = nb;
    }
    if ((i32)cnt < 0) {
        u32 p = buf + cnt * 4;
        for (u32 k = 0u - cnt; k; --k, p += 4)
            if (p) e.w32(p, 0);
    }
    call_v(e, kFreeB, 0, {buf});
    e.local_release(m);
    return s;
}

}  // namespace w6
}  // namespace vfsa
