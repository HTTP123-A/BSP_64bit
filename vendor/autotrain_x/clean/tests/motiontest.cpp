// motiontest: own\motion.cpp against the translated machine code, on made-up ships, planes, bodies and shapes; every byte of the objects is compared.
// motiontest.exe <exe> <rounds> <seed> [cw hex, default 007F]    run in the guest64 folder (replace.ini all=0). Generators: shiptest.cpp and entry_x64\tests\world\*32.cpp
#define main ship_main
#define Main ship_Main
#include "shiptest.cpp"
#undef main
#undef Main
#include "C:/BSP/Battlestation Pacifics/MOD/agents/sub/src32/src/entry_x64/tests/world/dyn_gjk_case.h"
#include <vector>
namespace mt {
static int g_bad, g_shown; static unsigned long long g_n, g_moved;
static Fn ours(u32 va, const char* module) { for (Rep* r = rep_list(); r; r = r->next) if (r->va == va && !strcmp(r->module, module)) return r->fn; printf("%08X %s not registered\n", va, module); exit(2); }
struct Regs_ { u32 eax, ecx, edx, ebx, esi; };
static bool call(Cpu& c, Fn fn, const Regs_& r, const std::vector<u32>& a, u32& eax) {   // false = stack or kept registers wrong
    const u32 sp = c.esp; c.esp -= 4 + 4 * (u32)a.size(); m32(c.esp) = 0xC0DE; for (size_t i = 0; i < a.size(); ++i) m32(c.esp + 4 + 4 * (u32)i) = a[i];
    c.eax = r.eax; c.ecx = r.ecx; c.edx = r.edx; c.ebx = r.ebx; c.esi = r.esi; c.edi = 0xD1; c.ebp = 0xBB; c.top = 0; const u16 cw = c.cw; fn(c);
    const bool ok = c.esp == sp && c.ebx == r.ebx && c.esi == r.esi && c.edi == 0xD1 && c.ebp == 0xBB && (c.top & 7) == 0 && c.cw == cw; c.esp = sp; c.cw = cw; eax = c.eax; return ok;
}
static u32 bits(float f) { u32 u; memcpy(&u, &f, 4); return u; }
// both on the same bytes; tries: the wave roll reads the clock
template <class Note> static void both(Cpu& c, u32 va, Fn us, const Regs_& r, const std::vector<u32>& a, u8* mem, u32 n, int tries, Note&& note) {
    static std::vector<u8> start, ref; start.assign(mem, mem + n); u32 e0 = 0, e1 = 0; bool ok = false; u32 at = 0, words = 0;
    for (int t = 0; t < tries && !ok; ++t) {
        memcpy(mem, start.data(), n); const bool k0 = call(c, core_fn(va), r, a, e0); ref.assign(mem, mem + n);
        memcpy(mem, start.data(), n); const bool k1 = call(c, us, r, a, e1); ok = true; words = 0;
        for (u32 o = 0; o < n; o += 4) if (memcmp(&ref[o], mem + o, 4) && !note(o, *(u32*)&ref[o], *(u32*)(mem + o))) { if (!words++) at = o; ok = false; }
        if (!k0 || !k1) { ok = false; at = 0xBAD00000 + k0 * 2 + k1; }
    }
    ++g_n; g_moved += memcmp(start.data(), ref.data(), n) != 0;
    if (!ok && ++g_bad && ++g_shown <= 12) printf("DIFF %08X at +%X (%u words): exe %08X %g ours %08X %g, before %08X\n", va, at, words, at < n ? *(u32*)&ref[at] : 0, at < n ? *(float*)&ref[at] : 0, at < n ? *(u32*)(mem + at) : 0, at < n ? *(float*)(mem + at) : 0, at < n ? *(u32*)&start[at] : 0);
}
static void say(const char* what) { printf("%-28s cw %04X: %llu cases, %llu changed something, %d different\n", what, g_cw, g_n, g_moved, g_bad); g_n = g_moved = 0; g_shown = 0; }
static int g_total; static void done(const char* what) { say(what); g_total += g_bad; g_bad = 0; }

// ---- ships
static void Near(Cpu& c) { c.eax = m32(c.ecx + 4); c.esp += 8; }
static void Where(Cpu& c) { const u32 o = m32(c.esp + 4); memset(gp(o), 0, 12); c.eax = o; c.esp += 8; }
static void ships(Cpu& c) {
    u8* mem = (u8*)gp(gpages(0x10000)); S = (Ship*)mem; g_unitVt = mem + 0x8000; g_game = mem + 0x9000; g_waves = mem + 0xC000; g_tune = mem + 0xD000; g_mods = mem + 0xE000;
    static const u32 VA[4] = {0x9329C0, 0x936DC0, 0x937440, 0x937630}, VT[4] = {0xD19630, 0xD196EC, 0xD196F0, 0xD196F4}; static const char* const N[4] = {"ships: surface", "ships: submarine", "ships: torpedo boat", "ships: landing"};
    U(g_unitVt, 0x5C) = host_fn("kind", ::Kind); U(g_unitVt, 0x110) = host_fn("health", Health); U(g_unitVt, 0x34) = host_fn("where", Where); m32(0xE188A8) = A(g_game); U(g_game, 0x19F0) = A(g_waves); m32(0xF88C30) = A(g_mods); m32(0xF8753C) = A(g_tune);
    u32 step = 1000; u8* aim = mem + 0xF000;
    for (int k = 0; k < 4; ++k) {
        const Fn us = ours(VA[k], "motion_ships"); int torque = 0, health = 0;
        for (int i = 0; i < g_rounds; ++i) {
            if (i % 16 == 0) Tune(); Make(k == 1 ? 1 : k == 2 ? 2 : 0); u8 *u = S->unit, *q = S->cls; U(S->ctrl, 0) = VT[k]; m32(0xF876B0) = ++step;
            Fl(S->ctrl, 0x398) = F(-0.3f, 0.3f); u[0x1189] = 0;
            Fl(u, 0x1200) = F(-1, 1); Fl(u, 0x1204) = F(-14, -8); Fl(u, 0x1208) = F(-35, -20); Fl(u, 0x120C) = F(-70, -50); U(u, 0x1268) = Rnd() % 4; Fl(u, 0x123C) = F(-60, 5); Fl(u, 0x1240) = F(0, 4); Fl(u, 0x1244) = F(0, 4);
            Fl(u, 0x1270) = F(-2, 2); Fl(u, 0x1274) = F(-1, 1); u[0x1278] = Ch(2); u[0x126C] = Ch(4); u[0x1281] = Ch(4); U(u, 0x97C) = Rnd() % 9;
            Fl(q, 0x510) = Ch(2) ? 0.0f : 1.0f; Fl(q, 0x514) = Ch(2) ? 0.0f : 1.0f; Fl(q, 0x824) = F(0.1f, 1); Fl(q, 0x82C) = F(1, 8); Fl(q, 0x830) = F(0.5f, 3); Fl(q, 0x834) = F(0.5f, 3);
            if (Ch(2)) { U(u, 0x740) = A(aim); U(aim, 0x50) = A(aim + 0x100); U(aim + 0x100, 0x1B0) = Ch(2) ? 8 : 3; U(aim + 0x100, 4) = Ch(2); }
            both(c, VA[k], us, {0xA, A(S->ctrl), 0xD, 0xB, 0x51}, {bits(Ch(15) ? 0.3f : 0.05f)}, mem, (sizeof(Ship) + 3) & ~3u, 4, [&](u32 o, u32, u32) { if (o == 0x400 + 0x164) { ++health; return true; }
                const bool tq = getenv("HEEL2") && o >= offsetof(Ship, mot) + 0x44 && o < offsetof(Ship, mot) + 0x50; torque += tq; return tq; });
        }
        done(N[k]); if (torque || health) printf("    allowed: torque words %d (HEEL2 set: another law), health word unit+164h %d\n", torque, health);
    }
}
// ---- planes
struct Plane { alignas(16) u8 ctl[0x100], dyn[0xD0], unit[0xD00], cls[0x620], parent[0x200], bomb[0x40], owner[0x100], site[0x100]; };
static u32 *vUnit, *vGate, *vParent, *vBomb, *vSite, *tun;
static void ret(Cpu& c, int pop) { c.esp += 4 + pop; }
static void pHeading(Cpu& c) { Push(c, mf(c.ecx + 0x700)); ret(c, 0); } static void pKind(Cpu& c) { c.eax = m32(c.ecx + 0x704) == m32(c.esp + 4) ? 0xABCDEF01u : 0xABCDEF00u; ret(c, 4); }
static void pGate(Cpu& c) { c.eax = m32(c.ecx + 8) | 0x55AA5500u; ret(c, 0); } static void pVel(Cpu& c) { const u32 o = m32(c.esp + 4); memcpy(gp(o), gp(c.ecx + 0x10), 12); c.eax = o; ret(c, 4); }
static void pBomb(Cpu& c) { c.eax = m32(c.ecx + 4); ret(c, 8); } static void pMass(Cpu& c) { Push(c, mf(c.ecx + 8)); ret(c, 0); } static bool g_planes; static void Product(Cpu& c) { if (!g_planes) return Mods(c); Push(c, mf(m32(c.esp + 8) + 0x708)); ret(c, 8); } static void pSite(Cpu& c) { c.eax = m32(c.ecx + 4); ret(c, 4); }
static void Matrix(u8* p, u32 o) {
    const float a = F(-3.2f, 3.2f), b = F(-1.5f, 1.5f), c = F(-3.2f, 3.2f), sa = sinf(a), ca = cosf(a), sb = sinf(b), cb = cosf(b), sc = sinf(c), cc = cosf(c);
    const float r[16] = {ca * cc + sa * sb * sc, cb * sc, ca * sb * sc - sa * cc, 0, sa * sb * cc - ca * sc, cb * cc, sa * sc + ca * sb * cc, 0, sa * cb, -sb, ca * cb, 0, F(-9000, 9000), Ch(4) ? F(-14, 6) : F(0, 5000), F(-9000, 9000), 1}; memcpy(p + o, r, 64);
}
static void PV(u8* p, u32 o, float r) { for (int i = 0; i < 3; ++i) Fl(p, o + 4 * i) = Ch(9) ? 0.0f : F(-r, r); }
static void MakePlane(Plane& q, int mode) {
    memset(&q, 0, sizeof q); U(q.ctl, 8) = A(q.unit); U(q.ctl, 0xC) = A(q.cls); U(q.ctl, 0x10) = A(q.dyn); U(q.ctl, 0xFC) = mode; q.ctl[4] = Ch(2); q.ctl[5] = Ch(4); q.ctl[0x94] = Ch(3);
    PV(q.ctl, 0x18, Ch(8) ? 0.5f : Ch(8) ? 0.008f : 90); PV(q.ctl, 0x24, 2); PV(q.ctl, 0x30, 90); Fl(q.ctl, 0x90) = F(0, 7); Fl(q.ctl, 0x98) = Ch(2) ? 1.0f : F(0.5f, 3); Fl(q.ctl, 0x9C) = Ch(2) ? 1.0f : F(0.3f, 2); Fl(q.ctl, 0xAC) = Ch(3) ? 0.0f : F(0, 2); Fl(q.ctl, 0x7C) = F(-10, 90);
    u8* d = q.dyn; PV(d, 0x88, Ch(2) ? 0.0f : 0.5f); PV(d, 0xB4, 1); Fl(d, 0x98) = F(-0.3f, 0.3f); Fl(d, 0x9C) = F(0.8f, 1); Fl(d, 0xA0) = F(-0.3f, 0.3f); d[0xA4] = Ch(5); d[0xC4] = Ch(3); Fl(d, 0xC0) = Ch(2) ? 0.0f : F(-0.1f, 1); Fl(d, 0xC8) = Ch(2) ? F(-1, 0) : F(0, 1); Fl(d, 0xCC) = F(0, 60);
    u8* u = q.unit; U(u, 0) = A(vUnit); U(u, 0x72C) = A(vGate); U(u, 0x734) = Ch(2); U(u, 0x538) = A(q.cls); U(u, 0x704) = Ch(3) ? 0x10 : Ch(3) ? 0x16 : 0; Fl(u, 0x700) = F(-4, 4); Fl(u, 0x708) = F(0.5f, 1.5f); Matrix(u, 0x74);
    if (Ch(3)) { U(u, 0x3C) = A(q.parent); U(q.parent, 0) = A(vParent); PV(q.parent, 0x10, 20); Matrix(q.parent, 0xCC); q.parent[0xC8] = 1; }
    u[0x5D] = Ch(3); u[0xC36] = Ch(2); u[0xC37] = Ch(2); u[0x904] = Ch(2); U(u, 0x900) = Ch(2) ? 6 : Ch(2) ? 4 : 1; Fl(u, 0x838) = F(-0.2f, 0.2f); Fl(u, 0x908) = Ch(2) ? F(0, 9) : F(-1, 120); Fl(u, 0x9F0) = Ch(3) ? 0.0f : F(0, 1.2f);
    Fl(u, 0xACC) = F(-12, 6); Fl(u, 0xBB0) = F(-1, 1); Fl(u, 0xBB4) = F(-1, 1); Fl(u, 0xBB8) = F(-1, 1); Fl(u, 0xBBC) = Ch(4) ? 0.0f : F(0, 1); Fl(u, 0xBC0) = F(0, 1); Fl(u, 0xBC4) = Ch(3) ? 1.0f : F(0.5f, 1.5f); Fl(u, 0xBFC) = F(0, 5);
    Fl(u, 0xC3C) = Ch(2) ? 0.0f : F(0, 4); Fl(u, 0xC64) = F(-1.6f, 1.6f); Fl(u, 0xC68) = F(-3.2f, 3.2f); Fl(u, 0xCC8) = F(0.5f, 1.2f); if (Ch(2)) { U(u, 0x994) = 1; U(u, 0x974) = A(q.bomb); U(q.bomb, 0) = A(vBomb); U(q.bomb, 4) = Ch(2); Fl(q.bomb, 8) = F(0, 1.2f); } u[0xBC8] = Ch(4);
    if (Ch(2)) { u[0xBF8] = 1; U(u, 0xBF4) = A(q.owner); Fl(q.owner, 0x88) = F(-4, 4); Fl(q.owner, 0xB4) = F(100, 300); if (Ch(2)) { U(q.owner, 4) = A(q.site); U(q.site, 0x7C) = A(q.site + 0x90); U(q.site, 0x90) = A(vSite); U(q.site, 0x94) = Ch(2); memcpy(q.owner + 0x48, u + 0x74, 64); Fl(q.owner, 0x78) += F(-60, 60); } }
    u8* k = q.cls; for (u32 o = 0x160; o < 0x210; o += 4) Fl(k, o) = F(0.05f, 2); Fl(k, 0x184) = F(20, 60); Fl(k, 0x164) = Ch(6) ? F(50, 300) : F(2, 20); Fl(k, 0x198) = Ch(2) ? 0.0f : 1.0f; Fl(k, 0x1FC) = F(0, 4); Fl(k, 0x208) = F(0, 0.5f); Fl(k, 0x1A0) = F(0.001f, 0.05f);
    Fl(k, 0x50C) = F(0.00005f, 0.002f); Fl(k, 0x188) = F(60, 150); Fl(k, 0x508) = F(0.5f, 6); Fl(k, 0x604) = F(1, 1.5f); Fl(k, 0x608) = F(0.5f, 1); Fl(k, 0x15C) = F(0.5f, 1); U(k, 0x144) = Ch(2) ? 1 + Rnd() % 3 : 0;
}
static void TunePlanes() {
    for (int i = 0; i < 0xA8; ++i) mf(0xF872E0 + 4 * i) = F(0.2f, 2.0f);
    static const struct { u32 va; float a, b; } T[] = {{0xF872F0, 1000, 4000}, {0xF872F4, 0.001f, 0.1f}, {0xF87300, 0.5f, 2}, {0xF87304, 0.1f, 1}, {0xF87308, 0.5f, 2}, {0xF8730C, 0.4f, 0.6f}, {0xF87310, 0.8f, 1.2f}, {0xF87314, 0.2f, 0.5f}, {0xF87318, 0.9f, 1.4f}, {0xF8731C, 0.3f, 0.6f},
        {0xF87320, 0.9f, 1.3f}, {0xF87324, 0, 0.3f}, {0xF87328, 1, 1.5f}, {0xF8737C, 0, 0.3f}, {0xF87380, 0.4f, 1}, {0xF87388, 1, 5}, {0xF8738C, 20, 60}, {0xF87390, 0.5f, 2}, {0xF873A8, 30, 70}, {0xF873AC, 10, 30}, {0xF873BC, 1, 4}, {0xF873CC, 0.3f, 0.7f}, {0xF873D0, 0.8f, 1}, {0xF87404, 0.2f, 0.9f},
        {0xF87408, 0, 0.3f}, {0xF8740C, 0.8f, 1.5f}, {0xF87344, 1, 3}, {0xF873E0, 0.5f, 3}, {0xF873DC, 5, 30}, {0xF873F8, 0.5f, 1.5f}};
    for (auto& t : T) mf(t.va) = F(t.a, t.b); mf(0xF87574) = mf(0xF87578) = mf(0xF8757C) = 0; m32(0xF87440) = A(tun); m32(0x1255004) = Ch(2) ? A(vUnit) : 1; tun[0x518 / 4] = 0x3F000000; *(float*)&tun[0x51C / 4] = F(0.5f, 3); m32(A(g_game) + 0x1FE4) = Ch(4) ? 2 : 0; m8(0xE0C978) = Ch(2);
}
static void planes(Cpu& c) {
    u8* mem = (u8*)gp(gpages(0x10000)); Plane& q = *(Plane*)mem; u32* v = (u32*)(mem + 0x8000); vUnit = v; vGate = v + 0x100; vParent = v + 0x140; vBomb = v + 0x180; vSite = v + 0x280; tun = v + 0x300; float* a3 = (float*)(mem + 0x7000);
    vUnit[0x50 / 4] = host_fn("h", pHeading); vUnit[0x5C / 4] = host_fn("k", pKind); vGate[0x38 / 4] = host_fn("g", pGate); vParent[0x34 / 4] = host_fn("v", pVel); vBomb[0x210 / 4] = host_fn("b", pBomb); vBomb[0x214 / 4] = host_fn("m", pMass); vSite[0x5C / 4] = host_fn("s", pSite);
    m32(0xF88C30) = A(g_mods); U(g_mods, 0xD0) = 1; const Fn us = ours(0x7DB680, "motion_planes");
    for (int mode = 0; mode < 4; ++mode) {
        for (int i = 0; i < g_rounds; ++i) { if (i % 16 == 0) TunePlanes(); MakePlane(q, mode); for (int k = 0; k < 3; ++k) a3[k] = F(-1, 1); const float dt = Ch(20) ? 0.0f : Ch(12) ? F(0.0005f, 0.013f) : Ch(6) ? F(0.2f, 0.4f) : 0.05f;
            both(c, 0x7DB680, us, {0xA, A(q.ctl), 0xD, 0xB, 0x51}, {bits(dt), bits(Ch(3) ? 0.0f : F(0, 12)), bits(F(-3, 3)), A(a3)}, mem, (sizeof(Plane) + 3) & ~3u, 1, [](u32, u32, u32) { return false; }); }
        char n[40]; snprintf(n, sizeof n, "planes: mode %d", mode); done(n);
    }
}
// ---- bodies
static float Odd() { const u32 r = Rnd() & 0x807FFFFF; u32 b; switch (Rnd() % 8) { case 0: return 0.f; case 1: return -0.f; case 2: b = r; break; case 3: b = r | (1 + Rnd() % 60) << 23; break; default: b = r | (90 + Rnd() % 70) << 23; } float f; memcpy(&f, &b, 4); return f; }
static void bodies(Cpu& c) {
    const u32 w = gpages(0x20000), B = w + 0x2A0; u8* mem = (u8*)gp(w); const Fn us[2] = {ours(0xC41550, "motion_bodies"), ours(0xC5B1B0, "motion_bodies")};
    for (int kind = 0; kind < 2; ++kind) {
        for (int i = 0; i < g_rounds / 8 + 1; ++i) {
            const bool odd = Ch(3); const u32 n = Rnd() % 40, M0 = B + n * 0x88, end = M0 + n * 0xC0; memset(mem, 0xCD, end - w); const auto v = [&](float a, float b) { return odd && Ch(3) ? Odd() : F(a, b); };
            mf(w + 4) = odd ? v(-1, 1) : 0; mf(w + 8) = -9.81f; mf(w + 12) = odd ? v(-1, 1) : 0; mf(w + 0x3C) = v(0.01f, 0.5f); mf(w + 0x40) = v(0.01f, 0.5f); m32(w + 0x44) = Rnd() % 20; m32(w + 0x204) = n ? B : w + 0x208; m32(w + 0x290) = Ch(9) ? 0 : n;
            for (u32 k = 0; k < n; ++k) {
                const u32 b = B + k * 0x88, m = M0 + k * 0xC0; m32(b + 4) = m; m32(b + 0x84) = k + 1 < n ? b + 0x88 : w + 0x208; float r[16]; u8 t[64]; Matrix(t, 0); memcpy(r, t, 64); for (int j = 0; j < 9; ++j) mf(b + 8 + 4 * j) = odd && Ch(60) ? Odd() : r[j / 3 * 4 + j % 3]; for (int j = 0; j < 3; ++j) mf(b + 0x2C + 4 * j) = v(-20000, 20000);
                static const u32 fl[] = {8, 8, 8, 0xC, 0xA, 4, 0x18, 0x11}; m32(b + 0x50) = fl[Rnd() % 8]; m32(b + 0x54) = Rnd() % 6 ? Rnd() % 12 : 0u - Rnd() % 3; const float sp = Rnd() % 4 ? 20.f : 0.02f; for (int j = 0; j < 6; ++j) mf(m + 4 * j) = v(-sp, sp) * (j < 3 ? 1.f : 0.1f);
                mf(m + 0x18) = v(1, 300); mf(m + 0x1C) = v(0.1f, 100); for (int j = 0; j < 6; ++j) { mf(m + 0x20 + 4 * j) = Ch(2) ? 0.f : v(-1, 1); mf(m + 0x38 + 4 * j) = Ch(4) ? 0.f : v(-1e7f, 1e7f); } mf(m + 0x50) = Ch(8) ? 0.f : v(1e-7f, 1e-3f); for (int j = 0; j < 3; ++j) mf(m + 0x54 + 4 * j) = v(1e-9f, 1e-4f);
                m8(m + 0xB4) = Ch(3); mf(m + 0xB8) = v(0, 2); mf(m + 0xBC) = Ch(9) ? 30.f : v(0, 2);
            }
            const auto nan = [](u32, u32 a, u32 b) { return (a & 0x7FFFFFFF) > 0x7F800000 && (b & 0x7FFFFFFF) > 0x7F800000; };
            both(c, kind ? 0xC5B1B0 : 0xC41550, us[kind], {0xA, 0xC, 0xD, kind ? w : 0xB, kind ? 0x51 : w}, {bits(0.05f)}, mem, end - w, 1, nan);
        }
        done(kind ? "bodies: positions" : "bodies: speeds");
    }
}
// ---- shapes
struct ExeHull { u32 vertex, n, c8, near_, pad[8]; int16_t start[27], z; };
static void shapes(Cpu& c, unsigned seed) {
    const u32 at = gpages(0x20000); u8* mem = (u8*)gp(at); ::Case& q = *(::Case*)(mem + 0x8000); Rng g(seed); static const u32 VT[5] = {0xD7A058, 0xD7A0C8, 0xD7A098, 0xD7A1B0, 0xD7A0AC}; const Fn us = ours(0xC53010, "motion_gjk");
    m32(0xCE2154) = host_fn("InitializeCriticalSectionAndSpinCount", [](Cpu& k) { k.eax = 1; k.esp += 12; });
    { const u16 cw = c.cw; c.cw = 0x027F; u32 e; call(c, core_fn(0xC48FD0), {}, {}, e); c.cw = cw; }   // the direction table, as the game makes it at start
    int hits = 0, bad = 0, shown = 0; const auto x = [&](int i) { return at + 0x1000 * i; };
    for (int i = 0; i < g_rounds; ++i) {
        MakeCase(g, q);
        for (int k = 0; k < 2; ++k) { const auto& s = q.shape[k]; const u32 p = x(k), b = p + 0x400, h = p + 0x600; memset(gp(p), 0xCC, 0x800); memcpy(gp(b + 8), s.body, 48); m32(p) = VT[s.kind]; m32(p + 4) = b; memcpy(gp(p + 0xC), s.lo, 24); memcpy(gp(p + 0x34), s.local, 48);
            if (s.kind == kHull) { auto* e = gp<ExeHull>(h); e->vertex = A(q.hull[k].v); e->near_ = A(q.hull[k].near_); memcpy(e->start, q.hull[k].start, 54); m32(p + 0x210) = h; } else memcpy(gp(p + 0x210), s.size, 36); }
        const u32 sol = x(2), hit = x(3), pa = A(q.pose[0]), pb = A(q.pose[1]); u32 e[2], r[2][10]; bool ok[2];
        for (int k = 0; k < 2; ++k) { memset(gp(sol), 0xCC, 0x210); m32(sol + 0x1F0) = 0x109EA50; m32(sol + 0x1F4) = 0x109ECC0; memset(gp(hit), 0xAB, 40); ok[k] = call(c, k ? us : core_fn(0xC53010), {pb, pa, x(1), 0xB, 0x51}, {sol, hit, x(0)}, e[k]); e[k] &= 0xFF; memcpy(r[k], gp(hit), 40); }
        hits += e[0] != 0; const bool same = e[0] == e[1] && ok[0] && ok[1] && (e[0] ? r[0][0] == r[1][0] && Same(*(Contact*)&r[0][1], *(Contact*)&r[1][1]) : !memcmp(r[0], r[1], 40));
        if (!same && ++bad && ++shown < 9) printf("DIFF shapes round %d kinds %u %u: exe %u ours %u registers %d %d\n", i, q.shape[0].kind, q.shape[1].kind, e[0], e[1], ok[0], ok[1]);
    }
    printf("%-28s cw %04X: %d pairs, %d touch, %d different\n", "shapes", c.cw, g_rounds, hits, bad); g_total += bad;
}
static unsigned long long Main(void* seed) {
    Cpu& c = *attach("test", 0x100000); c.cw = g_cw; m32(0x109DD78) = 1;   // the exe's sqrt answers NaN without the report of its C runtime
    ships(c); g_planes = true; if (getenv("HEEL2")) return g_total; planes(c); bodies(c); shapes(c, (unsigned)(size_t)seed); printf("motion over the translation: %s\n", g_total ? "FAIL" : "ok"); return g_total;
}
}
int main(int n, char** v) {
    load_image(v[1]); WholePages(v[1]); bind_imports(); g_rounds = atoi(v[2]); g_r = 0x9E3779B97F4A7C15ull * (atoi(v[3]) + 1); if (n > 4) g_cw = (u16)strtoul(v[4], nullptr, 16); replace_install();
    set_fn(0x78CF20, Water, "test"); set_fn(0x8E6430, mt::Product, "test"); set_fn(0x927F10, mt::Near, "test");
    const u32 size = 0x400000, st = gpages(size); low_stack(gp(st), size); return (int)run_on_stack(gp(st), size, mt::Main, (void*)(size_t)atoi(v[3])) != 0;
}
