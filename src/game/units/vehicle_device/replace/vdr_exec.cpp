// vdr_exec.cpp - B10 REPLACE executor (claude2 b10_class_replace, 09/12/2026). CHUA THU trong game.
// x86 only. Runs a plan (vdr_plan.h) by calling the exe's own functions at their fixed addresses. No CRT, no heap,
// no thread state, no exceptions: the same source is linked into bsp_ultra.dll and into out\vdr_exec_emu.dll (a
// fixed-base image without imports that test\emu_replace.py maps into Unicorn next to the real exe bytes).
//
//   extern "C" uint32_t __cdecl vdx_Run(const uint8_t* plan, uint32_t size, uint32_t* result)
//     returns an ExecStatus; *result = the class pointer (OP_PUBLISH) or 0 (OP_RETNULL).
//
// Conventions (checked in the exe, tools\conv_check.py): every helper takes ECX (and EDX where noted) and pops its own
// stack arguments (ret N) or has none, and keeps EBX/ESI/EDI/EBP. __fastcall function pointers match that: ECX, EDX,
// then the stack arguments right to left, callee pops. Where the exe function ignores EDX the value passed is 0.
// The plan is validated (header, op count, every string inside the pool) before the first call.
#include <cstdint>
#include <intrin.h>

#include "vdr_plan.h"

namespace {
using u32 = uint32_t;
using namespace vdr;

typedef u32(__fastcall* F0)(u32 ecx, u32 edx);
typedef u32(__fastcall* F1)(u32 ecx, u32 edx, u32 a1);
typedef u32(__fastcall* F2)(u32 ecx, u32 edx, u32 a1, u32 a2);
struct Proto16 { u32 w[4]; };
typedef u32(__fastcall* FFake)(u32 ecx, u32 edx, u32 n, Proto16 proto);   // 87C920 ret 14h
typedef u32(__cdecl* FNew)(u32 size);                                      // BF681B
typedef long(__stdcall* FIl)(volatile long*);                              // kernel32 Interlocked* through the exe IAT

inline u32& M(u32 a) { return *reinterpret_cast<u32*>(uintptr_t(a)); }
inline uint8_t& M8(u32 a) { return *reinterpret_cast<uint8_t*>(uintptr_t(a)); }
inline u32 P(const void* p) { return u32(uintptr_t(p)); }
inline u32 Rd32(const uint8_t* p) { return u32(p[0]) | u32(p[1]) << 8 | u32(p[2]) << 16 | u32(p[3]) << 24; }

// handle assignment of the readers (e.g. 0087CFB4..0087CFEE): new != old: store, AddRef(new), Release(old)
inline void Release(u32 h) {
    if (h && reinterpret_cast<FIl>(M(exe::IatInterlockedDecrement))(reinterpret_cast<volatile long*>(uintptr_t(h + 4))) == 0)
        reinterpret_cast<F0>(M(M(h)))(h, 0);   // vtable slot 0, ECX = handle
}
inline void Assign(u32 field, u32 h) {
    const u32 old = M(field);
    if (old == h) return;
    M(field) = h;
    if (h) reinterpret_cast<FIl>(M(exe::IatInterlockedIncrement))(reinterpret_cast<volatile long*>(uintptr_t(h + 4)));
    Release(old);
}
inline void ReleaseTmp(u32* tmp) {   // release of the temporary handle, then zero (0087CFF0..0087D018)
    if (*tmp) { Release(*tmp); *tmp = 0; }
}

struct OpRec { uint8_t op, base; u32 off, a, b, c; };
inline OpRec ReadOp(const uint8_t* p) {
    return OpRec{p[0], p[1], u32(p[2]) | u32(p[3]) << 8, Rd32(p + 4), Rd32(p + 8), Rd32(p + 12)};
}
}  // namespace

