// mr_rules4_msg.h - mission_rules port, turn 4 part "msg" (port_mission_rules_1211 luot 4, 11/12/2026). CHUA THU trong game.
// MessageManager load-time parser and the MessageRecord helpers, translated from the capstone listings
// asm/00704590_*.asm, asm/00703ff0_*.asm, asm/00705e00_*.asm (bsp_vanilla.exe == bsp_hybrid.exe bytes).
// Same rules as mr_rules.h..3.h: template<class E>, children stay in the exe (e.call in exe order with exe arguments),
// x87 -> template R (PC24 float / PC53 double) chosen from pc_mode(). Exe SEH frames are not rebuilt.
//
// Property reader (arg 1 of 704590, vtable +4 BeginGroup(key), +8 EndGroup(), +C ReadWithDefault(key, dst, default),
// +10 Read(key, dst), +14 HasKey(key) -> al): every key / dst / default is an 8-byte descriptor {kind, value} passed BY
// VALUE (kind 0 = char* / NativeString*, 1 = int, 2 = int*, 3 = bool*/bool), callee pops.
// MessageRecord: +0 text, +8 int (-1 = no voice), +C voice file (NativeString), +14 byte "needs streamed dialog",
// +18 streamed dialog file, +20 SoundSampleReference[4], +30 vector<TimedKey 1Ch> (subtitles).
#pragma once
#include "mr_rules.h"

