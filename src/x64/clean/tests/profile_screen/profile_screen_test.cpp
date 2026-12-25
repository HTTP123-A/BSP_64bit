// profile_screen_test.cpp - Linux: the profile screen of imports/imp_xlive.cpp as the game drives it (XShowSigninUI, XLivePreTranslateMessage, XLiveRender),
// with the window (usr::), the renderer's 2D layer and the game's input replaced by recorders. run.py here builds the game folder and calls the steps:
//   profile_screen_test <game folder> <save folder> first|second|click|nolayer       last line: PROFILE PASS | PROFILE FAIL <n>
#include XLIVE_CPP
#include <cstdarg>
#include <fstream>
#include <iterator>
static int bad; static std::vector<std::string> lines;
#define CK(c) do { if (!(c)) { ++bad; printf("  FAIL line %d: %s\n", __LINE__, #c); } } while (0)
namespace x32 {
void glog(const char* f, ...) { char b[2000]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); lines.push_back(b); }
void gstop(Cpu*, const char* f, ...) { printf("PROFILE FAIL stop %s\n", f); fflush(stdout); std::_Exit(1); }
Cpu* cur() { return nullptr; }
Imp::Imp(const char*, const char*, void (*)(Cpu&)) {}
namespace input { static int holds, frees; void hold(bool on) { ++(on ? holds : frees); } }
}
static uint8_t keyBytes[256];
namespace usr {   // imports/linux/user_sdl
static bool text; void textOwn(bool on) { text = on; }
uint8_t keyState(int vk) { return keyBytes[vk]; }
bool getRect(uint32_t, int32_t* r, bool) { r[0] = r[1] = 0; r[2] = 1600; r[3] = 900; return true; }
static std::vector<uint32_t> chars; void translate(const Msg& m) { if (m.wp == 13 || m.wp == 8 || m.wp == 27) chars.push_back(m.wp); }
}
static size_t quads; static std::string firstPicture;
static bool layer(const void* f, size_t n) { quads = n ? static_cast<const uilayer::Frame*>(f)->quads : 0; if (n) firstPicture = static_cast<const uilayer::Frame*>(f)->tex[0]; return true; }
static bool send(uint32_t msg, uint32_t wp, int x = 0, int y = 0) { prof::G_MSG m{0x10000, msg, wp, 0, 0, x, y}; return XLivePreTranslateMessage(&m) != FALSE; }
static void type(const char* s) { XLiveRender(); for (; *s; ++s) if (usr::text) send(0x102, static_cast<unsigned char>(*s)); }   // SDL has no letters unless they are asked for
static std::string who() { bool ok; const Identity i = GetIdentity(0, &ok); return ok ? i.name : ""; }
int main(int, char** v) {
    const auto wide = [](const char* s) { std::wstring r; for (; *s; ++s) r += static_cast<wchar_t>(static_cast<unsigned char>(*s)); return r; };
    x32::paths_init(wide(v[1]).c_str(), wide(v[2]).c_str()); const std::string step = v[3], save = v[2];
    if (step != "nolayer") x32::g_ui_layer = layer;
    CK(who().empty()); CK(!send(0x100, 'A'));                              // no screen: the keys are the game's
    XShowSigninUI(1, 0); XLiveRender();
    if (step == "first") {                                                 // no profile yet: a name is asked for
        CK(quads > 0 && firstPicture.rfind(v[1], 0) == 0); CK(x32::input::holds == 1); CK(who().empty());
        CK(send(0x100, 'H')); type("Hal"); send(0x100, 8); for (const uint32_t c : usr::chars) send(0x102, c); usr::chars.clear(); type("lsey"); CK(send(0x100, 13));
        keyBytes[13] = 0x80; XLiveRender(); CK(who() == "Halsey"); CK(quads == 0); CK(!usr::text); XLiveRender(); CK(!x32::input::frees);   // Enter still down: not for the game
        keyBytes[13] = 0; for (int i = 0; i < 4; ++i) XLiveRender(); CK(x32::input::frees == 1); CK(!send(0x100, 'A'));
        CK(GetIdentity(0).onlineXuid == 0 && GetIdentity(0).offlineXuid == picker::offlineXuid("Halsey"));
        CK(fposix::statPath(save + "/xlive_profiles.ini").ok);
    } else if (step == "enter") {                                          // Return alone: a new player reaches the menu, under a name that is not the computer's
        send(0x100, 13); XLiveRender(); CK(who() == "Player"); CK(quads == 0); CK(GetIdentity(0).onlineXuid == 0);
        std::ifstream f(save + "/xlive_profiles.ini"); std::string all{std::istreambuf_iterator<char>(f), {}}; CK(all.find(",Player") != all.npos);
        for (const auto& l : lines) if (l.find("signin mode") != l.npos) CK(l.find("name=(none given)") != l.npos);
    } else if (step == "second") {                                         // the list; a second profile with a save folder of its own
        CK(!usr::text); send(0x100, 40); send(0x100, 13); type("Nimitz"); send(0x100, 13); XLiveRender(); CK(who() == "Nimitz"); CK(GetIdentity(0).onlineXuid == 1);
    } else if (step == "click") {                                          // the mouse on the second line of the list: the one played before
        const float S = 900; const int x = static_cast<int>(800 + (0.4f - 0.5f) * S * 4 / 3), y = static_cast<int>(450 + (0.39f + 0.054f * 1.5f - 0.5f) * S);
        send(0x200, 0, x, y); XLiveRender(); CK(send(0x201, 1, x, y)); XLiveRender(); XLiveRender(); CK(who() == "Halsey"); CK(GetIdentity(0).onlineXuid == 0);
    } else CK(who() == "Halsey");                                          // no renderer for the screen: the last profile signs in
    if (bad) for (const auto& l : lines) printf("  log: %s\n", l.c_str());
    printf(bad ? "PROFILE FAIL %d\n" : "PROFILE PASS\n", bad); fflush(stdout); std::_Exit(bad != 0);
}
