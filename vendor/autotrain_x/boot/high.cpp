// high.cpp - boot.exe starts itself once more with two creation-time switches of Windows, so that everything the host allocates (heaps, memory of the DLLs, graphics driver, stacks) lies above 4 GB.
// boot.exe has a fixed base, so Windows hands out addresses from the bottom: 6 s after the start of the renderer the 4 GB of the guest were full ("no memory for the host stack of a thread").
// SetProcessMitigationPolicy inside the running process has no effect (tested). The first process only waits: it returns the exit code. When it is gone, the second one notices (runtime/quit.cpp) and leaves in order.
#define NOMINMAX
#include <windows.h>
#include <cstdlib>
#include <string>
namespace x32 {
// -1: go on in this process (it is the second one, or it could not be started: why says so). Otherwise the exit code of the second one.
int start_high(const char*& why) {
    why = nullptr; char b[16]; if (GetEnvironmentVariableA("G64_HIGH", b, sizeof b)) { SetEnvironmentVariableA("G64_HIGH", nullptr); return -1; }
    SIZE_T z = 0; InitializeProcThreadAttributeList(nullptr, 1, 0, &z); auto* l = (LPPROC_THREAD_ATTRIBUTE_LIST)malloc(z);
    DWORD64 f = PROCESS_CREATION_MITIGATION_POLICY_BOTTOM_UP_ASLR_ALWAYS_ON | PROCESS_CREATION_MITIGATION_POLICY_HIGH_ENTROPY_ASLR_ALWAYS_ON;
    if (!InitializeProcThreadAttributeList(l, 1, 0, &z) || !UpdateProcThreadAttribute(l, 0, PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY, &f, sizeof f, nullptr, nullptr)) { why = "attribute list"; return -1; }
    char exe[MAX_PATH]; GetModuleFileNameA(nullptr, exe, MAX_PATH); std::string c = GetCommandLineA(); STARTUPINFOEXA si{}; GetStartupInfoA(&si.StartupInfo); si.StartupInfo.cb = sizeof si; si.lpAttributeList = l; PROCESS_INFORMATION p;
    char me[16]; _ultoa_s(GetCurrentProcessId(), me, 10); SetEnvironmentVariableA("G64_FIRST", me); SetEnvironmentVariableA("G64_HIGH", "1"); const BOOL ok = CreateProcessA(exe, c.data(), nullptr, nullptr, TRUE, EXTENDED_STARTUPINFO_PRESENT | GetPriorityClass(GetCurrentProcess()), nullptr, nullptr, &si.StartupInfo, &p);
    SetEnvironmentVariableA("G64_HIGH", nullptr); if (!ok) { why = "CreateProcess"; return -1; }
    CloseHandle(p.hThread); WaitForSingleObject(p.hProcess, INFINITE); DWORD r = 0; GetExitCodeProcess(p.hProcess, &r); return r == 0xFFFFFFFF ? 1 : (int)r;
}
}
