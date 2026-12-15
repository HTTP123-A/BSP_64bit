// world_owner_link.h - hp of every unit is decided by BSP.exe (finish10_world_1412; flown as owner 14/12/2026).
// The DLL's hooks (0x879070 ApplyDamage, 0x877B90 setter) put one question at a time into the header fields reqSeq..aFor of world_link.h,
// the event "<section>_own" wakes BSP.exe's owner thread, the exe's own setter writes the answer. OwnDecide is the only formula: BSP.exe
// answers with it, and the DLL computes with it what BSP.exe cannot (no BSP.exe, timeout, object not published; counted).
// The DLL serialises its askers (lock) and never holds the lock while it runs exe code. Shared by the x86 DLL, x64 BSP.exe, offline test.
#pragma once
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include "world_link.h"

namespace wlink {

// The exe's setter 0x877B90 rule on bits, integer compares only (no FP: callable from the hook without touching the caller's x87 state):
// equal (fucompi, +0 == -0, NaN never equal) -> unchanged; else 0 > h -> +0; h > max -> max; else h (disassembly 0x877BAB..0x877C04).
inline bool BitsNan(uint32_t b) { return (b & 0x7FFFFFFFu) > 0x7F800000u; }
inline int32_t BitsOrd(uint32_t b) { return (b & 0x80000000u) ? -static_cast<int32_t>(b & 0x7FFFFFFFu) : static_cast<int32_t>(b); }
inline uint32_t SetterResultBits(uint32_t cur, uint32_t req, uint32_t mx) {
    if (BitsNan(req)) return req;
    if (!BitsNan(cur) && BitsOrd(req) == BitsOrd(cur)) return cur;
    if (BitsOrd(req) < 0) return 0u;
    if (!BitsNan(mx) && BitsOrd(req) > BitsOrd(mx)) return mx;
    return req;
}

// The 64-bit decision of 0x879070 UnitInstance_ApplyDamage(this, float dmg) ret 4, the part before its setter call. The DLL's hook
// also decides "no change" with it and asks BSP.exe only on a real change.
// R = the caller's x87 precision (float for PC24 = missions, double otherwise). false = early return (nothing written by the exe).
// In the x86 DLL this runs on SSE2 (MSVC default): the caller's x87 state is not touched.
inline uint32_t FBits(float f) { uint32_t b; memcpy(&b, &f, 4); return b; }
inline float FFrom(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }
template <class R> inline bool ApplyDamageNh(uint32_t hBits, uint32_t dmgBits, uint32_t armBits, uint32_t maxBits, uint32_t& nhBits) {
    const float dmg = FFrom(dmgBits), H0 = FFrom(hBits);
    uint32_t d = dmgBits;
    if (dmg > 0.0f) {                                                   // 8790B4 comiss; jbe
        if (0.0f >= H0) return false;                                   // 8790C1 comiss; jae
        const float a = FFrom(armBits);
        if (a > 0.0f) {
            const float oma = static_cast<float>(static_cast<R>(1) - static_cast<R>(a));                          // 8790EB
            const float thr = static_cast<float>((static_cast<R>(1) - static_cast<R>(oma)) * static_cast<R>(FFrom(maxBits)));   // 8790F7
            const R H = static_cast<R>(H0);
            if (static_cast<R>(thr) >= H) return false;                 // 879109 fcomi; jae
            const R diff = H - static_cast<R>(thr);                     // 879111
            if (static_cast<R>(dmg) > diff) d = FBits(static_cast<float>(diff));   // 879117
        }
    }
    nhBits = FBits(static_cast<float>(static_cast<R>(H0) - static_cast<R>(FFrom(d))));   // 879136
    return true;
}
inline bool CwIsPc24(uint32_t cw) { return ((cw >> 8) & 3u) == 0; }
struct OwnQuestion { uint32_t kind, key, value, hpBefore, hpMax, armour, netMode, dying, fpuCw, caller; };
struct OwnAnswer { uint32_t status = kOwnAnsPass, requested = 0, result = 0; };

// The decision: apply = damage after armour, then the setter's rule; setter = the setter's rule only.
inline OwnAnswer OwnDecide(const OwnQuestion& q) {
    OwnAnswer a;
    uint32_t req = q.value;
    if (q.kind == kOwnAskApply) {
        bool go = q.netMode != 2 && !q.dying;                          // 879070: client -> return; dying (+5Eh) -> return
        if (go) go = CwIsPc24(q.fpuCw) ? ApplyDamageNh<float>(q.hpBefore, q.value, q.armour, q.hpMax, req)
                                       : ApplyDamageNh<double>(q.hpBefore, q.value, q.armour, q.hpMax, req);
        if (!go) { a.status = kOwnAnsEarly; return a; }
    }
    a.status = kOwnAnsValue; a.requested = req; a.result = SetterResultBits(q.hpBefore, req, q.hpMax);
    return a;
}
// false = the call leaves +370h as it is (early return, or the setter's "equal"): nobody is asked
inline bool OwnChanges(const OwnQuestion& q) { const OwnAnswer a = OwnDecide(q); return a.status == kOwnAnsValue && a.result != q.hpBefore; }

// DLL side. Returns false on timeout (a = pass). usOut = the round trip in microseconds. The caller holds its ask lock.
inline bool OwnAsk(WorldHeader& h, HANDLE ev, const OwnQuestion& q, int64_t spinQpc, int64_t timeoutQpc, int64_t qpcFreq, OwnAnswer& a,
                   uint32_t& usOut) {
    LARGE_INTEGER t0; QueryPerformanceCounter(&t0);
    uint32_t n = h.reqSeq + 1; if (n == kOwnWriting || n == 0) n = 1;
    StoreRelease(&h.reqSeq, kOwnWriting);
    h.qKind = q.kind; h.qKey = q.key; h.qValue = q.value; h.qHpBefore = q.hpBefore; h.qHpMax = q.hpMax; h.qArmour = q.armour;
    h.qNetMode = q.netMode; h.qDying = q.dying; h.qFpuCw = q.fpuCw; h.qCaller = q.caller;
    StoreRelease(&h.reqSeq, n);
    if (ev) SetEvent(ev);
    bool ok = false;
    for (;;) {
        if (LoadAcquire(&h.ansSeq) == n) {
            a.status = h.aStatus; a.requested = h.aRequested; a.result = h.aResult;
            _ReadWriteBarrier();
            ok = h.aFor == n;
            break;
        }
        LARGE_INTEGER t; QueryPerformanceCounter(&t);
        const int64_t d = t.QuadPart - t0.QuadPart;
        if (d > timeoutQpc) break;
        if (d < spinQpc) _mm_pause(); else SwitchToThread();
    }
    LARGE_INTEGER t1; QueryPerformanceCounter(&t1);
    usOut = static_cast<uint32_t>((t1.QuadPart - t0.QuadPart) * 1000000 / (qpcFreq ? qpcFreq : 10000000));
    if (!ok) a = OwnAnswer();
    return ok;
}

// BSP.exe side: a new complete question? (last = the last question number answered or skipped)
inline bool OwnTake(const WorldHeader& h, uint32_t last, OwnQuestion& q, uint32_t& n) {
    n = LoadAcquire(&h.reqSeq);
    if (!n || n == kOwnWriting || n == last) return false;
    q.kind = h.qKind; q.key = h.qKey; q.value = h.qValue; q.hpBefore = h.qHpBefore; q.hpMax = h.qHpMax; q.armour = h.qArmour;
    q.netMode = h.qNetMode; q.dying = h.qDying; q.fpuCw = h.qFpuCw; q.caller = h.qCaller;
    _ReadWriteBarrier();
    return LoadAcquire(&h.reqSeq) == n;   // rewritten while copied: the asker gave up on n, skip it
}
inline void OwnPut(WorldHeader& h, uint32_t n, const OwnAnswer& a) {
    h.aStatus = a.status; h.aRequested = a.requested; h.aResult = a.result; h.aFor = n;
    StoreRelease(&h.ansSeq, n);
}

}  // namespace wlink
