// limit.cpp - does Windows move the caller's StackLimit (TEB+10h) when it sets PAGE_GUARD on another block? Caller on a stack of ours (clean/lowstack.asm). One thread, ends by itself. Main PC, 14.12.: never moved
#include <windows.h>
#include <intrin.h>
#include <cstdio>
extern "C" unsigned long long run_on_stack(void* base, unsigned long long size, unsigned long long (*fn)(void*), void* arg);
static char* at(unsigned long long a, size_t n) { return (char*)VirtualAlloc((void*)a, n, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE); }
static int moved;
static void one(const char* what, char* p) {
    if (!p) { printf("%s: address taken\n", what); return; } DWORD o; const auto a = __readgsqword(0x10); VirtualProtect(p, 0x10000, PAGE_READWRITE, &o); const auto b = __readgsqword(0x10); VirtualProtect(p + 0x10000, 0x1000, PAGE_READWRITE | PAGE_GUARD, &o); const auto c = __readgsqword(0x10); __writegsqword(0x10, a);
    moved += c != a || b != a; printf("%-22s block %p: limit %llX -> %llX -> %llX %s\n", what, p, a, b, c, a == c && a == b ? "same" : "CHANGED"); fflush(stdout);
}
static unsigned long long body(void*) {
    printf("on own stack: base %llX limit %llX dealloc %llX\n", __readgsqword(8), __readgsqword(0x10), __readgsqword(0x1478));
    one("far below", at(0x20000000, 0x400000)); one("just below", at(0x40000000 - 0x400000, 0x400000)); one("just above", at(0x41000000, 0x400000)); one("far above", at(0x60000000, 0x400000)); return 0;
}
int main() {
    char* s = at(0x40000000, 0x1000000); if (!s) return 2; DWORD o; VirtualProtect(s + 0x10000, 0x1000, PAGE_READWRITE | PAGE_GUARD, &o); run_on_stack(s, 0x1000000, body, nullptr);
    printf("changed %d times\n", moved); return 0;
}
