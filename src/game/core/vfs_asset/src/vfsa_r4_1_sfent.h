// vfsa_r4_1_sfent.h - luot 4 worker 1 (sfent): 0046CF40 BSP_SceneFile_ReadEntityBlock (port_vfs_asset_1211, 11/12/2026).
// CHUA THU trong game. Read with capstone (tools/fdis.py 46CF40, 729 insn, ret 58h, vanilla == hybrid).
//
// Exe frame (B = ESP after the 4 register pushes): the port keeps ONE local block F that mirrors B+0 .. B+1A0, so every
// pointer handed to a child is "F + same offset" (harness: both normalised to LOC):
//   +13 u8 "vt[+8] was called"     +14 progress-norm tmp / new(114h) / created entity   +1B u8 "delete bag at end"
//   +23 u8 ok flag (ReadFloat/Int)  +24 class entry -> later NativeString (Hidden path) -> low byte = child flag
//   +2C NativeString / pair<NativeString, ptr> (12 bytes)   +38 Duplicate() buffer (_free 0BF6989 at the end)
//   +3C NativeString of the first token   +44 u32 "string +24 constructed"   +48 float M[16] (read 4x4)
//   +88 pair<NativeString, ptr>   +94 map insert result   +A0 token buffer (strcpy, NOT bounded in the exe)
//   +120 / +160 Matrix_Multiply4x4 outputs (overlap the tail of the token buffer, written after its last use)
//   +1A0 SEH record (exe; +1A8 = EH state, mirrored by eh8/eh32) - the exe strcpy reaches it when strlen(token) >= 100h
//   (diag below); 108h..10Ah chars: the EH-state writes clobber the token tail, the port does the same writes.
// Stack args (22 dwords, ret 58h): a0 tokenizer, a1 parent object (vt[+10h] = name), a2, a3 (C string compared with
// the "_W_" suffix of the token), a4..a19 parent 4x4 matrix BY VALUE, a20 (low byte = "generate" flag; the exe
// overwrites the low byte of its own arg slot with EqualsCStringInsensitive), a21 (low byte = "hidden pass" flag).
// pm = address of the 16 matrix dwords (game: &a4 on the real stack; harness: a local copy).
// Recursion ("entity" child blocks): the port calls the EXE address 0x46CF40 through Env::call with 22 dwords (the
// multiplied matrix by value) - with the hook installed this re-enters the port entry, like the exe calls itself.
// x87: progress fidiv (R), |row0|^2 sum (R), compare with 1e-10 (double, NaN -> zero branch like `jbe`), sqrt (0BF7030
// _CIsqrt computed here: correctly rounded, FSTP dword after it), 9 products m*len (exact product, PC24 keeps the
// extended exponent before the FSTP -> mul_st). Children stay in the exe (Env::call), same order and arguments.
// SEH/EH states of the exe (bag, PropertyBagRef, HiddenEntityRecord, pair<string, ptr>) are not rebuilt: no C++
// exception goes through the port (same rule as HOOK_NOTES "Rui ro khi ghep").
#pragma once
#include "vfsa_r3.h"
#include <cfloat>

