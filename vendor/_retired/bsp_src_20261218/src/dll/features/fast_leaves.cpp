// fast_leaves.cpp - [fast_leaves]: the busiest tiny exe functions as naked leaves without the bridge (claude3 modern_algos_1312 p5, 13/12/2026).
// CHUA THU trong game. Code: fast_leaves_asm.h. Runs after every installer: it replaces the 5-byte jump of OUR OWN hook only; an address that is not
// hooked by us (module off, skipped by its ini list, changed bytes) is left alone and logged.
//   [fast_leaves]
//   enabled=0        0 = today's path | 1 = leaves | 2 = today's path runs, the leaf's result is compared with it (slow; counts differences)
//   mask=0x7FFFF     one bit per leaf in the order of fl_rows (FlId): 0 world sphere, 1 sphere transform, 2 view matrix, 3 matrix multiply, 4 matrix copy,
//                    5 accumulate abs, 6 light type, 7 rotating gun type, 8 cruiser type, 9 stream frequency, 10 pixel shader, 11 vertex shader,
//                    12 mesh element, 13 affine inverse, 14 effect job, 15 effect options, 16 normalize, 17 group sphere, 18 interpolation descriptor
// Log: "fast_leaves: ..." per address; BSPCHECK fastleaves_mode / calls / checked / bad.
#include "../ultra.h"
#include "fast_leaves_asm.h"
#include <cmath>
#include <cstring>

extern "C" {   // lift -> lift tables of three modules: they must forget an address whose jump no longer goes to their stub
extern volatile long ma32_direct_on, fx32_direct_on, rr32_direct_on;
int ma32_direct_build(); int fx32_direct_build(); int rr32_direct_build();
}

namespace ultra::fastleaves {
namespace {
using u32 = uint32_t;
volatile long g_checked[FL_COUNT], g_bad[FL_COUNT];
u32 g_old[FL_COUNT];          // where our jump went before (mode 2 runs it)
int g_mode = 0, g_installed = 0;

// ---- mode 2: [xmm0-7][pushad][back into the entry][id][return address][arguments]
struct Frame { float xmm[8][4]; u32 edi, esi, ebp, esp, ebx, edx, ecx, eax, back, id, ret, a[4]; };
static_assert(offsetof(Frame, id) == 164 && offsetof(Frame, a) == 172);

u32 Old(int i, u32 c, u32 d, const u32* a) {
    const u32 f = g_old[i];
    switch (fl_rows[i].args) {
    case 0: return reinterpret_cast<u32(__fastcall*)(u32, u32)>(f)(c, d);
    case 1: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32)>(f)(c, d, a[0]);
    case 2: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32)>(f)(c, d, a[0], a[1]);
    default: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32, u32)>(f)(c, d, a[0], a[1], a[2], a[3]);
    }
}
u32 Leaf(int i, u32 c, u32 d, const u32* a) {
    void* f = reinterpret_cast<void*>(fl_rows[i].leaf);
    switch (fl_rows[i].args) {
    case 0: return reinterpret_cast<u32(__fastcall*)(u32, u32)>(f)(c, d);
    case 1: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32)>(f)(c, d, a[0]);
    case 2: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32)>(f)(c, d, a[0], a[1]);
    default: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32, u32)>(f)(c, d, a[0], a[1], a[2], a[3]);
    }
}
bool Same(const float* x, const float* y, int n) {   // 1e-5 of the biggest number in the block (sums may cancel); NaN only against NaN
    float big = 0;
    for (int k = 0; k < n; ++k) if (x[k] == x[k] && std::fabs(x[k]) > big) big = std::fabs(x[k]);
    for (int k = 0; k < n; ++k) {
        if (x[k] == y[k] || (x[k] != x[k] && y[k] != y[k])) continue;
        if (!(std::fabs(x[k] - y[k]) <= 1e-5f * big)) return false;
    }
    return true;
}
template <class T> T& M(u32 a) { return *reinterpret_cast<T*>(a); }

