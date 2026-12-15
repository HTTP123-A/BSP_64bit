// user32 (hidden window), advapi32, shell32, ole32, ws2. Registry writes only on the 64-bit side (there they stay in memory)
#include "t.h"
#include <string>
#define U "user32.dll"
#define AD "advapi32.dll"
#define K "kernel32.dll"
static int g_seen[0x400]; static W g_create[12], g_mm; static W g_self;
static W wndproc(W* a) {   // like the exe's: remembers messages, keeps "this" in extra word 0, changes MINMAXINFO, passes on
    if (a[1] < 0x400) ++g_seen[a[1]];
    if (a[1] == WM_CREATE) { memcpy(g_create, P(a[3]), 48); call(U, "SetWindowLongA", {a[0], 0, g_create[0]}); return 0; }
    if (a[1] == WM_GETMINMAXINFO) { P<W>(a[3])[6] = 100; P<W>(a[3])[7] = 100; ++g_mm; }
    if (a[1] == WM_APP % 0x400) {} if (a[1] == WM_USER + 5) return a[2] * 2 + a[3];
    return call(U, "DefWindowProcA", {a[0], a[1], a[2], a[3]});
}
void cases() {
    const W b = mem(4096), n = mem(64), cls = str("G64Class");
    // ---- window
    W* c = P<W>(b); c[0] = 0x2000; c[1] = callback(wndproc, 4); c[3] = 0x18; c[4] = 0x400000; c[6] = call(U, "LoadCursorA", {0, 0x7F00}); OUT("cursor %d pop %u", c[6] != 0, g_pop); c[9] = cls;
    seterr(77); OUT("class %d err %u pop %u", call(U, "RegisterClassA", {b}) != 0, lasterr(), g_pop); SHOW(U, "RegisterClassA", b);
    const W r = mem(16); P<W>(r)[2] = 1280; P<W>(r)[3] = 720; SHOW(U, "AdjustWindowRect", r, 0xC00000, 0); dump("rect", r, 16);
    const W h = SHOWH(U, "CreateWindowExA", 0, cls, str("title"), 0xC00000, 20, 30, 640, 480, 0, 0, 0x400000, 0x123456);
    OUT("create: param %X inst %X parent %X %d %d %d %d style %X name %s class %s ex %X", g_create[0], g_create[1], g_create[3], g_create[4], g_create[5], g_create[6], g_create[7], g_create[8], P<char>(g_create[9]) ? "ptr" : "0", g_create[10] ? "ptr" : "0", g_create[11]);
    OUT("seen nccreate %d create %d nccalc %d minmax %d", g_seen[WM_NCCREATE], g_seen[WM_CREATE], g_seen[WM_NCCALCSIZE], g_mm > 0);
    SHOW(U, "GetWindowLongA", h, 0); OUT("proc %d", call(U, "GetWindowLongA", {h, (W)-4}) == c[1]); OUT("style %X ex %X inst %X", call(U, "GetWindowLongA", {h, (W)-16}), call(U, "GetWindowLongA", {h, (W)-20}), call(U, "GetWindowLongA", {h, (W)-6}));
    SHOW(U, "SetWindowLongA", h, 4, 0x80001234); SHOW(U, "GetWindowLongA", h, 4); SHOW(U, "SetWindowLongA", h, (W)-21, 0x90001234); SHOW(U, "GetWindowLongA", h, (W)-21); SHOW(U, "SetWindowLongA", h, (W)-16, 0x80000000); OUT("style %X", call(U, "GetWindowLongA", {h, (W)-16}));
    SHOW(U, "SetWindowPos", h, 0, 50, 60, 320, 200, 0x24 | 0x10); SHOW(U, "GetWindowRect", h, r); dump("rect", r, 16); SHOW(U, "GetClientRect", h, r); dump("client", r, 16); P<W>(b)[0] = 60; SHOW(U, "GetWindowInfo", h, b); dump("info", b, 48);
    // ---- messages
    PostMessageA((HWND)(intptr_t)(int)h, WM_USER + 7, 11, -2); SHOW(U, "PeekMessageA", b, h, WM_USER + 7, WM_USER + 7, 1); W* m = P<W>(b); OUT("  hwnd %d msg %X wp %X lp %X", m[0] == h, m[1], m[2], m[3]); SHOW(U, "TranslateMessage", b); SHOW(U, "PeekMessageA", b, h, WM_USER + 7, WM_USER + 7, 1);
    m[0] = h; m[1] = WM_USER + 5; m[2] = 4; m[3] = 100; m[4] = 1; SHOW(U, "DispatchMessageA", b); OUT("send %d", (int)SendMessageA((HWND)(intptr_t)(int)h, WM_USER + 5, 1, -5)); SHOWV(U, "PostQuitMessage", 9); memset(m, 0, 28); SHOW(U, "PeekMessageA", b, 0, WM_QUIT, WM_QUIT, 1); OUT("  quit %X %u", m[1], m[2]);
    const W dc = SHOWH(U, "GetDC", h); SHOW("gdi32.dll", "GetDeviceCaps", dc, 12); SHOW(U, "ReleaseDC", h, dc); SHOWH(U, "GetDesktopWindow"); SHOW(U, "GetSystemMetrics", 0); SHOW(U, "GetSystemMetrics", 23); SHOW(U, "GetDoubleClickTime"); SHOW(U, "GetKeyNameTextA", 0x1E0000, b, 50); OUT("  %s", P<char>(b));
    { const W p0 = raw(addr(U, "GetKeyState"), {0x10}); (void)p0; OUT("pop %u", g_pop); call(U, "ShowCursor", {1}); OUT("pop %u", g_pop); call(U, "ShowCursor", {0}); call(U, "GetFocus", {}); OUT("pop %u", g_pop); call(U, "GetActiveWindow", {}); OUT("pop %u", g_pop); call(U, "GetLastActivePopup", {h}); OUT("pop %u", g_pop); const W ws = call(U, "GetProcessWindowStation", {}); OUT("station %d pop %u", ws != 0, g_pop); SHOW(U, "GetUserObjectInformationA", ws, 1, b, 12, n); OUT("  need %u", *P<W>(n)); }
#if defined(_WIN64)
    OUT("[only here] t"); memset(g_seen, 0, sizeof g_seen); const W old = call(U, "ShowWindow", {h, 1}); if (old || g_seen[WM_ACTIVATE] != 1 || g_seen[WM_SETFOCUS] != 1 || g_seen[WM_SIZE] != 1 || call(U, "GetFocus", {}) != h || IsWindowVisible((HWND)(intptr_t)(int)h) || !(call(U, "GetWindowLongA", {h, (W)-16}) & WS_VISIBLE)) OUT("ShowWindow play is wrong"); if (g_pop != 2) OUT("pop?");
    { const W k = mem(8); W e = call(AD, "RegCreateKeyExA", {0x80000001, str("Software\\G64Test"), 0, 0, 0, 0x20006, 0, k, k + 4}); if (e || P<W>(k)[1] != 1) OUT("reg create %u", e); e = call(AD, "RegSetValueExA", {*P<W>(k), str("V"), 0, 1, str("abc"), 4}); *P<W>(n) = 64; W e2 = call(AD, "RegQueryValueExA", {*P<W>(k), str("v"), 0, n + 4, b, n}); if (e || e2 || strcmp(P<char>(b), "abc") || P<W>(n)[0] != 4 || P<W>(n)[1] != 1) OUT("reg value %u %u", e, e2); call(AD, "RegCloseKey", {*P<W>(k)}); e = call(AD, "RegOpenKeyExA", {0x80000001, str("Software\\G64Test"), 0, 0x20019, k}); if (e) OUT("reg open %u", e); call(AD, "RegCloseKey", {*P<W>(k)}); HKEY q; if (!RegOpenKeyA(HKEY_CURRENT_USER, "Software\\G64Test", &q)) OUT("REAL REGISTRY WAS WRITTEN"); if (call(AD, "RegDeleteKeyA", {0x80000001, str("Software\\G64Test")})) OUT("reg delete"); }
#endif
    // ---- registry reads (32-bit view)
    const W k = mem(8); SHOW(AD, "RegOpenKeyExA", 0x80000002, str("SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion"), 0, 0x20019, k); *P<W>(n) = 4096; SHOW(AD, "RegQueryValueExA", *P<W>(k), str("SystemRoot"), 0, n + 4, b, n); OUT("  %s type %u len %u", P<char>(b), P<W>(n)[1], P<W>(n)[0]); *P<W>(n) = 2; SHOW(AD, "RegQueryValueExA", *P<W>(k), str("SystemRoot"), 0, 0, b, n); OUT("  len %u", *P<W>(n)); SHOW(AD, "RegQueryValueExA", *P<W>(k), str("nope"), 0, 0, 0, n); SHOW(AD, "RegCloseKey", *P<W>(k)); SHOW(AD, "RegOpenKeyExA", 0x80000002, str("SOFTWARE\\NoSuchKeyG64"), 0, 0x20019, k);
    SHOW(AD, "RegOpenKeyExA", 0x80000002, str("SOFTWARE\\Valve\\Steam"), 0, 0x20019, k); if (*P<W>(k)) { *P<W>(n) = 4096; SHOW(AD, "RegQueryValueExA", *P<W>(k), str("InstallPath"), 0, 0, b, n); OUT("  %s", P<char>(b)); SHOW(AD, "RegCloseKey", *P<W>(k)); }
    // ---- security: the calls of BSP_XLivePipe_Create / CopyLogonSid / IsUserAdministrator
    const W au = mem(8), sid = mem(8); P<unsigned char>(au)[5] = 5; SHOW(AD, "AllocateAndInitializeSid", au, 2, 32, 544, 0, 0, 0, 0, 0, 0, sid); const W l = call(AD, "GetLengthSid", {*P<W>(sid)}); OUT("len %u pop %u", l, g_pop); dump("sid", *P<W>(sid), l); SHOW(AD, "CheckTokenMembership", 0, *P<W>(sid), n); OUT("  member %u", *P<W>(n)); const W s2 = mem(64); SHOW(AD, "CopySid", 64, s2, *P<W>(sid)); dump("copy", s2, l); SHOW(AD, "CopySid", 4, s2, *P<W>(sid));
    SHOW(AD, "OpenProcessToken", 0xFFFFFFFF, 8, k); const W tok = *P<W>(k); SHOW(AD, "GetTokenInformation", tok, 2, 0, 0, n); const W need = *P<W>(n), tg = mem(need); SHOW(AD, "GetTokenInformation", tok, 2, tg, need, n); const W cnt = *P<W>(tg); OUT("  %u groups, needed %u", cnt, need); unsigned sum = 0; for (W i = 0; i < cnt; ++i) { const W q = P<W>(tg + 4)[2 * i], z = call(AD, "GetLengthSid", {q}); for (W j = 0; j < z; ++j) sum = sum * 31 + P<unsigned char>(q)[j]; sum = sum * 31 + P<W>(tg + 4)[2 * i + 1]; } OUT("  sum %08X", sum);
    SHOW(AD, "GetTokenInformation", tok, 1, 0, 0, n); SHOW(AD, "GetTokenInformation", tok, 1, b, 400, n); dump("user", P<W>(b)[0], 12); *P<W>(n) = 0; SHOW(AD, "GetTokenInformation", tok, 20, b, 4, n); OUT("  elevated %u size %u", *P<W>(b), *P<W>(n)); SHOW(K, "CloseHandle", tok);
    W* e = P<W>(b); memset(e, 0, 64); e[0] = 0x1F01FF; e[1] = 2; e[2] = 0; e[5] = 0; e[6] = 2; e[7] = *P<W>(sid); const W acl = mem(8); SHOW(AD, "SetEntriesInAclW", 1, b, 0, acl); dump("acl", *P<W>(acl), P<WORD>(*P<W>(acl))[1]); const W sd = mem(32); SHOW(AD, "InitializeSecurityDescriptor", sd, 1); SHOW(AD, "SetSecurityDescriptorDacl", sd, 1, *P<W>(acl), 0); OUT("  rev %u control %X dacl right %d", P<unsigned char>(sd)[0], P<WORD>(sd)[1], P<W>(sd)[4] == *P<W>(acl)); SHOW(K, "LocalFree", *P<W>(acl)); SHOW(AD, "FreeSid", *P<W>(sid));
    SHOW(AD, "CryptAcquireContextW", k, 0, 0, 1, 0xF0000000); SHOW(AD, "CryptGenRandom", *P<W>(k), 16, b); SHOW(AD, "CryptReleaseContext", *P<W>(k), 0);
    // ---- the rest
    SHOW("shell32.dll", "SHGetSpecialFolderPathA", 0, b, 5, 0); OUT("  %s", P<char>(b)); OUT("htons %X pop %u", call("ws2_32.dll", "#9", {0x1234}) & 0xFFFF, g_pop); const W we = SHOWH("ws2_32.dll", "WSACreateEvent"); SHOW("ws2_32.dll", "WSACloseEvent", we); SHOW("winmm.dll", "timeBeginPeriod", 1);
    *P<W>(b) = 60; call("powrprof.dll", "GetActivePwrScheme", {n}); OUT("pop %u", g_pop);
    SHOW(U, "SetFocus", 0); OUT("destroy %d", (int)DestroyWindow((HWND)(intptr_t)(int)h)); OUT("ncdestroy seen %d", g_seen[WM_NCDESTROY]);
}
