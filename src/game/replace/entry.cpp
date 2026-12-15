// entry.cpp - entry address -> adapter, site rows -> replacement list.
#include "entry.h"
#include <unordered_map>
#include <vector>
namespace x32 {
static std::unordered_map<const void*, const Abi*>& abis() { static std::unordered_map<const void*, const Abi*> m; return m; }
struct Bad { const char* module; u32 va; const char* name; const char* why; };
static std::vector<Bad>& bads() { static std::vector<Bad> v; return v; }
void abi_add(const Abi* a, int n) { for (int i = 0; i < n; ++i) abis()[a[i].entry] = &a[i]; }
void reg_fn(const char* module, u32 va, Fn fn, const char* name) { new Rep(va, module, name ? name : "", fn); }
void reg_site(const char* module, u32 va, const void* entry, int pop, const char* name) {
    auto i = abis().find(entry);
    if (i == abis().end()) { bads().push_back({module, va, name, "entry without a convention row"}); return; }
    if (pop >= 0 && (u32)pop != i->second->pop) { bads().push_back({module, va, name, "pop differs from the table"}); return; }
    reg_fn(module, va, i->second->fn, name);
}
void clean_report() { for (const Bad& b : bads()) glog("clean: not registered %08X %s %s: %s", b.va, b.module, b.name ? b.name : "", b.why); glog("clean: %u rows not registered", (u32)bads().size()); }
}
