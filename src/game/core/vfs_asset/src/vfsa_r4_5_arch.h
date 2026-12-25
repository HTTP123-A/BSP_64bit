// vfsa_r4_5_arch.h - vfs/asset port, round 4 worker 5 (tag arch): archive load/save + stream constructors
// (port_vfs_asset_1211 luot 4, claude3, 11/12/2026). CHUA THU trong game.
// Read with capstone from bsp_vanilla.exe (== bsp_hybrid.exe for every function here). Same rules as rounds 1-3:
// every exe child stays in the exe (Env::call), same order and arguments; exe stack locals handed to children are
// Env locals. Archive interface (ar = object with vtable): vt[4](tag, key) begin, vt[8]() end, vt[0Ch](...) write,
// vt[10h]({0, name}, {type, ptr}) read, vt[14h](tag, key) -> AL "has", vt[18h](arr) read id array. Every 8-byte
// {type, value} pair is passed BY VALUE (2 dwords, callee pops).
// "slot" parameters = address of the exe's by-value stack argument (entry: &a0), used by the exe as scratch for a
// read (tag 1 / tag 4 into the ARG SLOT, as 9C2D00 luot 3). The port writes ar into it first (no-op in the game:
// the slot already holds ar; harness: the C++ slot is a LOCALS address).
// Byte values passed as {3, byte} (96D3E0, 95BB10): the exe writes only the low byte of the pushed dword (upper 3
// bytes = stack garbage); the port passes the byte zero-extended (harness compares the low byte, cases_r4_5_arch.py).
#pragma once
#include "vfsa_r3.h"

namespace vfsa {
namespace w5 {

template <class E>
inline u32 ar_vt(E& e, u32 ar, u32 off, std::initializer_list<u32> a) {
    return call_i(e, vfn(e, ar, off), ar, a);
}
template <class E>
inline u32 call_edx(E& e, u32 target, u32 ecx, u32 edx) {
    const u32 none[1] = {0};
    return e.call(target, ecx, none, 0, RET_EAX, edx).eax;
}
template <class E>
inline u32 cstrlen(E& e, u32 p) {
    u32 n = 0;
    while (e.r8(p + n)) ++n;
    return n;
}

// ------------------------------------------------------------------ 005BAF30 VoiceLine_ConstructFromArchive(ar) ret 4
// vt = CF0ED4, +8/+0Ch/+10h = 0; ar->vt[10h]({0, CF0DF8}, {4, &v}) -> [+2Ch] = v; str = {}; ar->vt[10h]({0, CF1010},
// {0, &str}); CreateSubtitleWidgets(this, &str); [+18h] = -1; free str; EAX = this.
template <class E>
u32 voiceline_ctor_5baf30(E& e, u32 s, u32 ar) {
    e.w32(s, ::game::exe::var::rdata::rdata_CF0ED4);
    e.w32(s + 8, 0);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    const u32 m = e.local_mark();
    const u32 v = e.local(4), str = e.local(8);
    e.w32(v, v);   // exe: the slot holds a stack address (ESP) before the read
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::shortcut, 4, v});
    e.w32(s + 0x2C, e.r32(v));
    e.w32(str, 0);
    e.w32(str + 4, 0);
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::text, 0, str});
    call_v(e, ::game::exe::fn::hud::BSP_VoiceLine_CreateSubtitleWidgets, s, {str});
    e.w32(s + 0x18, 0xFFFFFFFFu);
    str_free(e, str);
    e.local_release(m);
    return s;
}

