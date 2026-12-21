// setup.h - start states written by hand. fix/ADDRESS/setup.cpp fills this world before every case; what it does not touch stays made-up and random.
//   SETUP(0x5AB190) { m32(self + 0x10) = object(0x200); arg(1) = 3; answer(0x4B4B00, object(0x400)); }
// self = ecx at the start (the object), c = the registers (c.edx, c.esi ..), arg(1) = first word on the stack behind the return address.
#pragma once
#include "int.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>
namespace ori {
inline u32& arg(u32 n) { touch(g_entry + 4 * n, 4); return *(u32*)(uintptr_t)(g_entry + 4 * n); }
inline u32 random(u32 n) { return R_.n(n); }                                          // 0 .. n-1, another one in every case, the same on both sides
inline u32 object(u32 bytes) { const u32 a = make_object(bytes); touch(a, bytes); return a; }   // a new object full of random fields; its word 0 is a table of made-up functions
inline u32 empty(u32 bytes) { const u32 a = object(bytes); std::memset((void*)(uintptr_t)a, 0, bytes); return a; }       // the same, all 0
inline u32 text(const char* t) { const u32 n = (u32)std::strlen(t) + 1, a = empty(n + 15); std::memcpy((void*)(uintptr_t)a, t, n); return a; }      // characters, closed by 0
inline void set(u32 at, u32 value) { touch(at, 4); *(u32*)(uintptr_t)at = value; }   // also for globals: set(0xE188A8, object(0x2400))
inline void set(u32 at, int value) { set(at, (u32)value); }
inline void set(u32 at, float value) { set(at, fb(value)); }
inline void setByte(u32 at, u32 value) { touch(at, 1); *(u8*)(uintptr_t)at = (u8)value; }
inline void string(u32 at, const char* t) { set(at, (u32)std::strlen(t)); set(at + 4, *t ? text(t) : 0); }            // the game's String {length, characters}
inline void answer(u32 callee, u32 value, u32 nth = ALWAYS) { g_fixed.push_back({callee, nth, value}); }                // only with made-up callees (second way of judging): eax behind the nth call (0 = first) of callee
inline void fill(u32 callee, u32 argument, u32 offset, u32 value, u32 nth = ALWAYS) { g_filled.push_back({callee, nth, argument, offset, value}); }     // the callee writes value to argument + offset (argument 0 = ecx, 1 = first on the stack)
extern "C" void fs_twin_also(u32 a, u32 va) __attribute__((weak));   // o4fs55 (patch_twinalso.py)
inline void twin_also(u32 at, u32 row) { if (!fs_twin_also) { std::fprintf(stderr, "twin_also needs judge objects o4fs55 or later\n"); std::abort(); } fs_twin_also(at, row); }   // before the C++ run the owner of the object at "at" is imported from its shell by twin row "row" (its type's row whose self is that object), as birth gives every unit its owner
inline void keep(u32 at, u32 bytes) { g_kept.push_back({at, bytes}); }     // o4fs52 (patch_keep.py): the edit of the odd cases leaves these bytes as the start set them: a word the game always has valid
constexpr u32 slot(u32 offset) { return VSTUB + 4 * offset; }                       // the made-up virtual function at table + offset, as callee: answer(slot(0x5C), 1)
}
#define SETUP(address) static void setup_##address(x32::Cpu& c, x32::u32 self); static ori::HandSetup hand_##address{address, setup_##address, nullptr}; \
    static const bool on_##address = (hand_##address.next = ori::g_hand, ori::g_hand = &hand_##address, true); using namespace ori; static void setup_##address([[maybe_unused]] x32::Cpu& c, [[maybe_unused]] x32::u32 self)
