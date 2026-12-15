// drawtest.cpp - clean/draw_calls.cpp against the translated functions of the exe: made-up renderer object, real device objects of ours, random calls. Compared: every byte of the guest memory both see,
// stack and saved registers, and the records for the renderer. drawtest.exe <exe image> <rounds>
#include "../../clean/clean.h"
#include "../../d3d9/direct.h"
#include "../../d3d9/ring.h"
#include <cstdio>
#include <vector>
namespace x32 { void load_image(const char* path); void bind_imports(); void hooks_to_table() {} }
using namespace x32; static unsigned long long g_r = 88172645463325252ull; static u32 rnd(u32 n) { g_r ^= g_r << 13; g_r ^= g_r >> 7; g_r ^= g_r << 17; return (u32)(g_r >> 20) % n; }
static u32 g_deleted;                                              // in the arena: count of destructor calls
static void vt_field(Cpu& c, u32 off) { c.eax = m32(c.ecx + off); c.esp += 4; }
template <u32 O> static void field(Cpu& c) { vt_field(c, O); }
static void dtor(Cpu& c) { m32(g_deleted) += c.ecx; m32(c.ecx + 4) = 1; c.esp += 4; c.eax = 0; }
static const struct { u32 va, words; const char* name; } F[] = {{0xB21820, 3, "VSConst"}, {0xB218C0, 3, "PSConst"}, {0xB21C20, 1, "BindPS"}, {0xB21D10, 1, "BindVS"}, {0xB24460, 2, "RS"}, {0xB24610, 3, "SS"}, {0xB24710, 2, "Tex"}, {0xB23F20, 1, "Layout"}, {0xB24840, 2, "VStream"}, {0xB24A40, 2, "Freq"}, {0xB24B00, 2, "IStream"}, {0xB21B40, 3, "Draw"}, {0xB24010, 5, "DrawIdx"}};
int main(int argc, char** argv) {
    load_image(argv[1]); bind_imports(); Cpu& c = *attach("test", 0x100000); typedef const std::vector<u8>* (*Last)(); const u32 N = 0x10000, M = gpages(N); u32 at = M + 0x3000; auto take = [&](u32 n) { const u32 p = at; at += n + 15 & ~15u; return p; };
    const u32 o = take(64), pp = take(64); const u32 d3d = gcall(c, import_address("d3d9.dll", "Direct3DCreate9"), {32}); const u32 v[14] = {640, 480, 22, 1, 0, 0, 1, 0, 1, 1, 75, 0, 0, 0}; memcpy(gp(pp), v, 56);
    if (gcall(c, m32(m32(d3d) + 64), {d3d, 0, 1, 0, 0x44, pp, o})) return puts("no device"), 1; const u32 dev = m32(o); HMODULE m = GetModuleHandleA("sink.dll"); Last last = m ? (Last)GetProcAddress(m, "sink_last") : nullptr; if (!last || !ring::on) return puts("no sink"), 1;
    auto make = [&](u32 slot, auto... a) { if (gcall(c, m32(m32(dev) + 4 * slot), {dev, (u32)a...})) printf("slot %u failed\n", slot); return m32(o); };
    // native objects and wrappers: {vtable, count, ...}
    const u32 R = take(0x2000), vt = take(0x60), vs = take(0x60), vp = take(0x40), info = take(0x200); g_deleted = take(16); u32 tex[5]{}, decl[4]{}, sh[2][5]{}, str[6]{}, ix[4]{}; const u32 data = take(4096); for (u32 i = 0; i < 1024; ++i) m32(data + 4 * i) = rnd(~0u);
    m32(vt) = host_fn("dtor", dtor); m32(vt + 8) = host_fn("f10", field<0x10>); m32(vt + 0x1C) = m32(vt + 8); m32(vp + 0x1C) = m32(vt + 8);
    m32(vs) = m32(vt); m32(vs + 0x20) = host_fn("f14", field<0x14>); m32(vs + 0x24) = host_fn("f18", field<0x18>); m32(vs + 0x28) = host_fn("f1c", field<0x1C>); m32(vs + 0x2C) = 0xB48CF0; const u32 vs2 = take(0x60), vi = take(0x60), vi2 = take(0x60); memcpy(gp(vs2), gp(vs), 0x60); m32(vs2 + 0x2C) = m32(vt + 8);
    m32(vi) = m32(vt); m32(vi + 0x28) = 0xB48DC0; m32(vi2) = m32(vt); m32(vi2 + 0x28) = m32(vt + 8);
    const u32 el = take(32); const u32 e4[4] = {0, 2, 0xFF, 17}; memcpy(gp(el), e4, 16); const u32 code = take(64); 
    for (u32 i = 1; i < 5; ++i) { tex[i] = take(32); m32(tex[i]) = vt; m32(tex[i] + 4) = 3; m32(tex[i] + 0x10) = i == 4 ? 0 : make(23, 16, 16, 1, 0, 21, 1, o, 0); }
    for (u32 i = 1; i < 4; ++i) { decl[i] = take(32); m32(decl[i]) = vt; m32(decl[i] + 4) = 3; m32(decl[i] + 0x10) = make(86, el, o); }
    for (u32 k = 0; k < 2; ++k) for (u32 i = 1; i < 5; ++i) { const u32 c4[2] = {k ? 0xFFFE0200 : 0xFFFF0200, 0xFFFF}; memcpy(gp(code), c4, 8); sh[k][i] = take(32); m32(sh[k][i] + 8) = i == 4 ? m32(sh[k][3] + 8) : make(k ? 91 : 106, code, o); }
    u32 buf[3]; for (u32& b : buf) b = make(26, 4096, 8, 0, 1, o, 0); for (u32 i = 1; i < 6; ++i) { const u32 p = take(32), s = str[i] = take(0x60); m32(p) = vp; m32(p + 0x10) = buf[i % 3]; m32(info + 0xCC + 4 * (i % 2)) = 16 + 4 * (i % 2); m32(s) = i & 1 ? vs : vs2; m32(s + 4) = 3; m32(s + 0x10) = buf[i % 3]; m32(s + 0x14) = 50 * i; m32(s + 0x18) = info + 4 * (i % 2); m32(s + 0x1C) = (i / 3) * 64; m32(s + 0x54) = i == 2 ? 0x40000002 : 0x40000001; m32(s + 0x58) = p; }
    for (u32 i = 1; i < 4; ++i) { const u32 p = take(32); ix[i] = take(32); m32(p) = vp; m32(p + 0x10) = make(27, 1000, 0, 101, 1, o, 0); m32(ix[i]) = i & 1 ? vi : vi2; m32(ix[i] + 4) = 3; m32(ix[i] + 8) = p; m32(ix[i] + 0x10) = m32(p + 0x10); }
    const u32 cs = take(64); gcall(c, import_address("kernel32.dll", "InitializeCriticalSection"), {cs}); m32(R + 4) = cs; m32(R + 0x1A10) = dev; gfx::Dev* D = gfx::device_at(dev);
    Fn ours[13]{}; for (u32 i = 0; i < 13; ++i) { for (Rep* r = rep_list(); r; r = r->next) if (r->va == F[i].va) ours[i] = r->fn; if (!ours[i]) return printf("%X missing\n", F[i].va), 1; }
    { gfx::Lock l; ring::frame_end(0); } const u32 rounds = argc > 2 ? atoi(argv[2]) : 100000; u32 wrong = 0, sent = 0, count[13]{}, emitted[13]{}; std::vector<u8> before(N), mem(N), rec;
    for (u32 q = 0; q < rounds && wrong < 10; ++q) {
        const u32 i = rnd(13); u32 a[5] = {rnd(4), data + 16 * rnd(8), rnd(4), rnd(9), rnd(3)}; switch (F[i].va) {
            case 0xB21820: case 0xB218C0: a[0] = rnd(200); a[2] = rnd(3) * rnd(20); break; case 0xB21C20: a[0] = sh[0][rnd(5)]; break; case 0xB21D10: a[0] = sh[1][rnd(5)]; break; case 0xB24460: a[0] = rnd(6) + 7; a[1] = rnd(3); break; case 0xB24610: a[0] = rnd(20); a[1] = 1 + rnd(13); a[2] = rnd(3); break;
            case 0xB24710: a[0] = rnd(3) * 8; a[1] = tex[rnd(5)]; break; case 0xB23F20: a[0] = decl[rnd(4)]; break; case 0xB24840: a[0] = rnd(2); a[1] = str[rnd(6)]; break; case 0xB24A40: a[1] = rnd(2); break; case 0xB24B00: a[0] = ix[rnd(4)]; a[1] = rnd(3) * 100; break;
            case 0xB24010: a[1] = rnd(5); a[2] = rnd(5) * 60; a[3] = rnd(9) * 3; a[4] = rnd(4); break; }
        if (!rnd(50)) m8(0x108D6DC) = (u8)rnd(2); m8(0x108D6DD) = m8(0x108D6DC); m8(R + 0x1D8A) = !rnd(40); m32(R + 0x1D90) = !rnd(40);
        auto run = [&](Fn f) {
            memset(D->rsKnown, 0, sizeof D->rsKnown); memset(D->ssKnown, 0, sizeof D->ssKnown); const u32 sp = c.esp; for (u32 k = F[i].words; k--;) { c.esp -= 4; m32(c.esp) = a[k]; } c.esp -= 4; m32(c.esp) = 0xC0DE; c.ecx = R; c.ebx = 0xB; c.esi = 0x51; c.edi = 0xD1; c.ebp = 0xBB;
            f(c); const bool ok = c.esp == sp && c.ebx == 0xB && c.esi == 0x51 && c.edi == 0xD1 && c.ebp == 0xBB; c.esp = sp; { gfx::Lock l; ring::put(r4::OP_NOTE, {0}); ring::frame_end(0); } return ok; };
        memcpy(before.data(), gp(M), N); const u32 lock0 = m32(0x108D6E0); const bool ok1 = run(core_fn(F[i].va)); mem.assign(gp<u8>(M), gp<u8>(M) + N); rec = *last(); const u32 lock1 = m32(0x108D6E0); memcpy(gp(M), before.data(), N); const bool ok2 = run(ours[i]);
        const auto& r2 = *last(); const size_t tail = 32; const bool same = rec.size() == r2.size() && !memcmp(rec.data(), r2.data(), rec.size() - std::min(tail, rec.size())); ++count[i]; if (rec.size() > 32) ++emitted[i]; sent += rec.size() > 32;
        if (!ok1 || !ok2 || !same || lock1 != lock0 || m32(0x108D6E0) != lock0 || memcmp(mem.data(), gp(M), N)) { ++wrong; u32 k = 0; while (k < N && !memcmp(&mem[k], gp(M + k), 4)) k += 4; printf("WRONG round %u %s(%X %X %X %X %X): registers %d %d, records %d (%zu, %zu bytes), first byte +%X\n", q, F[i].name, a[0], a[1], a[2], a[3], a[4], ok1, ok2, same, rec.size(), r2.size(), k < N ? M + k - R : 0); }
    }
    printf("drawtest: wrong %u of %u calls, %u with records\n", wrong, rounds, sent); for (u32 i = 0; i < 13; ++i) printf("  %-8s %u calls, %u with records\n", F[i].name, count[i], emitted[i]); return wrong != 0;
}