// ------------------------------------------------------------------ 009AFFF0 BotApproachLand_ConstructFromStream
// (a0, ar) ret 8. x87: [+5Ch] = [[+8]+18Ch] * 0.75 (double constant CEC9D8, R = float PC24 / double PC53);
// Random_UniformFloatRange(0, 1) (ECX = 1 as the exe) -> fchs -> [+B0h]. Target read into the a0 ARG SLOT (tag 4);
// AirOps_GetBlock(ECX target, DL = 0; EDX upper bytes are garbage in the exe). ArchiveReaderRef by value: Open into
// a local, then its 3 dwords are pushed to TimeFreqPair_Read (callee destroys its copy, the local is not destroyed:
// exactly one destroy as in the exe, where the ref is built in place in the callee's arg area).
template <class R, class E>
u32 botapproach_land_ctor_9afff0(E& e, u32 s, u32 a0, u32 ar, u32 slot) {
    const u32 t = call_i(e, ::game::exe::fn::settings::tuning, s, {});
    call_v(e, ::game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, s, {a0, x87copy(e.r32(t + 0x52C))});
    e.w32(s, ::game::exe::var::rdata::rdata_D1FDB8);
    e.w8(s + 0x44, 0);
    e.w32(s + 0x4C, 0x3F800000);
    e.w32(s + 0x48, 0x3F800000);
    e.w32(s + 0x50, 1);
    const float x = e.rf(e.r32(s + 8) + 0x18C);
    e.w32(s + 0x64, ::game::exe::floatBits(1e+01f));
    e.wf(s + 0x5C, st<R>((R)x * (R)0.75));
    e.w32(s + 0xA4, 0);
    e.w32(s + 0xAC, 0x3F800000);
    const double r = call_d(e, ::game::exe::fn::random::between, 1, {0, 0x3F800000});
    e.wf(s + 0xB0, (float)(-r));
    e.w32(slot, slot);   // exe: ESP written into the a0 slot before the read
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::airBaseEntity, 4, slot});
    const u32 tgt = e.r32(slot);
    e.w32(s + 0x30, tgt);
    const u32 blk = call_edx(e, ::game::exe::fn::planes::airBaseOf, tgt, 0);
    e.w32(s + 0x2C, blk);
    e.w32(s + 0x34, call_i(e, ::game::exe::fn::planes::joinLanding, blk, {e.r32(a0 + 0x9D4)}));
    const u32 m = e.local_mark();
    const u32 ref = e.local(12);
    call_i(e, ::game::exe::fn::files::BSP_ArchiveReaderRef_Open, ar, {ref, 0, ::game::exe::var::text::updateLandQueueTimer});
    call_v(e, ::game::exe::fn::other::BSP_TimeFreqPair_Read, s + 0xAC, {e.r32(ref), e.r32(ref + 4), e.r32(ref + 8)});
    e.local_release(m);
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::approachAngle, 2, s + 0x54});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::approachPitch, 2, s + 0x58});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::standbyheightadd, 2, s + 0x60});
    u32 p = e.r32(s + 0x30);
    if (!e.r8(p + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, p, {});
    e.w32(s + 0x38, x87copy(e.r32(p + 0xFC)));
    e.w32(s + 0x3C, x87copy(e.r32(p + 0x100)));
    e.w32(s + 0x40, x87copy(e.r32(p + 0x104)));
    p = e.r32(s + 4);
    if (!e.r8(p + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, p, {});
    e.w32(s + 0x3C, x87copy(e.r32(p + 0x100)));
    call_v(e, ::game::exe::fn::other::BSP_BotApproachLand_Geometry, s, {0});
    return s;
}

// ------------------------------------------------------------------ 008D9F20 SceneTokenizer_ConstructFromStream
// (stream, suffix) ret 8. Clears the tokenizer, name = Resize(12, 0) + memcpy("unknown file"), keeps a ref on the
// stream (InterlockedIncrement [st+4]), reads the whole stream into new[size] (vt[30h] size, vt[24h] read), then
// [+818h] = [E0C944] (suffix 0) or new(strlen(base) + strlen(suffix) + 2) = base + suffix (strcpy/strcat inline in
// the exe, byte copies here). EAX = this.
template <class E>
u32 scene_tokenizer_ctor_8d9f20(E& e, u32 s, u32 stm, u32 suffix) {
    const u32 str = s + 0x820;
    e.w32(s, ::game::exe::var::text::sceneTokenizerTable);
    e.w32(str, 0);
    e.w32(str + 4, 0);
    e.w32(s + 0x81C, 0);
    crt_memset(e, s + 5, 0, 0x400);
    crt_memset(e, s + 0x405, 0, 0x400);
    e.w8(s + 0x805, 0);
    e.w8(s + 0x80A, 0);
    e.w8(s + 0x809, 0);
    e.w8(s + 0x808, 0);
    e.w32(s + 0x814, 0);
    e.w32(s + 0x810, 0);
    e.w32(s + 0x80C, 0);
    e.w32(s + 0x818, 0);
    e.w8(s + 0x807, 0);
    e.w8(s + 0x806, 0);
    call_v(e, kStrResize, str, {0xC, 0});
    const u32 p = e.r32(str + 4);
    if (p) crt_memcpy(e, p, ::game::exe::var::text::unknown_file, e.r32(str));
    e.w32(s + 0x828, stm);
    iat_call(e, kIatInterlockedInc, {stm + 4});
    const u32 st1 = e.r32(s + 0x828);
    if (!st1) return s;
    const u32 sz = call_i(e, vfn(e, st1, 0x30), st1, {});
    e.w32(s + 0x830, sz);
    const u32 buf = call_i(e, kNewB, 0, {sz});
    const u32 n = e.r32(s + 0x830);
    const u32 st2 = e.r32(s + 0x828);
    e.w32(s + 0x82C, buf);
    e.w32(s + 0x834, 0);
    call_v(e, vfn(e, st2, 0x24), st2, {buf, n, 0});
    if (!suffix) {
        e.w32(s + 0x818, e.r32(::game::exe::var::text::usualDelimiters));
        return s;
    }
    const u32 l1 = cstrlen(e, e.r32(::game::exe::var::text::usualDelimiters));
    const u32 l2 = cstrlen(e, suffix);
    const u32 q = call_i(e, kNewB, 0, {l2 + l1 + 2});
    e.w32(s + 0x818, q);
    u32 src = e.r32(::game::exe::var::text::usualDelimiters), d = q;
    for (;;) {
        const u8 c = e.r8(src++);
        e.w8(d++, c);
        if (!c) break;
    }
    const u32 cnt = cstrlen(e, suffix) + 1;
    d = e.r32(s + 0x818);
    while (e.r8(d)) ++d;
    for (u32 i = 0; i < cnt; ++i) e.w8(d + i, e.r8(suffix + i));
    return s;
}

// ------------------------------------------------------------------ 0095BB10 VehicleUnit_LoadArchiveCommon(ar) ret 4
// UnitTickableEntity_WriteState(this, ar); class id ([+538h] ? registry[[+538h]+70h] : 0); 2 x begin; SkillLevel_Write;
// end; 3 tagged floats written only when != default (TaggedValue_Equals({2, field}, {2, default}) == 0); flags.
template <class E>
u32 vehicle_load_common_95bb10(E& e, u32 s, u32 ar) {
    call_v(e, ::game::exe::fn::other::BSP_UnitTickableEntity_WriteState, s, {ar});
    const u32 b = e.r32(s + 0x538);
    u32 cls = 0;
    if (b) {
        const u32 reg = call_i(e, ::game::exe::fn::mission::unitClasses, 0, {});
        cls = e.r32(reg + 4 * e.r32(b + 0x70) + 0x2010);
    }
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::vehicleclass, 1, cls});
    ar_vt(e, ar, 4, {0, ::game::exe::var::text::vehicle_D1A930});
    ar_vt(e, ar, 4, {0, ::game::exe::var::text::botLevelHandler});
    call_v(e, ::game::exe::fn::save::SkillLevel_Write, s + 0x38C, {ar});
    ar_vt(e, ar, 8, {});
    const u32 m = e.local_mark();
    const u32 A = e.local(8), B = e.local(8);
    static constexpr u32 kTv[3][3] = {{0x6F0, ::game::exe::floatBits(9e+01f), ::game::exe::var::text::exitTimer}, {0x700, 0xD01502F9, ::game::exe::var::text::lastFireTime},
                                  {0x704, 0xD01502F9, ::game::exe::var::text::lastSmokeTime}};   // 90.0f, -1e10f (movss: bit copies)
    for (int k = 0; k < 3; ++k) {
        e.w32(B + 4, kTv[k][1]);
        e.w32(B, 2);
        e.w32(A, 2);
        e.w32(A + 4, e.r32(s + kTv[k][0]));
        if (!(call_i(e, ::game::exe::fn::taggedValue::equals, A, {B}) & 0xFF)) ar_vt(e, ar, 0xC, {0, kTv[k][2], e.r32(A), e.r32(A + 4)});
    }
    e.local_release(m);
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::enablePlayerSteer, 3, e.r8(s + 0x6C8)});
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::fireState, 1, e.r32(s + 0x6E4)});
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::torpedoDeviation, 2, e.r32(s + 0x6D4)});
    const u32 p = e.r32(s + 0x6DC);
    if (p && !e.r8(p + 0x10)) ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::weaponDirector, 3, 1});
    return ar_vt(e, ar, 8, {});
}

