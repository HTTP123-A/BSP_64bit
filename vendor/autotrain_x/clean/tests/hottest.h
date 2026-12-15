// hottest.h - own\hot_*.cpp against the translated machine code on made-up objects with the sizes and values of a battle: largest difference and time per call.
#pragma once
#define main ship_main
#define Main ship_Main
#include "shiptest.cpp"
#undef main
#undef Main
#include <functional>
#include <vector>
namespace hot_test {
inline Fn ours(u32 va) { for (Rep* r = rep_list(); r; r = r->next) if (r->va == va && !strncmp(r->module, "hot_", 4)) return r->fn; printf("%08X not registered\n", va); exit(2); }
inline int g_bad; inline const bool g_show = getenv("SHOW") != nullptr;
inline double now() { LARGE_INTEGER t, f; QueryPerformanceCounter(&t); QueryPerformanceFrequency(&f); return t.QuadPart * 1e6 / f.QuadPart; }
struct Block { const char* name; void* at; u32 bytes; float tolerance; bool floats = true; u32 stride = 0, used = 0; bool mixed = false; };   // used: compared bytes of every stride; mixed: pointers, numbers and floats, word by word
struct Regs { u32 eax = 0xA, ecx = 0xC, edx = 0xD, ebx = 0xB, esi = 0x51, edi = 0xD1; };
inline bool run(Cpu& c, Fn fn, const Regs& r, const std::vector<u32>& a) {
    const u32 sp = c.esp; c.esp -= 4 + 4 * (u32)a.size(); m32(c.esp) = 0xC0DE; for (size_t i = 0; i < a.size(); ++i) m32(c.esp + 4 + 4 * (u32)i) = a[i];
    c.eax = r.eax; c.ecx = r.ecx; c.edx = r.edx; c.ebx = r.ebx; c.esi = r.esi; c.edi = r.edi; c.ebp = 0xBB; c.top = 0; c.cw = g_cw; fn(c);
    return c.ebx == r.ebx && c.esi == r.esi && c.edi == r.edi && c.ebp == 0xBB;
}
// both on the same memory. result: what the two answers are compared by besides the blocks (0 eax, 1 st0, 2 nothing)
struct Test {
    const char* name; u32 va; int result = 2; float tolerance = 1e-6f; double exeTime = 0, ourTime = 0, worst = 0; int cases = 0, wrong = 0; const char* where = "";
    void both(Cpu& c, const Regs& r, const std::vector<u32>& a, const std::vector<Block>& blocks, int cdeclWords = 0) {
        const Fn us = ours(va), exe = core_fn(va); static std::vector<std::vector<u8>> start, ref; start.resize(blocks.size()); ref.resize(blocks.size()); const u32 sp = c.esp;
        auto save = [&](auto& to) { for (size_t i = 0; i < blocks.size(); ++i) to[i].assign((u8*)blocks[i].at, (u8*)blocks[i].at + blocks[i].bytes); };
        auto back = [&] { for (size_t i = 0; i < blocks.size(); ++i) memcpy(blocks[i].at, start[i].data(), blocks[i].bytes); };
        save(start); double t = now(); const bool k0 = run(c, exe, r, a); exeTime += now() - t; const u32 e0 = c.eax, s0 = c.esp, p0 = c.top & 7; const double f0 = c.st[p0]; save(ref); c.esp = sp;
        back(); t = now(); const bool k1 = run(c, us, r, a); ourTime += now() - t; const u32 s1 = c.esp, p1 = c.top & 7; const double f1 = c.st[p1]; const u32 e1 = c.eax; c.esp = sp; c.top = 0;
        ++cases; bool bad = !k0 || !k1 || s0 != s1 || p0 != p1 || (result == 0 && e0 != e1); if (bad) where = "registers";
        if (result == 1) { const double d = std::fabs(f0 - f1) / std::max(1e-30, std::fabs(f0)); if (!(d <= tolerance) && f0 != f1) { bad = true; where = "st0"; } if (d > worst) worst = d; }
        for (size_t i = 0; i < blocks.size(); ++i) {
            const Block& b = blocks[i]; if (!b.floats) { if (memcmp(ref[i].data(), b.at, b.bytes)) { bad = true; where = b.name; } continue; }
            if (b.mixed) { const u32 *x = (u32*)ref[i].data(), *y = (u32*)b.at; for (u32 k = 0; k < b.bytes / 4; ++k) if (x[k] != y[k]) { float p, q; memcpy(&p, x + k, 4); memcpy(&q, y + k, 4); const double d = std::fabs((double)p - q) / std::max(1e-3, (double)std::fabs(p));
                if (d <= b.tolerance) { if (d > worst) worst = d, where = b.name; } else { if (wrong < 3) printf("  %s +%X: before %08X exe %08X %g ours %08X %g\n", b.name, 4 * k, ((u32*)start[i].data())[k], x[k], p, y[k], q); bad = true; where = b.name; break; } } continue; }
            const float *x = (float*)ref[i].data(), *y = (float*)b.at; double top = 0, off = 0; for (u32 k = 0; k < b.bytes / 4; ++k) { if (b.stride && 4 * k % b.stride >= b.used) continue; if (g_show && k < 8 && cases == 1) printf("  %s[%u] before %g exe %g ours %g\n", b.name, k, ((float*)start[i].data())[k], x[k], y[k]); top = std::max(top, (double)std::fabs(x[k])); if (memcmp(x + k, y + k, 4) && x[k] != y[k]) off = std::max(off, std::isfinite(x[k] - y[k]) ? (double)std::fabs(x[k] - y[k]) : 1e30); }
            const double d = off ? off / std::max(top, 1e-30) : 0; if (d > worst) { worst = d; where = b.name; } if (d > b.tolerance) { bad = true; where = b.name; }
        }
        if (bad) ++wrong;
    }
    void done() { printf("%-34s %08X %6d cases, %4d wrong, largest difference %.2g (%s); translation %.2f us, ours %.2f us a call = %.0f times\n", name, va, cases, wrong, worst, where, exeTime / cases, ourTime / cases, exeTime / std::max(ourTime, 1e-9)); g_bad += wrong; }
};
inline u8* memory(u32 n) { return (u8*)gp(gpages((n + 0xFFFF) & ~0xFFFFu)); }
inline u32 bits(float f) { u32 u; memcpy(&u, &f, 4); return u; }
}
