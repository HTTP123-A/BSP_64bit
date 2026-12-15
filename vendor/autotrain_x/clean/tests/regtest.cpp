// counts what registers: links every module object with a small runtime of its own. regtest.exe HOOKS.tsv
#include "../clean.h"
#include "../entry.h"
#define NOMINMAX
#include <windows.h>
#include <map>
#include <set>
namespace x32 {
__declspec(thread) u32 g_fs; static Cpu g_c; Cpu* cur() { return &g_c; }
void call(Cpu&, u32 t) { printf("call %08X\n", t); exit(2); }
void glog(const char* f, ...) { va_list a; va_start(a, f); vprintf(f, a); va_end(a); puts(""); }
[[noreturn]] void gstop(Cpu*, const char* f, ...) { va_list a; va_start(a, f); vprintf(f, a); va_end(a); puts(" STOP"); exit(3); }
static std::map<u32, std::string> g_set; static int g_twice; static const char* g_mod;
static std::map<u32, Fn> g_fn;
bool set_fn(u32 va, Fn f, const char* who) { g_fn[va] = f; auto i = g_set.find(va); if (i != g_set.end()) { ++g_twice; printf("twice %08X %s / %s\n", va, who, i->second.c_str()); return false; } g_set[va] = who; return true; }
double slow_add(double a, double b) { return a + b; } double slow_mul(double a, double b) { return a * b; } double slow_div(double a, double b) { return a / b; } double slow_sqrt(double a) { return sqrt(a); }
}
#include <initializer_list>
namespace x32 { u32 import_address(const char*, const char*) { return 0; } void gfree(u32) {} void (*g_stop_note)(void**, unsigned);
u32 gmalloc(u32, bool) { return 0; } u32 host_fn(const char*, void (*)(Cpu&)) { return 1; } static void none(Cpu&) {} Fn core_fn(u32) { return none; } u32 gcall(Cpu&, u32, std::initializer_list<u32>, u32, u32) { return 0; } std::wstring path_map(const std::wstring& p, bool) { return p; } std::wstring path_map(const char* p, bool) { return std::wstring(p, p + strlen(p)); } }
static void image(const char* path) {                                     // the exe's bytes at their addresses: the Install() functions look at them
    FILE* f = fopen(path, "rb"); if (!f) { printf("no exe %s\n", path); exit(4); } static unsigned char h[4096]; fread(h, 1, sizeof h, f);
    auto* nt = (IMAGE_NT_HEADERS32*)(h + ((IMAGE_DOS_HEADER*)h)->e_lfanew); DWORD old; if (!VirtualProtect((void*)0x400000, 0xE70000, PAGE_READWRITE, &old)) { puts("0x400000 is not ours"); exit(4); }
    memcpy((void*)0x400000, h, 4096); auto* s = IMAGE_FIRST_SECTION(nt); for (int i = 0; i < nt->FileHeader.NumberOfSections; ++i) { fseek(f, s[i].PointerToRawData, SEEK_SET); fread((void*)(uintptr_t)(0x400000 + s[i].VirtualAddress), 1, s[i].SizeOfRawData, f); } fclose(f);
}
#pragma comment(lib, "dbghelp.lib")
#include <dbghelp.h>
static LONG CALLBACK crash(EXCEPTION_POINTERS* e) { if (e->ExceptionRecord->ExceptionCode != 0xC0000005) return 0; HANDLE p = GetCurrentProcess(); SymInitialize(p, nullptr, TRUE); CONTEXT c = *e->ContextRecord; STACKFRAME64 f{}; f.AddrPC.Offset = c.Rip; f.AddrFrame.Offset = c.Rbp; f.AddrStack.Offset = c.Rsp; f.AddrPC.Mode = f.AddrFrame.Mode = f.AddrStack.Mode = AddrModeFlat;
    printf("CRASH at %p address %p\n", e->ExceptionRecord->ExceptionAddress, (void*)e->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < 12 && StackWalk64(IMAGE_FILE_MACHINE_AMD64, p, GetCurrentThread(), &f, &c, nullptr, SymFunctionTableAccess64, SymGetModuleBase64, nullptr); ++i) { char b[600]; auto* s = (SYMBOL_INFO*)b; s->SizeOfStruct = sizeof *s; s->MaxNameLen = 400; DWORD64 d = 0; puts(SymFromAddr(p, f.AddrPC.Offset, &d, s) ? s->Name : "?"); } fflush(stdout); ExitProcess(5); }
#pragma init_seg(compiler)
static const bool g_veh = (puts("start"), AddVectoredExceptionHandler(1, crash), setvbuf(stdout, nullptr, _IONBF, 0), true);
int main(int n, char** v) {
    image(v[2]);
    x32::clean_report(); x32::replace_install(); std::set<unsigned> hook; char l[4000];
    if (n > 1) if (FILE* f = fopen(v[1], "r")) { while (fgets(l, sizeof l, f)) { unsigned a; if (sscanf(l, "done\thook\t%x", &a) == 1) hook.insert(a); } fclose(f); }
    if (FILE* q = fopen("out_rows.txt", "w")) { for (x32::Rep* r = x32::rep_list(); r; r = r->next) fprintf(q, "%08X\t%s\t%s\t%d\n", r->va, r->module, r->name, (int)x32::rep_on(r->module, r->va)); fclose(q); }   // every row, also the older ones: address, switch, name, on (halve.py, autotrain)
    FILE* o = fopen("out_registered.txt", "w"); for (auto& [a, w] : x32::g_set) fprintf(o, "%08X\t%s\n", a, w.c_str()); fclose(o); o = fopen("out_fn.txt", "w"); for (auto& [a, f] : x32::g_fn) fprintf(o, "%08X\t%llX\t%s\n", a, (unsigned long long)f, x32::g_set[a].c_str()); fclose(o); int in = 0; for (auto& [a, w] : x32::g_set) in += hook.count(a); printf("registered %zu (twice %d), of these in HOOKS.tsv %d of %zu\n", x32::g_set.size(), x32::g_twice, in, hook.size());
}