// ------------------------------------------------------------------ 007B3000 PathSourceRef_LoadFromArchive(ar) ret 4
// has({0, D05398}) -> begin; PathSource_CreateFromArchiveKind(ECX &a0 SLOT (out ref), EDX ar); intrusive-ref assign
// into [+4] (InterlockedIncrement new / Decrement old -> old->vt[0]() at 0); release the temp ref in the slot; end.
// Then read {1, +8}, {1, slot} -> [+0Ch] = slot dword, {3, +10h}; EAX = last read's EAX.
template <class E>
u32 pathsource_ref_load_7b3000(E& e, u32 s, u32 ar, u32 slot) {
    e.w32(slot, ar);
    if (ar_vt(e, ar, 0x14, {0, ::game::exe::var::text::pathIntf}) & 0xFF) {
        ar_vt(e, ar, 4, {0, ::game::exe::var::text::pathIntf});
        const u32 r = call_edx(e, ::game::exe::fn::save::PathSource_CreateFromArchiveKind, slot, ar);
        const u32 nw = e.r32(r);
        const u32 old = e.r32(s + 4);
        if (old != nw) {
            e.w32(s + 4, nw);
            if (nw) iat_call(e, kIatInterlockedInc, {nw + 4});
            if (old && iat_call(e, kIatInterlockedDec, {old + 4}) == 0) call_v(e, vfn(e, old, 0), old, {});
        }
        const u32 tmp = e.r32(slot);
        if (tmp && iat_call(e, kIatInterlockedDec, {tmp + 4}) == 0) call_v(e, vfn(e, tmp, 0), tmp, {});
        ar_vt(e, ar, 8, {});
    }
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::index_D05390, 1, s + 8});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::mode, 1, slot});
    e.w32(s + 0xC, e.r32(slot));
    return ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::forward, 3, s + 0x10});
}

// ------------------------------------------------------------------ 00970FF0 / 009721C0 ArchiveReader_LoadStringSet /
// LoadEntitySet (ECX ar, EDX owner, a0, a1) ret 8. ar->vt[4](a0, a1); id array on the stack = 250 x {key, sub}
// (key = -1) + count (= 0) -> ar->vt[18h](&arr); for i < count (signed, re-read): read + insert into owner+4; end.
// count > 250 reads past the array in the exe (stack) and past the local here (different garbage) - archive damage.
constexpr u32 kIdArr = 0x7D0;
template <class E>
u32 id_array_read(E& e, u32 ar, u32 a0, u32 a1) {
    ar_vt(e, ar, 4, {a0, a1});
    const u32 arr = e.local(kIdArr + 4);
    for (u32 i = 0; i < 250; ++i) e.w32(arr + 8 * i, 0xFFFFFFFFu);
    e.w32(arr + kIdArr, 0);
    ar_vt(e, ar, 0x18, {arr});
    return arr;
}
// 970FF0: str = {}; ar->vt[10h]({key, sub}, {0, &str}); NativeStringSetCI_Insert(owner+4, &out, &str); free str.
template <class E>
u32 load_string_set_970ff0(E& e, u32 ar, u32 owner, u32 a0, u32 a1) {
    const u32 m = e.local_mark();
    const u32 arr = id_array_read(e, ar, a0, a1);
    const u32 str = e.local(8), out = e.local(8);
    for (i32 i = 0; i < (i32)e.r32(arr + kIdArr); ++i) {
        const u32 ent = arr + 8 * (u32)i;
        e.w32(str, 0);
        e.w32(str + 4, 0);
        ar_vt(e, ar, 0x10, {e.r32(ent), e.r32(ent + 4), 0, str});
        call_v(e, ::game::exe::fn::stl::nativeStringSetCIInsert, owner + 4, {out, str});
        str_free(e, str);
    }
    const u32 r = ar_vt(e, ar, 8, {});
    e.local_release(m);
    return r;
}
// 9721C0: ar->vt[10h]({key, sub}, {4, &ent}); id = ent ? u16 [ent+174h] : (ar->vt[10h]({key, sub}, {1, &w}), u16 w);
// 971190(ECX owner+4, &out, &id).
template <class E>
u32 load_entity_set_9721c0(E& e, u32 ar, u32 owner, u32 a0, u32 a1) {
    const u32 m = e.local_mark();
    const u32 arr = id_array_read(e, ar, a0, a1);
    if ((i32)e.r32(arr + kIdArr) > 0) {
        const u32 L = e.local(4), W = e.local(4), id = e.local(4), out = e.local(8);
        for (i32 i = 0; i < (i32)e.r32(arr + kIdArr); ++i) {
            const u32 ent = arr + 8 * (u32)i;
            ar_vt(e, ar, 0x10, {e.r32(ent), e.r32(ent + 4), 4, L});
            const u32 p = e.r32(L);
            u32 v;
            if (p) {
                v = e.r16(p + 0x174);
            } else {
                ar_vt(e, ar, 0x10, {e.r32(ent), e.r32(ent + 4), 1, W});
                v = e.r16(W);
            }
            e.w32(id, v);
            call_v(e, ::game::exe::fn::save::function_971190, owner + 4, {out, id});
        }
    }
    const u32 r = ar_vt(e, ar, 8, {});
    e.local_release(m);
    return r;
}