// Rows * M, 4 floats per row (sphere = one row with w = 1, its 4th result is the radius). L 13/12: the a69 compare flight counted 23 of 704 million as different,
// nearly all "position * camera matrix": near the camera sums of +-10000 cancel to almost 0, so plain rounding is more than 1e-5 of the RESULT. The limit is now
// 1e-6 of the numbers that were ADDED (a float is good to 6e-8, about 7 roundings). g_moved: another thread changed an input between the two runs, no verdict.
volatile long g_moved;
bool WithinRounding(const float* rows, const float* m, const float* x, const float* y, int n) {
    const bool sphere = n == 4;
    for (int i = 0; i < n; i += 4)
        for (int j = 0; j < 4; ++j) {
            const float a = x[i + j], b = y[i + j];
            if (a == b || (a != a && b != b)) continue;
            float sum = 0;
            if (sphere && j == 3) sum = 10.0f * std::fabs(a);   // radius: nothing cancels
            else for (int k = 0; k < 4; ++k) sum += std::fabs((sphere && k == 3 ? 1.0f : rows[i + k]) * m[4 * k + j]);
            if (!(std::fabs(a - b) <= 1e-6f * sum)) return false;
        }
    return true;
}
bool Overlap(u32 a, u32 an, u32 b, u32 bn) { return a < b + bn && b < a + an; }
void LogFloats(const char* what, const float* v, int n) {
    for (int i = 0; i < n; i += 4) Log("fast_leaves:   %s %.9g %.9g %.9g %.9g", what, v[i], v[i + 1], v[i + 2], v[i + 3]);
}

