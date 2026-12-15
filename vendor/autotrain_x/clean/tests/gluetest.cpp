// gluetest: typed calls to guest addresses (guestfn.h), the entry adapter (entry.h) and the special registers of physics_port, against expected words.
// A fake guest function (call) writes down what it got and answers.
#include <tuple>
#include "../guestfn.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdio>
namespace x32 {
static Cpu g_c; Cpu* cur() { return &g_c; }
static struct { u32 va, ecx, edx, a[12]; } got; static u32 g_pop; static bool g_st;
void call(Cpu& c, u32 t) {
    got = {t, c.ecx, c.edx}; for (int i = 0; i < 12; ++i) got.a[i] = m32(c.esp + 4 + 4 * i);
    if (m32(c.esp) != 0xC0DE) { puts("return address"); exit(1); }
    c.eax = 0x80000102; c.edx = 0x55; c.ecx = 0x66; c.ebx = 1; c.esi = 2; c.edi = 3; c.ebp = 4; if (g_st) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = 1.5; } c.esp += 4 + g_pop;
}
Fn core_fn(u32) { return nullptr; }
double slow_add(double a, double b) { return a + b; }
void glog(const char* f, ...) {} [[noreturn]] void gstop(Cpu*, const char* f, ...) { puts(f); exit(3); }
Rep::Rep(u32 v, const char* m, const char* n, Fn f) : va(v), module(m), name(n), fn(f), next(nullptr) {}
}
using namespace x32;
#define ONE(cc, f) do { static const Abi row[] = { X64_ABI(cc, ::f) }; row[0].fn(c); is(true, ""); } while (0)
static int bad, n; static void is(bool ok, const char* what) { ++n; if (!ok) { ++bad; printf("WRONG %s\n", what); } }
static u32 f2u(float f) { u32 u; memcpy(&u, &f, 4); return u; }
static struct { u32 a; float b; u8 c; double d; s16 e; u32* p; } in;
static float __fastcall entry1(u32 a, u32 p, float b, u8 c, double d) { in.a = a; in.p = (u32*)(uintptr_t)p; in.b = b; in.c = c; in.d = d; cur()->ecx = 9; return 2.25f; }
static u8 __fastcall entry2(u32 a, float b, u32 edx) { in.a = a; in.b = b; in.p = (u32*)(uintptr_t)edx; return 1; }
static s16 __stdcall entry3(float a, s16 e) { in.b = a; in.e = e; return -2; }
struct V3 { float x, y, z; }; static V3 vin; static u32 __cdecl entry4(V3 v, u32 a) { vin = v; in.a = a; return 77; }
int main() {
    char* mem = (char*)VirtualAlloc((void*)0x10000000, 0x10000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE); if (!mem) return 9;
    Cpu& c = *cur(); const u32 top = 0x10008000; auto reset = [&](u32 pop, bool st) { g_pop = pop; g_st = st; c = Cpu{}; c.esp = top; c.ebx = 11; c.esi = 12; c.edi = 13; c.ebp = 14; };
    auto kept = [&] { return c.esp == top && c.ebx == 11 && c.esi == 12 && c.edi == 13 && c.ebp == 14 && (c.top & 7) == 0; };
    reset(12, false); { GuestFn<CC_FASTCALL, u32(u32, u32, float, u32, u8)> f(0x401000u); const u32 r = f(1, 2, 3.5f, 4, 0xFE); is(r == 0x80000102 && got.ecx == 1 && got.edx == 2 && got.a[0] == f2u(3.5f) && got.a[1] == 4 && got.a[2] == 0xFE && kept(), "fastcall"); }
    reset(8, true); { GuestFn<CC_THISCALL, float(void*, int, float)> f(0x401000u); const float r = f((void*)0x1234, -5, 1.f); is(r == 1.5f && got.ecx == 0x1234 && got.a[0] == (u32)-5 && got.a[1] == f2u(1.f) && kept(), "thiscall float"); }
    reset(0, false); { GuestFn<CC_CDECL, bool(double, V3)> f(0x401000u); const bool r = f(2.0, V3{1, 2, 3}); double d; memcpy(&d, got.a, 8); is(r && d == 2.0 && got.a[2] == f2u(1) && got.a[4] == f2u(3) && kept(), "cdecl double, struct"); }
    reset(4, false); { GuestFn<CC_FASTCALL, void(float, u32, u32)> f(0x401000u); f(1.f, 7, 8); is(got.ecx == 7 && got.edx == 8 && got.a[0] == f2u(1.f) && kept(), "fastcall, float first"); }
    reset(0, false); { GuestFn<CC_STDCALL, u64()> f(0x401000u); is(f() == 0x5580000102ull && kept(), "64-bit result"); }
    { GuestFn<CC_FASTCALL, u32(float, s16)> h((const void*)+[](float, s16 e) -> u32 { return (u32)e * 2; }); is(h(1.f, 21) == 42, "host function called directly"); }
    reset(0, false); { m32(top + 4) = f2u(1.25f); m32(top + 8) = 0xABCDEF07; const double d = 9.5; memcpy(gp(top + 12), &d, 8); c.ecx = 0x111; c.edx = 0x222;
        ONE(CC_FASTCALL, entry1); is(in.a == 0x111 && (uintptr_t)in.p == 0x222 && in.b == 1.25f && in.c == 7 && in.d == 9.5, "entry1 in");
        is(c.esp == top + 4 + 16 && c.ecx == 0x111 && c.edx == 0x222 && (c.top & 7) == 7 && c.st[7] == 2.25, "entry1 out"); }
    reset(0, false); { m32(top + 4) = f2u(-1.f); c.eax = 0x11223344; c.ecx = 5; c.edx = 6; ONE(CC_FASTCALL, entry2); is(in.a == 5 && in.b == -1.f && (uintptr_t)in.p == 6 && (c.eax & 0xFF) == 1 && c.esp == top + 8, "entry2"); }
    reset(0, false); { m32(top + 4) = f2u(4.f); m32(top + 8) = 0xFFFF; ONE(CC_STDCALL, entry3); is(in.b == 4.f && in.e == -1 && c.eax == (u32)-2 && c.esp == top + 12, "entry3"); }
    reset(0, false); { for (int i = 0; i < 4; ++i) m32(top + 4 + 4 * i) = i == 3 ? 99 : f2u((float)i); ONE(CC_CDECL, entry4); is(vin.y == 1 && vin.z == 2 && in.a == 99 && c.eax == 77 && c.esp == top + 4, "entry4 struct by value"); }
    printf("gluetest: %d checks, %d wrong\n", n, bad); return bad != 0;
}
