// crt_param.cpp (L 13/12; auto-test named the cause of the silent end on LG 04:04): the exe's VS2005 runtime ends the process with exit code 0xC000000D when
// a checked STL iterator is out of range (0xBF6713 _invalid_parameter_noinfo, 20,435 callers) or a CRT function gets a bad argument. No exception, no
// CRASH line, no dump. Everything goes through 0xBF65BB _invoke_watson; this hook records who asked and then lets the exe go on (= end) as before.
//   BF65BB 55                     push ebp
//   BF65BC 8D AC 24 58 FD FF FF   lea ebp, [esp - 2A8h]
// One raw line in crash_unhandled.txt, the same in the log, plus the checkpoint rings and reports. [crash] crt_param=0 = off.
#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" const unsigned char __ImageBase[];
namespace ultra::crtparam {
namespace {
constexpr uintptr_t kWatson = 0xBF65BB;
uintptr_t g_cont = kWatson + 8;

void __cdecl Report(const uint32_t* sp) {   // sp[0] = return address of the call to _invoke_watson
    static volatile LONG once; if (InterlockedExchange(&once, 1)) return;
    static char line[1500];
    int n = _snprintf_s(line, sizeof line, _TRUNCATE, "EXIT CRT_INVALID_PARAMETER code C000000D tid %08lX caller %08X stack:", GetCurrentThreadId(), sp[0]);
    const uint32_t dll = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(__ImageBase));
    const uint32_t dllSize = reinterpret_cast<const IMAGE_NT_HEADERS*>(__ImageBase + reinterpret_cast<const IMAGE_DOS_HEADER*>(__ImageBase)->e_lfanew)->OptionalHeader.SizeOfImage;
    const uint32_t top = __readfsdword(4);   // TEB StackBase
    const bool own = reinterpret_cast<uint32_t>(sp) >= __readfsdword(8) && reinterpret_cast<uint32_t>(sp) < top;   // converted code may run on its own private stack
    for (int i = 0, f = 0; i < 1500 && f < 48 && n > 0 && n < static_cast<int>(sizeof line) - 20; ++i) {
        if (own ? reinterpret_cast<uint32_t>(sp + i) + 4 > top : i >= 64) break;
        const uint32_t v = sp[i];
        __try {
            if (v >= 0x401005 && v < 0xCE2000) {   // a return address has a call in front of it
                const uint8_t* p = reinterpret_cast<const uint8_t*>(v);
                if (p[-5] != 0xE8 && !(p[-2] == 0xFF && (p[-1] & 0x38) == 0x10) && !(p[-3] == 0xFF && (p[-2] & 0x38) == 0x10) && !(p[-6] == 0xFF && (p[-5] & 0x38) == 0x10)) continue;
                n += _snprintf_s(line + n, sizeof line - n, _TRUNCATE, " %X", v); ++f;
            } else if (v - dll < dllSize) { n += _snprintf_s(line + n, sizeof line - n, _TRUNCATE, " dll+%X", v - dll); ++f; }
        } __except (EXCEPTION_EXECUTE_HANDLER) { break; }
    }
    char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, MAX_PATH);
    if (char* s = strrchr(path, '\\')) {
        strcpy_s(s + 1, MAX_PATH - (s + 1 - path), "crash_unhandled.txt");
        HANDLE h = CreateFileA(path, FILE_APPEND_DATA, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, line, static_cast<DWORD>(strlen(line)), &w, nullptr); WriteFile(h, "\r\n", 2, &w, nullptr); CloseHandle(h); }
    }
    Log("CRASH %s", line);
    FlushReports("crt-parameter");
}
__declspec(naked) void Stub() {
    __asm {
        pushfd
        pushad
        lea eax, [esp + 36]
        cld
        push eax
        call Report
        add esp, 4
        popad
        popfd
        push ebp
        lea ebp, [esp - 2A8h]
        jmp dword ptr [g_cont]
    }
}
}  // namespace
void Install() {
    if (!IniInt("crash", "crt_param", 1)) return;
    static const uint8_t orig[8] = {0x55, 0x8D, 0xAC, 0x24, 0x58, 0xFD, 0xFF, 0xFF};
    HookJmp("crash: CRT invalid parameter", kWatson, orig, sizeof orig, reinterpret_cast<const void*>(&Stub));
}
}
