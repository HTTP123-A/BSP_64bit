// dbghelp.h of the Linux boot: the stack report of gstop (runtime/rt.cpp) with glibc's backtrace and dladdr. Names come from the dynamic
// symbol table only (link with -rdynamic for more); addresses are printed when no name is known.
#pragma once
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <dlfcn.h>
#include <execinfo.h>
struct SYMBOL_INFO { uint32_t SizeOfStruct; uint32_t MaxNameLen; char Name[1]; };   // ULONG: 32 bits as on Windows
inline unsigned short CaptureStackBackTrace(uint32_t skip, uint32_t n, void** out, uint32_t*) {
    void* b[128]; int k = backtrace(b, 128); uint32_t m = 0;
    for (int i = static_cast<int>(skip) + 1; i < k && m < n; ++i) out[m++] = b[i];
    return static_cast<unsigned short>(m);
}
inline HANDLE GetCurrentProcess() { return reinterpret_cast<HANDLE>(static_cast<intptr_t>(-1)); }
inline BOOL SymInitialize(HANDLE, const char*, BOOL) { return TRUE; }
inline BOOL SymFromAddr(HANDLE, DWORD64 a, DWORD64* d, SYMBOL_INFO* y) {
    Dl_info i{}; const void* p = reinterpret_cast<const void*>(a);
    if (dladdr(p, &i) && i.dli_sname) { std::snprintf(y->Name, y->MaxNameLen, "%s", i.dli_sname); if (d) *d = a - reinterpret_cast<DWORD64>(i.dli_saddr); return TRUE; }
    std::snprintf(y->Name, y->MaxNameLen, "%llx", static_cast<unsigned long long>(a)); if (d) *d = 0; return TRUE;
}
