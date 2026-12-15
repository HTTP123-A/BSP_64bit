// c_check.cpp EXE strict : runs patches/check.cpp on an exe file copied to 0x400000. Run in a folder with PATCHES.tsv and game_core/image.txt
#include "../../runtime/guest.h"
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <vector>
namespace x32 {
void glog(const char* f, ...) { va_list a; va_start(a, f); vprintf(f, a); va_end(a); puts(""); }
[[noreturn]] void gstop(Cpu*, const char* f, ...) { va_list a; va_start(a, f); printf("STOP "); vprintf(f, a); va_end(a); puts(""); exit(3); }
bool rep_on(const char*, u32) { return getenv("ON") != nullptr; }
int patches_gate(bool); void patches_args(const char*);
}
char g_space[0x1200000];   // linked with /BASE:0x200000 /FIXED: covers 0x400000..0x1262000
int main(int, char** v) {
    FILE* f = nullptr; fopen_s(&f, v[1], "rb"); fseek(f, 0, SEEK_END); std::vector<unsigned char> b(ftell(f)); rewind(f); fread(b.data(), 1, b.size(), f); fclose(f);
    if ((size_t)g_space > 0x400000 || (size_t)g_space + sizeof g_space < 0x1262000) { puts("no memory at 400000"); return 9; }
    auto* p = b.data() + *(int*)(b.data() + 60); auto* s = p + 24 + *(unsigned short*)(p + 20);
    for (int i = 0; i < *(unsigned short*)(p + 6); ++i, s += 40) memcpy((char*)0x400000 + *(unsigned*)(s + 12), b.data() + *(unsigned*)(s + 20), *(unsigned*)(s + 16));
    const int bad = x32::patches_gate(atoi(v[2])); x32::patches_args("-map test"); printf("bad %d\n", bad); return bad;
}