// ------------------------------------------------------------------ 0044BE50 DialogCommand_CreateFromArchive() ret
// (ECX ar). str = {}; ar->vt[0Ch]({0, CE4AD0}, {0, &str}, {0, CE4AD8}) (3 pairs, callee pops 18h); type by name
// (_stricmp with CE4AD8 when str.ptr != 0, then NativeString_EqualsCStringInsensitive x4) -> new + vt; no match or
// new == 0 -> obj = 0 and the exe calls [0]->vt[8] (null deref crash): the port does the same read.
// obj->vt[8](ar); free str; EAX = obj.
template <class E>
u32 dialog_command_create_44be50(E& e, u32 ar) {
    const u32 m = e.local_mark();
    const u32 str = e.local(8);
    e.w32(str, 0);
    e.w32(str + 4, 0);
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::strings::type, 0, str, 0, ::game::exe::var::text::msg});
    u32 o = 0;
    const u32 p = e.r32(str + 4);
    if (p && call_i(e, ::game::exe::fn::other::stricmp, 0, {p, ::game::exe::var::text::msg}) == 0) {
        o = call_i(e, kNew, 0, {0x10});
        if (o) {
            e.w32(o, ::game::exe::var::rdata::rdata_CE49CC);
            e.w32(o + 8, 0);
            e.w32(o + 0xC, 0);
        }
    } else if (call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, str, {::game::exe::var::text::setpanel}) & 0xFF) {
        o = call_i(e, kNew, 0, {0x18});
        if (o) {
            e.w32(o, ::game::exe::var::rdata::rdata_CE49DC);
            e.w32(o + 8, 0);
            e.w32(o + 0xC, 0);
            e.w32(o + 0x10, 0);
            e.w32(o + 0x14, 0);
        }
    } else if (call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, str, {::game::exe::var::text::hidepanel}) & 0xFF) {
        o = call_i(e, kNew, 0, {8});
        if (o) e.w32(o, ::game::exe::var::rdata::rdata_CE4950);
    } else if (call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, str, {::game::exe::var::text::pause}) & 0xFF) {
        o = call_i(e, kNew, 0, {0xC});
        if (o) e.w32(o, ::game::exe::var::rdata::rdata_CE4960);
    } else if (call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, str, {::game::exe::var::text::callback}) & 0xFF) {
        o = call_i(e, kNew, 0, {0x10});
        if (o) {
            e.w32(o, ::game::exe::var::rdata::rdata_CE49EC);
            e.w32(o + 8, 0);
            e.w32(o + 0xC, 0);
        }
    }
    call_v(e, vfn(e, o, 8), o, {ar});
    str_free(e, str);
    e.local_release(m);
    return o;
}

// ------------------------------------------------------------------ 00804F10 ReconDetectionSet_ReadArchive(ar) ret 4
// 3 entries (stride 34h from this+10h): has(1, i) -> begin(1, i); read {2, &f}; level [e-8] = f < 0.25 ? 0 :
// f < 0.5 ? 1 : 2 (comiss: NaN -> 2); has(0, D08E7C) -> [e+4] = 1, read {1, &a0 SLOT} -> [e-4] = slot dword; end.
// EAX = last child EAX (has() when the last entry is absent).
template <class E>
u32 recon_detection_read_804f10(E& e, u32 s, u32 ar, u32 slot) {
    e.w32(slot, ar);
    u32 eax = 0;
    for (u32 i = 0; i < 3; ++i) {
        const u32 ed = s + 0x10 + 0x34 * i;
        eax = ar_vt(e, ar, 0x14, {1, i});
        if (!(eax & 0xFF)) continue;
        ar_vt(e, ar, 4, {1, i});
        ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::value, 2, ed});
        const float x = e.rf(ed);
        e.w32(ed - 8, (0.25f > x) ? 0u : (0.5f > x) ? 1u : 2u);
        if (ar_vt(e, ar, 0x14, {0, ::game::exe::var::text::forcedLevel}) & 0xFF) {
            e.w8(ed + 4, 1);
            ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::forcedLevel, 1, slot});
            e.w32(ed - 4, e.r32(slot));
        }
        eax = ar_vt(e, ar, 8, {});
    }
    return eax;
}

// ------------------------------------------------------------------ 0096CF10 Warning_SaveArchive(ar) ret 4
// Writes id (this->vt[10h]()), name ([+8] or F8A0C8), [+0Ch], [+10h]; list of 12-byte elements ([+18h]..[+1Ch],
// count = signed /12, checked index -> invalid_param) each el->vt[0](ar) inside begin(1, i)/end; then 3 observer
// fields (+38h, +50h, +68h) through a stack CallbackOwner temp {vt CE74FC/CE75CC, 0, 0, 0, 1, ptr}: Register(ptr,
// &T) when ptr != 0, write {4, [T+14h]}, Unregister when [T+14h] != 0, CallbackOwner_Destroy(&T). EAX = last Destroy.
template <class E>
u32 warning_save_96cf10(E& e, u32 s, u32 ar) {
    const u32 id = call_i(e, vfn(e, s, 0x10), s, {});
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::strings::type, 1, id});
    u32 nm = e.r32(s + 8);
    if (!nm) nm = ::game::exe::var::data::data_F8A0C8;
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::id, 0, nm});
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::state, 1, e.r32(s + 0xC)});
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::validityRefTime, 2, e.r32(s + 0x10)});
    ar_vt(e, ar, 4, {0, ::game::exe::var::text::message});
    for (u32 i = 0, off = 0;; ++i, off += 12) {
        u32 b = e.r32(s + 0x18);
        if (!b) break;
        if (i >= (u32)((i32)(e.r32(s + 0x1C) - b) / 12)) break;
        b = e.r32(s + 0x18);
        if (!b || !(i < (u32)((i32)(e.r32(s + 0x1C) - b) / 12))) invalid_param(e);
        const u32 vt4 = vfn(e, ar, 4);
        const u32 el = e.r32(s + 0x18) + off;
        call_v(e, vt4, ar, {1, i});
        call_v(e, vfn(e, el, 0), el, {ar});
        ar_vt(e, ar, 8, {});
    }
    ar_vt(e, ar, 8, {});
    static constexpr u32 kObs[3][2] = {{0x38, ::game::exe::var::text::shortcut}, {0x50, ::game::exe::var::text::ambient}, {0x68, ::game::exe::var::text::reporter}};
    const u32 m = e.local_mark();
    u32 r = 0;
    for (int k = 0; k < 3; ++k) {
        const u32 T = e.local(0x18);
        e.w32(T + 4, 0);
        e.w32(T + 8, 0);
        e.w32(T + 0xC, 0);
        const u32 p = e.r32(s + kObs[k][0]);
        e.w32(T, ::game::exe::vtable::EntityWatcher);
        e.w32(T + 0x14, p);
        e.w8(T + 0x10, 1);
        u32 c = p;
        if (p) {
            call_edx(e, ::game::exe::fn::entity::watch, p, T);
            c = e.r32(T + 0x14);
        }
        e.w32(T, ::game::exe::vtable::EntityWatcherB);
        ar_vt(e, ar, 0xC, {0, kObs[k][1], 4, c});
        e.w32(T, ::game::exe::vtable::EntityWatcher);
        const u32 c2 = e.r32(T + 0x14);
        if (c2) call_edx(e, ::game::exe::fn::entity::watchEnds, c2, T);
        r = call_i(e, ::game::exe::fn::observer::end, T, {});
    }
    e.local_release(m);
    return r;
}