namespace vfsa {
namespace w1 {

constexpr u32 kSelf46CF40 = ::game::exe::fn::files::BSP_SceneFile_ReadEntityBlock;
constexpr u32 kTokRead = ::game::exe::fn::text::readWord, kTokExpect = ::game::exe::fn::text::expectWord, kTokPeek = ::game::exe::fn::text::peekWord, kTokConsume = ::game::exe::fn::text::takeWord;
constexpr u32 kTokReadFloat = ::game::exe::fn::text::readFloat, kTokReadInt = ::game::exe::fn::text::readInteger;
constexpr u32 kCStrCmpI = ::game::exe::fn::cString::compareInsensitive, kStrDup = ::game::exe::fn::text::duplicateOnHeap, kStrRevFind = ::game::exe::fn::other::BSP_NativeString_ReverseFindHeader, kStrEqCStrI = ::game::exe::fn::nativeString::equalsCStringInsensitive;
constexpr u32 kProgress = ::game::exe::fn::other::BSP_LoadingProgress_ReportPhase, kClassFind = ::game::exe::fn::other::BSP_SceneClassMap_FindNode, kOrtho = ::game::exe::fn::math::makeSquare, kMatMul = ::game::exe::fn::ship::multiplied;
constexpr u32 kBagCtor = ::game::exe::fn::bag::make, kLookupName = ::game::exe::fn::other::BSP_SceneDatabase_LookupNameTableValue, kBagMerge = ::game::exe::fn::other::BSP_ScenePropertyBag_MergeFrom, kBagParse = ::game::exe::fn::other::BSP_ScenePropertyBag_Parse;
constexpr u32 kFormatStatic = ::game::exe::fn::text::formatStatic, kBagAddStr = ::game::exe::fn::other::BSP_ScenePropertyBag_AddStringProperty, kBagFind = ::game::exe::fn::scenePropertyBag::find;
constexpr u32 kIdToName = ::game::exe::fn::other::BSP_SceneDatabase_ClassIdToName, kShouldGen = ::game::exe::fn::other::BSP_SceneEntity_ShouldGenerate, kNameToId = ::game::exe::fn::other::BSP_SceneDatabase_ClassNameToId, kPreload = ::game::exe::fn::other::BSP_VehicleClass_RegisterPreload;
constexpr u32 kMpStock = ::game::exe::fn::scene::SceneEntity_RegisterMultiplayerStock, kBagRefCtor = ::game::exe::fn::bag::keep, kHiddenCtor = ::game::exe::fn::other::BSP_SceneHiddenEntityRecord_Construct, kPairCtor = ::game::exe::fn::scene::STL_PairNativeStringPtr_Construct;
constexpr u32 kPairCopy = ::game::exe::fn::scene::STL_PairNativeStringPtr_CopyConstruct, kMapInsert = ::game::exe::fn::other::STL_MapNativeStringPtr_Insert, kFreeB = ::game::exe::fn::crt::free;
constexpr u32 kSceneDb = ::game::exe::var::mission::unitStock, kNameTable = ::game::exe::var::data::data_E18678;
// token buffer: exe room before its SEH record = 100h bytes; port room (tokenizer keeps < 800h)
constexpr u32 kTokBuf = 0xA0, kTokRoom = 0x100, kTokCap = 0x900;
constexpr u32 kFrame = kTokBuf + kTokCap;                 // >= 1A0h (multiply outputs at +120h / +160h)
enum : u32 { DIAG_ENTITY_TOKEN = 8 };
struct Mat16 { u32 v[16]; };   // game entry: the by-value matrix as one stack object (&m = a4 slot)
static_assert(sizeof(Mat16) == 64, "4x4 by value");

// x87 FMUL of two floats then FSTP dword. The product is exact in a double. PC53 = one rounding. PC24 rounds to 24
// bits with the EXTENDED exponent first, then FSTP rounds again when the result is subnormal in float.
template <class R>
inline float mul_st(float a, float b) {
    double p = (double)a * (double)b;
    if (sizeof(R) == 4 && p == p && p != 0.0 && std::fabs(p) < (double)FLT_MIN) {
        const double k = 1267650600228229401496703205376.0;   // 2^100
        p = (double)(float)(p * k) / k;
    }
    return (float)p;
}

// diag (vfsa_diag = 1): the exe strcpy of the token into a 100h-byte stack room overwrites its SEH record / return
// address when strlen >= 100h. One line, then the port goes on like the exe would have written (into its own room).
inline void diag_token(HarnessEnv& e, u32 tokp, u32 len, u32 ret) {
    diag_log(e, kSelf46CF40, tokp, len, kTokRoom, ret, DIAG_ENTITY_TOKEN);
}
}  // namespace w1
}  // namespace vfsa
#if defined(_M_IX86)
#include <cstdio>
namespace vfsa {
namespace w1 {
template <u32 K>
inline void diag_token(Game32EnvT<K>&, u32 tokp, u32 len, u32 ret) {
    void(__cdecl * f)(const char*) = vfsa_diag_log;
    if (!f) return;
    char buf[160];
    std::snprintf(buf, sizeof buf, "vfsa diag 0046CF40: tok=%08X len=%u room=%u ret=%08X reason=entity_token_overflow",
                  tokp, len, kTokRoom, ret);
    f(buf);
}
}  // namespace w1
}  // namespace vfsa
#endif

