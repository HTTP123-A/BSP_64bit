// crttest: own\crt.cpp against the translated C library of the exe: result registers, st0, kept registers, every byte of the memory, errno and the state of rand.
// crttest.exe <exe> <rounds per function> <seed> [cw hex, default 007F] [time]     run in the guest64 folder (replace.ini all=0)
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
#include <string>
#include <vector>
namespace x32 { void load_image(const char* path); void bind_imports(); void replace_install(); struct Rep; Rep* rep_list(); }
using namespace x32;
static unsigned long long g_r; static u32 Rnd() { g_r ^= g_r << 13; g_r ^= g_r >> 7; g_r ^= g_r << 17; return (u32)(g_r >> 16); }
static bool Ch(u32 n) { return Rnd() % n == 0; }
static u16 g_cw = 0x7F; static int g_rounds, g_total; static u32 M, PTD, T1, T2, OUT_, ARR; static const u32 BYTES = 0x3000;
struct Case { std::vector<u32> a; double st[2]; int nst = 0; u32 eax = 0xA, ecx = 0xC, edx = 0xD; void d(double v) { u32 w[2]; memcpy(w, &v, 8); a.push_back(w[0]); a.push_back(w[1]); } };
struct Res { u32 eax, ecx, edx, ebx, esp, top; double st0; bool kept; };
static Res run(Cpu& c, Fn fn, const Case& k) {
    const u32 sp = c.esp; c.esp -= 64 + 4 * (u32)k.a.size(); const u32 low = c.esp; m32(low) = 0xC0DE; for (size_t i = 0; i < k.a.size(); ++i) m32(low + 4 + 4 * (u32)i) = k.a[i];
    c.eax = k.eax; c.ecx = k.ecx; c.edx = k.edx; c.ebx = 0xB; c.esi = 0x51; c.edi = 0xD1; c.ebp = 0xBB; c.top = 0; for (int i = 0; i < 8; ++i) c.st[i] = 7.5; for (int i = k.nst - 1; i >= 0; --i) { c.top = (c.top - 1) & 7; c.st[c.top] = k.st[i]; }
    c.cw = g_cw; c.df = 1; fn(c);   // df: the translation of strrchr forgot its cld (14/12, told the lead)
     Res r{c.eax, c.ecx, c.edx, c.ebx, c.esp - low, c.top & 7, c.st[c.top & 7], c.esi == 0x51 && c.edi == 0xD1 && c.ebp == 0xBB && c.cw == g_cw}; c.esp = sp; return r;
}
static u32 bitsf(float f) { u32 u; memcpy(&u, &f, 4); return u; } static unsigned long long bitsd(double d) { unsigned long long u; memcpy(&u, &d, 8); return u; }
enum { EAX = 1, EDX = 2, ST0 = 4, REM = 8, LOW8 = 16 };
static Fn ours(u32 va) { for (Rep* r = rep_list(); r; r = r->next) if (r->va == va && !strncmp(r->module, "crt_", 4)) return r->fn; printf("%08X not registered\n", va); exit(2); }
template <class G> static void test(Cpu& c, const char* name, u32 va, int what, G&& gen) {
    static std::vector<u8> start, ref; const Fn us = ours(va), ex = core_fn(va); int bad = 0, shown = 0; long long ulp = 0; int off = 0; if (getenv("NAMES")) puts(name);
    for (int i = 0; i < g_rounds; ++i) {
        for (u32 o = 0; o < BYTES; o += 4) m32(M + o) = 0xCCCCCCCC; Case k; gen(k); start.assign(gp<u8>(M), gp<u8>(M) + BYTES); m32(PTD + 8) = 0; m32(PTD + 0x14) = 1 + i;
        const Res a = run(c, ex, k); ref.assign(gp<u8>(M), gp<u8>(M) + BYTES); const u32 e0 = m32(PTD + 8), s0 = m32(PTD + 0x14); memcpy(gp(M), start.data(), BYTES); m32(PTD + 8) = 0; m32(PTD + 0x14) = 1 + i;
        const Res b = run(c, us, k); const u32 e1 = m32(PTD + 8), s1 = m32(PTD + 0x14); const u32 mask = what & LOW8 ? 0xFF : ~0u;
        bool ok = a.esp == b.esp && a.top == b.top && a.kept && b.kept && e0 == e1 && s0 == s1 && !memcmp(ref.data(), gp(M), BYTES) && (!(what & EAX) || (a.eax & mask) == (b.eax & mask)) && (!(what & EDX) || a.edx == b.edx) && (!(what & REM) || (a.ecx == b.ecx && a.ebx == b.ebx)) && ((what & REM) || (a.ebx == 0xB && b.ebx == 0xB));
        if (what & ST0 && bitsd(a.st0) != bitsd(b.st0) && !(a.st0 != a.st0 && b.st0 != b.st0)) { const long long u = std::signbit(a.st0) != std::signbit(b.st0) ? 1ll << 62 : llabs((long long)(bitsd(a.st0) - bitsd(b.st0))); if (ok && u <= 1) { if (off++ < 6 && getenv("ULP")) printf("  ULP %s %.17g %.17g exe %.17g ours %.17g\n", name, k.st[0], k.st[1], a.st0, b.st0); } else ok = false; if (u > ulp) ulp = u; }
        if (!ok && ++bad && ++shown <= 4) { u32 at = 0; while (at < BYTES && ref[at] == m8(M + at)) ++at; printf("  DIFF %s: eax %08X %08X edx %08X %08X st0 %.17g %.17g esp %X %X top %u %u errno %u %u rand %X %X memory at %X kept %d %d; x %.17g %.17g; %.60s | %.60s\n", name, a.eax, b.eax, a.edx, b.edx, a.st0, b.st0, a.esp, b.esp, a.top, b.top, e0, e1, s0, s1, at, a.kept, b.kept, k.nst ? k.st[0] : 0., k.nst > 1 ? k.st[1] : 0., (char*)start.data() + (T1 - M), (char*)start.data() + (T2 - M)); }
    }
    if (bad || off) printf("%-12s cw %04X: %d cases, %d different, %d by the last bit\n", name, g_cw, g_rounds, bad, off); g_total += bad;
}
static std::string Word(int max) { static const char* const set[] = {"aAbBzZ", "0123456789+-.eE xX", "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 _.,\\/:%-", "\t\r\n []{}@`~\x7f\x80\xff\xe1"}; std::string s; const char* p = set[Rnd() % 4]; const int n = Rnd() % (max + 1), l = (int)strlen(p); for (int i = 0; i < n; ++i) s += p[Rnd() % l]; return s; }
static u32 putz(u32 at, const std::string& s) { at += Rnd() % 5; memcpy(gp(at), s.c_str(), s.size() + 1); return at; }
static u32 putw(u32 at, const std::string& s) { at += 2 * (Rnd() % 3); for (size_t i = 0; i <= s.size(); ++i) m16(at + 2 * (u32)i) = i < s.size() ? (u16)((u8)s[i] | (Ch(9) ? 0x100 * (Rnd() % 40) : 0)) : 0; return at; }
static std::pair<std::string, std::string> Two() { std::string a = Word(40), b = Ch(2) ? a : Word(Ch(2) ? 3 : 40); if (!b.empty() && Ch(3)) b[Rnd() % b.size()] ^= Ch(2) ? 0x20 : 1; for (char& x : b) if (!x) x = 'q'; if (Ch(4)) b = b.substr(0, Rnd() % (b.size() + 1)); if (Ch(6) && !a.empty()) b = a.substr(Rnd() % a.size()); return {a, b}; }
static double Num() {
    double v; switch (Rnd() % 9) { case 0: return 0.0 * (Ch(2) ? 1 : -1); case 1: v = (int)(Rnd() % 2001) - 1000; break; case 2: { const unsigned long long u = (unsigned long long)Rnd() << 32 | Rnd(); memcpy(&v, &u, 8); if (!std::isfinite(v)) v = 1; break; }
        case 3: v = (Rnd() % 2000001 / 1e6) - 1; break; case 4: v = (float)((Rnd() % 2000001 / 1e6) - 1); break; case 5: v = ((double)Rnd() - 2147483648.0) / 65536; break; case 6: v = (int)(Rnd() % 101 - 50) * 1.5707963267948966; break; case 7: v = (float)(((double)Rnd() - 2147483648.0) / 1e6); break; default: v = ((double)Rnd() - 2147483648.0) * 4.0; } return v;
}
static std::string Digits() { char b[200]; switch (Rnd() % 6) { case 0: sprintf(b, "%d", (int)Rnd()); break; case 1: sprintf(b, "%.*g", Rnd() % 19, Num()); break; case 2: sprintf(b, "%.*f", Rnd() % 8, ((double)Rnd() - 2147483648.0) / 1e5); break; case 3: sprintf(b, "0x%x", Rnd()); break; case 4: sprintf(b, "%u%u", Rnd(), Rnd()); break; default: return Word(12); } std::string s = b; if (Ch(4)) s = " \t" + s; if (Ch(4)) s += Word(5); return s; }
static void Format(std::string& f, Case& k) {                             // random format with fitting arguments
    const int n = Rnd() % 6; for (int i = 0; i < n; ++i) {
        for (char x : Word(5)) if (x != '%') f += x; if (Ch(12)) { f += "%%"; continue; } f += '%'; for (int j = Rnd() % 3; j--;) f += "-+ #0"[Rnd() % 5];
        if (Ch(2)) { if (Ch(5)) { f += '*'; k.a.push_back(Rnd() % 24 - 4); } else f += std::to_string(1 + Rnd() % 20); } const bool real = Ch(3); if (Ch(2)) { f += '.'; if (Ch(5)) { f += '*'; k.a.push_back(Rnd() % 14); } else if (Rnd() % 6) f += std::to_string(Rnd() % 18); }
        if (real) { f += "fgeEG"[Rnd() % 5]; k.d(Num()); } else switch (Rnd() % 5) { case 0: f += 's'; k.a.push_back(Ch(20) ? 0 : putz(OUT_ + 0x800 + 0x40 * i, Word(30))); break; case 1: f += 'c'; k.a.push_back(1 + Rnd() % 255); break; case 2: if (Ch(2)) { f += Ch(2) ? "ll" : "I64"; f += "duxXo"[Rnd() % 5]; k.a.push_back(Rnd()); k.a.push_back(Ch(2) ? 0 : Rnd()); } else { f += "h"; f += "dux"[Rnd() % 3]; k.a.push_back(Rnd()); } break; case 3: f += 'p'; k.a.push_back(Rnd()); break; default: if (Ch(3)) f += 'l'; f += "diuxXo"[Rnd() % 6]; k.a.push_back(Ch(2) ? Rnd() : Rnd() % 100); }
    } f += Ch(2) ? "" : "end";
}
static void Compare(Cpu& c) { const u32 n = c.esp + 4; const int x = (int)m32(m32(n)) >> 8, y = (int)m32(m32(n + 4)) >> 8; c.eax = x < y ? -1 : x > y; c.esp += 4; }     // the low 8 bits show the order of equal ones
static void Compare3(Cpu& c) { const u32 n = c.esp + 8; const int x = (int)m32(m32(n)) >> 8, y = (int)m32(m32(n + 4)) >> 8; c.eax = (x < y ? -1 : x > y) * (int)m32(c.esp + 4); c.esp += 4; }
static void Ptd(Cpu& c) { c.eax = PTD; c.esp += 4; } static void Same(Cpu& c) { c.eax = m32(c.esp + 4); c.esp += 4; }
static void Refused(Cpu& c) { printf("  the exe would end the program here (invalid parameter)\n"); ++g_total; c.esp += 4; }
static void speed(Cpu& c) {
    LARGE_INTEGER q, a, b; QueryPerformanceFrequency(&q); const auto t = [&](const char* n, u32 va, Case k, int loops) { double ns[2]; for (int w = 0; w < 2; ++w) { const Fn f = w ? ours(va) : core_fn(va); double best = 1e99; for (int r = 0; r < 5; ++r) { QueryPerformanceCounter(&a); for (int i = 0; i < loops; ++i) run(c, f, k); QueryPerformanceCounter(&b); best = std::min(best, (b.QuadPart - a.QuadPart) * 1e9 / q.QuadPart / loops); } ns[w] = best; } printf("%-24s translated %8.1f ns   x64 %8.1f ns (both with about 10 ns of the test around)\n", n, ns[0], ns[1]); };
    strcpy(gp<char>(T1), "Models/Ships/USS_Enterprise/enterprise_hull.mmod"); strcpy(gp<char>(T2), "models/ships/uss_enterprise/enterprise_hull.MMOD"); strcpy(gp<char>(ARR), "%s %d %.3f");
    for (u32 n : {12u, 48u, 200u, 1024u, 16384u}) { Case k; const u32 big = gpages(0x20000); k.a = {big, big + 0x10000, n}; char s[40]; sprintf(s, "memcpy %u", n); t(s, 0xBF7680, k, 200000); k.a = {big, 0, n}; sprintf(s, "memset %u", n); t(s, 0xBF79F0, k, 200000); }
    Case k; k.a = {T1, T2}; t("_stricmp 48", 0xBF7FBF, k, 100000); t("strcmp", 0xC05920, k, 100000); k.a = {T1, T2}; t("strstr", 0xBF9440, k, 100000); k.a = {OUT_, ARR, T1, 42}; k.d(3.14159); t("sprintf", 0xBF7A6A, k, 20000);
    Case m; m.nst = 2; m.st[0] = 0.7; m.st[1] = 0.3; t("sqrt", 0xBF7030, m, 200000); t("sin", 0xBFE5E0, m, 100000); t("atan2", 0xBF701A, m, 100000); t("pow", 0xBFEB10, m, 100000); t("fmod", 0xBF857A, m, 100000); t("_ftol2_sse", 0xBF7420, m, 200000); Case f; f.d(2.7); t("floor", 0xBF85B0, f, 200000); Case r; t("rand", 0xBF98CF, r, 200000);
}
static unsigned long long Main(void* tm) {
    Cpu& c = *attach("test", 0x100000); M = gpages(0x10000); PTD = gpages(0x1000); T1 = M + 0x100; T2 = M + 0x400; OUT_ = M + 0x1000; ARR = M + 0x700;
    // the C library after its start: SSE2 found, a thread block with the "C" locale, the number converters, pointers not encoded
    m32(0x109EEA0) = m32(0x109EEA4) = 1; m32(0x109DD78) = 1; m32(PTD + 0x68) = m32(0xE160D0); m32(PTD + 0x6C) = m32(0xE162B0); m32(PTD + 0x24) = PTD + 0x300; m32(0xE15BE0) = 0xC06768; m32(0xE15BE4) = 0xC05E11; m32(0xE15BE8) = 0xC05D7B; m32(0xE15BEC) = 0xC05D0A;
    if (tm) { speed(c); return 0; }
    const auto S2 = [](Case& k) { auto [a, b] = Two(); k.a = {putz(T1, a), putz(T2, b)}; }; const auto S2N = [&](Case& k) { S2(k); k.a.push_back(Rnd() % 45); };
    const auto W2 = [](Case& k) { auto [a, b] = Two(); k.a = {putw(T1, a), putw(T2, b)}; }; const auto W2N = [&](Case& k) { W2(k); k.a.push_back(Rnd() % 45); };
    const auto SC = [](Case& k) { const std::string s = Word(50); k.a = {putz(T1, s), Ch(4) ? Rnd() % 256 : s.empty() ? 0 : (u32)(int)s[Rnd() % s.size()]}; }; const auto CH = [](Case& k) { k.a = {Rnd() % 257 - 1}; };
    const auto fill = [](u32 at, u32 n) { for (u32 i = 0; i < n; ++i) m8(at + i) = (u8)Rnd(); };
    const auto COPY = [&](Case& k) { const u32 n = Ch(3) ? Rnd() % 1200 : Rnd() % 70; fill(T1, 0x900); k.a = {T1 + Rnd() % 900, T1 + (Ch(2) ? Rnd() % 900 : 0x1000 + Rnd() % 900), n}; };
    test(c, "memcpy", 0xBF7680, EAX, COPY); test(c, "memmove", 0xBF87E0, EAX, COPY); test(c, "memset", 0xBF79F0, EAX, [&](Case& k) { k.a = {T1 + Rnd() % 64, Rnd(), Ch(3) ? Rnd() % 3000 : Rnd() % 80}; });
    test(c, "memcmp", 0xC1EF55, EAX, [&](Case& k) { const u32 n = Rnd() % 90; fill(T1, 100); memcpy(gp(T2 + 1), gp(T1), 100); if (Ch(2)) m8(T2 + 1 + Rnd() % 100) ^= 1 << Rnd() % 8; k.a = {T1, T2 + 1, n}; });
    test(c, "memchr", 0xBFA700, EAX, [&](Case& k) { fill(T1, 100); const u32 o = Rnd() % 8; k.a = {T1 + o, m8(T1 + Rnd() % 100), Rnd() % 90}; });
    const auto COPYS = [&](Case& k) { const u32 n = Rnd() % 200; fill(T1, 400); k.a = {T2, n + Rnd() % 50, T1 + Rnd() % 8, n}; }; test(c, "memcpy_s", 0xBF672C, EAX, COPYS); test(c, "memmove_s", 0xBF67A7, EAX, COPYS);
    test(c, "strcmp", 0xC05920, EAX, S2); test(c, "_stricmp", 0xBF7FBF, EAX, S2); test(c, "_strnicmp", 0xBFAE6B, EAX, S2N); test(c, "strncmp", 0xBF75B3, EAX, S2N); test(c, "strchr", 0xBF86F0, EAX, SC); test(c, "strrchr", 0xBF87B0, EAX, SC);
    test(c, "strstr", 0xBF9440, EAX, S2); test(c, "strspn", 0xBF9840, EAX, S2); test(c, "strcspn", 0xBF9A50, EAX, S2); test(c, "strpbrk", 0xBFF1D0, EAX, S2); test(c, "strncpy", 0xBF9280, EAX, S2N); test(c, "strncat", 0xBFB7B0, EAX, S2N);
    const auto CPS = [](Case& k) { const std::string a = Word(40), b = Word(40); k.a = {putz(T1, a), (u32)(a.size() + b.size() + 1 + Rnd() % 20), putz(T2, b)}; }; test(c, "strcpy_s", 0xBF93A4, EAX, CPS); test(c, "strcat_s", 0xBF97CB, EAX, CPS);
    test(c, "wcsncmp", 0xBFDCB7, EAX, W2N); test(c, "wcschr", 0xBFD6C1, EAX, [&](Case& k) { W2(k); k.a[1] = Ch(5) ? 0 : m16(k.a[0] + 2 * (Rnd() % 9)); }); test(c, "wcscspn", 0xC0382C, EAX, W2); test(c, "wcsncpy", 0xBFAEEF, EAX, W2N); test(c, "_wcsicmp", 0xC03A39, EAX, W2); test(c, "wcsstr", 0xBFD341, EAX, W2);
    static const struct { const char* n; u32 va; } kCt[] = {{"isupper", 0xBFD7B1}, {"islower", 0xBFD829}, {"isdigit", 0xBFD8A1}, {"isspace", 0xBFD998}, {"ispunct", 0xBFDA10}, {"iscntrl", 0xBFDC05}, {"isxdigit", 0xBFD91E}, {"isalpha", 0xBFD737}, {"isalnum", 0xBFDA8D}, {"toupper", 0xBF924E}, {"tolower", 0xBF9611}}; for (auto& t : kCt) test(c, t.n, t.va, EAX, CH);
    test(c, "iswspace", 0xBFD562, EAX, [](Case& k) { k.a = {Rnd() % 256}; });
    const auto DG = [](Case& k) { k.a = {putz(T1, Digits())}; }; test(c, "atol", 0xBF83F1, EAX, DG); test(c, "atoi", 0xBF8417, EAX, DG); test(c, "atof", 0xBFA66C, ST0, DG);
    test(c, "_itoa", 0xBF9010, EAX, [](Case& k) { k.a = {Ch(2) ? Rnd() : Rnd() % 2001 - 1000, T1, Ch(2) ? 10 : 2 + Rnd() % 35}; }); test(c, "strtol", 0xC03468, EAX, [&](Case& k) { DG(k); k.a.push_back(Ch(3) ? 0 : OUT_); k.a.push_back(Ch(2) ? 10 : Ch(3) ? 0 : 2 + Rnd() % 35); }); test(c, "strtod", 0xC0373C, ST0, [&](Case& k) { DG(k); k.a.push_back(Ch(3) ? 0 : OUT_); });
    test(c, "strerror", 0xBFFA8A, EAX, [](Case& k) { k.a = {Rnd() % 60 - 5}; }); test(c, "srand", 0xBF98C2, 0, [](Case& k) { k.a = {Rnd()}; }); test(c, "rand", 0xBF98CF, EAX, [](Case&) {});
    const u32 c2 = host_fn("cmp", Compare), c3 = host_fn("cmp3", Compare3); const auto SORT = [&](Case& k) { const u32 n = Rnd() % 90, r = Ch(2) ? 5 : 1000; for (u32 i = 0; i < n; ++i) m32(ARR + 8 * i) = (Rnd() % r) << 8 | i, m32(ARR + 8 * i + 4) = Rnd(); k.a = {ARR, n, 8, c2}; }; test(c, "qsort", 0xBFC350, 0, SORT); test(c, "qsort_s", 0xBFBF10, 0, [&](Case& k) { SORT(k); k.a[3] = c3; k.a.push_back(Ch(2) ? 1 : ~0u); });
    test(c, "sprintf", 0xBF7A6A, EAX, [](Case& k) { std::string f; Case v; Format(f, v); k.a = {OUT_, putz(T1, f)}; k.a.insert(k.a.end(), v.a.begin(), v.a.end()); });
    test(c, "sprintf_s", 0xBF7AFF, EAX, [](Case& k) { std::string f; Case v; Format(f, v); k.a = {OUT_, 0x700, putz(T1, f)}; k.a.insert(k.a.end(), v.a.begin(), v.a.end()); });
    test(c, "vsprintf_s", 0xBF7289, EAX, [](Case& k) { std::string f; Case v; Format(f, v); k.a = {OUT_, 0x700, putz(T1, f), ARR}; for (size_t i = 0; i < v.a.size(); ++i) m32(ARR + 4 * (u32)i) = v.a[i]; });
    for (int s = 0; s < 1; ++s) test(c, s ? "sscanf_s" : "sscanf", s ? 0xBF7573 : 0xBF7533, EAX, [s](Case& k) { std::string f, t; k.a = {0, 0}; const int n = 1 + Rnd() % 5; for (int i = 0; i < n; ++i) {
        static const char* const F[] = {"%d", "%f", "%lf", "%s", "%x", "%u", "%i", "%hd", "%[a-z]", "%[^,]", "%c", "%3d", "%5s", "%I64d", "%o", "%g", "%e", "%n", "%*d", "%*s"}; const int w = Rnd() % 20; f += F[w]; if (w < 18) { k.a.push_back(OUT_ + 0x40 * i); if (s && strchr("3890", "0003000088030000"[w < 16 ? w : 0]) && (w == 3 || w == 8 || w == 9 || w == 10 || w == 12)) k.a.push_back(0x40); }
        t += Rnd() % 4 ? Digits().substr(0, 50) : Word(10); if (Ch(2)) { f += ' '; t += ' '; } if (Ch(4)) { f += ','; t += ','; } } k.a[0] = putz(T1, t); k.a[1] = putz(T2, f); });
    const auto X1 = [](Case& k) { k.nst = 1; k.st[0] = Num(); if (g_cw == 0x7F && Ch(2)) k.st[0] = (float)k.st[0]; if (!std::isfinite(k.st[0])) k.st[0] = 1; }; const auto X2 = [&](Case& k) { X1(k); k.nst = 2; k.st[1] = Num(); if (Ch(2)) k.st[1] = (float)k.st[1]; if (!std::isfinite(k.st[1])) k.st[1] = 2; };
    static const struct { const char* n; u32 va; } kM[] = {{"sqrt", 0xBF7030}, {"sin", 0xBFE5E0}, {"cos", 0xBFE740}, {"tan", 0xBFA020}, {"asin", 0xBFE870}, {"acos", 0xBF9940}, {"atan", 0xBF8490}, {"exp", 0xBFEEEC}, {"log", 0xBFA910}, {"log10", 0xBFEDA0}};   // sinh, cosh, tanh: the translation stops at 0xC18920 (not translated)
    for (auto& t : kM) test(c, t.n, t.va, ST0, [&](Case& k) { X1(k); const std::string s = t.n; if (s == "sqrt" || s[0] == 'l') k.st[0] = fabs(k.st[0]) + (s[0] == 'l' ? 1e-300 : 0); else if (s == "asin" || s == "acos") while (fabs(k.st[0]) > 1) k.st[0] /= 1e9; else if (s == "exp" || s.back() == 'h') while (fabs(k.st[0]) > 700) k.st[0] /= 1e3; else while (fabs(k.st[0]) > 1e9) k.st[0] /= 1e6; });
    test(c, "atan2", 0xBF701A, ST0, X2); test(c, "pow", 0xBFEB10, ST0, [&](Case& k) { X2(k); k.st[1] = fabs(k.st[1]) + 1e-9; while (k.st[1] > 1e6) k.st[1] /= 1e5; while (fabs(k.st[0]) > 40) k.st[0] /= 1e3; }); test(c, "fmod", 0xBF857A, ST0, [&](Case& k) { X2(k); if (k.st[0] == 0) k.st[0] = 1; while (fabs(k.st[1]) > 1e12) k.st[1] /= 1e9; });
    const auto D1 = [](Case& k) { k.d(Num()); }; test(c, "floor", 0xBF85B0, ST0, D1); test(c, "ceil", 0xBFA7B0, ST0, D1); test(c, "modf", 0xBFE980, ST0, [](Case& k) { k.d(Num()); k.a.push_back(T1); }); test(c, "frexp", 0xBFEF3B, ST0, [](Case& k) { k.d(Num()); k.a.push_back(T1); }); test(c, "_finite", 0xBFA4EC, EAX, [](Case& k) { const unsigned long long u = (unsigned long long)(Rnd() | (Ch(3) ? 0x7FF00000 : 0)) << 32 | Rnd(); double d; memcpy(&d, &u, 8); k.a = {(u32)u, (u32)(u >> 32)}; });
    test(c, "difftime64", 0xBFF210, ST0, [](Case& k) { k.a = {Rnd(), Rnd() & 0x7FFF, Rnd(), Rnd() & 0x7FFF}; }); test(c, "_ftol2_sse", 0xBF7420, EAX, X1); test(c, "_ftol2", 0xBF7456, EAX | EDX, X1);
    const auto L2 = [](Case& k) { for (int i = 0; i < 2; ++i) { const int s = Rnd() % 4; k.a.push_back(Rnd() >> (s == 1 ? 20 : 0) | 1); k.a.push_back(s == 0 ? 0 : s == 1 ? (Ch(2) ? 0 : ~0u) : Rnd() >> (s == 2 ? 0 : 24)); } }; test(c, "_allmul", 0xBF7DF0, EAX | EDX, L2); test(c, "_alldiv", 0xBF7D40, EAX | EDX, L2); test(c, "_allrem", 0xC1AF90, EAX | EDX, L2); test(c, "_aulldiv", 0xC113A0, EAX | EDX, L2); test(c, "_aulldvrm", 0xC0F730, EAX | EDX | REM, L2);
    const auto SH = [](Case& k) { k.eax = Rnd(); k.edx = Rnd(); k.ecx = Rnd() % 300; }; test(c, "_allshl", 0xBF9640, EAX | EDX, SH); test(c, "_aullshr", 0xBFAED0, EAX | EDX, SH); test(c, "div", 0xC03DBE, EAX | EDX, [](Case& k) { k.a = {Rnd(), Rnd() >> Rnd() % 31 | 1}; });
    printf("C library over the translation, cw %04X, %d cases per function: %s (%d)\n", g_cw, g_rounds, g_total ? "FAIL" : "ok", g_total); return g_total;
}
int main(int n, char** v) {
    setvbuf(stdout, nullptr, _IONBF, 0); load_image(v[1]); bind_imports(); g_rounds = atoi(v[2]); g_r = 0x9E3779B97F4A7C15ull * (atoi(v[3]) + 1); if (n > 4) g_cw = (u16)strtoul(v[4], nullptr, 16); replace_install();
    set_fn(0xC051B7, Ptd, "test"); set_fn(0xC04FDE, Same, "test"); set_fn(0xBF66EF, Refused, "test");
    const u32 size = 0x400000, st = gpages(size); low_stack(gp(st), size); return (int)run_on_stack(gp(st), size, Main, (void*)(size_t)(n > 5)) != 0;
}
