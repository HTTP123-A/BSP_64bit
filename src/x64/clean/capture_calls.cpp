// capture_calls.cpp - fault sim CAPTURE (16.12): a few real calls of each replaced row, written down so that the Ubuntu replay runs the exe and our C++
// from the SAME real state (tools/faultsim/capture/README.md). OFF by default: nothing happens without boot\capture_calls.txt beside the program.
// boot\capture_calls.txt, one item a line:  "*" (every row that is on) | a module name | an address (whoever runs there) | per=N (calls per row, default 3)
//   | bytes=N (bytes kept of each object an argument points to, default 512) | depth=N (pointer levels followed, default 2) | objects=N (per call, default 48)
//   | mb=N (file size limit, default 512) | g ADDRESS LENGTH (a global range kept with every call)
// Output boot\captures\cap_<pid>.bin, records "CAP1": va, thread, eax..edi, x87 control word, 32 stack words from esp, the objects before the call
// (address, length, bytes); then "POST": eax, edx and the same objects after the call (what the row wrote). A row never sampled = one more reason to fly it.
// Same thunk idea as count_calls.cpp (one piece of code in front of each row); a thread inside a capture does not capture again.
#include "clean.h"
#include "../runtime/quit.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <share.h>
#include <string>
#include <vector>
#define NOMINMAX
#include <windows.h>
namespace x32 {
Rep* rep_list(); bool rep_on(const char* module, u32 va);
namespace {
struct Row { u32 va; volatile LONG left; Fn old; };
std::vector<Row> g_rows; u32 g_bytes = 512, g_depth = 2, g_objects = 48; u64 g_limit = 512ull << 20; volatile LONG64 g_written = 0;
std::vector<std::pair<u32, u32>> g_globals; SRWLOCK g_lock = SRWLOCK_INIT; FILE* g_out = nullptr; thread_local bool t_busy = false;
bool copy_guest(void* to, u32 from, u32 n) {          // false: not readable (no object there)
    __try { memcpy(to, (const void*)(uintptr_t)from, n); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
struct Obj { u32 at, len; std::vector<u8> pre; };
void gather(const Cpu& c, std::vector<Obj>& L) {
    std::vector<u32> todo = {c.ecx, c.edx, c.eax, c.esi, c.edi, c.ebx}; u32 st[32] = {}; copy_guest(st, c.esp, sizeof st);
    for (int i = 1; i < 17; ++i) todo.push_back(st[i]);
    for (auto& g : g_globals) { Obj o{g.first, g.second, std::vector<u8>(g.second)}; if (copy_guest(o.pre.data(), g.first, g.second)) L.push_back(std::move(o)); }
    for (u32 level = 0; level <= g_depth && !todo.empty(); ++level) {
        std::vector<u32> next;
        for (u32 p : todo) {
            if (L.size() >= g_objects) return;
            if (p < 0x10000 || (p & 3) || (p >= 0x400000 && p < 0x1270000)) continue;          // small numbers; the image itself is the same on the replay side
            bool have = false; for (auto& o : L) if (p >= o.at && p < o.at + o.len) { have = true; break; }
            if (have) continue;
            Obj o{p, g_bytes, std::vector<u8>(g_bytes)};
            if (!copy_guest(o.pre.data(), p, g_bytes)) { o.len = 64; o.pre.resize(64); if (!copy_guest(o.pre.data(), p, 64)) continue; }
            if (level < g_depth) for (u32 k = 0; k + 4 <= o.len; k += 4) { u32 w; memcpy(&w, &o.pre[k], 4); if (w >= 0x10000 && !(w & 3)) next.push_back(w); }
            L.push_back(std::move(o));
        }
        todo.swap(next);
    }
}
void put(const void* p, size_t n, std::string& b) { b.append((const char*)p, n); }
void capture(Cpu& c, u64 idx) {
    Row& r = g_rows[idx];
    if (t_busy || r.left <= 0 || g_written > (LONG64)g_limit || InterlockedDecrement(&r.left) < 0) { r.old(c); return; }
    t_busy = true; std::vector<Obj> L; gather(c, L); std::string b; u32 st[32] = {}; copy_guest(st, c.esp, sizeof st);
    const u32 head[2] = {0x31504143u, r.va}; const u32 tid = GetCurrentThreadId(); put(head, 8, b); put(&tid, 4, b); put(&c.eax, 32, b);
    const u16 cw = c.cw, n = (u16)L.size(); put(&cw, 2, b); put(&n, 2, b); put(st, sizeof st, b);
    for (auto& o : L) { put(&o.at, 4, b); put(&o.len, 4, b); put(o.pre.data(), o.len, b); }
    t_busy = false; r.old(c); t_busy = true;
    const u32 post[3] = {0x54534F50u, c.eax, c.edx}; put(post, 12, b);
    for (auto& o : L) { std::vector<u8> now(o.len); if (!copy_guest(now.data(), o.at, o.len)) now = o.pre; put(now.data(), o.len, b); }
    AcquireSRWLockExclusive(&g_lock); if (g_out) { fwrite(b.data(), 1, b.size(), g_out); InterlockedAdd64(&g_written, (LONG64)b.size()); } ReleaseSRWLockExclusive(&g_lock); t_busy = false;
}
void stop_capture() { AcquireSRWLockExclusive(&g_lock); if (g_out) { fclose(g_out); g_out = nullptr; } ReleaseSRWLockExclusive(&g_lock); }
}
void capture_calls_install() {
    FILE* f = _fsopen("boot\\capture_calls.txt", "r", 0x40); if (!f) return;
    std::set<std::string> wanted; u32 per = 3;
    for (char w[100]; fscanf_s(f, " %99s", w, 100u) == 1;) {
        std::string s = w; u32 a = 0, n = 0;
        if (s.rfind("per=", 0) == 0) per = (u32)atoi(s.c_str() + 4); else if (s.rfind("bytes=", 0) == 0) g_bytes = (u32)atoi(s.c_str() + 6) & ~3u;
        else if (s.rfind("depth=", 0) == 0) g_depth = (u32)atoi(s.c_str() + 6); else if (s.rfind("objects=", 0) == 0) g_objects = (u32)atoi(s.c_str() + 8);
        else if (s.rfind("mb=", 0) == 0) g_limit = (u64)atoi(s.c_str() + 3) << 20;
        else if (s == "g" && fscanf_s(f, " %x %x", &a, &n) == 2) g_globals.push_back({a, n});
        else wanted.insert(s);
    }
    fclose(f); if (g_bytes < 64) g_bytes = 64;
    std::vector<u32> list; std::set<u32> seen;
    for (const std::string& w : wanted) if (w.size() == 8 && w.find_first_not_of("0123456789ABCDEF") == w.npos) if (const u32 one = (u32)strtoul(w.c_str(), nullptr, 16); seen.insert(one).second) list.push_back(one);
    for (Rep* r = rep_list(); r; r = r->next) if ((wanted.count("*") || wanted.count(r->module)) && rep_on(r->module, r->va) && seen.insert(r->va).second) list.push_back(r->va);
    if (list.empty()) return;
    CreateDirectoryA("boot\\captures", nullptr); char name[80]; snprintf(name, sizeof name, "boot\\captures\\cap_%lu.bin", GetCurrentProcessId());
    g_out = _fsopen(name, "wb", 0x20); if (!g_out) { glog("capture of calls: cannot write %s", name); return; }
    struct Thunk { u8 code[24]; };
    auto* const page = (Thunk*)VirtualAlloc(nullptr, list.size() * sizeof(Thunk), MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE); if (!page) { glog("capture of calls: no memory"); return; }
    g_rows.reserve(list.size()); const u64 to = (u64)&capture;
    for (const u32 one : list) {
        u8* const p = page[g_rows.size()].code; const u32 idx = (u32)g_rows.size(); g_rows.push_back({one, (LONG)per, nullptr});
        p[0] = 0xBA; memcpy(p + 1, &idx, 4); p[5] = 0x48; p[6] = 0xB8; memcpy(p + 7, &to, 8); p[15] = 0xFF; p[16] = 0xE0;          // mov edx, idx; mov rax, capture; jmp rax (rcx = Cpu&)
        const Fn old = wrap_fn(one, (Fn)p); if (!old) { g_rows.pop_back(); continue; } g_rows.back().old = old;
    }
    FlushInstructionCache(GetCurrentProcess(), page, list.size() * sizeof(Thunk));
    quit_add("capture of calls", stop_capture); glog("capture of calls: %zu functions, %u calls each, %s", g_rows.size(), per, name);
}
}
