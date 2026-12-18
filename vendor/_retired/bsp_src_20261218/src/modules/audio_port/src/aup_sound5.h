// aup_sound5.h - audio port turn 3, part B: mission dialogue (VoiceManager / VoiceSlot / VoiceLine), options / settings
// audio pages, warning sound keys (port_audio_1211 luot 3). CHUA THU trong game. Same Env model; every GUI / Lua /
// mission / string child stays in the exe.
#pragma once
#include "aup_sound4.h"

namespace aup {

constexpr u32 kGameTimeG = ::game::exe::var::gameTime;        // float game time (seconds)
constexpr u32 kDialogMgrG = ::game::exe::var::mission::dialogs;       // StreamedDialogManager*
constexpr u32 kHostG = ::game::exe::var::theGame;            // game host (+18ECh local player, +1A08h mission Lua host, +21E4h panels)
constexpr u32 kIfaceG = ::game::exe::var::view;           // Interface* (+54h HUD map, +A4h VoiceManager)
constexpr u32 kCallNamedTS = ::game::exe::fn::menu::callLua;      // MissionLuaHost_CallNamedThreadSafe(this)(0, name*, args, 0, -1), ret 0x14
constexpr u32 kVoiceSlotPoll = ::game::exe::fn::voice::state;
constexpr u32 kPushPopDuck = ::game::exe::fn::sound::BSP_SoundManager_PushPopSpeechDuck;
constexpr u32 kCreateTracked = ::game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound;
constexpr u32 kApplyGlobalLevel = ::game::exe::fn::mission::setLoudness; // thiscall(mgr)(float), ret 4
constexpr u32 kVtObserverPair = ::game::exe::vtable::EntityWatcher;
constexpr u32 kSndClassVoiceG = ::game::exe::var::data::data_E19AC4;   // cached class index (static init flag 0xE19AC8 bit 0)

// signed element counts of {.., begin +4, end +8} vectors as the exe magic divisions (truncation toward zero)
inline u32 sdiv(u32 diff, i32 d) { return (u32)((i32)diff / d); }
template <class E> inline u32 local_side(E& e) {
    const u32 h = e.r32(kHostG);
    return e.r32(e.r32(h + e.r32(h + 0x18ec) * 4u + 0x18cc) + 0x28);
}

// ================================================================== 007027B0 VoiceSlot_PollState -> state
// slot: +0 state (1 = sound, 2 = streamed dialog), +4 SoundInstance*, +8 ref, +0C NativeString, +14 start time.
// state 1 ends when the instance completed (vt+0C) or game time - start > sample length (+2Ch) + 2 s: RequestStop(1),
// release, stop the extra ref, pop the speech duck.
template <class R, class E> u32 voice_slot_poll_impl(E& e, u32 s) {
    const u32 state = e.r32(s);
    if (state == 1) {
        const u32 t = e.r32(kGameTimeG);
        u32 inst = e.r32(s + 4);
        if (!al_of(e, vfn(e, inst, 0xc), inst, {})) {
            const u32 opts = e.r32(e.r32(s + 4) + 0x4c) + 8;
            const R a = R((double)fbits(t)) - R((double)e.rf(s + 0x14));
            const float b = st(R((double)e.rf(opts + 0x2c)) + R(2.0));
            if (!(dv(a) > (double)b)) return e.r32(s);
        }
        inst = e.r32(s + 4);
        call_v(e, vfn(e, inst, 8), inst, {1});
        if (const u32 o = e.r32(s + 4)) { ref_release(e, o); e.w32(s + 4, 0); }
        e.w32(s + 4, 0);
        const u32 ref = e.r32(s + 8);
        e.w32(s, 0);
        if (ref) {
            call_v(e, vfn(e, ref, 8), ref, {0});
            call_v(e, kSoundRefAdopt, s + 8, {0});
        }
        call_v(e, kPushPopDuck, e.r32(kSoundSys), {0});
        return e.r32(s);
    }
    if (state == 2) {
        if (!al_of(e, ::game::exe::fn::files::BSP_StreamedDialogManager_IsDialogPlaying, e.r32(kDialogMgrG), {})) e.w32(s, 0);   // IsDialogPlaying
        return e.r32(s);
    }
    return state;
}
template <class E> u32 voice_slot_poll_7027b0(E& e, u32 s) {
    return pc_mode() == PC53 ? voice_slot_poll_impl<double>(e, s) : voice_slot_poll_impl<X24>(e, s);
}

// ================================================================== 005B7FC0 VoiceSlot_Destroy
template <class E> void voice_slot_destroy_5b7fc0(E& e, u32 s) {
    if (const u32 p = e.r32(s + 0x10)) pool_return(e, p, e.r32(s + 0xc) + 1);
    if (const u32 o = e.r32(s + 8)) { ref_release(e, o); e.w32(s + 8, 0); }
    if (const u32 o = e.r32(s + 4)) { ref_release(e, o); e.w32(s + 4, 0); }
}

// ================================================================== 00702CC0 VoiceSlot_ConstructAndStart(clip*, sampleRef by value) -> this
// clip: +4 line data (+8 >= 0 valid, +14h streamed flag, +18h stream name, +20h[] sample refs), +8 index.
template <class E> u32 voice_slot_construct_702cc0(E& e, u32 s, u32 clip, u32 extra) {
    e.w32(s + 4, 0); e.w32(s + 8, 0); e.w32(s + 0xc, 0); e.w32(s + 0x10, 0);
    const u32 mk = e.local_mark();
    const u32 S = e.local(8), T = e.local(8), R = e.local(4);
    if (!(e.r32(::game::exe::var::data::data_E19AC8) & 1)) {
        e.w32(::game::exe::var::data::data_E19AC8, e.r32(::game::exe::var::data::data_E19AC8) | 1);
        call_i(e, kStrAssign, S, {::game::exe::var::text::Warnings});
        e.w32(kSndClassVoiceG, call_i(e, kFindClassByName, e.r32(kSoundSys), {S}));
        str_destroy(e, S);
    }
    e.w32(s + 0x14, e.r32(kGameTimeG));
    e.w32(s, 0);
    const u32 line = e.r32(clip + 4);
    if ((i32)e.r32(line + 8) >= 0) {
        call_v(e, kPushPopDuck, e.r32(kSoundSys), {1});
        if (extra) {
            call_i(e, kStrAssign, T, {::game::exe::var::text::Normal});
            const u32 sys = e.r32(kSoundSys);
            const u32 type = call_i(e, kFindTypeByName, sys, {T});
            const u32 cr = call_i(e, kCreateTracked, sys, {R, extra, e.r32(kSndClassVoiceG), type, 1});
            call_v(e, kVoiceSoundRefAssign, s + 8, {cr});
            if (const u32 o = e.r32(R)) { ref_release(e, o); e.w32(R, 0); }
            str_destroy(e, T);
        }
        if (e.r8(line + 0x14)) {
            call_i(e, kStrAssign, S, {::game::exe::var::strings::empty});
            const bool ne = al_of(e, kStrNotEqualCI, line + 0x18, {S});
            str_destroy(e, S);
            if (ne) {
                call_v(e, kStrAssignHeader, s + 0xc, {line + 0x18});
                call_v(e, ::game::exe::fn::sound::StreamedDialogManager_PlayDialogStream, e.r32(kDialogMgrG), {s + 0xc, ::game::exe::floatBits(0.1f)});   // PlayDialogStream(name, 0.1)
                e.w32(s, 2);
            }
        } else {
            const u32 ref = e.r32(line + e.r32(clip + 8) * 4u + 0x20);
            if (ref) iat_inc(e, ref + 4);
            if (ref) {
                call_i(e, kStrAssign, T, {::game::exe::var::text::Normal});
                const u32 sys = e.r32(kSoundSys);
                const u32 type = call_i(e, kFindTypeByName, sys, {T});
                const u32 cr = call_i(e, kCreateTracked, sys, {R, ref, e.r32(kSndClassVoiceG), type, 1});
                call_v(e, kVoiceSoundRefAssign, s + 4, {cr});
                if (const u32 o = e.r32(R)) { ref_release(e, o); e.w32(R, 0); }
                str_destroy(e, T);
                call_v(e, ::game::exe::fn::sound::Sound_SetStartTimer, e.r32(s + 4), {::game::exe::floatBits(0.1f)});           // Sound_SetStartTimer(0.1)
                e.w32(s, 1);
            }
            if (ref) ref_release(e, ref);
        }
    }
    if (extra) ref_release(e, extra);
    e.local_release(mk);
    return s;
}

// ================================================================== 005B9420 VoiceManager_PollScheduledPlayback -> al
template <class E> u32 voice_poll_scheduled_5b9420(E& e, u32 m) {
    if (e.r32(m + 0x74) != 0) {
        const i32 idx = call_i(e, kVoiceSlotPoll, m + 8, {}) == 0 ? 0 : -1;
        e.w32(m + 0x70, (u32)idx);
        if (idx >= 0) {
            call_v(e, ::game::exe::fn::sound::BSP_VoiceManager_StartScheduledRecord, m, {e.r32(m + 0x74)});      // StartScheduledRecord
            e.w32(m + 0x74, 0);
        }
        return 1;
    }
    const u32 i = e.r32(m + 0x70);
    if ((i32)i < 0) return 0;
    if (call_i(e, kVoiceSlotPoll, m + i * 24u + 8, {}) != 0) return 1;
    e.w32(m + 0x70, 0xFFFFFFFFu);
    return 0;
}

// ================================================================== 005B8C30 VoiceManager_UpdateSoundFade(dt)
template <class R, class E> void voice_update_fade_impl(E& e, u32 m, u32 dt) {
    const float step = st(R((double)e.rf(m + 0xdc)) * R((double)fbits(dt)));
    call_v(e, kStepTowards, m + 0xd4, {x87copy(e.r32(m + 0xd8)), bitsf(step)});
    if (feq(e.rf(m + 0xd4), e.rf(m + 0xd8))) {
        const u32 mk = e.local_mark();
        const u32 S = e.local(8), C = e.local(8);
        call_i(e, kStrAssign, S, {::game::exe::var::strings::empty});
        const bool ne = al_of(e, kStrNotEqualCI, m + 0xe0, {S});
        str_destroy(e, S);
        if (ne) {
            call_v(e, kDebugPrintf, 0, {::game::exe::var::text::MoveSoundFade_Callback});
            call_v(e, kStrCopyConstruct, C, {m + 0xe0});
            call_v(e, kStrAssignCStr, m + 0xe0, {::game::exe::var::strings::empty});
            call_v(e, kCallNamedTS, e.r32(e.r32(kHostG) + 0x1a08), {0, C, 0, 0, 0xFFFFFFFFu});
            str_destroy(e, C);
        }
        e.local_release(mk);
    }
    const u32 v = x87copy(e.r32(m + 0xd4));
    if (!feq(e.rf(e.r32(kSoundSys) + 0x6c), fbits(v))) {
        e.w32(e.r32(kSoundSys) + 0x6c, v);
        const u32 sys = e.r32(kSoundSys);
        call_v(e, kApplyGlobalLevel, sys, {x87copy(e.r32(sys + 0x4c))});
    }
}
template <class E> void voice_update_fade_5b8c30(E& e, u32 m, u32 dt) {
    pc_mode() == PC53 ? voice_update_fade_impl<double>(e, m, dt) : voice_update_fade_impl<X24>(e, m, dt);
}

// ================================================================== 005BBC10 VoiceManager_PlayLine(lineData, speaker, unit)
// category of the unit (4 enemy side, 1/2/3 by class flags vt+5C) selects the voice ref +A0h[cat] for the new line.
template <class E> void voice_play_line_5bbc10(E& e, u32 m, u32 a0, u32 speaker, u32 unit) {
    u32 cat = 0;
    if (unit) {
        const u32 side = local_side(e);
        auto f = [&](u32 k) { return al_of(e, vfn(e, unit, 0x5c), unit, {k}); };
        if (e.r32(unit + 0x54) != side && side != 2) cat = 4;
        else if (f(8)) cat = 1;
        else if (f(0x1a) || f(0x1b) || f(0x19)) cat = 2;
        else if (f(6)) cat = 3;
    }
    if (speaker || unit) call_v(e, ::game::exe::fn::weapons::BSP_HudMapScreen_SetSpeakingUnit, e.r32(e.r32(kIfaceG) + 0x54), {speaker, unit, 1});
    const u32 obj = call_i(e, kOpNew, 0, {0x38});
    const u32 mk = e.local_mark();
    const u32 zero = e.local(4);
    u32 rel, flag = 0, r = 0;
    if (obj) {
        u32 pref;
        if (unit) { pref = e.r32(m + 0xa0) + cat * 4u; rel = unit; }
        else { rel = 0; e.w32(zero, 0); pref = zero; flag = 1; }
        u32 x = 0;
        if (const u32 v = e.r32(pref)) { x = v; iat_inc(e, v + 4); }
        r = call_i(e, ::game::exe::fn::sound::VoiceLine_Construct, obj, {a0, speaker, x});        // VoiceLine_Construct
    } else {
        rel = unit;
    }
    call_v(e, ::game::exe::fn::network::VoiceLineQueue_Append, m + 0x54, {r});                          // VoiceLineQueue_Append
    if ((flag & 1) && rel) ref_release(e, rel);
    e.local_release(mk);
}

// ================================================================== 005B91E0 VoiceLine_AdvancePlayback -> al
template <class E> u32 voice_line_advance_5b91e0(E& e, u32 l) {
    const u32 idx = e.r32(l + 0x18);
    if (idx == 0xFFFFFFFFu) return 0;
    if (call_i(e, kVoiceSlotPoll, e.r32(e.r32(kIfaceG) + 0xa4) + idx * 24u + 8, {}) != 0) return 1;
    const u32 v = l + 4;
    auto cnt = [&]() -> u32 { const u32 b = e.r32(v + 4); return b ? sdiv(e.r32(v + 8) - b, 12) : 0u; };
    for (;;) {
        e.w32(l + 0x1c, e.r32(l + 0x1c) + 1);
        const u32 k = e.r32(l + 0x1c);
        if (!e.r32(v + 4) || k >= cnt()) break;
        if (!e.r32(v + 4) || k >= cnt()) invalid_param(e);
        const u32 p = e.r32(e.r32(v + 4) + k * 12u + 4);
        if ((i32)e.r32(p + 8) >= 0) break;
    }
    if (e.r32(l + 0x1c) >= cnt()) { e.w32(l + 0x18, 0xFFFFFFFFu); return 0; }
    const u32 r = call_i(e, ::game::exe::fn::camera_and_input::function_5B5E50, v, {e.r32(l + 0x1c)});
    const u32 r4 = e.r32(r + 4), r8 = e.r32(r + 8);
    call_v(e, ::game::exe::fn::sound::BSP_VoiceManager_StartClip, e.r32(e.r32(kIfaceG) + 0xa4), {e.r32(l + 0x18), ::game::exe::vtable::Clip, r4, r8, 0});   // StartClip
    return 1;
}

// ================================================================== 005BC640 VoiceManager_Update(dt) -> eax (1 = still busy)
template <class R, class E> u32 voice_update_impl(E& e, u32 m, u32 dt) {
    const R rdt = R((double)fbits(dt));
    // 1. queued lines (+58h list: node {prev, next, line})
    u32 n = e.r32(m + 0x58);
    while (n) {
        const u32 L = e.r32(n + 8);
        if (const u32 u = e.r32(L + 0x2c)) {
            bool drop = u == e.r32(::game::exe::var::playerObject);
            if (!drop) drop = (e.call(::game::exe::fn::unit::isSelectableForCurrentPlayer, u, nullptr, 0, RET_EAX, 1).eax & 0xFF) == 0;   // IsSelectable(dl = 1)
            if (drop) {
                const u32 w = e.r32(L + 0x34);
                e.w32(L + 0x2c, 0);
                call_v(e, vfn(e, w, 0x34), w, {0});
            }
        }
        bool sub = !(0.0f >= e.rf(L + 0x24));
        if (!sub && al_of(e, ::game::exe::fn::sound::BSP_VoiceLine_AdvancePlayback, L, {})) sub = true;
        if (sub) {
            e.w32(L + 0x24, bitsf(st(R((double)e.rf(L + 0x24)) - rdt)));
            n = e.r32(n + 4);
            continue;
        }
        const float t = st(R((double)e.rf(L + 0x20)) - rdt);
        e.w32(L + 0x20, bitsf(t));
        if (!(0.0f >= t) && e.r32(L + 0x14) != 0) { n = e.r32(n + 4); continue; }
        const u32 prev = e.r32(n);
        if (prev) e.w32(prev + 4, e.r32(n + 4));
        else e.w32(m + 0x58, e.r32(n + 4));
        u32 next;
        if (e.r32(n + 4)) { next = e.r32(n + 4); e.w32(next, e.r32(n)); }
        else { next = 0; e.w32(m + 0x5c, e.r32(n)); }
        e.w32(m + 0x54, e.r32(m + 0x54) - 1u);
        if (const u32 o = e.r32(n + 8)) call_v(e, vfn(e, o, 0), o, {1});
        call_v(e, kFree, 0, {n});
        n = next;
        e.w8(m + 0x60, 1);
    }
    // 2. relayout of the subtitle widgets
    if (e.r8(m + 0x60)) {
        n = e.r32(m + 0x58);
        e.w8(m + 0x60, 0);
        float acc = 0.0f;
        while (n) {
            if (e.r32(e.r32(n + 8) + 0x14) != 0) {
                if (e.rf(e.r32(n + 8) + 0x28) > acc) {
                    const u32 cfg = call_i(e, ::game::exe::fn::score::settings, 0, {});      // GlobalConfig_GetSingleton
                    const u32 L2 = e.r32(n + 8);
                    e.w32(L2 + 0x28, bitsf(st(R((double)e.rf(L2 + 0x28)) - R((double)e.rf(cfg + 0x80)))));
                }
                const u32 L3 = e.r32(n + 8);
                if (!(acc >= e.rf(L3 + 0x28))) e.w8(m + 0x60, 1);
                else e.w32(L3 + 0x28, bitsf(acc));
                const u32 sz = call_i(e, ::game::exe::fn::hud::BSP_GuiWidget_GetSize, e.r32(e.r32(n + 8) + 0x14), {});   // GuiWidget_GetSize
                const u32 L4 = e.r32(n + 8);
                acc = st(R((double)e.rf(sz + 4)) + R((double)e.rf(L4 + 0x28)));
                const u32 pos = call_i(e, ::game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, e.r32(L4 + 0x14), {});            // GetLocalPosition
                const u32 y = x87copy(e.r32(L4 + 0x28));
                const u32 x = x87copy(e.r32(pos));
                call_v(e, ::game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, e.r32(e.r32(n + 8) + 0x14), {x, y});            // SetLocalXYAndBounds
            }
            n = e.r32(n + 4);
        }
    }
    // 3. attached voices (+64h list with sentinel +68h: node {next, prev, voice})
    const u32 base = m + 0x64;
    n = e.r32(e.r32(m + 0x68));
    for (;;) {
        if (n == e.r32(base + 4)) break;
        if (n == e.r32(base + 4)) invalid_param(e);
        const u32 next = e.r32(n);
        if (n == e.r32(base + 4)) invalid_param(e);
        const u32 v = e.r32(n + 8);
        if (al_of(e, ::game::exe::fn::sound::AttachedVoice_Update, v, {})) { n = next; continue; }   // AttachedVoice_Update
        if (n == e.r32(base + 4)) invalid_param(e);
        if (n != e.r32(base + 4)) {
            e.w32(e.r32(n + 4), e.r32(n));
            e.w32(e.r32(n) + 4, e.r32(n + 4));
            call_v(e, kFree, 0, {n});
            e.w32(base + 8, e.r32(base + 8) - 1u);
        }
        if (v) {
            const u32 o = v + 0x18;
            e.w32(o, kVtObserverPair);
            if (const u32 c = e.r32(o + 0x14)) e.call(::game::exe::fn::entity::watchEnds, c, nullptr, 0, RET_VOID, o);   // UnregisterPair(ecx, edx)
            call_v(e, ::game::exe::fn::observer::end, o, {});                                                    // CallbackOwner_Destroy
            call_v(e, ::game::exe::fn::sound::BSP_VoiceSlot_Destroy, v, {});                                                    // VoiceSlot_Destroy
            call_v(e, kFree, 0, {v});
        }
        n = next;
    }
    if (e.r32(m + 0x54) == 0 && e.r32(m + 0x6c) == 0 && e.r32(e.r32(::game::exe::var::missionEvents) + 0xe8) == 0) return 0;
    return 1;
}
template <class E> u32 voice_update_5bc640(E& e, u32 m, u32 dt) {
    return pc_mode() == PC53 ? voice_update_impl<double>(e, m, dt) : voice_update_impl<X24>(e, m, dt);
}

// ================================================================== 005BBF10 VoiceManager_UpdateTimedSequence(dt) -> al
// rows +94h (0x34 bytes): +0 widget, +0C timer, +1C ratio, +20h has sequence, +24h sequence (+30h vector of 28-byte
// cues: +0 text, +8 Lua callback, +10h start, +14h duration, +18h flag), +28h next cue, +2Ch start time, +30h slot.
template <class R, class E> u32 voice_timed_sequence_impl(E& e, u32 m, u32 dt) {
    const R rdt = R((double)fbits(dt));
    const u32 mk = e.local_mark();
    if (al_of(e, ::game::exe::fn::input::actionPressed, e.r32(kHostG), {0xe6})) {         // InputAction_WasPressedThisFrame(skip)
        e.w32(m + 0x88, 0);
        e.w32(m + 0x8c, 0);
        const u32 i = e.r32(m + 0x70);
        if ((i32)i >= 0) {
            const u32 slot = m + i * 24u + 8;
            if (call_i(e, kVoiceSlotPoll, slot, {}) != 0) call_v(e, ::game::exe::fn::voice::stop, slot, {});   // VoiceSlot_Stop
        }
    }
    const u32 S1 = e.local(8), S2 = e.local(8), C = e.local(8), T = e.local(8), Sub = e.local(8), U = e.local(8);
    const u32 rect = e.local(8), v3 = e.local(12), rpos = e.local(16), key = e.local(4);
    auto rows = [&]() -> u32 { const u32 b = e.r32(m + 0x94); return b ? sdiv(e.r32(m + 0x98) - b, 52) : 0u; };
    for (u32 i = 0;; ++i) {
        if (!e.r32(m + 0x94) || i >= rows()) break;
        if (!e.r32(m + 0x94) || i >= rows()) invalid_param(e);
        const u32 row = e.r32(m + 0x94) + i * 0x34u;
        if (i != e.r32(m + 0x84)) {
            const u32 w = e.r32(row);
            if (al_of(e, vfn(e, w, 0x38), w, {})) {
                const float t = st(R((double)e.rf(row + 0xc)) - rdt);
                e.w32(row + 0xc, bitsf(t));
                u32 v = bitsf(t);
                if (0.0f > t) v = 0;
                else {
                    const u32 lim = x87copy(e.r32(m + 0x78));
                    if (t > fbits(lim)) v = lim;
                }
                e.w32(row + 0xc, v);
                if (fbits(v) > 0.0f) {
                    e.w32(row + 0x1c, bitsf(st(R((double)fbits(v)) / R((double)e.rf(m + 0x78)))));
                } else {
                    call_i(e, kStrAssign, S1, {::game::exe::var::strings::empty});
                    if (e.r32(S1) != 0 && e.r8(::game::exe::var::data::subtitlesOn) != 0) {
                        for (u32 o : {0x30u, 0x3cu, 0x40u}) { const u32 g = e.r32(m + o); call_v(e, vfn(e, g, 0x34), g, {1}); }
                        call_v(e, ::game::exe::fn::widget::setTextSource, e.r32(m + 0x34), {S1, 1});      // GuiText_SetLocalisedSource
                        call_v(e, ::game::exe::fn::widget::setTextSource, e.r32(m + 0x38), {S1, 1});
                        const float a = st(R((double)e.rf(e.r32(m + 0x34) + 0x114)) / R(960.0));
                        const double h = call_d(e, ::game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, e.r32(m + 0x34), {});   // TextContext_GetNormalizedTextHeight
                        const float hgt = st(R(h + 0.0083333333333333332));   // ST0 (unrounded) + qword const: one rounding, like the exe
                        e.w32(rect, bitsf(st(R((double)a) + R(0.0625))));
                        e.w32(rect + 4, bitsf(hgt));
                        const u32 g3c = e.r32(m + 0x3c);
                        call_v(e, vfn(e, g3c, 0x58), g3c, {rect});
                        const float b = st(R((double)e.rf(e.r32(m + 0x34) + 0x114)) / R(960.0));
                        const float off2 = st(R(dv(R((double)b) * R(0.5)) + 0.029166666666666667));   // qword const not pre-rounded
                        const u32 pos = call_i(e, ::game::exe::fn::widget::place, e.r32(m + 0x3c), {rpos});   // GetResolvedPosition
                        const float p0 = st(R((double)e.rf(pos)) - R((double)off2));
                        const float p1 = st(R((double)e.rf(pos + 4)) - R(0.0));
                        const float p2 = st(R((double)e.rf(pos + 8)) - R(1.0));
                        e.w32(v3, bitsf(p0)); e.w32(v3 + 4, bitsf(p1)); e.w32(v3 + 8, bitsf(p2));
                        call_v(e, ::game::exe::fn::widget::setPlace, e.r32(m + 0x40), {v3});                     // SetResolvedPosition
                    } else {
                        for (u32 o : {0x30u, 0x3cu, 0x40u}) { const u32 g = e.r32(m + o); call_v(e, vfn(e, g, 0x34), g, {0}); }
                        call_v(e, ::game::exe::fn::widget::setText, e.r32(m + 0x34), {::game::exe::var::strings::empty, 1});    // SetLocalisedCString
                        call_v(e, ::game::exe::fn::widget::setText, e.r32(m + 0x38), {::game::exe::var::strings::empty, 1});
                    }
                    str_destroy(e, S1);
                }
            }
            if (i != e.r32(m + 0x84)) continue;
        }
        if (e.r32(m + 0x74) != 0 || e.r8(row + 0x20) == 0) continue;
        const u32 vec = e.r32(row + 0x24) + 0x30;
        auto cues = [&]() -> u32 { const u32 b = e.r32(vec + 4); return b ? sdiv(e.r32(vec + 8) - b, 28) : 0u; };
        auto at = [&](u32 k) { return call_i(e, ::game::exe::fn::weapons::function_5B5DA0, vec, {k}); };
        if (e.r32(row + 0x28) >= cues()) continue;
        const float el = st(R((double)e.rf(kGameTimeG)) - R((double)e.rf(row + 0x2c)));
        bool adv = false;
        if (!feq(e.rf(at(e.r32(row + 0x28)) + 0x14), 0.0f)) {
            const u32 c2 = at(e.r32(row + 0x28));
            if ((double)el > (double)e.rf(c2 + 0x14)) adv = true;
        }
        if (!adv && feq(e.rf(at(e.r32(row + 0x28)) + 0x14), 0.0f)) {
            if (call_i(e, kVoiceSlotPoll, m + e.r32(row + 0x30) * 24u + 8, {}) != 0) {
                const u32 inst = e.r32(m + e.r32(row + 0x30) * 24u + 0xc);
                if (al_of(e, vfn(e, inst, 0xc), inst, {})) adv = true;
            }
        }
        if (adv) {
            call_i(e, kStrAssign, S2, {::game::exe::var::strings::empty});
            call_v(e, ::game::exe::fn::hud::BSP_VoiceManager_SetPanelText, m, {S2, 0});                       // SetPanelText
            str_destroy(e, S2);
            if (e.r32(at(e.r32(row + 0x28)) + 8) != 0) {
                const u32 c5 = at(e.r32(row + 0x28));
                call_v(e, kStrCopyConstruct, C, {c5 + 8});
                call_v(e, kCallNamedTS, e.r32(e.r32(kHostG) + 0x1a08), {0, C, 0, 0, 0xFFFFFFFFu});
                call_v(e, kStrDestroyStorage, C, {});
            }
            e.w32(row + 0x28, e.r32(row + 0x28) + 1);
        }
        if (e.r32(row + 0x28) >= cues()) continue;
        const u32 c6 = at(e.r32(row + 0x28));
        const float start = st(R((double)e.rf(c6 + 0x10)) + R(0.10000000149011612));
        if (!((double)el > (double)start)) continue;
        const u32 c7 = at(e.r32(row + 0x28));
        call_v(e, kStrCopyConstruct, T, {c7});
        const u32 tp = e.r32(T + 4);
        if (tp && e.r32(T) != 0) {
            const u32 n = call_i(e, kStrcspn, 0, {tp, ::game::exe::var::rdata::rdata_CEE73C});
            if (n != e.r32(T) && (i32)n > 0) {
                const u32 sr = call_i(e, kStrSubstring, T, {Sub, 0, n});
                u32 sp = e.r32(sr + 4);
                if (!sp) sp = ::game::exe::var::data::data_E1952E;
                const u32 colour = call_i(e, ::game::exe::fn::other::fn_BF8417, 0, {sp});      // atoi
                call_v(e, kStrDestroyStorage, Sub, {});
                e.w32(key, colour);
                const u32 pal = call_i(e, ::game::exe::fn::other::BSP_PanelPalette_ValueForKey, e.r32(e.r32(kHostG) + 0x21e4) + 0x10, {key});   // PanelPalette_ValueForKey
                e.w32(row + 0x10, e.r32(pal));
                e.w32(row + 0x14, e.r32(pal + 4));
                e.w32(row + 0x18, e.r32(pal + 8));
                e.w32(row + 0x1c, e.r32(pal + 0xc));
                const u32 ur = call_i(e, kStrSubstring, T, {U, n + 1, 0x7FFFFFFF});
                call_v(e, kStrAssignHeader, T, {ur});
                call_v(e, kStrDestroyStorage, U, {});
                if (colour) {
                    const u32 g = e.r32(m + 0x40);
                    call_v(e, vfn(e, g, 0x88), g, {colour, 0, kOne});
                }
            }
        }
        call_v(e, ::game::exe::fn::hud::BSP_VoiceManager_SetPanelText, m, {T, (u32)e.r8(c7 + 0x18)});
        str_destroy(e, T);
    }
    e.local_release(mk);
    e.w32(m + 0x8c, bitsf(st(R((double)e.rf(m + 0x8c)) - rdt)));
    if (al_of(e, ::game::exe::fn::sound::BSP_VoiceManager_PollScheduledPlayback, m, {})) return 1;                    // PollScheduledPlayback
    if (e.rf(m + 0x8c) > 0.0f) return 1;
    e.w32(m + 0x84, 0xFFFFFFFFu);
    const float t = st(R((double)e.rf(m + 0x88)) - rdt);
    e.w32(m + 0x88, bitsf(t));
    if (t > 0.0f) return 1;
    const u32 bl = call_i(e, ::game::exe::fn::other::BSP_PanelSequence_Advance, e.r32(e.r32(kHostG) + 0x21e4), {}) & 0xFF;   // PanelSequence_Advance
    if (bl) call_v(e, kDebugPrintf, 0, {::game::exe::var::text::vanmeg});
    const u32 w = e.r32(m + 0x28);
    call_v(e, vfn(e, w, 0x34), w, {(bitsf(t) & 0xFFFFFF00u) | bl});   // byte store over the float local (exe)
    return bl;
}
template <class E> u32 voice_timed_sequence_5bbf10(E& e, u32 m, u32 dt) {
    return pc_mode() == PC53 ? voice_timed_sequence_impl<double>(e, m, dt) : voice_timed_sequence_impl<X24>(e, m, dt);
}

// ================================================================== 004483F0 PanelSequence_RequestVoice(step*, id, name)
template <class E> void panel_request_voice_4483f0(E& e, u32 /*self*/, u32 step, u32 id, u32 name) {
    const u32 f = x87copy(e.r32(step + 0xc));
    e.w32(step + 0x3c, id);
    const u32 rec = call_i(e, ::game::exe::fn::mission::findVoice, e.r32(e.r32(kHostG) + 0x21dc), {name, 0});   // MessageRecord_ResolveNamed
    call_v(e, ::game::exe::fn::sound::VoicePanel_BeginRecord, e.r32(e.r32(kIfaceG) + 0xa4), {id, rec, f});                   // VoicePanel_BeginRecord
}

// ================================================================== 005B6910 VoicePanel_HidePublishedRow(idx, ...) (ret 0x10)
template <class E> void voice_panel_hide_row_5b6910(E& e, u32 s, u32 idx) {
    const u32 b = e.r32(s + 0x94);
    if (b == 0 || idx >= sdiv(e.r32(s + 0x98) - b, 52)) invalid_param(e);
    const u32 o = e.r32(idx * 0x34u + e.r32(s + 0x94));
    call_v(e, vfn(e, o, 0x34), o, {0});
}

// ================================================================== 005F4FA0 OptionsScreen_RefreshAudioRows
// row i slider = _ftol2(volume * 10.0 + 0.5) (x87 at the caller precision, _ftol2 SSE2 path = cvttsd2si).
template <class R, class E> void options_refresh_audio_impl(E& e, u32 s) {
    const u32 offs[4] = {0xf8, 0x100, 0x108, 0x104};
    for (u32 row = 0; row < 4; ++row) {
        const R x = R((double)fbits(x87copy(e.r32(s + offs[row])))) * R(10.0) + R(0.5);
        const u32 v = ftol2_sse(dv(x));
        const u32 ctl = call_i(e, ::game::exe::fn::other::STL_inst_00a9be00, e.r32(s + 0x88), {row});
        e.call(::game::exe::fn::camera::BSP_ControlBindingScreen_SetSliderRow, ctl, nullptr, 0, RET_VOID, v);           // SetSliderRow(ecx = row ctl, edx = value)
    }
}
template <class E> void options_refresh_audio_5f4fa0(E& e, u32 s) {
    pc_mode() == PC53 ? options_refresh_audio_impl<double>(e, s) : options_refresh_audio_impl<X24>(e, s);
}

// ================================================================== 005F59F0 OptionsScreen_BuildAudioPage
template <class E> void options_build_audio_5f59f0(E& e, u32 s) {
    e.w32(::game::exe::var::data::optionsPage, 2);
    const u32 mk = e.local_mark();
    const u32 S = e.local(8);
    str_literal(e, S, 0x12, ::game::exe::var::text::FE_opt_title_audio);
    call_v(e, ::game::exe::fn::other::BSP_OptionsScreen_BuildSettingsPage, s, {S, ::game::exe::var::data::data_E08AC0, 7, 4, ::game::exe::var::rdata::rdata_CF3808, 0});    // BuildSettingsPage
    str_destroy(e, S);
    call_v(e, ::game::exe::fn::sound::BSP_OptionsScreen_RefreshAudioRows, s, {});                                   // RefreshAudioRows
    e.local_release(mk);
}

// ================================================================== 0065FAA0 SupportManager_PlayCloseSound
template <class E> void support_close_sound_65faa0(E& e, u32 s) {
    const u32 mk = e.local_mark();
    const u32 S = e.local(8), R = e.local(4);
    if (!(e.r8(::game::exe::var::data::data_E19874) & 1)) {
        e.w32(::game::exe::var::data::data_E19874, e.r32(::game::exe::var::data::data_E19874) | 1);
        call_i(e, kStrAssign, S, {::game::exe::var::text::InGameGUI});
        e.w32(::game::exe::var::data::data_E19870, call_i(e, kFindClassByName, e.r32(kSoundSys), {S}));
        str_destroy(e, S);
    }
    str_literal(e, S, 6, ::game::exe::var::text::Normal);
    const u32 sys = e.r32(kSoundSys);
    const u32 smp = e.r32(s + 0x2c);
    const u32 type = call_i(e, kFindTypeByName, sys, {S});
    call_i(e, kCreateTracked, sys, {R, smp, e.r32(::game::exe::var::data::data_E19870), type, 1});
    if (const u32 o = e.r32(R)) { ref_release(e, o); e.w32(R, 0); }
    str_destroy(e, S);
    e.local_release(mk);
}

// ================================================================== 008D5430 Settings_ApplyAudio
template <class E> void settings_apply_audio_8d5430(E& e, u32 s) {
    e.w8(e.r32(kSoundSys) + 0x70, e.r8(s + 0x24));
    call_v(e, kApplyGlobalLevel, e.r32(kSoundSys), {x87copy(e.r32(s + 0x20))});
    const u32 v30 = e.r32(s + 0x30), v28 = e.r32(s + 0x28);
    e.w32(e.r32(kDialogMgrG) + 0x218, v28);
    e.w32(e.r32(kDialogMgrG) + 0x21c, v30);
    if (const u32 st_ = e.r32(::game::exe::var::menus::main)) {
        if (const u32 str = e.r32(st_ + 0x50)) call_v(e, ::game::exe::fn::files::BSP_SoundStream_SetGain, str, {x87copy(e.r32(s + 0x28))});   // SoundStream_SetGain
    }
    call_v(e, ::game::exe::fn::sound::SoundManager_SetClassLevels, e.r32(kSoundSys), {0xFFFF, x87copy(e.r32(s + 0x2c))});   // SetClassLevels
    const u32 mk = e.local_mark();
    const u32 S = e.local(8);
    struct Lv { u32 n, cstr, off; };
    const Lv lv[3] = {{8, ::game::exe::var::text::Warnings, 0x30}, {0xd, ::game::exe::var::text::GUITestSpeech, 0x30}, {8, ::game::exe::var::text::GUIMusic, 0x28}};
    for (const Lv& l : lv) {
        str_literal(e, S, l.n, l.cstr);
        const u32 f = x87copy(e.r32(s + l.off));
        const u32 sys = e.r32(kSoundSys);
        const u32 cls = call_i(e, kFindClassByName, sys, {S});
        call_v(e, ::game::exe::fn::sound::SoundManager_SetClassLevel, sys, {cls, f});                       // SetClassLevel
        str_destroy(e, S);
    }
    e.local_release(mk);
    u32 v = e.r32(s + 0x20);
    const u32 obj = call_i(e, ::game::exe::fn::menu::soundAnswerCall2, 0, {});
    if (0.0f > fbits(v)) v = 0;
    else if (fbits(v) > 1.0f) v = kOne;
    e.w32(obj + 0x10, v);
}

// ================================================================== 0097D650 Warning_ResolveEntitySoundKeys(name*, unit*)
// key = <separator char of name> + relation name; candidate keys = key + unit names (vt+10, vt+28, class table) when
// the local player's level >= 2, + one family suffix; then resolve_message_key(name, copy of +11Ch, sep, keys).
template <class E> void warning_resolve_keys_97d650(E& e, u32 w, u32 nm, u32 unit) {
    const u32 np = e.r32(nm + 4), sep = e.r32(w + 0x120);
    if (np == 0 || e.r32(nm) == 0 || sep == 0) return;
    const u32 n = call_i(e, kStrcspn, 0, {np, sep});
    if (n == e.r32(nm) || n == 0xFFFFFFFFu) return;
    const u32 mk = e.local_mark();
    const u32 P = e.local(8), K = e.local(8), R = e.local(8), T = e.local(8), U = e.local(8), W = e.local(8),
              X = e.local(8), V = e.local(16), Q = e.local(8), O = e.local(0x14);
    call_i(e, kStrSubstring, nm, {P, n, 1});
    e.w32(V + 4, 0); e.w32(V + 8, 0); e.w32(V + 0xc, 0);
    str_zero(e, K);
    call_v(e, kStrResize, K, {e.r32(P), 1});
    if (e.r32(P)) call_i(e, kMemcpy, 0, {e.r32(K + 4), e.r32(P + 4), e.r32(K)});
    const u32 rel = unit ? e.call(::game::exe::fn::side::relation, local_side(e), nullptr, 0, RET_EAX, unit).eax : 3u;   // Recon_RelationIfIdentified
    call_i(e, kStrAssign, R, {e.r32(::game::exe::var::mission::partyNames + rel * 4u)});
    const u32 rl = e.r32(R), rp = e.r32(R + 4);
    if (rl) {
        const u32 kl = e.r32(K);
        call_v(e, kStrResize, K, {rl + kl, 1});
        call_i(e, kMemcpy, 0, {e.r32(K + 4) + kl, rp, rl});
    }
    if (rp) pool_return(e, rp, rl + 1);
    auto level = [&]() -> i32 {
        const u32 b = local_side(e) * 0x34u + unit;
        return (i32)(e.r8(b + 0x1f8) ? e.r32(b + 0x1e8 + 8) : e.r32(b + 0x1e8 + 4));
    };
    auto add = [&](u32 cstr) {
        call_i(e, kStrAssign, T, {cstr});
        const u32 c = call_i(e, kStrConcat, K, {U, T});
        call_v(e, ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, V, {c});                               // CheckedNativeStringVector_Append
        str_destroy(e, U);
        str_destroy(e, T);
    };
    if (level() >= 2) add(call_i(e, vfn(e, unit, 0x10), unit, {}));
    if (level() >= 2) add(call_i(e, vfn(e, unit, 0x28), unit, {}));
    if (level() >= 2) {
        const u32 sub = unit + 0x170;
        add(e.r32(::game::exe::var::ship::categoryNamed + call_i(e, vfn(e, sub, 0), sub, {}) * 4u));
    }
    auto f5c = [&](u32 k) { return al_of(e, vfn(e, unit, 0x5c), unit, {k}); };
    if (f5c(6)) add(::game::exe::var::text::default_ship);
    else if (f5c(0xf)) add(::game::exe::var::text::default_plane);
    else if (f5c(0x18)) add(::game::exe::var::text::default_planesquadron);
    else if (al_of(e, ::game::exe::fn::ocean::ClassIdIsLandFamily, unit, {})) {                        // ClassIdIsLandFamily
        call_i(e, kStrAssign, W, {::game::exe::var::text::default_landobject});
        const u32 c = call_i(e, kStrConcat, K, {X, W});
        call_v(e, ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, V, {c});
        call_v(e, kStrDestroyStorage, X, {});
        call_v(e, kStrDestroyStorage, W, {});
    }
    str_zero(e, Q);
    call_v(e, kStrResize, Q, {e.r32(P), 1});
    if (e.r32(P)) call_i(e, kMemcpy, 0, {e.r32(Q + 4), e.r32(P + 4), e.r32(Q)});
    call_v(e, ::game::exe::fn::sound::function_97BD10, O, {w + 0x11c});
    call_v(e, ::game::exe::fn::sound::resolve_message_key, w, {nm, e.r32(O), e.r32(O + 4), e.r32(O + 8), e.r32(O + 0xc), e.r32(O + 0x10), e.r32(Q),
                              e.r32(Q + 4), V});                     // resolve_message_key (by-value object + string)
    str_destroy(e, K);
    if (const u32 first = e.r32(V + 4)) {
        const u32 a[2] = {V, w};
        e.call(::game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, first, a, 2, RET_VOID, e.r32(V + 8));     // NativeStringRange_Destroy(ecx, edx, ...)
        call_v(e, kFree, 0, {e.r32(V + 4)});
    }
    e.w32(V + 4, 0); e.w32(V + 8, 0); e.w32(V + 0xc, 0);
    str_destroy(e, P);
    e.local_release(mk);
}

// ================================================================== 0097DC80 pick_sound_key(out, list, unit) -> out
// random entry of the string vector, then ResolveEntitySoundKeys(out, unit). Empty list: the exe divides by 0 (#DE);
// the port stops the same way (no normal return).
template <class E> u32 pick_sound_key_97dc80(E& e, u32 w, u32 out, u32 list, u32 unit) {
    const u32 b = e.r32(list + 4);
    const u32 n = b ? (u32)((i32)(e.r32(list + 8) - b) >> 3) : 0u;
    const u32 r = call_i(e, ::game::exe::fn::random::bits, 1, {});                     // RandomThreads_NextU32 (ecx = 1)
    if (n == 0) { e.noreturn_after_call(); return out; }
    const u32 idx = r % n;
    const u32 b2 = e.r32(list + 4);
    if (b2 == 0 || idx >= (u32)((i32)(e.r32(list + 8) - b2) >> 3)) invalid_param(e);
    const u32 src = e.r32(list + 4) + idx * 8u;
    str_zero(e, out);
    if (out != src) {
        call_v(e, kStrResize, out, {e.r32(src), 1});
        if (e.r32(src)) call_i(e, kMemcpy, 0, {e.r32(out + 4), e.r32(src + 4), e.r32(out)});
    }
    call_v(e, ::game::exe::fn::mission::nameOfUnitVoice, w, {out, unit});
    return out;
}

// ================================================================== 00985C50 WarningManager_DispatchMusicOverChannel(name*)
template <class E> void warning_dispatch_music_985c50(E& e, u32 mgr, u32 name) {
    const u32 lk = e.r32(mgr + 0x24);
    if (lk) {
        call_i(e, e.r32(kIatEnterCs), 0, {lk});
        e.w32(lk + 0x18, e.r32(lk + 0x18) + 1);
    }
    e.w8(mgr + 0x104, 0);
    e.w8(mgr + 0x105, 0);
    const u32 mk = e.local_mark();
    const u32 S = e.local(8), V1 = e.local(16), V2 = e.local(16), tmp = e.local(8), slot = e.local(4), Lv = e.local(0x18);
    str_zero(e, S);
    call_v(e, kStrResize, S, {9, 1});
    const u32 sp = e.r32(S + 4), sl = e.r32(S);
    if (sp) call_i(e, kMemcpy, 0, {sp, ::game::exe::var::text::musicOver, sl + 1});
    const u32 ch = call_i(e, ::game::exe::fn::mission::listenersOf, mgr + 0xf8, {S});          // WarningManager_ChannelIndex
    if (sp) pool_return(e, sp, sl + 1);
    if (e.r32(ch + 8) != 0) {
        e.w32(V1 + 4, 0); e.w32(V1 + 8, 0); e.w32(V1 + 0xc, 0);
        const u32 p = call_i(e, kOpNew, 0, {0xc});
        u32 r = 0;
        if (p) {
            call_v(e, kStrCopyConstruct, tmp, {name});
            r = call_i(e, ::game::exe::fn::other::BSP_WarningEventRecord_Construct, p, {e.r32(tmp), e.r32(tmp + 4)});   // WarningEventRecord_Construct(string by value)
        }
        e.w32(slot, r);
        call_v(e, ::game::exe::fn::other::fn_975EA0, V1, {slot});                           // push_back
        e.w32(V2 + 4, 0); e.w32(V2 + 8, 0); e.w32(V2 + 0xc, 0);
        call_v(e, ::game::exe::fn::script::BSP_WarningChannel_Evaluate, mgr, {ch, V1, V2});                     // WarningChannel_Evaluate
        for (u32 i = 0;; ++i) {
            const u32 f = e.r32(V1 + 4);
            if (!f || i >= (u32)((i32)(e.r32(V1 + 8) - f) >> 2)) break;
            if (const u32 o = e.r32(f + i * 4u)) {
                call_v(e, vfn(e, o, 0), o, {1});
                e.w32(f + i * 4u, 0);
            }
        }
        const u32 f2 = e.r32(V2 + 4);
        if (f2 && ((i32)(e.r32(V2 + 8) - f2) >> 3) != 0) {
            const u32 q = call_i(e, kOpNew, 0, {0xc});
            u32 vv = 0;
            if (q) { e.w32(q, 0); e.w32(q + 4, 0); e.w32(q + 8, 0); vv = q; }
            call_v(e, ::game::exe::fn::other::variant_construct_string_00884fc0, Lv, {name});                        // variant(string)
            call_v(e, ::game::exe::fn::luaVariantVector::pushBack, vv, {Lv});                          // LuaVariantVector_PushBack
            call_v(e, ::game::exe::fn::other::variant_destruct_00884af0, Lv, {});                            // variant dtor
            for (u32 i = 0;; ++i) {
                const u32 f = e.r32(V2 + 4);
                if (!f || i >= (u32)((i32)(e.r32(V2 + 8) - f) >> 3)) break;
                call_v(e, kCallNamedTS, e.r32(e.r32(kHostG) + 0x1a08), {0, f + i * 8u, vv, 0, 0xFFFFFFFFu});
            }
            if (vv) {
                call_v(e, ::game::exe::fn::script::BSP_LuaVariantVector_Resize, vv, {0});                       // LuaVariantVector_Resize(0)
                call_v(e, kFree2, 0, {e.r32(vv)});
                call_v(e, kFree, 0, {vv});
            }
            e.w8(mgr + 0x105, 1);
        }
        if (const u32 c = e.r32(V2 + 4)) {
            const u32 last = e.r32(V2 + 8);
            for (u32 it = c; it != last; it += 8) {
                if (const u32 q2 = e.r32(it + 4)) pool_return(e, q2, e.r32(it) + 1);
            }
            call_v(e, kFree, 0, {e.r32(V2 + 4)});
        }
        e.w32(V2 + 4, 0); e.w32(V2 + 8, 0); e.w32(V2 + 0xc, 0);
        if (const u32 f1 = e.r32(V1 + 4)) call_v(e, kFree, 0, {f1});
    }
    e.local_release(mk);
    if (lk) {
        e.w32(lk + 0x18, e.r32(lk + 0x18) - 1u);
        call_i(e, e.r32(kIatLeaveCs), 0, {lk});
    }
}

}  // namespace aup