extern "C" void __cdecl fl_compare(Frame* f) {
    const int i = static_cast<int>(f->id);
    const u32 c = f->ecx, d = f->edx;
    const u32* a = f->a;
    bool ok = true;
    float t[16], u[16];
    u32 r = f->eax;
    switch (i) {
    case FL_WORLD_SPHERE: case FL_GROUP_SPHERE: {
        const bool miss = !(M<u32>(c + 0x138) & 0x30) && !(i == FL_GROUP_SPHERE && M<uint8_t>(c + 0x175));
        r = Old(i, c, d, a);
        ok = r == c + 0x13C;
        // "valid" mark gone right after today's code set it: another thread moved the node meanwhile (B6DA07, B6DBC0 ... clear it). The leaf never
        // touches the node here, so this says nothing about it (the 4 differences of the A72 flight). No numbers to compare then: the matrix is moving
        if (const u32 mark = M<u32>(c + 0x138); !(mark & 0x30)) {
            static volatile long s_logged;
            InterlockedIncrement(&g_moved);
            if (InterlockedIncrement(&s_logged) <= 5)            // proof: the old code's answer, the mark when checked and a moment later, the thread
                Log("fast_leaves: mark cleared by another thread: %s node=%08X answer=%08X [+138]=%08X now %08X matrix valid %u tid %lu", fl_rows[i].name, c, r, mark, M<u32>(c + 0x138), (M<u32>(c + 0x5C) >> 1) & 1, GetCurrentThreadId());
        }
        else if (miss) {
            const u32 b[2] = {reinterpret_cast<u32>(t), c + 0xF0};
            Leaf(FL_SPHERE_XFORM, c + 8, 0, b);
            const float* const now = &M<float>(c + 0x13C);
            if (ok && !Same(now, t, 4) && !WithinRounding(&M<float>(c + 8), &M<float>(c + 0xF0), now, t, 4)) {
                std::memcpy(u, t, 16);                       // once more: the node's matrix may have moved between the two (other threads refresh it)
                Leaf(FL_SPHERE_XFORM, c + 8, 0, b);
                if (std::memcmp(u, t, 16)) InterlockedIncrement(&g_moved);
                else { ok = false; if (g_bad[i] < 5) { LogFloats("sphere", &M<float>(c + 8), 4); LogFloats("matrix", &M<float>(c + 0xF0), 16); LogFloats("today", now, 4); LogFloats("leaf", t, 4); } }
            }
        }
        break;
    }
    case FL_VIEW_MATRIX: r = Old(i, c, d, a); ok = r == c + 0x60 && (M<u32>(c + 0x5C) & 8); break;
    case FL_SPHERE_XFORM: case FL_MAT_MUL: {
        const int n = i == FL_MAT_MUL ? 16 : 4;
        const u32 dst = a[0];
        float rows[16], m[16], o[16];                        // the leaf runs on copies; the inputs are read again after the old call
        std::memcpy(rows, reinterpret_cast<const void*>(c), n * 4);
        std::memcpy(m, reinterpret_cast<const void*>(a[1]), 64);
        const u32 b[2] = {reinterpret_cast<u32>(t), reinterpret_cast<u32>(m)};
        Leaf(i, reinterpret_cast<u32>(rows), d, b);
        const bool inPlace = Overlap(dst, n * 4, c, n * 4) || Overlap(dst, n * 4, a[1], 64);
        r = Old(i, c, d, a);
        std::memcpy(o, reinterpret_cast<const void*>(dst), n * 4);
        ok = r == dst && (Same(o, t, n) || WithinRounding(rows, m, o, t, n));
        if (!ok && r == dst && !inPlace && (std::memcmp(rows, reinterpret_cast<const void*>(c), n * 4) || std::memcmp(m, reinterpret_cast<const void*>(a[1]), 64))) {
            InterlockedIncrement(&g_moved);
            ok = true;
        }
        if (!ok && g_bad[i] < 5) { LogFloats("row", rows, n); LogFloats("matrix", m, 16); LogFloats("today", o, n); LogFloats("leaf", t, n); }
        break;
    }
    case FL_MAT_COPY: {
        const u32 b[1] = {a[0]};
        Leaf(i, reinterpret_cast<u32>(t), d, b);
        r = Old(i, c, d, a);
        ok = r == c && Same(&M<float>(c), t, 16);
        break;
    }
    case FL_ACCUM_ABS: case FL_NORMALIZE_FLOOR:
        std::memcpy(t, reinterpret_cast<const void*>(c), 12);
        Leaf(i, reinterpret_cast<u32>(t), d, a);
        Old(i, c, d, a);
        ok = Same(&M<float>(c), t, 3);
        break;
    case FL_AFFINE_INVERSE:
        std::memcpy(u, reinterpret_cast<const void*>(d), 64);
        Old(i, c, d, a);
        if (c != d) { Leaf(i, reinterpret_cast<u32>(t), reinterpret_cast<u32>(u), a); ok = Same(&M<float>(c), t, 12) && Same(&M<float>(c + 48), t + 12, 4); }
        break;                                              // EAX stays
    case FL_STREAM_FREQ: {
        const u32 slot = c + ((a[0] + 0x178) << 4);
        Old(i, c, d, a);
        ok = M<u32>(slot) == a[1];
        break;
    }
    case FL_BIND_PS: case FL_BIND_VS: {                      // the leaf's decision "nothing to do" against the exe's bind counter
        const u32 cur = M<u32>(c + (i == FL_BIND_PS ? 0x176C : 0x1770)), counter = c + (i == FL_BIND_PS ? 0x1BBC : 0x1BC0), n = M<u32>(counter);
        const bool same = cur && a[0] ? M<u32>(cur + 8) == M<u32>(a[0] + 8) : cur == a[0];
        Old(i, c, d, a);
        ok = (M<u32>(counter) == n) == same;
        break;
    }
    case FL_LIGHT_IS_TYPE: r = Old(i, c, d, a); ok = (r & 0xFF) == (Leaf(i, c, d, a) & 0xFF); break;
    default: {                                               // pure reads (types, mesh element, singletons that exist after the old call)
        const u32 o = Old(i, c, d, a);
        r = o;
        ok = o == Leaf(i, c, d, a);
    }
    }
    f->eax = r;
    g_checked[i] = g_checked[i] + 1;
    if (!ok) {
        const long n = InterlockedIncrement(&g_bad[i]);
        if (n <= 5) Log("fast_leaves: DIFFERENT %s ecx=%08X edx=%08X a=%08X %08X ret=%08X", fl_rows[i].name, c, d, a[0], a[1], f->ret);
    }
}