// ------------------------------------------------------------------ 00904F70 World_ReadArchive(ar) ret 4
// begin(0, D184C0); while has(1, i): push_back an (uninitialized stack) MatrixInterpolator into list this+4B0h
// (BuyNode(head, [head+4], &val), IncSize(1), link), checked --end (invalid_param), begin(1, i),
// MatrixInterpolator_ReadArchive(last+8, ar), end. end; begin(0, D184B0); Stationaries_ReadArchive(ECX ar); end.
template <class E>
u32 world_read_904f70(E& e, u32 s, u32 ar) {
    ar_vt(e, ar, 4, {0, ::game::exe::var::text::matrixInterpolators});
    const u32 m = e.local_mark();
    const u32 val = e.local(0x64);
    const u32 list = s + 0x4B0;
    for (u32 i = 0;; ++i) {
        if (!(ar_vt(e, ar, 0x14, {1, i}) & 0xFF)) break;
        const u32 head = e.r32(s + 0x4B4);
        const u32 node = call_i(e, ::game::exe::fn::ai::STL_list_buynode, list, {head, e.r32(head + 4), val});
        call_v(e, 0x904E50, list, {1});
        e.w32(head + 4, node);
        e.w32(e.r32(node + 4), node);
        const u32 h2 = e.r32(list + 4);
        const u32 last = e.r32(h2 + 4);
        if (last == h2) invalid_param(e);
        if (last == e.r32(list + 4)) invalid_param(e);
        ar_vt(e, ar, 4, {1, i});
        call_v(e, ::game::exe::fn::files::BSP_MatrixInterpolator_ReadArchive, last + 8, {ar});
        ar_vt(e, ar, 8, {});
    }
    e.local_release(m);
    ar_vt(e, ar, 8, {});
    ar_vt(e, ar, 4, {0, ::game::exe::var::text::stationaries});
    call_v(e, ::game::exe::fn::files::BSP_Stationaries_ReadArchive, ar, {});
    return ar_vt(e, ar, 8, {});
}

// ------------------------------------------------------------------ 0084F080 Stationaries_ReadArchive() ret (ECX ar)
// For i < ([F87564] - [F87560]) / 4 (re-read; stop when [F87560] == 0): st = vec[i]; begin(1, i); read {2, st+1A0h};
// x = [st+150h]: x > 0 (comiss) -> u = float(float(1 - x) * [st+17Ch]) (x87, R = float PC24 / double PC53),
// [st+1A0h] >= u -> [st+1A0h] = u; else u = [st+17Ch] (fld/fstp: sNaN quiet), [st+1A0h] >= u -> = u, [st+1A4h] = 1,
// st->vt[70h](1). fcomi: NaN -> no write. end each pass.
template <class R, class E>
void stationaries_read_84f080(E& e, u32 ar) {
    for (u32 i = 0;; ++i) {
        const u32 b = e.r32(::game::exe::var::data::data_F87560);
        if (!b) return;
        if (i >= (u32)((i32)(e.r32(::game::exe::var::data::data_F87564) - b) >> 2)) return;
        const u32 stn = e.r32(b + 4 * i);
        ar_vt(e, ar, 4, {1, i});
        const u32 vp = stn + 0x1A0;
        ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::damage, 2, vp});
        const float x = e.rf(stn + 0x150);
        if (x > 0.0f) {
            const float t = st<R>((R)1 - (R)x);
            const float u = st<R>(x87_mul<R>((R)t, (R)e.rf(stn + 0x17C)));
            if (e.rf(vp) >= u) e.wf(vp, u);
        } else {
            const u32 ub = x87copy(e.r32(stn + 0x17C));
            if (e.rf(vp) >= fbits(ub)) {
                e.w32(vp, ub);
                e.w8(stn + 0x1A4, 1);
                call_v(e, vfn(e, stn, 0x70), stn, {1});
            }
        }
        ar_vt(e, ar, 8, {});
    }
}

