// count_calls.cpp - how often each of our functions was called in this run: a function that was never called has proved nothing by a good flight.
// boot\count_calls.txt beside the program: names of parts (switches; counts what is on) or addresses (counts whoever runs there), one a line; "*" = every function that is on. At the end boot\calls.txt: ADDRESS calls. No file = nothing happens.
// Each function gets a piece of machine code in front of it that adds one and jumps on; no frame, so stacks and exceptions stay as they are. Two threads at the same moment may lose a count.
#include "clean.h"
#include "../runtime/quit.h"
#include <algorithm>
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
void k3_hooked(Fn direct, u32 va, Cpu& c);   // own/shared/k3_direct.cpp (namespace scope: a block-scope declaration links as ::k3_hooked under MSVC, 17.12 B10.66 LNK2019)
bool k3_counting = false;                                                 // own/shared/k3_direct.h: direct C++ -> C++ calls (K3) count with k3_count() while this counts
Rep* rep_list(); bool rep_on(const char* module, u32 va);
namespace {
struct Thunk { u8 code[24]; };
u64* g_calls; std::vector<u32> g_counted;
std::vector<std::pair<u32, u32>> g_index;                                 // address -> counter, sorted: for k3_count
void write_calls() {
    FILE* f = _fsopen("boot\\calls.txt", "w", 0x20); if (!f) return;
    for (size_t i = 0; i < g_counted.size(); ++i) fprintf(f, "%08X %llu\n", g_counted[i], g_calls[i]);
    fclose(f);
}
}
// a direct C++ -> C++ call (K3) skips the thunk at the dispatcher: it adds to the same counter here
void k3_count(u32 va) {
    const auto i = std::lower_bound(g_index.begin(), g_index.end(), std::pair<u32, u32>{va, 0u});
    if (i != g_index.end() && i->first == va) ++g_calls[i->second];
}
void count_calls_install() {
    FILE* f = _fsopen("boot\\count_calls.txt", "r", 0x40); if (!f) return;
    std::set<std::string> wanted; std::string word;
    for (int ch; ; word += (char)ch) { while ((ch = fgetc(f)) == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == EOF) { if (!word.empty()) wanted.insert(word); word.clear(); if (ch == EOF) break; } if (ch == EOF) break; }   // no fscanf_s: the Linux boot builds this file too
    fclose(f);
    std::vector<u32> list; std::set<u32> seen;
    for (const std::string& w : wanted) if (w.size() == 8 && w.find_first_not_of("0123456789ABCDEF") == w.npos) if (const u32 one = (u32)strtoul(w.c_str(), nullptr, 16); seen.insert(one).second) list.push_back(one);      // an address: whoever runs there, the translation too
    for (Rep* r = rep_list(); r; r = r->next) {
        if ((wanted.count("*") || wanted.count(r->module)) && rep_on(r->module, r->va) && seen.insert(r->va).second) list.push_back(r->va);
    }
    if (list.empty()) return;
    const size_t counters = list.size() * 8;
    auto* const page = (u8*)VirtualAlloc(nullptr, counters + list.size() * sizeof(Thunk), MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE); if (!page) { glog("count of calls: no memory"); return; }
    g_calls = (u64*)page; auto* thunks = (Thunk*)(page + counters);
    for (const u32 one : list) {
        u8* const p = thunks[g_counted.size()].code; const Fn old = wrap_fn(one, (Fn)p); if (!old) continue;
        const s32 away = (s32)((u8*)&g_calls[g_counted.size()] - (p + 7)); const u64 to = (u64)old;
        static const u8 add[3] = {0x48, 0xFF, 0x05}, jump[6] = {0xFF, 0x25, 0, 0, 0, 0};                       // inc qword [rip+away]; jmp [rip]
        memcpy(p, add, 3); memcpy(p + 3, &away, 4); memcpy(p + 7, jump, 6); memcpy(p + 13, &to, 8);
        g_counted.push_back(one);
    }
    for (u32 i = 0; i < (u32)g_counted.size(); ++i) g_index.push_back({g_counted[i], i});
    std::sort(g_index.begin(), g_index.end()); k3_counting = !g_counted.empty();
    { extern void (*k3_hook)(Fn, u32, Cpu&); if (k3_counting) k3_hook = k3_hooked; }   // direct C++ -> C++ calls (K3) count too (own/shared/k3_direct.cpp)
    quit_add("count of calls", write_calls); glog("count of calls: %zu functions", g_counted.size());
}
}
