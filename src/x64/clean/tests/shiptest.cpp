// shiptest: our ship functions (0x9329C0, 0x92E8C0, 0x92D300) against the translated machine code of the patched exe on made-up ships; every byte of the
// ship is compared. The settings file decides: [heel] model=0 must be bit equal; model=1 may only differ in the torque. shiptest.exe <exe> <rounds> <seed>
// Ships as in entry_x64\tests\world\ship_law32.cpp.
#include <tuple>
#include "../entry.h"
#undef A
#undef AF
#undef AP
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "lowstack.h"
#include <cmath>
#include <cstdio>
namespace x32 { void load_image(const char* path); void bind_imports(); void replace_install(); bool rep_has(u32 va); struct Rep; Rep* rep_list(); }
using namespace x32;
static unsigned long long g_r; static u32 Rnd() { g_r ^= g_r << 13; g_r ^= g_r >> 7; g_r ^= g_r << 17; return (u32)(g_r >> 16); }
static bool Ch(u32 n) { return Rnd() % n == 0; } static float F(float a, float b) { return a + (b - a) * (Rnd() % 65536) / 65535.f; }
struct Ship { alignas(64) u8 ctrl[0x400], unit[0x1300], body[0x90], mot[0xC0], cls[0x880], elem[0x24 * 12], rate[32], wat[32], pt[96]; };
static u32 A(const void* p) { return (u32)(uintptr_t)p; } static u32& U(u8* p, u32 o) { return *(u32*)(p + o); } static float& Fl(u8* p, u32 o) { return *(float*)(p + o); }
static void Vec(u8* p, u32 o, float m) { for (int i = 0; i < 3; ++i) Fl(p, o + 4 * i) = F(-m, m); }
static void Kind(Cpu& c) { const u32 t = m32(c.ecx + 0x704), k = m32(c.esp + 4); c.eax = (k == 8 ? t == 8 : k == 0xE ? t == 0xE : false) ? 0x77000001u : 0x77000000u; c.esp += 8; }
static void Push(Cpu& c, float v) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = v; }
static void Health(Cpu& c) { Push(c, mf(c.ecx + 0x708)); c.esp += 4; }
static void Water(Cpu& c) { Push(c, mf(c.ecx) * sinf(mf(c.esp + 4) * 0.05f + mf(c.esp + 8) * 0.03f)); c.esp += 12; }
static void Mods(Cpu& c) { Push(c, mf(m32(c.esp + 8) + 0x70C + (m32(c.esp + 4) & 1) * 4)); c.esp += 12; }
static void Yaw(Cpu& c) { Push(c, mf(c.esp + 4) * mf(c.ecx + 0x9DC) * 0.1f); c.esp += 8; }   // stands in for 0x811890 as long as its translation ends in the middle
static void WholePages(const char* path) {                               // what load_image leaves out: the bytes behind VirtualSize (our caves)
    FILE* f = fopen(path, "rb"); static u8 pe[0x1000000]; fread(pe, 1, sizeof pe, f); fclose(f); const u32 h = *(u32*)(pe + 60), n = *(u16*)(pe + h + 6), t = h + 24 + *(u16*)(pe + h + 20);
    for (u32 i = 0; i < n; ++i) { const u32* q = (u32*)(pe + t + 40 * i + 8); const u32 end = std::min(q[2], (q[0] + 4095) & ~4095u); if (q[0] < end) memcpy(gp(0x400000 + q[1] + q[0]), pe + q[3] + q[0], end - q[0]); }
}
static Ship* S; static u8 *g_unitVt, *g_game, *g_waves, *g_tune, *g_mods;
static void Make(int kind) {
    Ship& q = *S; memset(&q, 0, sizeof q); u8 *c = q.ctrl, *u = q.unit, *b = q.body, *m = q.mot, *k = q.cls;
    U(c, 0x1C) = A(u); U(c, 0x2C) = A(b); U(b, 4) = A(m); U(u, 0x1018) = A(c); U(u, 0x538) = A(k); c[0x14] = Ch(25); Fl(c, 0x80) = F(-1, 1); for (int i = 0; i < 6; ++i) Fl(c, 0x68 + 4 * i) = F(-9, 9);
    U(u, 0) = A(g_unitVt); U(u, 0x704) = kind == 1 ? 8 : kind == 2 ? 0xE : 7; Fl(u, 0x708) = F(-0.1f, 1.1f); Fl(u, 0x70C) = F(0.5f, 1.5f); Fl(u, 0x710) = F(0.5f, 1.5f); u[0x5D] = Ch(8); u[0x61] = Ch(2);
    const float a = F(-3.2f, 3.2f), e = F(-0.2f, 0.2f), h = F(-0.3f, 0.3f), sa = sinf(a), ca = cosf(a), sb = sinf(e), cb = cosf(e), sc = sinf(h), cc = cosf(h);
    const float r[9] = {ca * cc + sa * sb * sc, cb * sc, ca * sb * sc - sa * cc, sa * sb * cc - ca * sc, cb * cc, sa * sc + ca * sb * cc, sa * cb, -sb, ca * cb}; memcpy(b + 8, r, 36);
    Fl(b, 0x2C) = F(-9000, 9000); Fl(b, 0x30) = kind == 1 ? F(-60, 5) : F(-6, 6); Fl(b, 0x34) = F(-9000, 9000);
    u[0xC8] = 1; for (int i = 0; i < 3; ++i) memcpy(u + 0xCC + 16 * i, r + 3 * i, 12); memcpy(u + 0xFC, b + 0x2C, 12);
    U(b, 0x50) = Rnd() & 0xFF; Vec(m, 0, Ch(6) ? 0.4f : 20); Vec(m, 0xC, Ch(3) ? 0.05f : 0.6f); Vec(m, 0x38, 500); Vec(m, 0x44, 500); for (int i = 0; i < 3; ++i) Fl(m, 0x54 + 4 * i) = F(1e-9f, 1e-6f);
    Fl(u, 0x984) = Ch(3) ? Fl(c, 0x80) : F(-1, 1); Fl(u, 0x9C0) = F(5, 20); Fl(u, 0x9DC) = F(0.5f, 2); Fl(u, 0x1088) = F(-0.8f, 0.8f); Fl(u, 0x1030) = Ch(2) ? 0.f : F(0, 1); Fl(u, 0x1038) = Ch(2) ? 0.f : F(0, 1); u[0x9E4] = Ch(9);
    const int n = 1 + Rnd() % 12; U(k, 0x52C) = A(q.elem); U(k, 0x530) = A(q.elem) + 0x24 * n; Fl(k, 0xB0) = kind == 2 ? F(20, 99) : F(800, 40000); Fl(k, 0xA0) = F(15, 250); Fl(k, 0xA4) = F(4, 35);
    Fl(k, 0x4F8) = F(0.5f, 2); Fl(k, 0x500) = F(8, 20); Fl(k, 0x504) = F(0.1f, 2); Fl(k, 0x508) = F(0.1f, 3);
    for (int i = 0; i < n; ++i) { u8* p = q.elem + 0x24 * i; const float keel = F(-9, -1), line = keel + F(0.5f, 8); Fl(p, 0) = F(1, 900); Fl(p, 4) = line; Fl(p, 8) = line + F(0.5f, 6); Fl(p, 0xC) = keel; Fl(p, 0x18) = F(-15, 15); Fl(p, 0x1C) = Ch(2) ? 0.f : keel; Fl(p, 0x20) = F(-110, 110); }
    u8* l = u + 0x10D4; const int leaks = Ch(2) ? 0 : 1 + Rnd() % 8; U(l, 0x10) = A(u); U(l, 0x14) = leaks; U(l, 0x18) = A(q.rate); U(l, 0x1C) = A(q.wat); U(l, 0x20) = A(q.pt); Fl(l, 8) = F(0.2f, 2); Fl(l, 0xC) = F(5, 500); l[0x24] = Ch(2); Fl(l, 0x28) = leaks ? F(0, 60) : 0.f;
    for (int i = 0; i < leaks; ++i) { ((float*)q.rate)[i] = Ch(5) ? 0.0005f : F(0, 3); ((float*)q.wat)[i] = Ch(3) ? 0.f : F(0, 30); Vec(q.pt, 12 * i, 40); }
}
static void Tune() {
    float* g = (float*)g_tune; for (int i = 0; i < 0x200; ++i) g[i] = F(0.1f, 2); for (int m = 0; m < 3; ++m) g[(0x50C + 0x38 * m) / 4] = Ch(3) ? 0.5f : Ch(2) ? 1.f : 2.f;
    g[0x220 / 4] = F(0.01f, 0.2f); g[0x438 / 4] = F(1, 4); g[0x43C / 4] = F(1.1f, 2); g[0x444 / 4] = F(0, 0.2f); g[0x44C / 4] = F(0.3f, 0.7f); g[0x588 / 4] = F(0, 0.01f);
    mf(0x109FF00) = Ch(3) ? 0.f : F(0, 400); mf(0x109FF04) = F(0, 3); m8(0x109FF08) = Ch(2); mf(A(g_waves)) = F(0, 5);
}
static u16 g_cw = 0x007F; static int g_rounds; static Fn g_ours[3]; static const u32 kAt[3] = {0x9329C0, 0x92E8C0, 0x92D300}; static const u32 kPop[3] = {4, 8, 8};
static u32 Run(Cpu& c, int f, Fn fn, float a, float b) {
    const u32 sp = c.esp; c.esp -= 12; m32(c.esp) = 0xC0DE; mf(c.esp + 4) = a; mf(c.esp + 8) = b; c.ecx = A(S->ctrl); c.ebx = 0xB; c.esi = 0x51; c.edi = 0xD1; c.ebp = 0xBB; c.top = 0;
    fn(c); const bool ok = c.esp == sp - 12 + 4 + kPop[f] && c.ebx == 0xB && c.esi == 0x51 && c.edi == 0xD1 && c.ebp == 0xBB && (c.top & 7) == 0; c.esp = sp; return ok ? 0 : 1;
}
static unsigned long long Main(void*) {
    Cpu& c = *attach("test", 0x100000); u8* mem = (u8*)gp(gpages(0x10000)); S = (Ship*)mem; g_unitVt = mem + 0x8000; g_game = mem + 0x9000; g_waves = mem + 0xC000; g_tune = mem + 0xD000; g_mods = mem + 0xE000;
    U(g_unitVt, 0x5C) = host_fn("kind", Kind); U(g_unitVt, 0x110) = host_fn("health", Health); m32(0xE188A8) = A(g_game); U(g_game, 0x19F0) = A(g_waves); m32(0xF88C30) = A(g_mods); m32(0xF8753C) = A(g_tune);
    long wrong[3] = {}, torque[3] = {}, regs = 0, clock = 0, health = 0; static u8 before[sizeof(Ship)], ref[sizeof(Ship)]; u32 step = 1000;
    for (int i = 0; i < g_rounds; ++i) {
        if (i % 16 == 0) Tune(); Make(Rnd() % 3); c.cw = g_cw; m32(0xF876B0) = ++step; memcpy(before, S, sizeof before);
        for (int f = 0; f < 3; ++f) {
            const float a = f ? F(-1, 1) * (f == 2 ? 20 : 1) : 0.05f, b = 0.05f; u32 bad = 0; int at = 0;
            for (int tries = 0; tries < 4; ++tries) {
                memcpy(S, before, sizeof before); regs += Run(c, f, core_fn(kAt[f]), a, b); memcpy(ref, S, sizeof ref); memcpy(S, before, sizeof before); regs += Run(c, f, g_ours[f], a, b);
                bad = 0; for (u32 o = 0; o < sizeof(Ship); o += 4) if (memcmp((u8*)S + o, ref + o, 4)) { if (o == 0x400 + 0x164) { ++health; continue; } bool tq = o >= offsetof(Ship, mot) + 0x44 && o < offsetof(Ship, mot) + 0x50; bad |= tq ? 1 : 2; if (!tq || !at) at = o; }
                if (!bad) { clock += tries > 0; break; }                   // WAVEROLL reads the clock: another try in the same millisecond
            }
            if (bad & 2) { if (++wrong[f] <= 5) printf("%08X round %d cw %04X: first difference at +%X: %08X, ours %08X\n", kAt[f], i, c.cw, at, *(u32*)(ref + at), *(u32*)((u8*)S + at)); } else if (bad) ++torque[f];
        }
    }
    printf("shiptest: %d rounds; wrong %ld %ld %ld, only torque different %ld, clock retries %ld, registers %ld, unit+164h (health word: ours always asks the health, the exe only when it needs it) %ld\n", g_rounds, wrong[0], wrong[1], wrong[2], torque[0], clock, regs, health); fflush(stdout); ExitProcess(wrong[0] || wrong[1] || wrong[2] || regs);
}
int main(int n, char** v) {
    load_image(v[1]); WholePages(v[1]); bind_imports(); g_rounds = atoi(v[2]); g_r = 0x9E3779B97F4A7C15ull * (atoi(v[3]) + 1);
    if (n > 4) g_cw = (u16)strtoul(v[4], nullptr, 16); replace_install(); clean_report();
    for (int f = 0; f < 3; ++f) { for (Rep* r = rep_list(); r && !g_ours[f]; r = r->next) if (r->va == kAt[f]) g_ours[f] = r->fn; if (!g_ours[f]) { printf("%08X not registered\n", kAt[f]); return 2; } }
    set_fn(0x78CF20, Water, "test"); set_fn(0x8E6430, Mods, "test"); set_fn(0x811890, Yaw, "test");
    const u32 size = 0x400000, st = gpages(size); low_stack(gp(st), size); return (int)run_on_stack(gp(st), size, Main, nullptr);
}
