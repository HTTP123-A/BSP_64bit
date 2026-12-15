// host32.cpp - 32-bit reference: puts the image (exe + test module) at 0x400000, fills the import table with the real Windows functions and runs the module natively
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
extern "C" char guest_space;
static void WINAPI put(const char* s) { fputs(s, stdout); fflush(stdout); }
static void WINAPI none() { puts("import that does not exist here"); ExitProcess(9); }
int main(int, char** v) {                                             // host32 <image> <entry> <rounds>
    typedef unsigned char u8; char* B = (char*)0x400000; DWORD old; if (&guest_space > B || &guest_space + 0xE80000 < B + 0xE70000 || !VirtualProtect(B, 0xE70000, PAGE_EXECUTE_READWRITE, &old)) { printf("guest space at %p\n", &guest_space); return 8; }
    FILE* f = fopen(v[1], "rb"); fseek(f, 0, SEEK_END); const long n = ftell(f); rewind(f); u8* p = (u8*)malloc(n); fread(p, 1, n, f); fclose(f);
    auto* h = (IMAGE_NT_HEADERS32*)(p + ((IMAGE_DOS_HEADER*)p)->e_lfanew); memcpy(B, p, h->OptionalHeader.SizeOfHeaders); auto* s = IMAGE_FIRST_SECTION(h);
    for (int i = 0; i < h->FileHeader.NumberOfSections; ++i) memcpy(B + s[i].VirtualAddress, p + s[i].PointerToRawData, min(s[i].SizeOfRawData, s[i].Misc.VirtualSize));
    for (auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(B + h->OptionalHeader.DataDirectory[1].VirtualAddress); d->Name; ++d) { const HMODULE m = _stricmp(B + d->Name, "kernel32.dll") ? nullptr : GetModuleHandleA("kernel32.dll");
        auto* t = (DWORD*)(B + (d->OriginalFirstThunk ? d->OriginalFirstThunk : d->FirstThunk)); for (auto* i = (DWORD*)(B + d->FirstThunk); *t; ++t, ++i) { void* a = m && !(*t >> 31) ? (void*)GetProcAddress(m, B + *t + 2) : nullptr; *i = (DWORD)(a ? a : (void*)none); } }
    const DWORD ver[] = {2, 2600, 0x501, 5, 1}; memcpy((void*)0x109DD84, ver, sizeof ver); for (int i = 0; i < 4; ++i) InitializeCriticalSection((CRITICAL_SECTION*)(0x109DC48 + 24 * i));
    if (!((int(__cdecl*)(int))0xC119BF)(1) || !((int(__cdecl*)())0xC053DC)()) { puts("CRT start failed"); return 7; }
    ((int(__cdecl*)())0xBF6F8A)();                                    // atexit table
    static const char* N[] = {"RaiseException", "CreateThread", "ResumeThread", "SuspendThread", "WaitForSingleObject", "CloseHandle", "TlsAlloc", "TlsFree", "TlsGetValue", "TlsSetValue", "FlsAlloc", "FlsFree", "FlsGetValue", "FlsSetValue", "ExitThread", "SetThreadPriority", "GetThreadPriority", "GetCurrentThreadId", "GetExitCodeThread", "GetLastError", "SetLastError", "VirtualAlloc", "VirtualProtect", "SetThreadAffinityMask", "RtlUnwind", "Sleep"};
    static void* api[40]; api[0] = put; for (int i = 0; i < _countof(N); ++i) api[i + 1] = (void*)GetProcAddress(GetModuleHandleA("kernel32.dll"), N[i]);
    ((void(__cdecl*)(void*, int))strtoul(v[2], 0, 16))(api, atoi(v[3])); return 0;
}
