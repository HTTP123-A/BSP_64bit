// prof.h - where the time goes: prof=1 looks at the calling thread 1000 times a second and writes the share of every line of bsp_r4.dll (innermost frame of ours; "+ module" = inside a call into that module).
#pragma once
#include <windows.h>
#include <dbghelp.h>
#include <timeapi.h>
#include <algorithm>
#include <map>
#include <string>
#include <thread>
#include <vector>
#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "winmm.lib")
namespace prof {
struct Hit { DWORD64 leaf, own; }; static std::vector<Hit> hits; static std::atomic<bool> stop; static std::thread worker; static std::atomic<int> depth;
static void start() {
    HANDLE me; DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &me, THREAD_ALL_ACCESS, FALSE, 0); hits.reserve(200000); const DWORD64 lib = (DWORD64)GetModuleHandleW(L"bsp_r4.dll"); const DWORD64 end = lib + ((IMAGE_NT_HEADERS*)(lib + ((IMAGE_DOS_HEADER*)lib)->e_lfanew))->OptionalHeader.SizeOfImage;
    worker = std::thread([=] {
        timeBeginPeriod(1); SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
        while (!stop) {
            Sleep(1); if (!depth) continue; if (SuspendThread(me) == ~0u) break; CONTEXT c{}; c.ContextFlags = CONTEXT_FULL; Hit h{};
            if (GetThreadContext(me, &c)) { h.leaf = c.Rip; for (int i = 0; i < 40 && c.Rip; ++i) { if (c.Rip >= lib && c.Rip < end) { h.own = c.Rip - (i ? 1 : 0); break; } DWORD64 base; auto* f = RtlLookupFunctionEntry(c.Rip, &base, nullptr); if (!f) { c.Rip = *(DWORD64*)c.Rsp; c.Rsp += 8; } else { void* d; DWORD64 e; RtlVirtualUnwind(0, base, c.Rip, f, &c, &d, &e, nullptr); } } }
            ResumeThread(me); if (h.leaf && hits.size() < hits.capacity()) hits.push_back(h);
        }
    });
}
static void report(const char* file) {
    stop = true; worker.join(); const HANDLE p = GetCurrentProcess(); SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME); SymInitialize(p, nullptr, TRUE); std::map<std::string, int> fn, line, mod; 
    for (const Hit& h : hits) {
        IMAGEHLP_MODULE64 m{sizeof m}; const std::string in = SymGetModuleInfo64(p, h.leaf, &m) ? m.ModuleName : "?"; ++mod[in]; std::string f = "(not ours)", l = f;
        if (h.own) { char b[sizeof(SYMBOL_INFO) + 512]{}; auto* s = (SYMBOL_INFO*)b; s->SizeOfStruct = sizeof(SYMBOL_INFO); s->MaxNameLen = 500; DWORD64 d; if (SymFromAddr(p, h.own, &d, s)) f = s->Name; IMAGEHLP_LINE64 n{sizeof n}; DWORD d2; l = SymGetLineFromAddr64(p, h.own, &d2, &n) ? std::string(strrchr(n.FileName, '\\') + 1) + ":" + std::to_string(n.LineNumber) : f; if (in != "bsp_r4") l += " + " + in; }
        ++fn[f]; ++line[l];
    }
    FILE* o = fopen(file, "w"); if (!o) return; auto put = [&](const char* t, std::map<std::string, int>& x, size_t most) { std::vector<std::pair<int, std::string>> v; for (auto& e : x) v.push_back({e.second, e.first}); std::sort(v.rbegin(), v.rend()); fprintf(o, "== %s (%zu looks)\n", t, hits.size()); for (size_t i = 0; i < v.size() && i < most; ++i) fprintf(o, "%5.1f %%  %s\n", 100.0 * v[i].first / hits.size(), v[i].second.c_str()); };
    put("modules", mod, 20); put("functions", fn, 25); put("lines", line, 70); fclose(o);
}
}
