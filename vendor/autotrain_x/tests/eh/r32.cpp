// r32.cpp - real functions of the exe with try / catch, called from a 32-bit test module. The same image (exe + this module) runs twice: its machine code in a
// 32-bit process (host32.cpp) and translated in x64. The exe's bytes are the reference; nothing is replaced except the imports.
#include "common.h"
namespace std { class exception { public: virtual ~exception(); virtual const char* what() const; void *a, *b; }; }       // only caught by reference
template <class F> static F fn(DWORD va) { return (F)va; }
static void* xnew(DWORD n) { return fn<void*(__cdecl*)(DWORD)>(0xBF681B)(n); }
static void xfree(void* p) { fn<void(__cdecl*)(void*)>(0xBF65AC)(p); }
struct Str { DWORD al; union { char b[16]; wchar_t w[8]; void* p; }; DWORD size, cap, pad[2]; };
// BSP_LegacySboString_GrowAllocation 4089E0 and its wide twin 56B0F0: the block of 1.5 times the size fails (bad_alloc), catch (...) asks for the exact size and goes on
static NI void grow(Out& o, bool wide, DWORD want, DWORD cap, DWORD len, int bytes) {
    Str s; memset(&s, 0xCC, sizeof s); s.size = len; s.cap = cap; const DWORD lim = wide ? 8 : 16, ch = wide ? 2 : 1;
    if (cap >= lim) { s.p = xnew(bytes); for (int i = 0; i < bytes; ++i) ((char*)s.p)[i] = (char)('a' + i % 26); } else for (int i = 0; i < 16; ++i) s.b[i] = (char)('A' + i);
    say(o, "\ngrow%d want%x cap%x: ", wide, want, cap);
    try { D d(o, 1); fn<void(__thiscall*)(Str*, DWORD, DWORD)>(wide ? 0x56B0F0 : 0x4089E0)(&s, want, len); const char* q = s.cap >= lim ? (char*)s.p : s.b; say(o, "cap%x size%d text ", s.cap, s.size); for (DWORD i = 0; i < (len + 1) * ch; ++i) say(o, "%x,", (BYTE)q[i]); if (s.cap >= lim) xfree(s.p); }
    catch (std::exception& e) { say(o, "left by %s, cap%x size%d ", e.what(), s.cap, s.size); if (s.cap >= lim) xfree(s.p); }
    say(o, "chain%d ", __readfsdword(0) % 4);
}
// std::ios_base::clear 991000: builds and throws ios_base::failure, or rethrows what is being handled
static NI void clear(Out& o, int state, int mask, bool again) {
    DWORD ios[16]; memset(ios, 0, sizeof ios); ios[3] = mask; say(o, "\nclear%d mask%d re%d: ", state, mask, again);
    auto f = [&](bool r) { fn<void(__thiscall*)(void*, int, int)>(0x991000)(ios, state, r); };
    try { D d(o, 2); if (again) { try { throw Cnt(&o, state); } catch (Cnt& c) { c.id += 10; f(true); say(o, "stays "); } } else { f(false); say(o, "no throw "); } }
    catch (std::exception& e) { say(o, "E:%s ", e.what()); } catch (const Cnt& c) { say(o, "C%d.%d ", c.id, c.gen); } say(o, "state%d ", ios[2]);
}
// std::istream::_Ipfx 991A90: a virtual call inside its try block throws; catch (...) sets badbit and goes on behind the block, or rethrows if the mask asks for it
static int __fastcall flow(DWORD* sb, int) { Out* const g_o = (Out*)sb[1]; const int g_how = sb[2]; int& g_left = (int&)sb[3]; say(*g_o, "flow%d ", g_left); if (g_left-- > 0) return ' '; switch (g_how) { case 0: return -1; case 1: return 'x'; case 2: throw 77; case 3: throw Cnt(g_o, 5); case 4: { D d(*g_o, 6); DWORD ios[16]; memset(ios, 0, sizeof ios); ios[3] = 7; fn<void(__thiscall*)(void*, int, int)>(0x991000)(ios, 1, 0); } } return 'y'; }
static NI void ipfx(Out& o, int how, int mask, int spaces) {
    static DWORD vt[8] = {0, 0, 0, 0, (DWORD)&flow, (DWORD)&flow, 0, 0}; static DWORD vb[2] = {0, 0x10}; static short ct[256]; for (int i = 0; i < 256; ++i) ct[i] = i == ' ' ? 0x48 : 0;
    DWORD facet[8] = {0, 0, 0, 0, (DWORD)ct}, vec[64], loc[8] = {0, 100, (DWORD)vec, 64}; for (DWORD& v : vec) v = (DWORD)facet; DWORD none = 0, cnt = 0, ploc = (DWORD)loc, sb[16] = {(DWORD)vt}; sb[8] = (DWORD)&none; sb[12] = (DWORD)&cnt;
    DWORD st[24]; memset(st, 0, sizeof st); st[0] = (DWORD)vb; DWORD* ios = st + 4; ios[3] = mask; ios[4] = 1; ios[9] = (DWORD)&ploc; ios[10] = (DWORD)sb; sb[1] = (DWORD)&o; sb[2] = how; sb[3] = spaces;
    say(o, "\nipfx how%d mask%d spaces%d: ", how, mask, spaces);
    try { D d(o, 3); const int r = fn<int(__thiscall*)(void*, int)>(0x991A90)(st, 0) & 0xFF; say(o, "r%d ", r); } catch (std::exception& e) { say(o, "E:%s ", e.what()); } catch (int i) { say(o, "I%d ", i); } catch (const Cnt& c) { say(o, "C%d.%d ", c.id, c.gen); }
    say(o, "state%d refs%d ", ios[2], loc[1]);
}
// STL_Record10hRange_UninitializedCopy 43D110: a fault inside it passes its C++ handler and reaches our __except
static NI void fault(Out& o) { DWORD src[8] = {0x3F800000, 0x40000000, 0x7FFFFFF0, 0x1000, 0, 0, 0, 0}, dst[8]; say(o, "\nfault: "); __try { fn<DWORD(__fastcall*)(void*, void*, void*, int, int, int)>(0x43D110)(src, src + 8, dst, 0, 0, 0); say(o, "never "); } __except (GetExceptionCode() == 0xC0000005) { say(o, "AV dst%x,%x ", dst[0], dst[1]); } }
// a C++ exception that ends in __except: this CRT skips the destructors (RtlUnwind gets no record), a 2022 CRT with __except_handler4 runs them
static NI void thrower(Out& o) { D d(o, 8); throw Cnt(&o, 1); }
static NI void cxx_seh(Out& o) { say(o, "\ncxxseh: "); __try { thrower(o); } __except (say(o, "filter%x ", GetExceptionCode()), 1) { say(o, "except "); } }
static void round(Out& o) {
    for (int w = 0; w < 2; ++w) { grow(o, w, 40, 15 >> w, 5, 0); grow(o, w, 40, 31, 20, 64); grow(o, w, 40, w ? 0x50000000 : 0x90000000, 20, 64); grow(o, w, 3000, w ? 0x50000000 : 0xA0000000, 30, 64); grow(o, w, 0xF0000000, 31, 20, 64); grow(o, w, 0x7FFFFFF0, 15 >> w, 3, 0); }
    for (int s = 0; s < 8; ++s) for (int m = 0; m < 8; m += s & 1 ? 1 : 3) for (int r = 0; r < 2; ++r) clear(o, s, m, r);
    for (int h = 0; h < 5; ++h) for (int m = 0; m < 8; ++m) ipfx(o, h, m, m % 3);
    cxx_seh(o); fault(o); say(o, "\n");
}
struct W { Out o; unsigned bad; }; static W g_w[5]; static int g_rounds;
static DWORD WINAPI work(void* p) { W& w = *(W*)p; round(w.o); const int n = w.o.n; static const auto hash = [](Out& o, int a) { unsigned h = 5381; for (int i = a; i < o.n; ++i) h = h * 33 + o.b[i]; return h; }; const unsigned h0 = hash(w.o, 0); for (int r = 1; r < g_rounds; ++r) { round(w.o); w.bad += hash(w.o, n) != h0; w.o.n = n; } w.o.b[n] = 0; return h0; }
extern "C" void __cdecl entry(const Api* a, int rounds) {
    api = a; g_trace = rounds < 0; g_rounds = rounds; HANDLE h[4]; if (g_trace) { round(g_w[0].o); return; } work(&g_w[0]); a->put(g_w[0].o.b);
    for (int i = 0; i < 4; ++i) h[i] = a->Create(0, 0, work, &g_w[i + 1], 0, 0);
    Out& o = g_w[0].o; o.n = 0; for (int i = 0; i < 4; ++i) { DWORD c = 0; a->Wait(h[i], INFINITE); a->Code(h[i], &c); a->Close(h[i]); say(o, "thread%d hash %x bad %d\n", i, c, g_w[i + 1].bad); } say(o, "main bad %d\n", g_w[0].bad); a->put(o.b);
}
#include "nocrt.h"