namespace mr {

// ------------------------------------------------------------------ exe addresses (strings read with capstone/PE)
constexpr u32 MSG_S_EMPTY = ::game::exe::var::strings::empty;      // ""
constexpr u32 MSG_S_TEXT = ::game::exe::var::text::text;       // "text"
constexpr u32 MSG_S_SUBTITLES = ::game::exe::var::text::subtitles;  // "subtitles"
constexpr u32 MSG_S_VOICE = ::game::exe::var::text::voice;      // "voice"
constexpr u32 MSG_S_TUTORIALS = ::game::exe::var::text::tutorials;  // "tutorials"
constexpr u32 MSG_S_SLASH = ::game::exe::var::rdata::rdata_CE7898;      // "/"
constexpr u32 MSG_S_ACTOR = ::game::exe::var::text::actor;      // "actor"
constexpr u32 MSG_S_LANGUAGE = ::game::exe::var::text::LANGUAGE;   // "LANGUAGE"
constexpr u32 MSG_S_FSB = ::game::exe::var::text::fsb;        // ".fsb"
constexpr u32 MSG_S_STREAMED = ::game::exe::var::text::sound_messages_streamed_dialogs;   // "sound/messages/streamed_dialogs/"
constexpr u32 MSG_S_D358 = ::game::exe::var::rdata::rdata_CFD358;       // ResolveNamed suffix
constexpr u32 MSG_S_D354 = ::game::exe::var::rdata::rdata_CFD354;       // ResolveNamed prefix
constexpr u32 MSG_VOICE_DIRS = ::game::exe::var::data::data_E08FCC;   // const char*[4] "sound/messages/LANGUAGE/..."
constexpr u32 MSG_FILESYS = ::game::exe::var::mission::fileSystem;     // file system* (vt+8 VoiceFileExists(NativeString*), vt+C StreamExists)
constexpr u32 MSG_SOUNDCACHE = ::game::exe::var::data::soundSamples;   // SoundSampleCache*
constexpr u32 MSG_SETTINGS = ::game::exe::var::settingsObject;     // GameSettings (ecx of 8D57A0)
constexpr u32 MSG_IAT_INC = ::game::exe::var::imports::interlockedIncrement;      // [IAT] InterlockedIncrement (stdcall)
constexpr u32 MSG_IAT_DEC = ::game::exe::var::imports::interlockedDecrement;      // [IAT] InterlockedDecrement (stdcall)
constexpr u32 MSG_ASSIGN = ::game::exe::fn::other::BSP_NativeString_Assign;       // NativeString_Assign(const char*) (ctor of an uninitialised local), ret 4
constexpr u32 MSG_SUBSTR = ::game::exe::fn::other::BSP_NativeString_Substring;       // NativeString_Substring(out, pos, n) -> out, ret 0Ch
constexpr u32 MSG_CONCAT = ::game::exe::fn::other::BSP_NativeString_Concat;       // NativeString_Concat(out, rhs) -> out = this + rhs, ret 8
constexpr u32 MSG_REPLACE = ::game::exe::fn::other::BSP_String_ReplaceSubstrings;      // String_ReplaceSubstrings(what, with, max), ret 0Ch
constexpr u32 MSG_LANGNAME = ::game::exe::fn::sound::BSP_GameSettings_GetVoiceLanguageName;     // GameSettings_GetVoiceLanguageName() -> char*
constexpr u32 MSG_ACQUIRE = ::game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName;      // SoundSampleCache_AcquireByName(out ref, NativeString*) -> out, ret 8
constexpr u32 MSG_SNDREF_ASSIGN = ::game::exe::fn::sound::BSP_SoundSampleReference_Assign;  // SoundSampleReference_Assign(const ref*), ret 4
constexpr u32 MSG_KEYS_RESIZE = ::game::exe::fn::mission::MessageTimedKeys_Resize;  // MessageTimedKeys_Resize(n, TimedKey by value 1Ch), ret 20h
constexpr u32 MSG_STRSTR = ::game::exe::fn::other::strstr;       // strstr (cdecl)
constexpr u32 MSG_STRICMP = ::game::exe::fn::other::stricmp;      // _stricmp (cdecl)
constexpr u32 MSG_EH_VEC_CTOR = ::game::exe::fn::other::fn_BF7CD1;  // `eh vector constructor iterator' (stdcall, ret 14h)

// NativeString dtor with the exe's cached ptr / len: pool->ReturnBlock(ptr, len + 1, 1)
template <class E>
inline void msg_free(E& e, u32 p, u32 len) {
    if (p) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {p, len + 1, 1});
    }
}
template <class E>
inline void msg_str_free(E& e, u32 s) { msg_free(e, e.r32(s + 4), e.r32(s)); }
// local NativeString {0, 0} then Resize(n, 1) -> {len, ptr} read right after (the exe caches them in registers)
template <class E>
inline void msg_str_new(E& e, u32 s, u32 n) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    call_v(e, G_STR_RESIZE, s, {n, 1});
}
// refcounted sound sample: InterlockedDecrement(o + 4) == 0 -> o->vt0() (no args)
template <class E>
inline void msg_ref_release(E& e, u32 o) {
    if (call_i(e, e.r32(MSG_IAT_DEC), 0, {o + 4}) == 0) call_v(e, vfn(e, o, 0), o, {});
}
template <class E>
inline u32 msg_vcall(E& e, u32 rd, u32 off, std::initializer_list<u32> a) {
    return e.call(vfn(e, rd, off), rd, a.begin(), (int)a.size(), RET_EAX).eax;
}
// dst += src (len sl, ptr sp): Resize(dst, len + sl, 1), memcpy(dst.ptr + oldlen, sp, sl)
template <class E>
inline void msg_append(E& e, u32 dst, u32 sp, u32 sl) {
    const u32 k0 = e.r32(dst);
    call_v(e, G_STR_RESIZE, dst, {sl + k0, 1});
    call_v(e, G_MEMCPY, 0, {e.r32(dst + 4) + k0, sp, sl});
}
// *dst = *src (NativeString::operator=): Resize(dst, src.len, 1); if src.len: memcpy(dst.ptr, src.ptr, dst.len)
template <class E>
inline void msg_str_copy(E& e, u32 dst, u32 src) {
    call_v(e, G_STR_RESIZE, dst, {e.r32(src), 1});
    if (e.r32(src) != 0) call_v(e, G_MEMCPY, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
}

// 00704590 MessageManager_ReadMessageRecord(PropertyReader* rd, const bool* voice_dirs) ret 8, ecx = MessageRecord.
// text / subtitles (TimedKeys 1-based groups: +0 text, +10 start, +14 end, +8 actor, +18 flag) / voice; empty voice ->
// +8 = -1. A voice under "tutorials" gets "/<language>" inserted after "tutorials" + 9 chars. Then for each enabled
// voice dir i (E08FCC[i], LANGUAGE -> language name): "<dir>[/]<voice>.fsb" exists -> slot i acquired and +14 cleared;
// else "<dir><voice>.fsb" (no slash) the same through 4E7BB0. Still +14 and +18 empty: streamed dialog
// "sound/messages/streamed_dialogs/<voice>.fsb" if vt+C exists.
// Exe frame (E = esp after push ebx/esi/edi): +13 voice non-empty, +14 &voice, +18 self, +1C slot ptr, +20 i,
// +24 / +28 acquired refs, +28..+84 NativeString temporaries (see comments), +58 actor H.
template <class E>
void msg_read_record_704590(E& e, u32 s, u32 rd, u32 flags) {
    const u32 mk = e.local_mark();
    const u32 lA = e.local(8), lB = e.local(8), lC = e.local(8), lD = e.local(8), lE = e.local(8), lF = e.local(8),
              lG = e.local(8), lH = e.local(8), lJ = e.local(8), lK = e.local(8), lL = e.local(8), lM = e.local(8),
              lN = e.local(8), lP = e.local(8), lQ = e.local(8), lU = e.local(8), lR = e.local(8), lR2 = e.local(8),
              lW = e.local(8), lX = e.local(8), lY = e.local(8), lZ = e.local(8), lT = e.local(8);
    const u32 str = s + 0xC;   // voice file name (E+14)
    msg_vcall(e, rd, 0xC, {0, MSG_S_TEXT, 0, s, 0, MSG_S_EMPTY});
    if ((msg_vcall(e, rd, 0x14, {0, MSG_S_SUBTITLES}) & 0xFF) != 0) {
        msg_vcall(e, rd, 4, {0, MSG_S_SUBTITLES});
        for (u32 i = 1;; ++i) {
            if ((msg_vcall(e, rd, 0x14, {1, i}) & 0xFF) == 0) break;
            const u32 vec = s + 0x30;
            // TimedKey by value: 16 zero bytes, the last 12 are not written by the exe = what the previous call left in
            // those stack slots: return address 0070466B of the HasKey call and its descriptor {1, i}.
            const u32 rz[8] = {i, 0, 0, 0, 0, 0x70466Bu, 1, i};
            e.call(MSG_KEYS_RESIZE, vec, rz, 8, RET_VOID);
            const u32 last = e.r32(vec + 8);
            if (e.r32(vec + 4) > last) invalid_param(e);          // checked iterator end()
            const u32 c1 = last - 0x1C;
            if (c1 > e.r32(vec + 8) || c1 < e.r32(vec + 4)) invalid_param(e);   // --end()
            const u32 el = last - 0x1C;
            if (el >= e.r32(vec + 8)) invalid_param(e);           // deref
            msg_vcall(e, rd, 4, {1, i});
            msg_vcall(e, rd, 0x10, {1, 1, 0, el});
            msg_vcall(e, rd, 0x10, {1, 2, 2, el + 0x10});
            msg_vcall(e, rd, 0x10, {1, 3, 2, el + 0x14});
            msg_vcall(e, rd, 0xC, {1, 4, 0, el + 8, 0, MSG_S_EMPTY});
            // default {3, false}: the exe writes only the low byte, the upper 3 come from the previous call's
            // descriptor in that slot (00CE3A0C) -> 00CE3A00
            msg_vcall(e, rd, 0xC, {1, 5, 3, el + 0x18, 3, ::game::exe::var::rdata::rdata_CE3A00});
            msg_vcall(e, rd, 8, {});
        }
        msg_vcall(e, rd, 8, {});
    }
    msg_vcall(e, rd, 0xC, {0, MSG_S_VOICE, 0, str, 0, MSG_S_EMPTY});
    // voice != "" (T = NativeString(""), E+38)
    msg_str_new(e, lT, 0);
    const u32 tp = e.r32(lT + 4);
    if (tp) call_v(e, G_MEMCPY, 0, {tp, MSG_S_EMPTY, e.r32(lT) + 1});
    u32 cmpv;
    if (e.r32(str) == 0) cmpv = e.r32(lT) != 0 ? 0xFFFFFFFFu : 0u;
    else if (e.r32(lT) == 0) cmpv = 1;
    else cmpv = call_i(e, MSG_STRICMP, 0, {e.r32(str + 4), tp});
    if (tp) msg_free(e, tp, e.r32(lT));
    if (cmpv == 0) {
        e.w32(s + 8, 0xFFFFFFFFu);
        e.local_release(mk);
        return;
    }
    const u32 vp = e.r32(str + 4);
    if (vp) {
        const u32 hit = call_i(e, MSG_STRSTR, 0, {vp, MSG_S_TUTORIALS});
        if (hit) {
            u32 off = hit - e.r32(str + 4);
            if (off != 0xFFFFFFFFu) {
                off += 9;
                const u32 lang = call_i(e, MSG_LANGNAME, MSG_SETTINGS, {});
                call_v(e, MSG_ASSIGN, lA, {lang});                         // E+48
                call_v(e, MSG_ASSIGN, lB, {MSG_S_SLASH});                  // E+50
                const u32 c = call_i(e, MSG_SUBSTR, str, {lC, off, 0x7FFFFFFF});   // E+28 tail
                const u32 d = call_i(e, MSG_SUBSTR, str, {lD, 0, off});           // E+30 head
                const u32 x1 = call_i(e, MSG_CONCAT, d, {lE, lB});        // E+38
                const u32 x2 = call_i(e, MSG_CONCAT, x1, {lF, lA});       // E+60
                const u32 g = call_i(e, MSG_CONCAT, x2, {lG, c});         // E+68
                if (str != g) msg_str_copy(e, str, g);
                msg_str_free(e, lG);
                msg_str_free(e, lF);
                msg_str_free(e, lE);
                msg_str_free(e, lD);
                msg_str_free(e, lC);
                msg_str_free(e, lB);
                msg_str_free(e, lA);
            }
        }
    }
    e.w32(lH, 0);   // actor (E+58)
    e.w32(lH + 4, 0);
    msg_vcall(e, rd, 0xC, {0, MSG_S_ACTOR, 0, lH, 0, MSG_S_EMPTY});
    e.w32(s + 8, 0);
    e.w8(s + 0x14, 1);
    for (u32 i = 0; i < 4; ++i) {
        const u32 p = s + 0x20 + 4 * i;
        const u32 o = e.r32(p);
        if (o) {
            msg_ref_release(e, o);
            e.w32(p, 0);
        }
        e.w32(p, 0);
        if (e.r8(flags + i) == 0) continue;
        const u32 dir = e.r32(MSG_VOICE_DIRS + 4 * i);
        if (dir == 0) continue;
        call_v(e, MSG_ASSIGN, lA, {dir});                              // E+48 dir
        const u32 lang = call_i(e, MSG_LANGNAME, MSG_SETTINGS, {});
        call_v(e, MSG_ASSIGN, lF, {lang});                             // E+60
        msg_str_new(e, lJ, 8);                                         // E+50 "LANGUAGE"
        const u32 jp = e.r32(lJ + 4), jl = e.r32(lJ);
        if (jp) call_v(e, G_MEMCPY, 0, {jp, MSG_S_LANGUAGE, jl + 1});
        call_v(e, MSG_REPLACE, lA, {lJ, lF, 0x7FFFFFFF});
        msg_free(e, jp, jl);
        msg_str_free(e, lF);
        call_v(e, MSG_CONCAT, lA, {lK, lH});                          // K (E+30) = dir + actor
        if (e.r8(e.r32(lK + 4) + e.r32(lK) - 1) != 0x2F) {
            call_v(e, MSG_ASSIGN, lL, {MSG_S_SLASH});                  // E+70
            const u32 ll = e.r32(lL), lp = e.r32(lL + 4);
            if (ll != 0) msg_append(e, lK, lp, ll);
            msg_free(e, lp, ll);
        }
        msg_str_new(e, lM, 4);                                         // E+40 ".fsb"
        u32 mp = e.r32(lM + 4);
        if (mp) call_v(e, G_MEMCPY, 0, {mp, MSG_S_FSB, e.r32(lM) + 1});
        const u32 nres = call_i(e, MSG_CONCAT, str, {lN, lM});        // E+78 = voice + ".fsb"
        const u32 nl = e.r32(nres);
        if (nl) {
            msg_append(e, lK, e.r32(nres + 4), nl);
            mp = e.r32(lM + 4);
        }
        msg_str_free(e, lN);
        msg_free(e, mp, e.r32(lM));
        const u32 fs = e.r32(MSG_FILESYS);
        const bool found = (call_i(e, vfn(e, fs, 8), fs, {lK}) & 0xFF) != 0;
        u32 al = e.r32(lA);
        if (found) {
            const u32 res = call_i(e, MSG_ACQUIRE, e.r32(MSG_SOUNDCACHE), {lR, lK});   // E+24
            const u32 v = e.r32(res);
            const u32 old = e.r32(p);
            if (old != v) {
                e.w32(p, v);
                if (v) call_v(e, e.r32(MSG_IAT_INC), 0, {v + 4});
                if (old) msg_ref_release(e, old);
            }
            const u32 r = e.r32(lR);
            if (r) {
                msg_ref_release(e, r);
                e.w32(lR, 0);
            }
            e.w8(s + 0x14, 0);
        } else {
            msg_str_new(e, lP, al);                                    // E+38 = dir (no slash)
            if (al) call_v(e, G_MEMCPY, 0, {e.r32(lP + 4), e.r32(lA + 4), e.r32(lP)});
            call_v(e, MSG_ASSIGN, lQ, {MSG_S_FSB});                    // E+68
            const u32 ures = call_i(e, MSG_CONCAT, str, {lU, lQ});    // E+80
            const u32 ul = e.r32(ures);
            if (ul) {
                msg_append(e, lP, e.r32(ures + 4), ul);
                al = e.r32(lA);
            }
            msg_str_free(e, lU);
            msg_str_free(e, lQ);
            const u32 fs2 = e.r32(MSG_FILESYS);
            if ((call_i(e, vfn(e, fs2, 8), fs2, {lP}) & 0xFF) != 0) {
                const u32 res = call_i(e, MSG_ACQUIRE, e.r32(MSG_SOUNDCACHE), {lR2, lP});   // E+28
                call_v(e, MSG_SNDREF_ASSIGN, p, {res});
                const u32 r = e.r32(lR2);
                if (r) {
                    msg_ref_release(e, r);
                    e.w32(lR2, 0);
                }
                e.w8(s + 0x14, 0);
            }
            msg_str_free(e, lP);
        }
        msg_str_free(e, lK);
        msg_free(e, e.r32(lA + 4), al);
    }
    if (e.r8(s + 0x14) != 0) {
        const u32 V = s + 0x18;
        const u32 sp = e.r32(V + 4);
        if (sp == 0 || call_i(e, MSG_STRICMP, 0, {sp, MSG_S_EMPTY}) == 0) {
            msg_str_new(e, lW, 4);                                     // E+48 ".fsb"
            const u32 wp = e.r32(lW + 4);
            if (wp) call_v(e, G_MEMCPY, 0, {wp, MSG_S_FSB, e.r32(lW) + 1});
            msg_str_new(e, lX, 0x20);                                  // E+50 streamed dir
            const u32 xp = e.r32(lX + 4), xl = e.r32(lX);
            if (xp) call_v(e, G_MEMCPY, 0, {xp, MSG_S_STREAMED, xl + 1});
            const u32 y = call_i(e, MSG_CONCAT, lX, {lY, str});       // E+80
            call_v(e, MSG_CONCAT, y, {lZ, lW});                       // E+40
            msg_str_free(e, lY);
            msg_free(e, xp, xl);
            msg_free(e, wp, e.r32(lW));
            const u32 fs = e.r32(MSG_FILESYS);
            if ((call_i(e, vfn(e, fs, 0xC), fs, {lZ}) & 0xFF) != 0 && V != lZ) msg_str_copy(e, V, lZ);
            msg_str_free(e, lZ);
        }
    }
    msg_str_free(e, lH);
    e.local_release(mk);
}

// 00703FF0 MessageRecord_Construct() -> eax = self (no args, ret)
template <class E>
u32 msg_record_ctor_703ff0(E& e, u32 s) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    e.w32(s + 0x18, 0);
    e.w32(s + 0x1C, 0);
    call_v(e, MSG_EH_VEC_CTOR, s, {s + 0x20, 4, 4, ::game::exe::fn::other::BSP_PointerSlot_ConstructNull_004ba0d0, ::game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810});   // SoundSampleReference[4] ctor / dtor
    e.w32(s + 0x34, 0);
    e.w32(s + 0x38, 0);
    e.w32(s + 0x3C, 0);
    return s;
}