extern "C" __declspec(naked) void __cdecl fl_shim() {        // called by the entry that MakeShim writes
    __asm {
        pushad
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        mov eax, esp
        push eax
        call fl_compare
        add esp, 4
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 128
        popad
        ret                                                  // to the entry's `add esp, 4 / ret n`
    }
}
// entry of mode 2, written as machine code: push id; call fl_shim; lea esp, [esp + 4]; ret n
uint8_t* MakeShim(int i) {
    static uint8_t* page;
    if (!page) page = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!page) return nullptr;
    uint8_t* const t = page + 32 * i;
    uint8_t* p = t;
    *p++ = 0x6A; *p++ = static_cast<uint8_t>(i);
    *p = 0xE8; const int32_t rel = static_cast<int32_t>(reinterpret_cast<u32>(&fl_shim) - (reinterpret_cast<u32>(p) + 5)); std::memcpy(p + 1, &rel, 4); p += 5;
    *p++ = 0x8D; *p++ = 0x64; *p++ = 0x24; *p++ = 0x04;
    *p++ = 0xC2; *p++ = static_cast<uint8_t>(4 * fl_rows[i].args); *p++ = 0;
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    return t;
}

void Report(CompStats& s) {
    long long calls = 0, checked = 0, bad = 0;
    for (int i = 0; i < FL_COUNT; ++i) { calls += static_cast<unsigned long>(fl_calls[i]); checked += static_cast<unsigned long>(g_checked[i]); bad += g_bad[i]; }
    s.calls = g_mode == 2 ? checked : calls; s.bad = bad; s.mode = g_mode == 2 ? "compare" : "replace";
    Log("BSPCHECK fastleaves_mode=%d fastleaves_on=%d fastleaves_calls=%lld fastleaves_checked=%lld fastleaves_bad=%lld fastleaves_moved=%ld", g_mode, g_installed, calls, checked, bad, g_moved);
    if (bad) for (int i = 0; i < FL_COUNT; ++i) if (g_bad[i]) Log("fast_leaves: %s bad=%ld of %ld", fl_rows[i].name, g_bad[i], g_checked[i]);
}
}  // namespace

void Install() {
    g_mode = IniInt("fast_leaves", "enabled", 0);
    if (g_mode != 1 && g_mode != 2) return;
    char text[32];
    IniString("fast_leaves", "mask", "0x7FFFF", text, sizeof text);
    const u32 mask = strtoul(text, nullptr, 0);
    for (int i = 0; i < FL_COUNT; ++i) {
        const FlRow& r = fl_rows[i];
        if (!(mask >> i & 1)) continue;
        uintptr_t old = 0;
        if (!HookIsOurs(r.va, &old)) { Log("fast_leaves: %08X %s is not our hook (module off or changed bytes), left alone", r.va, r.name); continue; }
        if (r.from && FlCrc(r.from, r.to) != r.crc) { Log("fast_leaves: %08X %s: exe code %08X-%08X was changed, left alone", r.va, r.name, r.from, r.to); continue; }
        g_old[i] = static_cast<u32>(old);
        const void* target = g_mode == 2 ? static_cast<const void*>(MakeShim(i)) : reinterpret_cast<const void*>(r.leaf);
        if (!target || !HookRetarget(r.name, r.va, target, g_mode == 2 ? &g_checked[i] : &fl_calls[i])) continue;
        ++g_installed;
        if (i == FL_SPHERE_XFORM && g_mode == 1) fl_x_sphere = reinterpret_cast<u32>(&fl_7c1180);
    }
    if (g_installed) {
        if (ma32_direct_on) ma32_direct_build();              // drop the replaced addresses: those calls go to the exe address = our leaf
        if (fx32_direct_on) fx32_direct_build();
        if (rr32_direct_on) rr32_direct_build();
        CompRegister("fastleaves", "replace", &Report);
    }
    Log("fast_leaves: enabled=%d mask=%08X, %d of %d installed - CHUA THU", g_mode, mask, g_installed, static_cast<int>(FL_COUNT));
}
}  // namespace ultra::fastleaves
