// guard_limit.cpp - does setting a guard page move the StackLimit (gs:[10h]) of the thread that sets it? On Windows of the LG: yes, when the thread runs on an own low stack and the page lies on a stack
// above it (14 Dec 2026, TRAIN1). low_stack() of clean/lowstack.h puts it back; "old" = without that. cl /MT /std:c++20 guard_limit.cpp lowstack.obj. Good = the limit stays in the "low_stack" lines
#include <windows.h>
#include <intrin.h>
#include <cstdio>
#include "../../clean/lowstack.h"
static bool old(char* p) { DWORD o; return VirtualProtect(p, 0x10000, PAGE_READWRITE, &o) && VirtualProtect(p + 0x10000, 0x1000, PAGE_READWRITE | PAGE_GUARD, &o); }
static void show(const char* w) { char b[200]; sprintf_s(b, "%s: base %llX limit %llX dealloc %llX\n", w, __readgsqword(8), __readgsqword(0x10), __readgsqword(0x1478)); DWORD n; WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), b, (DWORD)strlen(b), &n, nullptr); }
static char* pool;
static unsigned long long body(void*) { show("on own stack"); low_stack(pool + 0x400000, 0x400000); show("low_stack above"); low_stack(pool - 0x800000, 0x400000); show("low_stack below"); old(pool + 0x400000); show("old, above"); return 0; }
int main() { pool = (char*)VirtualAlloc(nullptr, 0x2000000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) + 0x1000000; show("windows stack"); low_stack(pool, 0x400000); show("after first"); run_on_stack(pool, 0x400000, body, nullptr); show("end"); }