// 00705E00 MessageRecord_ResolveNamed(NativeString* name, unused) ret 8, ecx = MessageManager (+4 map name -> record).
// Found -> &node->value (node + 14h). Else a new record (705C50 LookupOrInsert): name copied, +8 = -1, one subtitle key
// (TimedKey 0: text = D354 + name + D358, start 0.0, end = len(text) * voice+7C + voice+80 (x87), flag 1).
template <class R, class E>
u32 msg_resolve_named_705e00_t(E& e, u32 s, u32 name) {
    const u32 mk = e.local_mark();
    const u32 it = e.local(8), lA = e.local(8), lB = e.local(8), lC = e.local(8), lD = e.local(8);
    const u32 map = s + 4;
    call_v(e, ::game::exe::fn::menu::MessageRecordMap_Find, map, {it, name});   // MessageRecordMap_Find(out iterator {cont, node}, key)
    const u32 cont = e.r32(it);
    const u32 head = e.r32(map + 4);
    if (cont == 0 || cont != map) invalid_param(e);
    if (e.r32(it + 4) != head) {
        if (cont == 0) invalid_param(e);
        if (e.r32(it + 4) == e.r32(cont + 4)) invalid_param(e);
        const u32 r = e.r32(it + 4) + 0x14;
        e.local_release(mk);
        return r;
    }
    const u32 rec = call_i(e, ::game::exe::fn::scene::MessageRecordMap_LookupOrInsert, map, {name});   // MessageRecordMap_LookupOrInsert
    // TimedKey by value: 16 zero bytes + 12 bytes the exe never writes = the stack slots of the previous call
    u32 z4 = 0xFFFFFFFFu, z5 = 0x705E56u, z6 = name;   // rec == name: 705C50's push -1 / return address / name
    if (rec != name) {
        const u32 nl = e.r32(name);
        call_v(e, G_STR_RESIZE, rec, {nl, 1});
        z4 = ::game::exe::fn::other::fn_705E69;   // Resize: return address, n, 1
        z5 = nl;
        z6 = 1;
        if (e.r32(name) != 0) {
            const u32 n = e.r32(rec), src = e.r32(name + 4), dst = e.r32(rec + 4);
            call_v(e, G_MEMCPY, 0, {dst, src, n});
            z4 = dst;
            z5 = src;
            z6 = n;
        }
    }
    e.w32(rec + 8, 0xFFFFFFFFu);
    const u32 vec = rec + 0x30;
    const u32 rz[8] = {1, 0, 0, 0, 0, z4, z5, z6};
    e.call(MSG_KEYS_RESIZE, vec, rz, 8, RET_VOID);
    const u32 first = e.r32(vec + 4);
    const u32 l0 = e.r32(vec + 8);
    if (first > l0) {
        invalid_param(e);
        if (!(first < e.r32(vec + 8))) invalid_param(e);
    } else if (first == l0) {
        invalid_param(e);
    }
    call_v(e, MSG_ASSIGN, lA, {MSG_S_D358});
    const u32 b = call_i(e, MSG_ASSIGN, lB, {MSG_S_D354});
    const u32 c = call_i(e, MSG_CONCAT, b, {lC, name});
    const u32 d = call_i(e, MSG_CONCAT, c, {lD, lA});
    if (first != d) msg_str_copy(e, first, d);
    msg_str_free(e, lD);
    msg_str_free(e, lC);
    msg_str_free(e, lB);
    msg_str_free(e, lA);
    const u32 len = e.r32(first);
    e.w8(first + 0x18, 1);
    e.w32(first + 0x10, 0);
    const u32 vo = e.r32(e.r32(G_APP) + 0xA4);
    const double a = (double)e.rf(vo + 0x7C);
    double l = (double)(i32)e.r32(first);      // FILD dword (exact)
    if ((i32)len < 0) l = xadd<R>(l, 4294967296.0);
    double v = xmul<R>(a, l);
    v = xadd<R>(v, (double)e.rf(vo + 0x80));
    e.wf(first + 0x14, (float)v);
    e.local_release(mk);
    return rec;
}
template <class E>
u32 msg_resolve_named_705e00(E& e, u32 s, u32 name) {
    if (pc_mode() == PC53) return msg_resolve_named_705e00_t<double>(e, s, name);
    return msg_resolve_named_705e00_t<float>(e, s, name);
}

}  // namespace mr
