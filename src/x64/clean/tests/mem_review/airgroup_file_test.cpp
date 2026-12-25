// airgroup_file_test.cpp - review5 item 10: profiles\airgroup_presets.ini on a real disk (own/planes/airgroup.cpp over runtime/paths.cpp): the first use, a folder that
// cannot be written, a full disk, a file somebody cut or edited. One TEST = one process = one start of the game.
// with: save_disk_files.cpp
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_test.h"
#include <csignal>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <sys/resource.h>
#include "../../own/planes/airgroup.cpp"
namespace ultra { int IniInt(const char*, const char* key, int none) { return std::strcmp(key, "on") ? none : 1; } float IniFloat(const char*, const char*, float none) { return none; }
void IniString(const char*, const char*, const char* none, char* to, unsigned size) { std::snprintf(to, size, "%s", none); } void Log(const char*, ...) {} }
namespace x32 { Fn wrap_fn(u32, Fn) { return nullptr; } }
void diskStart(const char* game, const char* user); extern int syncError;
namespace fs = std::filesystem; namespace planes = game::planes; namespace fn = ::game::exe::fn;
static fs::path root;
static fs::path file() { return root / "user/profiles/airgroup_presets.ini"; }
static std::string content() { std::ifstream f(file(), std::ios::binary); std::stringstream s; s << f.rdbuf(); return fs::exists(file()) ? s.str() : "(none)"; }
static void put(const std::string& s) { fs::create_directories(file().parent_path()); std::ofstream(file(), std::ios::binary) << s; }
static void disk() {
    std::string t = (fs::temp_directory_path() / "airgroup file \xC3\xA4 XXXXXX").string(); root = mkdtemp(t.data()); fs::create_directories(root / "game");
    std::atexit([] { std::error_code e; fs::permissions(root / "user", fs::perms::owner_all, e); fs::permissions(root / "user/profiles", fs::perms::owner_all, e); fs::remove_all(root, e); });
    diskStart((root / "game").c_str(), (root / "user").c_str());
}
static void nextStart() { planes::g_profile = {}; planes::g_profileRead = false; planes::g_bases.clear(); }
static airgroup::CarrierProfile& of(int cls) { return airgroup::profileOf(planes::profile(), cls); }
static bool isDefault(int cls) { const auto a = airgroup::defaultsFor(cls); return !std::memcmp(a.preset, of(cls).preset, sizeof a.preset) && of(cls).chosen == 1; }
static std::string left() { std::string r; for (const auto& f : fs::directory_iterator(file().parent_path())) r += f.path().filename().string() + " "; return r; }
static const char* kOwn = "p2=Mine;10,60,30;2,4,5;1,2,4\r\n";

