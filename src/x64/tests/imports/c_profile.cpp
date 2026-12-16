// profile: the profile screen of our xlive (imp_xlive.cpp prof + picker.cpp) through the game's own calls, without a window or a renderer:
// XShowSigninUI opens it, messages come through XLivePreTranslateMessage, XLiveRender hands the 2D layer to a fake renderer, the choice comes back as
// XN_SYS_SIGNINCHANGED and as the online XUID (= save folder) of XUserGetSigninInfo. Only the 64-bit side does something; it prints deviations.
// Reads the game pictures of C:\BSP\BSP_Source\out\game (G64_TEST_GAME), writes only into its own folder.
#include "t.h"
#include <string>
#if defined(_WIN64)
#include "../../renderer/src/shared/ui_layer.h"
#include <fstream>
#include <sstream>
namespace x32 { extern bool (*g_ui_layer)(const void* frame, size_t bytes); void paths_init(const wchar_t* base, const wchar_t* overlay); }
#define CK(c) do { if (!(c)) OUT("line %d: %s", __LINE__, #c); } while (0)
static int g_frames, g_quads, g_clears; static std::string g_tex0;
static bool layer(const void* p, size_t n) {
    if (!p || n < sizeof(uilayer::Frame)) { ++g_clears; return true; }
    const auto* f = (const uilayer::Frame*)p; ++g_frames; g_quads = (int)f->quads; g_tex0 = f->tex[0]; return true;
}
static W X(int ord, std::initializer_list<W> a) { char n[12]; snprintf(n, sizeof n, "#%d", ord); return call("xlive.dll", n, a); }
static W g_msg;
static void msg(W m, W w) { P<W>(g_msg)[0] = 0; P<W>(g_msg)[1] = m; P<W>(g_msg)[2] = w; P<W>(g_msg)[3] = 0; const W r = X(5030, {g_msg}); CK(r == 1); }
static void type(const char* s) { for (; *s; ++s) msg(WM_CHAR, (unsigned char)*s); }
static void frame() { X(5002, {}); }
static std::string file(const std::string& f) { std::ifstream s(f); std::ostringstream o; o << s.rdbuf(); return o.str(); }
#endif
void cases() {
#if defined(_WIN64)
    char c[300]; GetCurrentDirectoryA(300, c); const std::string here = c;
    char g[300]; const std::string game = GetEnvironmentVariableA("G64_TEST_GAME", g, 300) ? g : "C:\\BSP\\BSP_Source\\out\\game";
    CreateDirectoryA("boot", nullptr); { FILE* f = fopen("boot\\live.ini", "w"); fputs("own_folders=1\n", f); fclose(f); } SetEnvironmentVariableA("G64_HOME", here.c_str());   // saves below <game>\user_folders (overlay)
    { FILE* f = fopen("x.ini", "w"); fputs("[stub]\nlog=1\n[signin]\nname=Tester\n", f); fclose(f); } SetEnvironmentVariableA("XLIVE_STUB_INI", (here + "\\x.ini").c_str());
    x32::paths_init(std::wstring(game.begin(), game.end()).c_str(), L"over");
    x32::g_ui_layer = layer; g_msg = mem(32); const W n = mem(64), b = mem(256);
    const W l = X(5270, {0x2F, 0});
    auto signin = [&] { W id = 0; while (X(651, {l, 0, n, n + 4})) if (P<W>(n)[0] == 0xA) id = 1; return id; };
    // 1. nobody: the screen opens on the name page; nothing reaches the game until a profile is made
    CK(X(5260, {1, 0}) == 0); frame(); CK(g_frames == 1 && g_quads > 50 && g_tex0.find("interface") != std::string::npos);
    CK(X(5262, {0}) == 0);                                            // still signed out
    msg(WM_KEYDOWN, VK_ESCAPE); frame(); CK(g_frames == 2 && signin() == 0);
    type("Test"); msg(WM_KEYDOWN, VK_RETURN); frame(); CK(signin() == 1 && g_clears >= 1);
    CK(X(5262, {0}) == 1); memset(P(b), 0xCC, 0x28); X(5267, {0, 2, b}); CK(P<W>(b)[0] == 0 && P<W>(b)[1] == 0);   // online XUID 0 = save\0
    X(5263, {0, b, 32}); CK(!strcmp(P<char>(b), "Test"));
    CK(file("xlive_profiles.ini").find("profile=0,") != std::string::npos);
    // 2. signed in: a second profile, chosen with the arrows
    const int f0 = g_frames; CK(X(5260, {1, 0}) == 0); frame(); CK(g_frames == f0 + 1);
    msg(WM_KEYDOWN, VK_DOWN); msg(WM_KEYDOWN, VK_RETURN); type("Second"); msg(WM_KEYDOWN, VK_RETURN); frame(); CK(signin() == 1);
    memset(P(b), 0xCC, 0x28); X(5267, {0, 2, b}); CK(P<W>(b)[0] == 1 && P<W>(b)[1] == 0);   // save\1
    X(5263, {0, b, 32}); CK(!strcmp(P<char>(b), "Second"));
    // 3. Esc on the list with someone signed in: closed, no change, no notification
    X(5260, {1, 0}); frame(); msg(WM_KEYDOWN, VK_ESCAPE); frame(); CK(signin() == 0); memset(P(b), 0xCC, 0x28); X(5267, {0, 2, b}); CK(P<W>(b)[0] == 1);
    // 4. a new run reads the list: newest first, the last one remembered
    const std::string ini = file("xlive_profiles.ini"); CK(ini.find("last=1") != std::string::npos && ini.find("profile=1,") < ini.find("profile=0,"));
    // 5. keys outside the screen go to the game
    P<W>(g_msg)[1] = WM_KEYDOWN; P<W>(g_msg)[2] = VK_RETURN; CK(X(5030, {g_msg}) == 0);
    x32::g_ui_layer = nullptr;
#endif
}
