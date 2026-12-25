// picker_test.cpp - the profile screen without the game: store rules, keys, characters, mouse, and the draw lists for the mock pictures.
//   picker_test.exe <game folder> <work folder>   -> prints PASS/FAIL lines; writes <work>\<page>.uil (draw lists, text) for mock.py
// Build + run: python -B tests/picker/run.py (cl x64 from proto/env64.txt). Uses no guest code.
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../imports/picker.h"
#include <cstdio>
#include <fstream>
#include <set>
#include <sstream>
using namespace picker;
static int g_bad, g_ok;
#define CK(c) do { if (c) ++g_ok; else { ++g_bad; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static std::string G, W;
static bool readGame(const std::string& rel, std::string& out) { std::ifstream f(G + "\\" + rel, std::ios::binary); if (!f) return false; std::ostringstream s; s << f.rdbuf(); out = s.str(); return true; }
static void dump(const Draw& d, const char* name) {   // text: "tex <i> <rel>" then "q x0 y0 x1 y1 u0 v0 u1 v1 rgba tex"
    std::ofstream f(W + "\\" + name + ".uil");
    for (size_t i = 0; i < d.tex.size(); ++i) f << "tex " << i << ' ' << d.tex[i] << '\n';
    for (const auto& q : d.q) f << "q " << q.x0 << ' ' << q.y0 << ' ' << q.x1 << ' ' << q.y1 << ' ' << q.u0 << ' ' << q.v0 << ' ' << q.u1 << ' ' << q.v1 << ' ' << q.rgba << ' ' << (int)q.tex << '\n';
}
static void typeText(Ui& u, const char* s) { for (; *s; ++s) u.chr((wchar_t)*s); }
int main(int argc, char** argv) {
    if (argc < 3) { printf("picker_test <game folder> <work folder>\n"); return 2; }
    G = argv[1]; W = argv[2]; CreateDirectoryA(W.c_str(), nullptr);
    const std::wstring ini = std::wstring(W.begin(), W.end()) + L"\\xlive_profiles.ini"; DeleteFileW(ini.c_str());
    std::set<uint32_t> folders;                     // save folders that exist
    auto taken = [&](uint32_t id) { return folders.count(id) != 0; };
    Art art; CK(art.load(readGame)); if (!art.error.empty()) printf("art: %s\n", art.error.c_str());
    CK(art.viper().g.count('A') && art.viper().line == 26 && art.viper().texW == 512);
    // ---- empty: the screen opens on the name page, cannot be left without a profile
    Store s; s.load(ini, taken); CK(s.list().empty());
    Ui u; u.open(s, false); CK(u.isOpen() && u.page() == Page::Name);
    Draw d; u.mouse(0.62f, 0.45f, 0, 0); u.build(art, d, 0.2); dump(d, "name_empty");
    u.key(VK_ESCAPE); CK(u.isOpen() && u.page() == Page::Name);                         // nothing to go back to
    { Store e; DeleteFileW((ini + L".enter").c_str()); e.load(ini + L".enter", [](uint32_t) { return false; }); Ui w; w.open(e, false); w.key(VK_RETURN); uint32_t n = 99;   // Return alone goes on
      CK(!w.isOpen() && w.chosen(n) && n == 0 && e.find(0)->name == "Player"); w.open(e, true); w.key(VK_DOWN); w.key(VK_RETURN); w.key(VK_RETURN); CK(w.chosen(n) && e.find(n)->name == "Player 2"); }
    typeText(u, "Te!st"); CK(u.typed() == "Test");                                      // '!' is not a name letter
    u.build(art, d, 0.2); dump(d, "name_typed");
    u.key(VK_RETURN); uint32_t id = 99; CK(!u.isOpen() && u.chosen(id) && id == 0);     // first profile = id 0 = save\0
    folders.insert(0); s.touch(0, 1765860000); s.save();
    // ---- reload: the list has it; create a second one with the mouse
    Store s2; s2.load(ini, taken); CK(s2.list().size() == 1 && s2.list()[0].name == "Test" && s2.lastId() == 0);
    folders.insert(1);                                                                  // a folder save\1 is there already (removed profile): skipped
    u.open(s2, true); CK(u.page() == Page::List && u.focus() == 0);
    u.key(VK_DOWN); CK(u.focus() == 1); u.build(art, d, 0.2); u.key(VK_RETURN); CK(u.page() == Page::Name);
    typeText(u, "test"); u.key(VK_RETURN); CK(u.isOpen() && u.page() == Page::Name);   // same name, other case: refused
    for (int i = 0; i < 4; ++i) u.chr(8); typeText(u, "Admiral Yamamoto99"); CK(u.typed().size() == kNameMax);
    for (int i = 0; i < 7; ++i) u.chr(8); typeText(u, "Halsey"); u.build(art, d, 0.2);
    // click "accept": find its box from the layout (item 0 on the name page) by moving over the left button
    bool clicked = false; for (float x = 0.25f; x < 0.5f && !clicked; x += 0.01f) for (float y = 0.55f; y < 0.7f && !clicked; y += 0.005f) { u.mouse(x, y, 0, 0); if (u.focus() == 0) { u.mouse(x, y, 1, 0); clicked = !u.isOpen(); } }
    CK(clicked && u.chosen(id) && id == 2);                                             // 1 is taken by a folder
    s2.touch(2, 1765900000); s2.save();
    Store s3; s3.load(ini, taken); CK(s3.list().size() == 2 && s3.list()[0].id == 2 && s3.lastId() == 2);
    for (int k = 0; k < 9; ++k) s3.add("Captain " + std::to_string(k)); s3.save();      // more rows than fit: scroll arrow
    u.open(s3, true); u.mouse(0.33f, 0.33f, 0, 0); u.build(art, d, 0.2); dump(d, "list");
    // ---- delete with the confirmation: "no" is the default, then yes
    u.key(VK_HOME); u.key(VK_DELETE); CK(u.page() == Page::Remove && u.focus() == 1); u.build(art, d, 0.2); dump(d, "remove");
    u.key(VK_RETURN); CK(u.page() == Page::List && s3.list().size() == 11);
    u.key(VK_HOME); const uint32_t victim = s3.list()[0].id; u.key(VK_DELETE); u.key(VK_LEFT); u.key(VK_RETURN); CK(s3.list().size() == 10 && !s3.find(victim));
    Store s4; s4.load(ini, taken); CK(s4.list().size() == 10 && !s4.find(victim));
    u.key(VK_ESCAPE); CK(!u.isOpen() && !u.chosen(id));                                // signed in already: Esc closes without a choice
    // ---- the old single profile: save\0 without the file is adopted under the ini's name
    DeleteFileW(ini.c_str()); Store s5; s5.load(ini, taken); s5.adopt("HoangPhuc"); CK(s5.list().size() == 1 && s5.list()[0].id == 0 && s5.list()[0].name == "HoangPhuc");
    CK(offlineXuid("HoangPhuc") == 0xE00000002A5CEA04ULL);                              // the XUID of the Lenovo log: the save keeps its owner
    // ---- damaged ini (crash while quitting, disk full, junk): bad lines are skipped, nothing hangs, the screen still works
    { std::ofstream f(ini, std::ios::binary | std::ios::trunc);
      f << "last=abc\r\nnext=\r\nprofile=1,123,Good\r\nprofile=2,5\r\nprofile=,,\r\nprofile=4294967295,1,Max\r\nprofile=7,9,Good\r\n";
      f.write("\0\0\xff\xfe\x01junk\0=\0", 12); f << "\r\nprofile=3,77,Bad!Name\r\nprofile=5,8,Tail"; }   // last line cut, no newline
    { std::ofstream t(ini + L".tmp", std::ios::binary); t << "profile=9,9,Half"; }            // a half-written .tmp is never read
    Store s6; s6.load(ini, taken);
    CK(s6.list().size() == 3 && s6.find(1) && s6.find(4294967295u) && s6.find(5) && !s6.find(7) && !s6.find(3) && !s6.find(9));
    u.open(s6, false); CK(u.isOpen() && u.page() == Page::List);
    for (int i = 0; i < 9 && u.focus() != 3; ++i) u.key(VK_DOWN); u.key(VK_RETURN);           // row after the profiles = create
    CK(u.page() == Page::Name); typeText(u, "Fresh"); u.key(VK_RETURN); id = 99; CK(!u.isOpen() && u.chosen(id) && s6.find(id) && s6.find(id)->name == "Fresh");
    Store s7; s7.load(ini, taken); CK(s7.list().size() == 4 && s7.byName("Fresh"));
    { std::ofstream f(ini, std::ios::binary | std::ios::trunc); } Store s8; s8.load(ini, taken); CK(s8.list().empty());   // 0 bytes = no profiles
    printf("%s: %d checks, %d failed\n", g_bad ? "FAIL" : "PASS", g_ok + g_bad, g_bad); return g_bad ? 1 : 0;
}