TEST("no folder profiles, no file: every carrier has its three presets, the file is made, and the next start reads the same") {
    disk(); CHECK(isDefault(50)); CHECK(of(50).chosen == 1);
    const std::string first = content(); size_t n = 0;
    for (size_t a = 0; (a = first.find("[carrier ", a)) != first.npos; ++a) ++n;
    CHECK(n == std::size(airgroup::kCarriers)); CHECK(left() == "airgroup_presets.ini ");
    nextStart(); for (const auto& c : airgroup::kCarriers) CHECK(isDefault(c.cls)); CHECK(content() == first);
}
TEST("a file of 0 bytes is as no file") { disk(); put(""); CHECK(isDefault(50)); CHECK(content().size() > 1000); }
TEST("the folder cannot be written: the presets work, it is said in the log") {
    disk(); fs::permissions(root / "user", fs::perms::owner_read | fs::perms::owner_exec);
    if (std::ofstream(root / "user/x")) { puts("root writes everywhere: not looked at"); return; }
    CHECK(isDefault(50)); CHECK(content() == "(none)"); CHECK(guest_test::lastLog.find("airgroup: cannot write") == 0);
}
TEST("the file cannot be written, the player's presets are read") {
    disk(); put(std::string("[carrier 50]\r\nchosen=2\r\n") + kOwn); fs::permissions(file(), fs::perms::owner_read); fs::permissions(file().parent_path(), fs::perms::owner_read | fs::perms::owner_exec);
    CHECK(of(50).chosen == 2); CHECK(!std::strcmp(of(50).preset[1].name, "Mine"));
}
TEST("lines that are cut, foreign or out of range: the rest stays, nothing reads past its line") {
    disk(); put(std::string("\xEF\xBB\xBF[carrier 50]\r\nchosen=3\r\n") + kOwn + "p1=Cut;10,20\r\np3\r\np3=\r\np9=X;1,1,1;1,1,1;1,1,1\r\nhello\r\n[other]\r\nchosen=2\r\n[carrier 52]\nchosen=77\np1=A name that is longer than it may be;999,-5,3;99,-1,0;77,0,0");
    CHECK(of(50).chosen == 3); CHECK(!std::strcmp(of(50).preset[1].name, "Mine")); CHECK(!std::memcmp(&of(50).preset[0], &airgroup::defaultsFor(50).preset[0], sizeof(airgroup::Preset)));
    CHECK(of(52).chosen == 3); const auto& p = of(52).preset[0]; CHECK(std::strlen(p.name) == 23);
    CHECK(p.share[0] == 100 && p.share[1] == 0 && p.share[2] == 3 && p.squad[0] == 5 && p.squad[1] == 0 && p.want[0] == airgroup::kRocketWant);
    const std::string now = content(); nextStart(); planes::profile(); CHECK(content() == now); CHECK(of(50).chosen == 3); CHECK(!std::strcmp(of(50).preset[1].name, "Mine"));
}
TEST("a full disk leaves the presets of the player") {
    disk(); planes::profile(); std::strcpy(of(50).preset[1].name, "Mine"); of(50).chosen = 2; planes::saveProfile(); const std::string good = content();
    std::signal(SIGXFSZ, SIG_IGN); rlimit r{500, RLIM_INFINITY}; setrlimit(RLIMIT_FSIZE, &r);
    of(50).chosen = 3; planes::saveProfile(); CHECK(guest_test::lastLog.find("airgroup: cannot write") == 0);
    CHECK(content() == good); CHECK(left() == "airgroup_presets.ini ");
    nextStart(); CHECK(of(50).chosen == 2); CHECK(!std::strcmp(of(50).preset[1].name, "Mine")); CHECK(content() == good);
}
TEST("a file that is there and cannot be read is not written over") {
    disk(); put(std::string("[carrier 50]\r\nchosen=2\r\n") + kOwn); fs::permissions(file(), fs::perms::none); if (std::ifstream(file())) { puts("root reads everything: not looked at"); return; }
    CHECK(isDefault(50)); planes::saveProfile(); fs::permissions(file(), fs::perms::owner_all); CHECK(content() == std::string("[carrier 50]\r\nchosen=2\r\n") + kOwn);
}
TEST("a mission loaded from a checkpoint: the panel and launch all know the player's preset") {
    disk(); of(50).chosen = 3;
    const u32 unit = block(0x1400), table = block(0x400), cls = block(0x100); word(unit) = table; word(table + 23 * 4) = 0x123; stub(0x123, [](Cpu& c) { answer(c, arg(c, 0) == 9); c.esp += 4; });
    word(unit + 0x538) = cls; word(cls + 0x70) = 50; stub(fn::unit::isSelectableForCurrentPlayer, [](Cpu& c) { answer(c, 1); });
    auto* base = x32::gp<planes::AirBase>(unit + 0x1188); base->owner.address = unit;
    x32::gp<float>(::game::exe::var::gameTime)[0] = 412.0f;
    planes::BaseState* b = planes::stateOf(base); CHECK(b && b->player && b->carrierCls == 50); CHECK(b && b->preset == 3);
}