// ------------------------------------------------------------------ 009768F0 Warning_LoadArchive(ar) ret 4
// read {0, +4} (name), {1, &a0 SLOT} -> [+0Ch], {2, +10h}; begin(0, CE49A4); while has(1, i): begin(1, i),
// MessageRef_ReadArchive(ECX &local, EDX ar) -> 5BB020(this+14h, it), end; end. 3 observer fields (+24h, +3Ch,
// +54h): read {4, SLOT}; v != [f+14h] -> Unregister(old, f) if old, [f+14h] = v, Register(v, f) if v. EAX as the exe.
template <class E>
u32 warning_load_9768f0(E& e, u32 s, u32 ar, u32 slot) {
    e.w32(slot, ar);
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::id, 0, s + 4});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::state, 1, slot});
    e.w32(s + 0xC, e.r32(slot));
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::validityRefTime, 2, s + 0x10});
    ar_vt(e, ar, 4, {0, ::game::exe::var::text::message});
    const u32 m = e.local_mark();
    const u32 out = e.local(12);
    for (u32 i = 0;; ++i) {
        if (!(ar_vt(e, ar, 0x14, {1, i}) & 0xFF)) break;
        ar_vt(e, ar, 4, {1, i});
        const u32 r = call_edx(e, ::game::exe::fn::save::MessageRef_ReadArchive, out, ar);
        call_v(e, ::game::exe::fn::other::fn_5BB020, s + 0x14, {r});
        ar_vt(e, ar, 8, {});
    }
    e.local_release(m);
    ar_vt(e, ar, 8, {});
    static constexpr u32 kObs[3][2] = {{0x24, ::game::exe::var::text::shortcut}, {0x3C, ::game::exe::var::text::ambient}, {0x54, ::game::exe::var::text::reporter}};
    u32 eax = 0;
    for (int k = 0; k < 3; ++k) {
        ar_vt(e, ar, 0x10, {0, kObs[k][1], 4, slot});
        const u32 v = e.r32(slot);
        const u32 f = s + kObs[k][0];
        const u32 old = e.r32(f + 0x14);
        eax = v;
        if (old != v) {
            if (old) eax = call_edx(e, ::game::exe::fn::entity::watchEnds, old, f);
            e.w32(f + 0x14, v);
            if (v) eax = call_edx(e, ::game::exe::fn::entity::watch, v, f);
        }
    }
    return eax;
}

// ------------------------------------------------------------------ 00903C60 MatrixInterpolator_ReadArchive(ar) ret 4
template <class E>
u32 matrix_interp_read_903c60(E& e, u32 s, u32 ar) {
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::entity, 4, s});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::translation, 5, s + 4});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::rotation, 5, s + 0x10});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::time, 2, s + 0x1C});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::initialMatrix, 7, s + 0x20});
    return ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::initialTime, 2, s + 0x60});
}

// ------------------------------------------------------------------ 0096D3E0 ReconWarning_SaveArchive(ar) ret 4
// Warning_SaveArchive(this, ar) (through the exe address); write {4, [+80h]}, {1, [+84h]}, {1, [+88h]}, {5, +8Ch},
// {3, byte [+98h]} (byte: see top of file). EAX = last write's EAX.
template <class E>
u32 recon_warning_save_96d3e0(E& e, u32 s, u32 ar) {
    call_v(e, ::game::exe::fn::files::BSP_Warning_SaveArchive, s, {ar});
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::entity, 4, e.r32(s + 0x80)});
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::oldLevel, 1, e.r32(s + 0x84)});
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::newLevel, 1, e.r32(s + 0x88)});
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::position, 5, s + 0x8C});
    return ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::player, 3, e.r8(s + 0x98)});
}

// ------------------------------------------------------------------ 0097B4D0 StringListWarning_LoadArchive(ar) ret 4
// Warning_LoadArchive(this, ar); begin(0, CE4AD8); while has(1, i): str = {}, read {1, i}/{0, &str},
// CheckedNativeStringVector_Append(this+6Ch, &str), free str; EAX = end().
template <class E>
u32 stringlist_warning_load_97b4d0(E& e, u32 s, u32 ar) {
    call_v(e, ::game::exe::fn::files::BSP_Warning_LoadArchive, s, {ar});
    ar_vt(e, ar, 4, {0, ::game::exe::var::text::msg});
    const u32 m = e.local_mark();
    const u32 str = e.local(8);
    for (u32 i = 0;; ++i) {
        if (!(ar_vt(e, ar, 0x14, {1, i}) & 0xFF)) break;
        e.w32(str, 0);
        e.w32(str + 4, 0);
        ar_vt(e, ar, 0x10, {1, i, 0, str});
        call_v(e, ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, s + 0x6C, {str});
        str_free(e, str);
    }
    e.local_release(m);
    return ar_vt(e, ar, 8, {});
}