namespace vfsa {
namespace w1 {

template <class E>
inline void pool_ret(E& e, u32 p, u32 n) {
    const u32 pool = call_i(e, kPoolGet, 0, {});
    call_v(e, kPoolReturn, pool, {p, n, 1});
}

// BSP_SceneEntity_ShouldGenerate(name, buf, a1, &M, bag, a2, parent matrix by value, flag) ret 5Ch -> AL
template <class E>
inline u32 should_generate(E& e, u32 s, u32 F, u32 a1, u32 a2, u32 bag, u32 pm, u32 flag) {
    u32 a[23];
    for (int i = 0; i < 16; ++i) a[6 + i] = e.r32(pm + 4u * i);   // rep movsd before the ClassIdToName call
    a[22] = flag;
    const u32 ce = e.r32(F + 0x24);
    a[0] = call_i(e, kIdToName, e.r32(kSceneDb), {e.r32(ce)});
    a[1] = F + kTokBuf;
    a[2] = a1;
    a[3] = F + 0x48;
    a[4] = bag;
    a[5] = a2;
    return e.call(kShouldGen, s, a, 23, RET_EAX).eax & 0xFFu;
}

// 0046CF40 BSP_SceneFile_ReadEntityBlock(tok, a1, a2, a3, Matrix4x4 parent, a20, a21) thiscall ret 58h.
template <class R, class E>
void scene_entity_block_46cf40(E& e, u32 s, u32 tok, u32 a1, u32 a2, u32 a3, u32 pm, u32 a20, u32 a21, u32 ret_addr) {
    const u32 mark = e.local_mark();
    const u32 F = e.local(kFrame);
    const u32 M = F + 0x48;
    auto cmpi = [&](u32 a, u32 b) { return e.call(kCStrCmpI, a, nullptr, 0, RET_EAX, b).eax; };
    auto peek = [&]() { return call_i(e, kTokPeek, tok, {}); };
    auto expect = [&](u32 k) { call_v(e, kTokExpect, tok, {k}); };
    // EH state of the exe at frame+1A8h: written like the exe (byte / dword), because a token of >= 108h chars
    // reaches it (the exe then hands the clobbered token to its children - kept identical)
    auto eh8 = [&](u8 v) { e.w8(F + 0x1A8, v); };
    auto eh32 = [&](u32 v) { e.w32(F + 0x1A8, v); };
    e.w32(F + 0x44, 0);

    // loading progress: fild [tok+834h] / fidiv [tok+830h] -> FSTP dword, ECX = 2
    {
        const R q = (R)((double)(i32)e.r32(tok + 0x834) / (double)(i32)e.r32(tok + 0x830));
        call_v(e, kProgress, 2, {bitsf(st(q))});
    }

    // strcpy(F + A0h, ReadToken()) - unbounded in the exe (room 100h before its SEH record)
    const u32 tp = call_i(e, kTokRead, tok, {});
    u32 n = 0;
    for (;; ++n) {
        u8 c = e.r8(tp + n);
        if (n == kTokCap - 1) c = 0;   // port only: never past the local room
        e.w8(F + kTokBuf + n, c);
        if (!c) break;
    }
    if (vfsa_diag && n >= kTokRoom) diag_token(e, tp, n, ret_addr);
    e.w32(F + 0x3C, 0);
    e.w32(F + 0x40, 0);
    call_v(e, kStrResize, F + 0x3C, {n, 1});
    if (const u32 p = e.r32(F + 0x40)) crt_memcpy(e, p, F + kTokBuf, e.r32(F + 0x3C) + 1);

    // "_W_" suffix of the token == a3 (case-insensitive) -> low byte of a20
    eh32(0);
    e.w32(F + 0x2C, 0);
    e.w32(F + 0x30, 0);
    call_v(e, kStrResize, F + 0x2C, {3, 1});
    const u32 wp = e.r32(F + 0x30), wn = e.r32(F + 0x2C);
    if (wp) crt_memcpy(e, wp, ::game::exe::var::rdata::rdata_CE5854, wn + 1);
    const u32 pos = call_i(e, kStrRevFind, F + 0x3C, {F + 0x2C, 0x7FFFFFFF});
    if (wp) pool_ret(e, wp, wn + 1);
    if (pos != 0xFFFFFFFFu) {
        const u32 sub = call_i(e, kStrSubstring, F + 0x3C, {F + 0x2C, pos + 3, 0x7FFFFFFF});
        const u32 al = call_i(e, kStrEqCStrI, sub, {a3});
        a20 = (a20 & 0xFFFFFF00u) | (al & 0xFFu);
        str_free(e, F + 0x2C);
    }

    // "(" class ")" -> class entry
    expect(::game::exe::var::rdata::rdata_CE5850);
    const u32 ct = call_i(e, kTokRead, tok, {});
    const u32 dup = call_i(e, kStrDup, ct, {});
    e.w32(F + 0x38, dup);
    call_i(e, kStrAssign, F + 0x2C, {dup});
    eh8(1);
    const u32 node = call_i(e, kClassFind, s + 0x34, {F + 0x2C, F + 0x14});
    // memreview: no class of that name (a typing error, a scene of another edition): the exe read address 8. The block is read to its end, but
    // nothing is made of it, nor of the entities inside it (they get the same flag)
    if (!node) {
        x32::glog("scene file: entity \"%s\" has the unknown class \"%s\", it is left out", reinterpret_cast<const char*>(uintptr_t(F + kTokBuf)), reinterpret_cast<const char*>(uintptr_t(dup)));
        a20 &= 0xFFFFFF00u;                                               // a21 stays: a preload pass is still one for the entities inside
    }
    e.w32(F + 0x24, node ? e.r32(node + 8) : 0);
    eh8(0);
    str_free(e, F + 0x2C);
    expect(::game::exe::var::rdata::rdata_CE584C);
    expect(::game::exe::var::rdata::rdata_CE4D38);
    expect(::game::exe::var::text::localframe);

    // localframe: 16 floats, row 0 length -> orthonormalize -> rows 0..2 (xyz) * length
    for (u32 i = 0; i < 16; ++i) {
        const double v = call_d(e, kTokReadFloat, tok, {F + 0x23});
        e.wf(M + 4 * i, (float)v);
    }
    {
        const float m0 = e.rf(M), m1 = e.rf(M + 4), m2 = e.rf(M + 8);
        R acc = (R)m1 * (R)m1 + (R)m0 * (R)m0;
        acc = acc + (R)m2 * (R)m2;
        const float sq = st(acc);
        const float len = ((double)sq > 1e-10) ? (float)std::sqrt((double)sq) : 0.0f;   // jbe: NaN -> 0
        call_v(e, kOrtho, M, {});
        static const u8 idx[9] = {0, 1, 2, 4, 5, 6, 8, 9, 10};
        for (int k = 0; k < 9; ++k) e.wf(M + 4u * idx[k], mul_st<R>(e.rf(M + 4u * idx[k]), len));
    }
    expect(::game::exe::var::rdata::rdata_CE5698);
    if (cmpi(peek(), ::game::exe::var::text::template_) == 0) {   // template <name> ;
        call_v(e, kTokConsume, tok, {});
        call_i(e, kTokRead, tok, {});
        expect(::game::exe::var::rdata::rdata_CE5698);
    }
    u32 uid = 0;
    if (cmpi(peek(), ::game::exe::var::text::uid) == 0) {   // uid <int> ;
        call_v(e, kTokConsume, tok, {});
        uid = call_i(e, kTokReadInt, tok, {F + 0x23});
        expect(::game::exe::var::rdata::rdata_CE5698);
    }
    expect(::game::exe::var::text::properties);                     // properties
    const u32 bp = call_i(e, kNew, 0, {0x114});
    e.w32(F + 0x14, bp);
    eh8(2);
    const u32 bag = bp ? call_i(e, kBagCtor, bp, {0}) : 0;
    eh8(0);
    if (cmpi(peek(), ::game::exe::var::rdata::rdata_CE5850) == 0) {   // ( name name ... )
        call_v(e, kTokConsume, tok, {});
        do {
            const u32 t = call_i(e, kTokRead, tok, {});
            const u32 v = call_i(e, kLookupName, e.r32(kNameTable), {t});
            call_v(e, kBagMerge, bag, {v, 1});
        } while (cmpi(peek(), ::game::exe::var::rdata::rdata_CE584C) != 0);
        expect(::game::exe::var::rdata::rdata_CE584C);
    }
    cmpi(peek(), ::game::exe::var::rdata::rdata_CE4D38);               // result unused in the exe
    call_v(e, kBagParse, bag, {tok, 1, 0});
    if (uid) {
        const u32 c144 = e.r32(s + 0x144);
        const u32 cls = node ? e.r32(e.r32(F + 0x24)) : 0;
        u32 sv = ::game::exe::var::strings::empty;
        if (c144 && cls == 0x44) {
            u32 nm = e.r32(s + 0x148);
            if (!nm) nm = ::game::exe::var::data::data_E18560;
            sv = call_i(e, kFormatStatic, 0, {::game::exe::var::text::s_LS_i_trn, nm, uid});
        }
        call_v(e, kBagAddStr, bag, {::game::exe::var::text::EXTDATAPATH, sv});
    }

    // memreview: a property that only the template Common brings: an entity without it reads as not hidden, party 0 (the exe read address 0Ch)
    auto hidden = [&]() { const u32 p = call_i(e, kBagFind, bag, {::game::exe::var::text::Hidden}); return p != 0 && e.r8(p + 0xC) != 0; };
    const u8 t4 = e.r8(s + 4);
    e.w8(F + 0x1B, 1);
    e.w32(F + 0x14, 0);
    e.w8(F + 0x13, 0);
    const bool skip = t4 && hidden();
    if (!skip && (u8)a20 && should_generate(e, s, F, a1, a2, bag, pm, 0)) {
        if ((u8)a21) {
            const u32 f = call_i(e, kBagFind, bag, {::game::exe::var::planes::nameType});
            const u32 ce = e.r32(F + 0x24);
            bool special = true;
            if (f) {
                static const u32 ids[6] = {0x47, 0x19, 0x1B, 0x1C, 0x34, 0x4D};
                special = false;
                for (int k = 0; k < 6 && !special; ++k) {
                    const u32 nm = call_i(e, kIdToName, e.r32(kSceneDb), {e.r32(ce)});
                    special = call_i(e, kNameToId, s, {nm}) == ids[k];
                }
                if (!special) {
                    const u32 f2 = call_i(e, kBagFind, bag, {::game::exe::var::planes::nameType});
                    call_v(e, kPreload, e.r32(f2 + 0xC), {});
                    const u32 nm = call_i(e, kIdToName, e.r32(kSceneDb), {e.r32(ce)});
                    call_v(e, kMpStock, s, {bag, nm});
                    const u32 fn8 = e.r32(ce + 8);
                    e.w8(F + 0x13, 1);
                    call_v(e, fn8, bag, {});
                }
            }
            if (special) {
                const u32 id = e.r32(ce);
                if (id == 0x4D || id == 0x44) {
                    const u32 nm = call_i(e, kIdToName, e.r32(kSceneDb), {id});
                    call_v(e, kMpStock, s, {bag, nm});
                    const u32 fn8 = e.r32(ce + 8);
                    e.w8(F + 0x13, 1);
                    call_v(e, fn8, bag, {});
                }
            }
        } else {
            // create: class entry [+4](ECX = class id, EDX = token buffer, a1, &M, bag, a2) callee pops 10h
            const u32 ce = e.r32(F + 0x24);
            const u32 ca[4] = {a1, M, bag, a2};
            const u32 cls = e.r32(ce), fn4 = e.r32(ce + 4);
            const u32 ent = e.call(fn4, cls, ca, 4, RET_EAX, F + kTokBuf).eax;
            e.w32(F + 0x14, ent);
            if (ent) {
                const u32 q = call_i(e, kNew, 0, {0xC});
                e.w32(F + 0x2C, q);
                eh8(3);
                const u32 r = q ? call_i(e, kBagRefCtor, q, {bag}) : 0;
                eh8(0);
                e.w32(ent + 0xC0, r);
            }
        }
    }

    // Hidden pass
    if (hidden() && (u8)a20 &&
        should_generate(e, s, F, a1, a2, bag, pm, 1)) {
        call_v(e, e.r32(e.r32(F + 0x24) + 8), bag, {});
        const u32 found = call_i(e, kBagFind, bag, {::game::exe::var::planes::nameParty}), party = found ? e.r32(found + 0xC) : 0;
        if (!(u8)a21) {
            const u32 q = call_i(e, kNew, 0, {0x5C});
            e.w32(F + 0x2C, q);
            eh8(4);
            u32 rec = 0;
            if (q) {
                const u32 nm = a1 ? call_i(e, vfn(e, a1, 0x10), a1, {}) : ::game::exe::var::strings::empty;
                call_i(e, kStrAssign, F + 0x24, {nm});
                eh8(5);
                e.w32(F + 0x44, 1);
                rec = call_i(e, kHiddenCtor, q, {bag, e.r32(F + 0x38), F + kTokBuf, party, M, F + 0x24});
            }
            // pair<NativeString, ptr>(NativeString(token) by value, rec)
            const u32 tmp = e.local(8);
            eh32(6);
            call_i(e, kStrAssign, tmp, {F + kTokBuf});
            const u32 pa[2] = {e.r32(tmp), e.r32(tmp + 4)};
            const u32 pr = e.call(kPairCtor, F + 0x88, pa, 2, RET_EAX, rec).eax;
            eh32(7);
            call_i(e, kPairCopy, F + 0x2C, {pr});
            eh8(8);
            call_v(e, kMapInsert, s + 0x18, {F + 0x94, F + 0x2C});
            eh8(7);
            str_free(e, F + 0x2C);
            eh8(6);
            str_free(e, F + 0x88);
            eh32(0);
            if (e.r8(F + 0x44) & 1) str_free(e, F + 0x24);
            e.w8(F + 0x1B, 0);
        }
    }

    const bool keep = e.r32(F + 0x14) != 0 || ((u8)a21 && e.r8(F + 0x13));
    e.w8(F + 0x24, keep ? 1 : 0);
    // entity { ... } children: recursion with M * parent
    while (cmpi(peek(), ::game::exe::var::text::entity) == 0) {
        call_v(e, kTokConsume, tok, {});
        u32 out, f21;
        if ((u8)a21) {
            out = call_i(e, kMatMul, M, {F + 0x160, pm});
            f21 = a21;
        } else {
            out = call_i(e, kMatMul, M, {F + 0x120, pm});
            f21 = 0;
        }
        u32 ra[22];
        ra[0] = tok;
        ra[1] = e.r32(F + 0x14);
        ra[2] = a2;
        ra[3] = a3;
        for (int i = 0; i < 16; ++i) ra[4 + i] = e.r32(out + 4u * i);
        ra[20] = e.r32(F + 0x24);
        ra[21] = f21;
        e.call(kSelf46CF40, s, ra, 22, RET_VOID);
    }
    expect(::game::exe::var::rdata::rdata_CE4CD4);
    if (e.r8(F + 0x1B) && bag) call_v(e, vfn(e, bag, 0), bag, {1});
    if (const u32 d = e.r32(F + 0x38)) call_v(e, kFreeB, 0, {d});
    eh32(0xFFFFFFFFu);
    str_free(e, F + 0x3C);
    e.local_release(mark);
}

}  // namespace w1
}  // namespace vfsa
