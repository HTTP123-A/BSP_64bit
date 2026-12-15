// lifted_hit.cpp - inside bsp_test.dll (test only, step10_fast.md lane A, K1): every address of test\lifted_hit.txt whose translated body runs today
// gets a trap round it: the first call logs "LIFTED_HIT <address>" once, then (and every later call) the translated body runs as before, so a miss
// never stops the game. Addresses where C++ runs now are counted, not trapped (their translated body is reached only through core_fn).
// Thunks: 24 bytes each, made at run time (mov edx, index; mov rax, common; jmp rax), page set to read+execute after writing.
#include "test_api.h"
#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <windows.h>
namespace x32 {
Fn wrap_fn(u32 va, Fn f); Fn find(u32 va);
namespace {
std::vector<u32> g_va; std::vector<Fn> g_orig; std::atomic<u8>* g_seen; std::string g_list;
void common(Cpu& c, u32 i) { if (!g_seen[i].exchange(1, std::memory_order_relaxed)) glog("LIFTED_HIT %08X", g_va[i]); g_orig[i](c); }
void install() {
    std::vector<u32> want;
    if (FILE* f = _fsopen(g_list.c_str(), "r", 0x40)) { char l[200]; while (fgets(l, sizeof l, f)) { unsigned a; if (sscanf(l, "%x", &a) == 1) want.push_back(a); } fclose(f); }
    u32 none = 0, cxx = 0;
    for (u32 va : want) { const Fn now = find(va), body = core_fn(va); if (!now || !body) { ++none; continue; } if (now != body) { ++cxx; continue; } g_va.push_back(va); g_orig.push_back(body); }
    const size_t n = g_va.size(); g_seen = new std::atomic<u8>[n](); 
    u8* code = (u8*)VirtualAlloc(nullptr, n * 24 + 4096, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!code) { glog("LIFTED_HIT: no memory for %zu thunks, nothing trapped", n); return; }
    for (size_t i = 0; i < n; ++i) { u8* t = code + i * 24; t[0] = 0xBA; const u32 k = (u32)i; memcpy(t + 1, &k, 4); t[5] = 0x48; t[6] = 0xB8; const u64 p = (u64)(void*)&common; memcpy(t + 7, &p, 8); t[15] = 0xFF; t[16] = 0xE0; }
    DWORD old; VirtualProtect(code, n * 24 + 4096, PAGE_EXECUTE_READ, &old); FlushInstructionCache(GetCurrentProcess(), code, n * 24);
    u32 put = 0; for (size_t i = 0; i < n; ++i) if (wrap_fn(g_va[i], (Fn)(void*)(code + i * 24))) ++put;
    glog("LIFTED_HIT traps: %u of %zu listed addresses trapped (translation runs there), %u run C++ now (not trapped), %u have no function", put, want.size(), cxx, none);
}
}
void lifted_hit_setup(const TestApi* a) {
    g_list = std::string(a->dir) + "lifted_hit.txt";
    if (GetFileAttributesA(g_list.c_str()) == INVALID_FILE_ATTRIBUTES) return;
    *a->after_replace = install; glog("LIFTED_HIT: %s found, traps go in after replace_install", g_list.c_str());
}
}
