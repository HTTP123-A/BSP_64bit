#pragma once
#include "x32lift.h"
#include <initializer_list>
#include <string>
const x32::u32 IMAGE = 0x00E30000, STACK = 0x08000000, STACK_SIZE = 0x400000, TEB = 0x05000000, STUB = 0x06000000, SCRATCH = 0x06100000, HEAP = 0x10000000, HEAP_USED = 0x10000000;
void boot(const char* exe); void crt_thread_init();
x32::u32 gcall(x32::u32 va, x32::u32 ecx = 0, x32::u32 edx = 0, std::initializer_list<x32::u32> st = {}, double* st0 = nullptr);
x32::u32 g_malloc(x32::u32 n); void g_release(x32::u32 p); x32::u32 heap_end();
x32::u32 new_stub(const std::string& n, void (*f)(x32::Cpu&));
extern x32::u16 g_cw;
namespace x32 { extern u64 g_calls, g_icalls; void set_fn(u32 va, Fn f); }
