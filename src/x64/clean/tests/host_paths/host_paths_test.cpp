// host_paths_test.cpp - runtime/paths.cpp of Linux with a game folder and a save folder whose names are not plain English (run.py here).
//   host_paths_test <game folder> <save folder>    last line: HOST_PATHS PASS | HOST_PATHS FAIL <n>
// paths_init gets both as clean/linux/boot/main_linux.cpp gives them: the bytes of G64_BASE / G64_OVERLAY, one per wide character.
#include "../../../runtime/guest.h"
#include "../../../imports/linux/file_posix.h"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <string>
namespace x32 {
void glog(const char* f, ...) { va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); std::printf("\n"); }
void gstop(Cpu*, const char* f, ...) { va_list a; va_start(a, f); std::vprintf(f, a); va_end(a); std::printf("\nHOST_PATHS FAIL stop\n"); std::fflush(stdout); std::_Exit(1); }
Cpu* cur() { return nullptr; }
uint32_t path_miss(const std::wstring& guest); std::string ansi_folder(const std::wstring&, int csidl);   // runtime/paths.cpp, imports/imp_system.cpp
Imp::Imp(const char*, const char*, void (*)(Cpu&)) {}
}
static int bad = 0;
static void is(const char* what, const std::string& got, const std::string& want) { if (got == want) return; ++bad; std::printf("  FAIL %s: %s, not %s\n", what, got.c_str(), want.c_str()); }
int main(int argc, char** argv) {
    if (argc < 3) return 2;
    const std::string game = argv[1], save = argv[2]; const auto bytes = [](const std::string& s) { std::wstring r; for (const char c : s) r += static_cast<wchar_t>(static_cast<unsigned char>(c)); return r; };
    x32::paths_init(bytes(game).c_str(), bytes(save).c_str());
    if (x32::path_miss(L"Scripts\\MISSION.lua")) { ++bad; std::printf("  FAIL a file of the game folder is missing\n"); }
    is("read", fposix::utf8(x32::path_map(L"Scripts\\MISSION.lua", false)), game + "/scripts/mission.lua");
    is("write", fposix::utf8(x32::path_map(L"scripts\\new.sav", true)), save + "/scripts/new.sav");
    is("save folder", fposix::utf8(x32::overlay_dir()), save);
    const std::string docs = x32::ansi_folder({}, 5);   // the game's Documents, on the first start with an empty save folder: made, and there for the game at once
    if (x32::path_miss(fposix::wide(docs))) { ++bad; std::printf("  FAIL %s was made and is not found\n", docs.c_str()); }
    std::printf(bad ? "HOST_PATHS FAIL %d\n" : "HOST_PATHS PASS\n", bad); std::fflush(stdout); std::_Exit(bad != 0);
}
