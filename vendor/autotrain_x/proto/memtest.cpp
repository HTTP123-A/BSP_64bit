// is the guest's address range free in a fresh x64 process?  prints largest free block below 4 GB and whether 0x400000 maps
#include <windows.h>
#include <cstdio>
#pragma comment(lib, "user32.lib")
int main() {
    if (GetModuleHandleA("user32") == nullptr) LoadLibraryA("user32.dll"); LoadLibraryA("d3d11.dll"); LoadLibraryA("dxgi.dll"); LoadLibraryA("d3d12.dll");
    unsigned long long a = 0x10000, freeb = 0, best = 0, bestA = 0, used = 0; MEMORY_BASIC_INFORMATION m;
    while (a < 0x100000000ull && VirtualQuery((void*)a, &m, sizeof m)) { unsigned long long e = (unsigned long long)m.BaseAddress + m.RegionSize; if (e > 0x100000000ull) e = 0x100000000ull; if (m.State == MEM_FREE) { freeb += e - a; if (e - a > best) best = e - a, bestA = a; } else { used += e - a; printf("[%llX+%llX t%lX] ", a, e - a, m.Type); } a = e; }
    void* p = VirtualAlloc((void*)0x400000, 0xE30000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    void* h = VirtualAlloc((void*)0x1300000, 0x7F000000 - 0x1300000, MEM_RESERVE, PAGE_READWRITE), *h2 = VirtualAlloc((void*)0x80000000ull, 0x7FFF0000, MEM_RESERVE, PAGE_READWRITE);
    void* dx = VirtualAlloc(nullptr, 1 << 20, MEM_RESERVE, PAGE_READWRITE); // an ordinary allocation: above 4 GB?
    printf("image %s, 2 GB heap %s, upper 2 GB %s, free %llu MB, largest %llX+%llu MB, normal alloc %p\n", p ? "ok" : "FAIL", h ? "ok" : "FAIL", h2 ? "ok" : "FAIL", freeb >> 20, bestA, best >> 20, dx);
}