// ------------------------------------------------------------------ 0096DD30 WarningManager_SaveArchive(ar) ret 4
// {3, byte [+D0h]}; then 7 sections, each begin(0, name) ... end, over containers walked with checked iterators
// {cont, node} kept in stack locals (increment = exe function on &iter; invalid_param on the same conditions as the
// exe, including the doubled checks): 1 map +D4h (write {1,i},{4,[n+0Ch]} when byte [n+10h]; 77AF90),
// 2/3 lists +E0h/+ECh (begin(1, i), [n+8]->vt[8](ar), end; next = [n]), 4 nested map +F8h (begin(0, name[n+10h]),
// inner map n+14h: begin(0, name), [x+14h]->vt[8](ar), end; 966960 / 96A280), 5 +144h ({0,name},{1,[n+14h]};
// 4FBD20), 6 +150h ({0,name},{2,[n+14h]}; 443880), 7 +184h (begin(1, u16 [[n+0Ch]+174h]), {2,[n+10h]},
// [n+18h] != 0 -> {2,[n+14h]}, end; 9669E0). name = [p] or F8A0C8. EAX = last end().
// The exe keeps the section-1/2/3 counter and the section-4/7 container in its ar ARG SLOT; here C++ variables.
template <class E>
u32 warningmgr_save_96dd30(E& e, u32 s, u32 ar) {
    ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::disableAll, 3, e.r8(s + 0xD0)});
    ar_vt(e, ar, 4, {0, ::game::exe::var::text::disableEntity});
    const u32 m = e.local_mark();
    const u32 it = e.local(8), it2 = e.local(8);
    auto nm = [&](u32 p) -> u32 { const u32 v = e.r32(p); return v ? v : ::game::exe::var::data::data_F8A0C8; };
    {   // 1
        const u32 c = s + 0xD4;
        e.w32(it, c);
        e.w32(it + 4, e.r32(e.r32(s + 0xD8)));
        for (u32 i = 0;;) {
            const u32 ic = e.r32(it), n = e.r32(it + 4);
            const u32 end = e.r32(c + 4);
            if (!ic || ic != c) invalid_param(e);
            if (n == end) break;
            if (!ic) invalid_param(e);
            if (n == e.r32(ic + 4)) invalid_param(e);
            if (e.r8(n + 0x10)) {
                if (n == e.r32(ic + 4)) invalid_param(e);
                ar_vt(e, ar, 0xC, {1, i, 4, e.r32(n + 0xC)});
                ++i;
            }
            call_v(e, 0x77AF90, it, {});
        }
    }
    ar_vt(e, ar, 8, {});
    static constexpr u32 kLists[2][2] = {{0xE0, ::game::exe::var::text::waitingQueue}, {0xEC, ::game::exe::var::text::disableList}};
    for (int k = 0; k < 2; ++k) {   // 2, 3
        ar_vt(e, ar, 4, {0, kLists[k][1]});
        const u32 c = s + kLists[k][0];
        u32 n = e.r32(e.r32(c + 4));
        for (u32 i = 0;; ++i) {
            if (n == e.r32(c + 4)) break;
            if (n == e.r32(c + 4)) invalid_param(e);
            const u32 vt4 = vfn(e, ar, 4);
            const u32 el = e.r32(n + 8);
            call_v(e, vt4, ar, {1, i});
            call_v(e, vfn(e, el, 8), el, {ar});
            ar_vt(e, ar, 8, {});
            if (n == e.r32(c + 4)) invalid_param(e);
            n = e.r32(n);
        }
        ar_vt(e, ar, 8, {});
    }
    {   // 4
        ar_vt(e, ar, 4, {0, ::game::exe::var::text::luaListeners});
        const u32 c4 = s + 0xF8;
        e.w32(it2, c4);
        e.w32(it2 + 4, e.r32(e.r32(s + 0xFC)));
        for (;;) {
            const u32 ic2 = e.r32(it2), nd = e.r32(it2 + 4);
            const u32 end = e.r32(c4 + 4);
            if (!ic2 || ic2 != c4) invalid_param(e);
            if (nd == end) break;
            if (!ic2) invalid_param(e);
            if (nd == e.r32(ic2 + 4)) invalid_param(e);
            ar_vt(e, ar, 4, {0, nm(nd + 0x10)});
            if (nd == e.r32(ic2 + 4)) invalid_param(e);
            e.w32(it, nd + 0x14);
            e.w32(it + 4, e.r32(e.r32(nd + 0x18)));
            for (;;) {
                const u32 n2 = e.r32(it2 + 4);
                if (n2 == e.r32(e.r32(it2) + 4)) invalid_param(e);
                const u32 iend = e.r32(e.r32(it2 + 4) + 0x18);
                const u32 icont = e.r32(it2 + 4) + 0x14;
                const u32 ic = e.r32(it), x = e.r32(it + 4);
                if (!ic || ic != icont) invalid_param(e);
                if (x == iend) break;
                if (!ic) invalid_param(e);
                if (x == e.r32(ic + 4)) {
                    invalid_param(e);
                    if (x == e.r32(ic + 4)) invalid_param(e);
                }
                const u32 name = nm(x + 0x10);
                const u32 ob = e.r32(x + 0x14);
                ar_vt(e, ar, 4, {0, name});
                call_v(e, vfn(e, ob, 8), ob, {ar});
                ar_vt(e, ar, 8, {});
                call_v(e, ::game::exe::fn::other::fn_966960, it, {});
            }
            ar_vt(e, ar, 8, {});
            call_v(e, 0x96A280, it2, {});
        }
        ar_vt(e, ar, 8, {});
    }
    static constexpr u32 kMaps[2][4] = {{0x144, ::game::exe::var::text::useCount, 1, ::game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator}, {0x150, ::game::exe::var::text::lastUse, 2, ::game::exe::fn::other::BSP_increment_native_soldier_loop_iterator_00443}};
    for (int k = 0; k < 2; ++k) {   // 5, 6
        ar_vt(e, ar, 4, {0, kMaps[k][1]});
        const u32 c = s + kMaps[k][0];
        e.w32(it, c);
        e.w32(it + 4, e.r32(e.r32(c + 4)));
        for (;;) {
            const u32 ic = e.r32(it), n = e.r32(it + 4);
            const u32 end = e.r32(c + 4);
            if (!ic || ic != c) invalid_param(e);
            if (n == end) break;
            if (!ic) invalid_param(e);
            if (n == e.r32(ic + 4)) invalid_param(e);
            const u32 v = e.r32(n + 0x14);
            if (n == e.r32(ic + 4)) invalid_param(e);
            ar_vt(e, ar, 0xC, {0, nm(n + 0x10), kMaps[k][2], v});
            call_v(e, kMaps[k][3], it, {});
        }
        ar_vt(e, ar, 8, {});
    }
    {   // 7
        ar_vt(e, ar, 4, {0, ::game::exe::var::text::shipNoiseInfo});
        const u32 c = s + 0x184;
        e.w32(it, c);
        e.w32(it + 4, e.r32(e.r32(s + 0x188)));
        for (;;) {
            const u32 ic = e.r32(it), n = e.r32(it + 4);
            const u32 end = e.r32(c + 4);
            if (!ic || ic != c) invalid_param(e);
            if (n == end) break;
            if (!ic) invalid_param(e);
            if (n == e.r32(ic + 4)) {
                invalid_param(e);
                if (n == e.r32(ic + 4)) invalid_param(e);
            }
            ar_vt(e, ar, 4, {1, e.r16(e.r32(n + 0xC) + 0x174)});
            ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::collisionSoundDisableTime, 2, e.r32(n + 0x10)});
            if (e.r32(n + 0x18)) ar_vt(e, ar, 0xC, {0, ::game::exe::var::text::airRaidSoundExpires, 2, e.r32(n + 0x14)});
            ar_vt(e, ar, 8, {});
            call_v(e, ::game::exe::fn::other::fn_9669E0, it, {});
        }
    }
    e.local_release(m);
    return ar_vt(e, ar, 8, {});
}

