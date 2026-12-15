// xlive: our shims against the 32-bit xlive.dll of BSP_Source (copied, exe patches switched off). First every ordinal with zeros, then the game's own sequences.
#include "t.h"
#include <string>
static std::string D() { char b[300]; return GetEnvironmentVariableA("G64_XLIVE", b, 300) && sizeof(void*) == 4 ? b : "xlive.dll"; }
static std::string g_d;
static W X(int ord, std::initializer_list<W> a) { char n[12]; snprintf(n, sizeof n, "#%d", ord); return call(g_d.c_str(), n, a); }
#define XS(ord, ...) do { const W r_ = X(ord, {__VA_ARGS__}); OUT("%d = %08X pop %u", ord, r_, g_pop); } while (0)
static const struct { int o, n; } ALL[] = {
#include "xlive_words.inc"
};
void cases() {
    g_d = D(); const W b = mem(4096), ov = mem(64), n = mem(64), h1 = mem(64);
    for (auto& x : ALL) { if (x.o == 5002 || x.o == 5003) continue; W a[16] = {}; char s[12]; snprintf(s, sizeof s, "#%d", x.o); W r = 0; switch (x.n) {   // all arguments 0
        case 0: r = X(x.o, {}); break; case 1: r = X(x.o, {0}); break; case 2: r = X(x.o, {0, 0}); break; case 3: r = X(x.o, {0, 0, 0}); break; case 4: r = X(x.o, {0, 0, 0, 0}); break; case 5: r = X(x.o, {0, 0, 0, 0, 0}); break;
        case 6: r = X(x.o, {0, 0, 0, 0, 0, 0}); break; case 7: r = X(x.o, {0, 0, 0, 0, 0, 0, 0}); break; case 8: r = X(x.o, {0, 0, 0, 0, 0, 0, 0, 0}); break; case 9: r = X(x.o, {0, 0, 0, 0, 0, 0, 0, 0, 0}); break; case 10: r = X(x.o, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}); break; case 11: r = X(x.o, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}); break; case 12: r = X(x.o, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}); break; default: OUT("words %d?", x.n); }
        (void)a; if (x.o == 5270) OUT("5270 handle %d pop %u", r != 0, g_pop); else OUT("%d = %08X pop %u", x.o, r, g_pop); }
    // start-up (0xA40DF0)
    XS(5297, b, 0x20029900); XS(5310); memset(P(b), 0xCC, 400); XS(1, 0x202, b); OUT("  wsa %02X%02X %s", P<unsigned char>(b)[1], P<unsigned char>(b)[0], P<char>(b) + 4 + 257); XS(38, 0xC02); XS(84, 0x20C); XS(5005, 0, 0); XS(5007, 0);
    const W l = X(5270, {0x2F, 0}); OUT("listener %d pop %u", l != 0 && l != 0xFFFFFFFF, g_pop); XS(5262, 0); memset(P(b), 0xCC, 64); XS(5267, 0, 1, b); dump("info", b, 0x28); XS(651, l, 0, n, n + 4);
    // message box with an overlapped result, then sign in
    memset(P(ov), 0, 64); const W ev = call("kernel32.dll", "CreateEventA", {0, 1, 0, 0}); P<W>(ov)[3] = ev; P<W>(b)[0] = wstr(L"Sign in"); P<W>(b)[1] = wstr(L"No"); XS(5266, 1, wstr(L"t"), wstr(L"?"), 2, b, 0, 1, n, ov); P<W>(ov)[3] = 1; dump("ov", ov, 32); P<W>(ov)[3] = ev; OUT("  result %u, event %u", *P<W>(n), call("kernel32.dll", "WaitForSingleObject", {ev, 0})); XS(1083, ov, n, 1); XS(1082, ov); P<W>(ov)[0] = 997; XS(1083, ov, n, 0); XS(1082, ov);
    XS(5260, 1, 0); memset(P(n), 0, 32); XS(651, l, 0, n, n + 4); OUT("  id %X param %u next word %X", P<W>(n)[0], P<W>(n)[1], P<W>(n)[2]); XS(651, l, 0, n, n + 4); XS(5262, 0); XS(5262, 1); XS(5261, 0, n); dump("xuid", n, 8); XS(5263, 0, b, 128); OUT("  %s", P<char>(b)); memset(P(b), 0xCC, 64); XS(5267, 0, 2, b); dump("info", b, 0x28); XS(5267, 1, 1, b); XS(5265, 0, 0xFE, n); OUT("  allowed %u", *P<W>(n));
    // profile settings (0x8D45D0)
    const W ids = mem(32); const W idv[4] = {0x10040015, 0x10040024, 0x10040002, 0x10040003}; memcpy(P(ids), idv, 16); *P<W>(n) = 0; XS(5331, 0, 0, 4, ids, n, 0, 0); const W need = *P<W>(n); memset(P(b), 0xCC, 400); XS(5331, 0, 0, 4, ids, n, b, 0); OUT("  need %u count %u points inside %d", need, P<W>(b)[0], P<W>(b)[1] == b + 8); dump("settings", b + 8, 0xA0); XS(5331, 0, 7, 4, ids, n, b, ov); OUT("  ov %u %X", P<W>(ov)[0], P<W>(ov)[6]);
    // DLC list (0x994450)
    memset(P(n), 0xCC, 32); XS(5360, 4, 0, n, n + 4); const W en = P<W>(n)[1]; OUT("  buffer %u handle %d next word %X", P<W>(n)[0], en != 0 && en != 0xFFFFFFFF, P<W>(n)[2]); XS(5256, en, b, 128, n, 0); memset(P(ov), 0, 64); XS(5256, en, b, 128, n, ov); dump("ov", ov, 32); XS(5256, 0x1234, b, 128, n, 0); SHOW(g_d.c_str(), "#5251", en); SHOW(g_d.c_str(), "#5251", en);
    // network calls offline
    W s = X(3, {2, 2, 17}); OUT("socket %X", s); XS(27); XS(26, str("192.168.1.2")); XS(26, str("x")); XS(40, 0x1234); XS(73, b); dump("addr", b, 36); XS(75); memset(P(n), 0xCC, 32); XS(54, n, n + 8); OUT("  kid byte %X next %X", P<unsigned char>(n)[0] >> 4, P<W>(n)[6]); XS(53, n, 16); memset(P(n), 0xCC, 32); XS(70, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, n); dump("qos", n, 12); memset(P(n), 0xCC, 32); XS(71, 0, 0, n); dump("qos", n, 12); memset(P(n), 0xCC, 32); XS(67, str("host"), 0, n); dump("dns", n, 12); XS(5008, 0, n, n + 4); dump("xhv", n, 12); XS(18, s, b, 10, 0); XS(27);
    // sessions, stats, strings: 64-bit values in the middle of the arguments
    memset(P(n), 0xCC, 48); memset(P(ov), 0, 64); XS(5300, 1, 0, 2, 2, n, b, ov, n + 8); dump("session", n, 16); dump("ov", ov, 32); XS(5317, 5, 0x11111111, 0x22222222, 1, b, ov); dump("ov", ov, 32); XS(5333, 5, 0, 1, 2, n, b, ov); XS(5319, 1, 0, 5, 1, 0, 0, 0, 0, n, b, ov); XS(5314, 0, 1, 2, n); XS(5252, 0, 1, 2); XS(5365, 0, 1, 2, 3, 4);
    memset(P(n), 0xCC, 48); XS(5286, 1, 2, 3, 4, 5, b, n, n + 4); dump("stats", n, 12); XS(5284, 1, 2, 3, 4, b, n, n + 4); memset(P(b), 0xCC, 64); XS(5303, 0, str("en"), 3, b + 200, 64, b, 0); OUT("  strings %u points inside %d", P<WORD>(b)[0], P<W>(b)[1] == b + 8); dump("res", b + 8, 16); memset(P(n), 0xCC, 48); XS(5304, ov, n, n + 8, n + 16); dump("progress", n, 28); XS(5312, 0, 0, 5, n, n + 4); XS(5335, 0, 5, n, n + 4); dump("title", n, 12); XS(5276, 0, 1, 4, b); XS(5292, 0, 1, 2, ov); XS(5022, b); XS(5030, b); XS(5006);
    { const DWORD t0 = GetTickCount(); for (int i = 0; i < 61; ++i) X(5002, {}); const DWORD dt = GetTickCount() - t0; printf("[ t] limiter: %lu ms for 61 frames\n", dt); OUT("limiter 60 frames/s: %s pop %u", dt > 900 && dt < 1400 ? "about a second" : "wrong", g_pop); } X(5003, {}); OUT("pop %u", g_pop);
}
