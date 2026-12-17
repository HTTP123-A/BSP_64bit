// test_retired_watch.cpp - own/shared/retired_watch.cpp on Windows: a touch of a retired dword is logged with its code address,
// in both ways of watching (debug registers for up to four dwords, guard pages for more), and untouched neighbours on the same page are not.
// Build: cl /nologo /EHsc /std:c++20 /O1 test_retired_watch.cpp ..\..\clean\own\shared\retired_watch.cpp
// Run:   test_retired_watch.exe registers   |   test_retired_watch.exe guards     (the test sets BSP_WATCH_RETIRED itself)
#include "../../clean/own/shared/retired_watch.h"
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <string>

int main(int argc, char** argv) {
    const bool guards = argc > 1 && std::strcmp(argv[1], "guards") == 0;
    if (!std::getenv("BSP_WATCH_RETIRED")) {                   // the watch reads the variable at start-up: run ourselves again with it set
        char self[MAX_PATH]; GetModuleFileNameA(nullptr, self, MAX_PATH);
        const std::string log = std::string(self) + (guards ? ".guards.log" : ".registers.log");
        DeleteFileA(log.c_str());
        SetEnvironmentVariableA("BSP_WATCH_RETIRED", log.c_str());
        std::string line = std::string("\"") + self + "\" " + (guards ? "guards" : "registers");
        STARTUPINFOA si{sizeof si}; PROCESS_INFORMATION pi{};
        if (!CreateProcessA(nullptr, line.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) return 2;
        WaitForSingleObject(pi.hProcess, INFINITE);
        DWORD code = 1; GetExitCodeProcess(pi.hProcess, &code);
        std::FILE* f = std::fopen(log.c_str(), "r");
        int touched = 0, wrong = 0; char text[512];
        while (f && std::fgets(text, sizeof text, f)) {
            std::fputs(text, stdout);
            if (std::strstr(text, "retired test::")) ++touched;
            if (std::strstr(text, "retired ? ")) ++wrong;
        }
        if (f) std::fclose(f);
        const bool pass = code == 0 && touched >= 2 && wrong == 0;
        std::printf("%s: %s (touches %d, strangers %d, child exit %lu)\n", guards ? "guards" : "registers", pass ? "PASS" : "FAIL", touched, wrong, code);
        return pass ? 0 : 1;
    }
    auto* page = static_cast<volatile unsigned*>(VirtualAlloc(reinterpret_cast<void*>(0x30000000), 4096, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (!page) return 3;
    const unsigned base = static_cast<unsigned>(reinterpret_cast<uintptr_t>(page));
    game::retire(base + 16, 4, "test::quality");
    if (guards) game::retire(base + 64, 20, "test::table");    // five dwords: more than the debug registers hold
    Sleep(8000);                                               // the watch starts 5 s after start-up, the watcher arms within 2 s
    page[0] = 1;                                               // a neighbour on the same page: not logged
    unsigned v = page[4];                                      // read of the retired dword
    page[4] = v + 1;                                           // write of it
    if (guards) page[17] = 5;
    page[1] = page[0];
    Sleep(200);
    return 0;
}
namespace ultra { void IniString(const char*, const char*, const char* value, char* out, unsigned size) { std::snprintf(out, size, "%s", value); } }   // no bsp_ultra.ini in the test
