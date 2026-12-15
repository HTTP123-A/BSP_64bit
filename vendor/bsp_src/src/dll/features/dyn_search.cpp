// dyn_search.cpp - [dyn_physics] gjk: the physics world's collision search for two convex shapes, 0xC53010 and everything below it (0xC51EF0, 0xC3CC30,
// 0xC51C20, 0xC48BE0, the shapes' support functions), by modules\dyn_gjk\dyn_gjk.h (stage 11 lane C, 14/12/2026). CHUA THU in game.
//   0 = off (default) | 1 = compare: the exe's own code (exe_copy.h) answers and keeps its result, the new one must be equal in every bit |
//   2 = own: the new code answers; every check-th call runs as 1.
// The exe asks here from its job threads, one pair of shapes per call (about 170 calls per step), so the answer is computed in place: one question to
// BSP.exe per pair would cost far more than the search. The same source runs in 64 bits for the day when BSP.exe owns the bodies and the pairs.
#include <stdio.h>
#include "ultra.h"
#include "dyn_exe_copy_table.h"
#include "plane_law.h"                         // plaw::M, PcFlag
#include "../../modules/dyn_gjk/dyn_gjk.h"

namespace ultra::dyngjk {
extern const wchar_t* exeFile;
const wchar_t* exeFile;                         // the test's: the exe is not its own program file there
namespace {
using plaw::M; using Exe = execopy::Copy<execopy::DynCode>;
constexpr uint32_t kSearch = 0xC53010, kDirections = 0x109EA50;
int g_mode; uint32_t g_check; double g_us; Exe g_exe;   // g_exe: without scratch words, so all threads share it
struct Counters { volatile long calls, hit, pc24, own, old, compared, wrong, nan, kind[gjk::kKinds]; } g;
volatile long long g_tOurs, g_tExe; volatile long g_logs, g_whyLogs;
int64_t Now() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart; }

// nullptr = read; else why the exe has to do it
const char* Read(gjk::Shape& s, uint32_t at) {
    switch (M<uint32_t>(M<uint32_t>(at) + 0xC)) {                          // its support function says what it is
    case 0xC38970: s.kind = gjk::kSphere; break;
    case 0xC38470: s.kind = gjk::kBox; break;
    case 0xC38810: s.kind = gjk::kCylinder; break;
    case 0x405D80: s.kind = gjk::kTriangle; break;
    case 0xC385B0: s.kind = gjk::kHull; break;
    default: return "a kind of shape this code does not know";
    }
    const uint32_t body = M<uint32_t>(at + 4);
    if (!body) return "a shape without a body";
    plaw::Read(s.lo, at + 0xC, 24); plaw::Read(s.local, at + 0x34); plaw::Read(s.body, body + 8);
    if (s.kind == gjk::kHull) {
        const uint32_t h = M<uint32_t>(at + 0x210);
        s.hull = {reinterpret_cast<const gjk::HullVertex*>(static_cast<uintptr_t>(M<uint32_t>(h))), reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(M<uint32_t>(h + 0xC))),
                  reinterpret_cast<const int16_t*>(static_cast<uintptr_t>(h + 0x4A))};
    } else plaw::Read(s.size, at + 0x210, s.kind == gjk::kTriangle ? 36 : 12);
    return nullptr;
}
uint32_t RunExe(uint32_t fn, uint32_t poseA, uint32_t poseB, uint32_t shapeB, uint32_t solver, uint32_t contact, uint32_t shapeA) {
    uint32_t r;
    __asm {
        push shapeA
        push contact
        push solver
        mov ecx, poseA
        mov edx, shapeB
        mov eax, poseB
        call fn
        mov r, eax
    }
    return r & 0xFF;
}
void Flush();
void Often() { static volatile long last = static_cast<long>(GetTickCount()); const long now = static_cast<long>(GetTickCount()), was = last; if (now - was > 60000 && InterlockedCompareExchange(&last, now, was) == was) Flush(); }
uint32_t __stdcall Answer(uint32_t poseA, uint32_t poseB, uint32_t shapeB, uint32_t solver, uint32_t contact, uint32_t shapeA) {
    const long n = InterlockedIncrement(&g.calls);
    if ((n & 1023) == 1) Often();
    const uint32_t pcf = plaw::PcFlag();
    gjk::Shape a, b;
    const char* no = pcf == ~0u ? "x87 is neither at 24 nor at 53 bits" : Read(a, shapeA);
    if (!no) no = Read(b, shapeB);
    if (no) {
        InterlockedIncrement(&g.old);
        if (InterlockedIncrement(&g_whyLogs) <= 40) Log("GJK: shapes %08X (vtable %08X) and %08X (vtable %08X) by the exe's code: %s", shapeA, M<uint32_t>(shapeA), shapeB, M<uint32_t>(shapeB), no);
        return RunExe(g_exe.At(kSearch), poseA, poseB, shapeB, solver, contact, shapeA);
    }
    if (pcf) InterlockedIncrement(&g.pc24);
    InterlockedIncrement(&g.kind[a.kind]); InterlockedIncrement(&g.kind[b.kind]);
    float pa[12], pb[12]; plaw::Read(pa, poseA); plaw::Read(pb, poseB);
    gjk::Contact c;
    const int64_t t0 = Now();
    const bool hit = gjk::Intersect(pcf ? 24 : 53, a, pa, b, pb, *reinterpret_cast<const gjk::Directions*>(static_cast<uintptr_t>(kDirections)), c);
    const int64_t t1 = Now(); InterlockedExchangeAdd64(&g_tOurs, t1 - t0);
    if (hit) InterlockedIncrement(&g.hit);
    if (g_mode == 2 && !(g_check && n % g_check == 0)) {
        if (hit) { M<uint32_t>(contact) = 1; memcpy(&M<uint8_t>(contact + 4), &c, sizeof c); }
        InterlockedIncrement(&g.own);
        return hit;
    }
    const uint32_t want = RunExe(g_exe.At(kSearch), poseA, poseB, shapeB, solver, contact, shapeA);
    InterlockedExchangeAdd64(&g_tExe, Now() - t1);
    InterlockedIncrement(&g.compared);
    bool same = (want != 0) == hit; int nan = 0;
    const auto *x = &M<uint32_t>(contact + 4), *y = reinterpret_cast<const uint32_t*>(&c);
    for (int i = 0; same && hit && i < 9; ++i) if (x[i] != y[i]) { if ((x[i] & 0x7FFFFFFF) > 0x7F800000 && (y[i] & 0x7FFFFFFF) > 0x7F800000) ++nan; else same = false; }
    if (nan) InterlockedIncrement(&g.nan);
    if (same) return want;
    InterlockedIncrement(&g.wrong);
    if (InterlockedIncrement(&g_logs) > 40) return want;
    const float* e = &M<float>(contact + 4);
    Log("GJK DIFF x87=%d kinds %u %u: exe %u ours %d; exe a %.9g %.9g %.9g b %.9g %.9g %.9g n %.9g %.9g %.9g | ours a %.9g %.9g %.9g b %.9g %.9g %.9g n %.9g %.9g %.9g | pose a %.9g %.9g %.9g b %.9g %.9g %.9g", pcf ? 24 : 53, a.kind, b.kind, want, hit,
        e[0], e[1], e[2], e[3], e[4], e[5], e[6], e[7], e[8], c.a[0], c.a[1], c.a[2], c.b[0], c.b[1], c.b[2], c.normal[0], c.normal[1], c.normal[2], pa[9], pa[10], pa[11], pb[9], pb[10], pb[11]);
    return want;
}
// bool 0xC53010(solver, contact, shapeA), and in registers ecx = pose of A, eax = pose of B, edx = shape B; ret 0Ch. Its callers know what it leaves
// alone, so everything but eax is kept, the xmm registers too.
__declspec(naked) void Hook() {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push edx
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        push dword ptr [ebp + 16]
        push dword ptr [ebp + 12]
        push dword ptr [ebp + 8]
        push edx
        push eax
        push ecx
        call Answer
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        mov edx, dword ptr [ebp - 8]
        mov ecx, dword ptr [ebp - 4]
        mov esp, ebp
        pop ebp
        ret 12
    }
}
void Flush() {
    const double n = g.calls ? g.calls : 1, c = g.compared ? g.compared : 1;
    Log("BSPCHECK gjk mode=%d calls=%ld touching=%ld x87_24=%ld own=%ld old_way=%ld compared=%ld gjk_bad=%ld nan_contacts=%ld | shapes: sphere=%ld box=%ld cylinder=%ld triangle=%ld hull=%ld | avg us: ours %.2f exe %.2f", g_mode, g.calls, g.hit, g.pc24, g.own,
        g.old, g.compared, g.wrong, g.nan, g.kind[0], g.kind[1], g.kind[2], g.kind[3], g.kind[4], g_tOurs * g_us / n, g_tExe * g_us / c);
}
}  // namespace

