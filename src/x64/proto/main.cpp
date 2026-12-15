// guest64 prototype, x64 console. Same calls as tools/ref_unicorn.py; prints the same text, then compares guest memory byte for byte.
#include "host.h"
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <vector>
using namespace x32;
void use_repo_functions(); void use_repo_ui(); extern u64 g_repo[4];
static std::string out; static char tb[4096];
#define P(...) (snprintf(tb, sizeof tb, __VA_ARGS__), out += tb)
static std::vector<u8> file(const char* n) { std::vector<u8> v; if (FILE* f = fopen(n, "rb")) { fseek(f, 0, SEEK_END); v.resize(ftell(f)); rewind(f); fread(v.data(), 1, v.size(), f); fclose(f); } return v; }
static u32 mem(u32 n) { u32 p = g_malloc(n); memset(&m8(p), 0, (n + 15) & ~15u); return p; }
static u32 cs(const char* s) { u32 p = mem((u32)strlen(s) + 1); strcpy((char*)&m8(p), s); return p; }
static void cap(Cpu& c) {   // lua_CFunction of the host called by the guest VM
    const u32 L = c.ecx, base = m32(L + 12), n = (m32(L + 8) - base) / 16; P("cap ");
    for (u32 i = 0; i < n; ++i) { u32 s = base + 16 * i, t = m32(s + 8); if (i) P(" | ");
        if (t == 3) P("n:%016llx(%.17g)", m64(s), md(s)); else if (t == 4) out += "s:" + std::string((char*)&m8(m32(s) + 16), m32(m32(s) + 12)); else P("%s", t == 1 ? "boolean" : t == 0 ? "nil" : "?"); }
    P("\n"); c.eax = 0; c.esp += 4;
}
int main(int ac, char** av) {
    const bool pc53 = ac > 1 && atoi(av[1]) == 53, repo = ac > 2 && atoi(av[2]); const char* dir = ac > 3 ? av[3] : ".";
    g_cw = pc53 ? 0x27F : 0x7F; LARGE_INTEGER f, t0, t1, t2; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t0);
    boot("C:\\BSP\\BSP_Source\\out\\ref\\bsp.exe"); crt_thread_init(); if (repo) { use_repo_functions(); use_repo_ui(); }
    if (ac > 1 && !strcmp(av[1], "ctors")) {
        auto v = file((std::string(dir) + "\\out\\ctors.bin").c_str()); const u32 n = *(u32*)v.data(), *l = (u32*)v.data() + 1, dn = 0x109F800 - 0xE08000; const u8* ref = v.data() + 4 + 4 * n; u32 bd = 0, bh = 0; const u64 c0 = g_icalls;
        for (u32 i = 0; i < n; ++i) gcall(l[i]);
        for (u32 i = 0; i < dn; ++i) if (ref[i] != m8(0xE08000 + i)) { if (++bd <= 8) printf("data %08X ref %02X here %02X\n", 0xE08000 + i, ref[i], m8(0xE08000 + i)); }
        const u32 hn = heap_end() - HEAP; for (u32 i = 0; i < hn && 4 + 4 * n + dn + i < v.size(); ++i) if (ref[dn + i] != m8(HEAP + i)) { if (++bh <= 8) printf("heap %08X ref %02X here %02X\n", HEAP + i, ref[dn + i], m8(HEAP + i)); }
        printf("static constructors: %u run; bytes different .data %u of %u, heap %u of %u (ref %llu)\n", n, bd, dn, bh, hn, (u64)v.size() - 4 - 4 * n - dn); return 0;
    }
    QueryPerformanceCounter(&t1);
    P("== pc%d\n", pc53 ? 53 : 24);
    const u32 L = gcall(0xA68950, 0xA6A1D0, 0); gcall(0xA68280, L, 6, {100});
    for (u32 k = 0xCF8350; m32(k + 4); k += 8) { gcall(0xA67B20, L, m32(k + 4), {0}); gcall(0xA67A50, L, m32(k)); gcall(0xA68090, L, 1, {0}); }
    auto scr = [](const char* s) { strcpy((char*)&m8(SCRATCH + 0x100), s); return SCRATCH + 0x100; };
    gcall(0xA67B20, L, new_stub("__cap", cap), {0}); gcall(0xA67E40, L, (u32)-10002, {scr("__cap")});
    auto run = [&](const char* s, u32 n) {
        u32 a = g_malloc(n + 1); memcpy(&m8(a), s, n); m8(a + n) = 0; u32 st = gcall(0xA6A160, L, a, {n, scr("=chunk")}); g_release(a);
        if (!st) st = gcall(0xA680E0, L, 0, {0, 0});
        return st ? std::string((char*)&m8(m32(m32(L + 8) - 16) + 16)) : std::string("None");
    };
    auto sc = file((std::string(dir) + "\\proto\\script.lua").c_str()); const std::string er = run((char*)sc.data(), (u32)sc.size()); out += "script error: " + er + "\n";
    const u32 owner = mem(0x600); gcall(0xB66C00, owner, 0, {L});
    const u32 ss = mem(0x600), buf = mem(0x10000); m32(ss + 0x50C) = buf; m32(0x109CECC) = ss;
    const u32 g = mem(32), o2 = mem(32), o3 = mem(32);
    gcall(0xB67980, owner, 0, {g}); gcall(0xB67800, g, 0, {o2, cs("T")}); gcall(0xB67800, g, 0, {o3, cs("K")});
    auto flush = [&](const char* n) { u32 k = m32(ss + 0x520); P("%s %u bytes\n", n, k); out += std::string((char*)&m8(buf), k) + "\n"; m32(ss + 0x520) = 0; };
    gcall(0x43C530, o2, 0, {5, 0}); flush("DumpSourceText");
    const u32 w = mem(16); m32(w) = 0xCE4104; gcall(0x435D30, 0, 0, {w, o3, o2}); flush("WriteArchive");   // virtual calls through the guest vtable CE4104
    for (u32 kind : {0, 1, 3, 6, 7, 9, 10}) { u32 p = mem(0x30); m32(p + 4) = kind; mf(p + 12) = 1234.56789f; mf(p + 16) = -0.001f; mf(p + 20) = 3e7f; u32 r = gcall(0x8F0E20, p, 0); P("prop %u %s\n", kind, (char*)&m8(r)); }
    QueryPerformanceCounter(&t2);
    auto ref = file((std::string(dir) + "\\out\\ref_pc" + (pc53 ? "53" : "24") + ".bin").c_str()); const u32 dn = 0x109F800 - 0xE08000, hn = heap_end() - HEAP; u32 bad = 0, badd = 0;
    if (ref.size() != dn + hn) printf("heap size differs: ref %llX here %X\n", (u64)ref.size() - dn, hn);
    for (u32 i = 0; i < dn && i < ref.size(); ++i) if (ref[i] != m8(0xE08000 + i)) { if (++badd <= 8) printf("data %08X ref %02X here %02X\n", 0xE08000 + i, ref[i], m8(0xE08000 + i)); }
    for (u32 i = 0; i < hn && dn + i < ref.size(); ++i) if (ref[dn + i] != m8(HEAP + i)) { if (++bad <= 8) printf("heap %08X ref %02X here %02X\n", HEAP + i, ref[dn + i], m8(HEAP + i)); }
    if (FILE* o = fopen((std::string(dir) + "\\out\\x64_" + (pc53 ? "53" : "24") + (repo ? "_repo" : "") + ".txt").c_str(), "wb")) { fwrite(out.data(), 1, out.size(), o); fclose(o); }
    printf("pc%d repo=%d: %llu host calls, %llu calls through the address table; bytes different: .data %u of %u, heap %u of %u; boot %.1f ms, run %.1f ms; repo bodies entered %llu %llu %llu %llu\n", pc53 ? 53 : 24, repo, g_calls, g_icalls, badd, dn, bad, hn,
           1e3 * (t1.QuadPart - t0.QuadPart) / f.QuadPart, 1e3 * (t2.QuadPart - t1.QuadPart) / f.QuadPart, g_repo[0], g_repo[1], g_repo[2], g_repo[3]);
    if (ac > 4) { const char* b = "__t = 0; __t = Tick(3000000); __cap('tick', __t)"; QueryPerformanceCounter(&t1); run(b, (u32)strlen(b)); QueryPerformanceCounter(&t2); printf("bench Tick(3e6): %.0f ms\n", 1e3 * (t2.QuadPart - t1.QuadPart) / f.QuadPart); }
}
