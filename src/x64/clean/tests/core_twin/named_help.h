// named_help.h - for cases_named.cpp and cases_named_battle.cpp: a heap both sides ask in the same way, and the game's texts
#pragma once
#include "../effects_twin/twin.h"
#include "own/shared/memory.h"
#include <algorithm>
#include <string>
using namespace twin;
#define DIRECT(VA) extern "C" void k3_00##VA(x32::Cpu& c) { x32::call(c, 0x##VA##u); }   // our C++ calls our C++ directly there: the twin answers it as it answers the exe

constexpr u32 kPool = 0x71000000, kFileSystem = 0x72000000;                // two objects that are only named, never touched

// ---- memory: the pool of small blocks is asked by the exe and by our C++ with the same two calls (memory.cpp has a twin test of its own)
namespace game {
void* poolAllocate(u32 bytes) { return call<void*>(0xBD1120, call<u32>(0x419CC0, 0), {bytes, 1}); }
void poolRelease(void* block, u32 bytes) { if (block) call(0xBD1510, call<u32>(0x419CC0, 0), {block, bytes, 1}); }
void* allocate(u32 bytes) { return call<void*>(0xBF681B, 0, {bytes}); }
void release(void* block) { if (block) call(0xBF6989, 0, {block}); }
}
static u32 g_heap, g_heapEnd;                                              // the address of the word that says how much of the heap is used: it goes back with the memory
static u32 block(u32 bytes) { const u32 at = m32(g_heap); m32(g_heap) = at + ((bytes + 15) & ~15u); if (m32(g_heap) > g_heapEnd) { std::puts("the test's heap is full"); std::exit(3); } return at; }
static void heapIsKnown(u32 bytes) {
    g_heap = arena(4); m32(g_heap) = arena(bytes); g_heapEnd = m32(g_heap) + bytes; fill(m32(g_heap), bytes);
    callee(0x419CC0, {"SizedStoragePool_GetSingleton", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = kPool; }});
    callee(0xBD1120, {"SizedStoragePool_AllocateBlock", "i x i i", 2, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = block(argument(c, 0)); }});
    callee(0xBD1510, {"SizedStoragePool_ReturnBlock", "i x i i i", 3});
    callee(0xBF65AC, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None});
    callee(0xBF7680, {"memcpy", "x x x x x", 3, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); }, Pops::None, false});   // ours copies on the spot
    for (u32 va : {0x41DD40u, 0x41DD20u, 0x41E870u, 0xBF55BEu}) through(va);
}
// a text that a function was given is written down here, so the texts of both sides are compared
static u32 g_told;
static void tell(const std::string& s) { for (char ch : s + '\n') m32(g_told) = m32(g_told) * 16777619u ^ static_cast<u8>(ch); }
static std::string gameText(u32 string) { return m32(string + 4) ? std::string(&reinterpret_cast<char&>(m8(m32(string + 4))), m32(string)) : std::string(); }
static void setGameText(u32 string, const std::string& s) {
    m32(string) = static_cast<u32>(s.size()); m32(string + 4) = 0; if (s.empty()) return;
    m32(string + 4) = block(static_cast<u32>(s.size()) + 1); memcpy(&m8(m32(string + 4)), s.c_str(), s.size() + 1);
}