void Install() {                                // after dyn_physics
    const int m = IniInt("dyn_physics", "gjk", 0);
    if (m != 1 && m != 2) return;
    g_check = static_cast<uint32_t>(IniInt("dyn_physics", "gjk_check", 64));
    LARGE_INTEGER f; QueryPerformanceFrequency(&f); g_us = 1e6 / double(f.QuadPart);
    if (const char* no = execopy::FromFile(g_exe, exeFile)) { Log("ERROR GJK: search off: %s", no); return; }
    static const uint8_t kOrig[] = {0x83, 0xEC, 0x30, 0x56, 0x8B, 0x74, 0x24, 0x38};
    g_mode = m;
    if (!HookJmp("gjk: search of two convex shapes", kSearch, kOrig, sizeof kOrig, reinterpret_cast<const void*>(&Hook))) { g_mode = 0; Log("ERROR GJK: search off: 0xC53010 is not the exe's code"); return; }
    AddFlush(&Flush);
    for (uint32_t va : {0xC38970u, 0xC38470u, 0xC38810u, 0x405D80u, 0xC385B0u, 0xC358A0u}) if (M<uint8_t>(va) == 0xE9) Log("GJK: the support function %08X is a hook of ours: the compare asks it", va);
    Log("GJK: [dyn_physics] gjk=%d gjk_check=%u (CHUA THU)", m, g_check);
}
}  // namespace ultra::dyngjk
