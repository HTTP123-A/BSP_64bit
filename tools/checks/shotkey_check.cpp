// shotkey_check.cpp - test of renderer/src/host_dx11/shot_file.h and shot_toast.h (branch shotkey, 23.12); built and run by tools/checks/shotkey_check.py.
// argv[1] = a scratch folder. Prints one "ok" / "FAIL" line a case, exit code = number of FAIL lines.
#include "../../src/x64/renderer/src/host_dx11/shot_file.h"
#include "../../src/x64/renderer/src/host_dx11/shot_toast.h"
#include "../../src/x64/renderer/linux/png_write.h"
#include <cstring>
#include <fstream>
#include <regex>
static int g_fail;
static void say(bool ok, const char* what, const std::string& more = {}) { std::printf("%s %s%s%s\n", ok ? "ok  " : "FAIL", what, more.empty() ? "" : ": ", more.c_str()); if (!ok) ++g_fail; }
static bool pngEnc(const std::string& p, uint32_t w, uint32_t h, const uint8_t* px) { return bsppng::writeBGRA(p, w, h, px); }
static bool failEnc(const std::string&, uint32_t, uint32_t, const uint8_t*) { return false; }
static bool halfEnc(const std::string& p, uint32_t, uint32_t, const uint8_t*) { std::ofstream(p, std::ios::binary) << "half"; return false; }   // leaves a stub behind
int main(int argc, char** argv) {
    namespace fs = std::filesystem; if (argc < 2) return 99;
    const fs::path root = fs::u8path(argv[1]); std::error_code ec; fs::remove_all(root, ec); fs::create_directories(root, ec);
    // name: BSP_<date>_<time>.png, the next one of the same second gets _2
    const std::string folder = shotfile::u8(root / "pics"); fs::create_directories(folder, ec);
    const std::time_t t = 1798000000; const std::string a = shotfile::name(folder, t);
    say(std::regex_match(shotfile::u8(fs::u8path(a).filename()), std::regex(R"(BSP_\d{4}-\d{2}-\d{2}_\d{2}-\d{2}-\d{2}\.png)")), "name BSP_<date>_<time>.png", a);
    std::ofstream(fs::u8path(a)) << "x"; const std::string b = shotfile::name(folder, t);
    say(b != a && b.find("_2.png") != std::string::npos, "second in the same second gets _2", b);
    // folder: BSP_SHOT_DIR wins
#ifdef _WIN32
    _putenv_s("BSP_SHOT_DIR", folder.c_str());
#else
    setenv("BSP_SHOT_DIR", folder.c_str(), 1);
#endif
    say(shotfile::dir() == folder, "BSP_SHOT_DIR is the folder", shotfile::dir());
#ifdef _WIN32
    _putenv_s("BSP_SHOT_DIR", "");
#else
    unsetenv("BSP_SHOT_DIR");
#endif
    const std::string def = shotfile::dir();
#ifdef _WIN32
    say(def.find("My Games") != std::string::npos && def.find("Screenshots") != std::string::npos, "default folder Documents\\My Games\\BSP\\Screenshots", def);
#else
    say(def.size() > 12 && def.compare(def.size() - 12, 12, "/screenshots") == 0, "default folder <overlay>/screenshots", def);
#endif
    // a good write: the finished file only, no .part left
    std::vector<uint8_t> px(16 * 8 * 4, 200); std::string why;
    const std::string good = shotfile::u8(root / "pics" / "sub" / "good.png");   // the folder "sub" does not exist yet
    say(shotfile::write(good, 16, 8, px.data(), pngEnc, why) && fs::exists(fs::u8path(good)) && !fs::exists(fs::u8path(good + ".part")), "write makes the folder and the file", why);
    std::ifstream f(fs::u8path(good), std::ios::binary); char sig[8] = {}; f.read(sig, 8);
    say(!std::memcmp(sig, "\x89PNG\r\n\x1a\n", 8), "the file is a PNG");
    // the plants: nothing throws, a reason comes back, no stub is left
    std::ofstream(fs::u8path(shotfile::u8(root / "afile"))) << "x";
    why.clear(); bool ok = shotfile::write(shotfile::u8(root / "afile" / "x.png"), 16, 8, px.data(), pngEnc, why);   // the "folder" is a file
    say(!ok && !why.empty(), "plant: the folder cannot be made -> false + reason", why);
    why.clear(); ok = shotfile::write(shotfile::u8(root / "pics" / "enc.png"), 16, 8, px.data(), failEnc, why);
    say(!ok && !why.empty() && !fs::exists(fs::u8path(shotfile::u8(root / "pics" / "enc.png"))), "plant: the encoder fails -> false + reason + no file", why);
    why.clear(); ok = shotfile::write(shotfile::u8(root / "pics" / "half.png"), 16, 8, px.data(), halfEnc, why);
    say(!ok && !fs::exists(fs::u8path(shotfile::u8(root / "pics" / "half.png.part"))) && !fs::exists(fs::u8path(shotfile::u8(root / "pics" / "half.png"))), "plant: a half written file is removed", why);
    why.clear(); ok = shotfile::write(shotfile::u8(root / "pics" / "none.png"), 16, 8, px.data(), nullptr, why);
    say(!ok && !why.empty(), "plant: no encoder -> false + reason", why);
    // the note on the screen
    int w = 0, h = 0; const auto s1 = shottoast::make("Screenshot saved", 3, w, h); int w2 = 0, h2 = 0; const auto s2 = shottoast::make("Screenshot failed", 3, w2, h2);
    size_t white = 0; for (uint32_t c : s1) white += c == 0xFFFFFFFFu;
    say(w > 200 && h > 20 && s1.size() == (size_t)w * h && white > 100 && w2 > w - 20 && s2.size() == (size_t)w2 * h2, "toast pixels: box with letters", std::to_string(w) + "x" + std::to_string(h) + ", " + std::to_string(white) + " white");
    bool all = true; for (const char* c = "Screenshot saved failed"; *c; ++c) if (*c != ' ' && !shottoast::find(*c)) all = false;
    say(all, "toast font has every letter of both texts");
    return g_fail;
}