extern "C" u32 __cdecl vdx_Run(const uint8_t* plan, u32 size, u32* result) {
    *result = 0;
    if (size < kHeader || Rd32(plan) != kMagic || Rd32(plan + 4) != kVersion) return EX_BADPLAN;
    const u32 nops = Rd32(plan + 8), opsAt = Rd32(plan + 12), strAt = Rd32(plan + 16), strSize = Rd32(plan + 20);
    if (opsAt != kHeader || nops == 0 || nops > 100000 || opsAt + nops * kOpSize != strAt || strAt + strSize != size) return EX_BADPLAN;
    const uint8_t* pool = plan + strAt;
    // validate everything before the first exe call (a bad plan must not leave a half-built class)
    bool sawEnd = false;
    for (u32 i = 0; i < nops; ++i) {
        const OpRec o = ReadOp(plan + opsAt + i * kOpSize);
        if (o.op >= OP_COUNT || o.base > BASE_ELEM || o.off > 0x400) return EX_BADPLAN;
        u32 s = kNoStr, n = 0;
        if (o.op == OP_STRDUP) s = o.a;
        if (o.op == OP_NSSET || o.op == OP_EFXNAME_IFNULL || o.op == OP_MESH) { s = o.a; n = o.b; if (s == kNoStr) return EX_BADPLAN; }
        if (o.op == OP_EMBER) { s = o.b; n = o.c; }
        if (s != kNoStr) {
            if (s >= strSize) return EX_BADPLAN;
            u32 e = s;
            while (e < strSize && pool[e]) ++e;   // NUL inside the pool
            if (e >= strSize) return EX_BADPLAN;
            if (o.op != OP_STRDUP && e - s != n) return EX_BADPLAN;
        }
        if (o.op == OP_NEW && o.a >= 7) return EX_BADPLAN;
        if (o.op == OP_END) { sawEnd = i == nops - 1; break; }
    }
    if (!sawEnd) return EX_BADPLAN;

    u32 obj = 0, elem = 0;
    for (u32 i = 0; i < nops; ++i) {
        const OpRec o = ReadOp(plan + opsAt + i * kOpSize);
        const u32 base = o.base == BASE_ELEM ? elem : obj;
        if (o.op != OP_END && o.op != OP_SETGOT && o.op != OP_RETNULL && o.op != OP_NEW && !obj) return EX_NOOBJ;
        if (o.base == BASE_ELEM && !elem && (o.op == OP_W32 || o.op == OP_W8 || o.op == OP_EFX || o.op == OP_EFXNAME_IFNULL ||
                                            o.op == OP_BULLETCLS)) return EX_NOELEM;
        switch (o.op) {
        case OP_END: return EX_OK;
        case OP_SETGOT: {   // 004430D3..0044316C, 0044339D..004433CA
            u32 g[5] = {0, 0, 0, 0, 0}, dc[5] = {0, 0, 0, 0, 0}, row[5] = {0, 0, 0, 0, 0}, ns[2] = {0, 0};
            reinterpret_cast<F1>(exe::LuaGlobals)(M(exe::World) + exe::WorldLuaOwner, 0, P(g));
            reinterpret_cast<F2>(exe::LuaGetByName)(P(g), 0, P(dc), exe::StrDeviceClass);
            reinterpret_cast<F2>(exe::LuaGetByIndex)(P(dc), 0, P(row), o.a);
            reinterpret_cast<F1>(exe::NsFromCStr)(P(ns), 0, exe::StrGot);
            reinterpret_cast<F2>(exe::LuaSetBoolean)(P(row), 0, P(ns), 1);
            reinterpret_cast<F0>(exe::NsFree)(P(ns), 0);
            reinterpret_cast<F0>(exe::LuaRelease)(P(row), 0);
            reinterpret_cast<F0>(exe::LuaRelease)(P(dc), 0);
            reinterpret_cast<F0>(exe::LuaRelease)(P(g), 0);
            break;
        }
        case OP_RETNULL: *result = 0; break;
        case OP_NEW: {   // 004431A7..00443330
            const TypeInfo& t = kTypes[o.a];
            obj = reinterpret_cast<FNew>(exe::OperatorNew)(t.size);
            if (!obj) return EX_NEWFAILED;
            reinterpret_cast<F0>(t.ctor)(obj, 0);
            if (t.vptrAfter) M(obj) = t.vptrAfter;
            break;
        }
        case OP_STRDUP: M(obj + o.off) = reinterpret_cast<F0>(exe::StrDup)(o.a == kNoStr ? 0 : P(pool + o.a), 0); break;
        case OP_NSSET: {   // 0087CB73..0087CB94
            const u32 ns = obj + o.off;
            reinterpret_cast<F2>(exe::NsResize)(ns, 0, o.b, 1);
            if (o.b && M(ns + 4)) __movsb(reinterpret_cast<unsigned char*>(uintptr_t(M(ns + 4))), pool + o.a, M(ns));
            break;
        }
        case OP_W32: M(base + o.off) = o.a; break;
        case OP_W8: M8(base + o.off) = uint8_t(o.a); break;
        case OP_SECPUSH: {   // 0087CE00..0087CEB6
            u32 proto[12];
            __stosd(reinterpret_cast<unsigned long*>(proto), 0, 12);
            proto[10] = proto[11] = ::game::exe::floatBits(1e+01f);   // 10.0f [00CE38B8]
            reinterpret_cast<F1>(exe::SecPushBack)(obj + 0x18, 0, P(proto));
            proto[0] = ::game::exe::var::rdata::rdata_D0DF04;
            ReleaseTmp(&proto[9]);
            const u32 last = M(obj + 0x20);
            if (!last) return EX_NOELEM;
            elem = last - 0x30;
            break;
        }
        case OP_FAKEPUSH: {   // 0087D2BB..0087D337
            const u32 vec = obj + 8, first = M(vec + 4);
            const u32 n = first ? (M(vec + 8) - first) >> 4 : 0;
            Proto16 p{{::game::exe::floatBits(-1.0f), 0xFFFFFFFFu, 0, 0}};   // {-1.0f, -1, (stack garbage in the exe, overwritten), null}
            reinterpret_cast<FFake>(exe::FakeResize)(vec, 0, n + 1, p);
            if (!M(vec + 4)) return EX_NOELEM;
            elem = M(vec + 4) + 16 * n;
            break;
        }
        case OP_BULPUSH: {   // 00732C90..00732CAB
            const u32 n = M(obj + 0x78);
            reinterpret_cast<F1>(exe::BulletsResize)(obj + 0x74, 0, n + 1);
            if (!M(obj + 0x74)) return EX_NOELEM;
            elem = M(obj + 0x74) + 0x48 * n;
            break;
        }
        case OP_EFX: {
            u32 tmp = 0;
            reinterpret_cast<F1>(exe::Effect)(P(&tmp), o.a, o.b);
            Assign(base + o.off, tmp);
            ReleaseTmp(&tmp);
            break;
        }
        case OP_EFXNAME_IFNULL: {   // 0087D031..0087D0F6
            if (M(base + o.off)) break;
            u32 ns[2] = {0, 0}, tmp = 0;
            reinterpret_cast<F1>(exe::NsFromCStr)(P(ns), 0, P(pool + o.a));
            reinterpret_cast<F1>(exe::EffectByName)(P(&tmp), P(ns), o.c);
            Assign(base + o.off, tmp);
            ReleaseTmp(&tmp);
            reinterpret_cast<F0>(exe::NsFree)(P(ns), 0);
            break;
        }
        case OP_BULLETCLS: {   // 00731951..007319B8
            u32 tmp = 0;
            reinterpret_cast<F0>(exe::BulletClass)(P(&tmp), o.a);
            Assign(base + o.off, tmp);
            ReleaseTmp(&tmp);
            break;
        }
        case OP_MESH: {   // 00732B58..00732BA4
            u32 ns[2] = {0, 0};
            reinterpret_cast<F1>(exe::NsFromCStr)(P(ns), 0, P(pool + o.a));
            M(obj + o.off) = reinterpret_cast<F0>(exe::Mesh)(P(ns), 0);
            reinterpret_cast<F0>(exe::NsFree)(P(ns), 0);
            break;
        }
        case OP_EMBER: {   // 0087D5F0..0087D68A
            u32 ns[2] = {0, 0}, key = o.a;
            reinterpret_cast<F1>(exe::NsFromCStr)(P(ns), 0, P(pool + o.b));
            const u32 h = reinterpret_cast<F0>(exe::Soldier)(P(ns), 0);
            const u32 slot = reinterpret_cast<F1>(exe::EmberIndex)(obj + 0x60, 0, P(&key));
            M(slot + 0x40) = h;
            reinterpret_cast<F0>(exe::NsFree)(P(ns), 0);
            break;
        }
        case OP_PUBLISH: {   // 0044334F..00443373
            M(obj + 0x6C) = o.a;
            const u32 reg = reinterpret_cast<F0>(exe::Registry)(0, 0);
            if (int32_t(o.a) >= int32_t(M(reg + 8))) reinterpret_cast<F1>(exe::RegistryResize)(reg + 4, 0, o.a + 1);
            M(M(reg + 4) + 4 * o.a) = obj;
            *result = obj;
            break;
        }
        default: return EX_BADOP;
        }
    }
    return EX_BADPLAN;   // no OP_END (checked above; unreachable)
}
