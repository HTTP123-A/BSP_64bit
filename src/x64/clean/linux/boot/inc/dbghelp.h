// dbghelp.h of the Linux boot: the stack report of gstop (runtime/rt.cpp) with glibc's backtrace and dladdr. Names come from the dynamic
// symbol table, then from the table of all functions in the program's own file; addresses are printed when no name is known.
#pragma once
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cxxabi.h>
#include <dlfcn.h>
#include <elf.h>
#include <execinfo.h>
#include <fcntl.h>
#include <link.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
struct SYMBOL_INFO { uint32_t SizeOfStruct; uint32_t MaxNameLen; char Name[1]; };   // ULONG: 32 bits as on Windows
inline unsigned short CaptureStackBackTrace(uint32_t skip, uint32_t n, void** out, uint32_t*) {
    void* b[128]; int k = backtrace(b, 128); uint32_t m = 0;
    for (int i = static_cast<int>(skip) + 1; i < k && m < n; ++i) out[m++] = b[i];
    return static_cast<unsigned short>(m);
}
inline HANDLE GetCurrentProcess() { return reinterpret_cast<HANDLE>(static_cast<intptr_t>(-1)); }
inline BOOL SymInitialize(HANDLE, const char*, BOOL) { return TRUE; }
// the function of the program at address a: the .symtab of /proc/self/exe (the package is not stripped). For the last lines of a stopping game only: the whole table is read each time.
inline bool own_function(uint64_t a, char* name, size_t room, uint64_t& start) {
    static const uint8_t* file; static uint64_t base; static size_t bytes;
    if (!file) {
        const int f = open("/proc/self/exe", O_RDONLY); struct stat st{}; if (f < 0) return false;
        if (fstat(f, &st) == 0) if (void* m = mmap(nullptr, st.st_size, PROT_READ, MAP_PRIVATE, f, 0); m != MAP_FAILED) { bytes = st.st_size; file = static_cast<const uint8_t*>(m); }
        close(f); if (!file) return false;
        if (reinterpret_cast<const Elf64_Ehdr*>(file)->e_type == ET_DYN) dl_iterate_phdr([](dl_phdr_info* i, size_t, void* b) { *static_cast<uint64_t*>(b) = i->dlpi_addr; return 1; }, &base);
    }
    const auto* e = reinterpret_cast<const Elf64_Ehdr*>(file); if (bytes < sizeof *e || e->e_shoff + uint64_t(e->e_shnum) * sizeof(Elf64_Shdr) > bytes) return false;
    const auto* s = reinterpret_cast<const Elf64_Shdr*>(file + e->e_shoff); a -= base;
    for (int i = 0; i < e->e_shnum; ++i) {
        if (s[i].sh_type != SHT_SYMTAB || s[i].sh_link >= e->e_shnum || s[i].sh_offset + s[i].sh_size > bytes) continue;
        const auto* y = reinterpret_cast<const Elf64_Sym*>(file + s[i].sh_offset); const char* text = reinterpret_cast<const char*>(file + s[s[i].sh_link].sh_offset);
        for (uint64_t k = 0; k < s[i].sh_size / sizeof *y; ++k) {
            if (ELF64_ST_TYPE(y[k].st_info) != STT_FUNC || a - y[k].st_value >= y[k].st_size) continue;
            int bad = 0; char* plain = abi::__cxa_demangle(text + y[k].st_name, nullptr, nullptr, &bad); std::snprintf(name, room, "%s", bad == 0 && plain ? plain : text + y[k].st_name); std::free(plain);
            start = y[k].st_value + base; return true;
        }
    }
    return false;
}
inline BOOL SymFromAddr(HANDLE, DWORD64 a, DWORD64* d, SYMBOL_INFO* y) {
    Dl_info i{}; const void* p = reinterpret_cast<const void*>(a);
    if (dladdr(p, &i) && i.dli_sname) { std::snprintf(y->Name, y->MaxNameLen, "%s", i.dli_sname); if (d) *d = a - reinterpret_cast<DWORD64>(i.dli_saddr); return TRUE; }
    if (uint64_t start = 0; own_function(a, y->Name, y->MaxNameLen, start)) { if (d) *d = a - start; return TRUE; }
    std::snprintf(y->Name, y->MaxNameLen, "%llx", static_cast<unsigned long long>(a)); if (d) *d = 0; return TRUE;
}