// ------------------------------------------------------------------ 009A6D40 BotApproachDogfight_ConstructFromStream
// (a0, ar) ret 8. SpeedReference(this, [a0+50h], tuning[650h]); ref = ArchiveReaderRef_Open(ar, {0, D1F624}) ->
// TargetRef_ConstructFromStream(this+2Ch, ref by value; local + copy like 9AFFF0); 2 observer fields (+A0h vt CF89B4,
// +B8h vt CF6514); read {4, &a0 SLOT} into +B8h; clear +A0h; +A0h = [+44h] if [+44h]->vt[5Ch](0Fh). x87 (R = float
// PC24 / double PC53): d = entity pos - [+48h..+50h] (float each), A/B/C = squares (kept in R, the exe stores A and C
// as qword = exact), [+D4h] = (B + A) + C > 1e-10 ? float(_CIsqrt) : 0; [+D8h] = C + (A + 0) > 1e-10 ? ... : 0
// (sqrt 0BF7030 takes ST0: Env::call_st0in). Then reads {3,+D0h}, {2,+DCh}, {2,+E0h}, {2,+E8h}; [+E4h] = -1.0f.
template <class R>
inline R x87_add(R a, R b) { return (a != a && b != b) ? x87_nan2(a, b) : a + b; }
template <class R>
inline R x87_sub(R a, R b) { return (a != a && b != b) ? x87_nan2(a, b) : a - b; }
template <class R, class E>
float dist_sqrt(E& e, R sum) {
    const float l = st<R>(sum);
    if (!((double)l > 1e-10)) return 0.0f;
    const u32 none[1] = {0};
    return (float)e.call_st0in(::game::exe::fn::libcrt::sqrt, 0, (double)l, none, 0, RET_ST0).st0;
}
template <class E>
void observer_set(E& e, u32 f, u32 v) {
    const u32 old = e.r32(f + 0x14);
    if (old == v) return;
    if (old) call_edx(e, ::game::exe::fn::entity::watchEnds, old, f);
    e.w32(f + 0x14, v);
    if (v) call_edx(e, ::game::exe::fn::entity::watch, v, f);
}
template <class R, class E>
u32 botapproach_dogfight_ctor_9a6d40(E& e, u32 s, u32 a0, u32 ar, u32 slot) {
    const u32 t = call_i(e, ::game::exe::fn::settings::tuning, s, {});
    call_v(e, ::game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, s, {e.r32(a0 + 0x50), x87copy(e.r32(t + 0x650))});
    const u32 m = e.local_mark();
    const u32 ref = e.local(12);
    e.w32(s, ::game::exe::var::rdata::rdata_D1F844);
    call_i(e, ::game::exe::fn::files::BSP_ArchiveReaderRef_Open, ar, {ref, 0, ::game::exe::var::text::targetLock});
    call_v(e, ::game::exe::fn::ai::BSP_BotApproachTargetRef_ConstructFromStream, s + 0x2C, {e.r32(ref), e.r32(ref + 4), e.r32(ref + 8)});
    e.local_release(m);
    const u32 fa = s + 0xA0, fb = s + 0xB8;
    e.w32(fa + 4, 0);
    e.w32(fa + 8, 0);
    e.w32(fa + 0xC, 0);
    e.w32(fa + 0x14, 0);
    e.w8(fa + 0x10, 1);
    e.w32(fa, ::game::exe::vtable::Watcher);
    e.w32(fb + 4, 0);
    e.w32(fb + 8, 0);
    e.w32(fb + 0xC, 0);
    e.w32(fb + 0x14, 0);
    e.w8(fb + 0x10, 1);
    e.w32(fb, ::game::exe::vtable::SquadronWatcher);
    e.w32(slot, slot);   // exe: ESP written into the a0 slot before the read
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::squadName, 4, slot});
    observer_set(e, fb, e.r32(slot));
    const u32 c = e.r32(fa + 0x14);
    if (c) {
        call_edx(e, ::game::exe::fn::entity::watchEnds, c, fa);
        e.w32(fa + 0x14, 0);
    }
    u32 p = e.r32(s + 0x44);
    if (p) {
        const u32 al = call_i(e, vfn(e, p, 0x5C), p, {0xF}) & 0xFF;
        if (!al) p = 0;
        observer_set(e, fa, p);
    }
    const float px = e.rf(s + 0x48), py = e.rf(s + 0x4C), pz = e.rf(s + 0x50);
    const u32 en = e.r32(s + 4);
    if (!e.r8(en + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, en, {});
    const float d0 = st<R>(x87_sub<R>((R)e.rf(en + 0xFC), (R)px));
    const float d1 = st<R>(x87_sub<R>((R)e.rf(en + 0x100), (R)py));
    const float d2 = st<R>(x87_sub<R>((R)e.rf(en + 0x104), (R)pz));
    const R A = x87_mul<R>((R)d0, (R)d0), C = x87_mul<R>((R)d2, (R)d2), B = x87_mul<R>((R)d1, (R)d1);
    e.wf(s + 0xD4, dist_sqrt<R>(e, x87_add<R>(x87_add<R>(B, A), C)));
    e.wf(s + 0xD8, dist_sqrt<R>(e, x87_add<R>(C, x87_add<R>(A, (R)0))));
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::inattackrange, 3, s + 0xD0});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::targetfindangle, 2, s + 0xDC});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::targetfindweight, 2, s + 0xE0});
    ar_vt(e, ar, 0x10, {0, ::game::exe::var::text::washittimer, 2, s + 0xE8});
    e.w32(s + 0xE4, ::game::exe::floatBits(-1.0f));
    return s;
}

}  // namespace w5
}  // namespace vfsa
