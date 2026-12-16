// game.h - common ground of the x64 C++ that stands for functions of the game: 32-bit pointers, calls into the game, and how our functions get their arguments.
//
//   Ref<T>                     a pointer field of a game object (4 bytes)
//   call(fn, self, {a, b})     calls a member or stdcall / cdecl function of the game; callFloat and callVirtual likewise
//   GAME_MEMBER(fn) ...        turns a plain typed C++ function into a replacement: see the table at the end of strings.cpp
//
// Rules for a replacement:
//   R member(Object* self, int a, float b)      first parameter = the object, the others as the game passes them; pointers stay pointers
//   a String (or another struct) passed BY VALUE belongs to the function: take it as String&, and destroy it before you leave
//   objects of ours that the game gets to see must lie below 4 GB: the stack and game memory do, new / malloc of the 64-bit program do not
#pragma once
#include "../hot.h"
#include "../../entry.h"
#include "../../call_check.h"
#include <cstring>
#include <string_view>

template <> struct hot::Ref<void> {
    u32 address;
    void* get() const { return reinterpret_cast<void*>(static_cast<uintptr_t>(address)); }
    explicit operator bool() const { return address != 0; }
};

namespace game {
using hot::Ref; using hot::Vec3; using hot::addressOf; using hot::global;
using x32::Cpu; using x32::u8; using x32::u16; using x32::u32; using x32::u64; using x32::s32;
using s16 = int16_t;

inline Cpu& cpu() { return *x32::cur(); }
// an argument word for a call: numbers, float bits, pointers
inline u32 word(float v) { return std::bit_cast<u32>(v); }
template <class T> requires std::is_integral_v<T> || std::is_enum_v<T> u32 word(T v) { return static_cast<u32>(v); }
template <class T> u32 word(T* p) { return addressOf(p); }
template <class T> u32 word(Ref<T> p) { return p.address; }
struct Word {
    u32 value;
    template <class T> Word(T v) : value(word(v)) {}
    operator u32() const { return value; }
};
template <class R> R resultOf(u32 eax) {
    if constexpr (std::is_void_v<R>) return;
    else if constexpr (std::is_pointer_v<R>) return reinterpret_cast<R>(static_cast<uintptr_t>(eax));
    else if constexpr (std::is_same_v<R, bool>) return (eax & 0xFF) != 0;
    else return static_cast<R>(eax);
}
// R = what the function answers in eax; float has its own call. callRegisters is for functions that take a second argument in edx
template <class R = u32> R callRegisters(u32 function, Word self, Word second, std::initializer_list<Word> arguments = {}) {
    if (x32::call_check) [[unlikely]] x32::call_check(function, self, static_cast<int>(arguments.size()));
    Cpu& c = cpu();
    const u32 stack = c.esp;
    c.esp -= 4 + 4 * static_cast<u32>(arguments.size());
    x32::m32(c.esp) = 0xC0DE;
    u32 at = c.esp;
    for (const Word& argument : arguments) x32::m32(at += 4) = argument.value;
    c.ecx = self;
    c.edx = second;
    x32::call(c, function);
    c.esp = stack;
    return resultOf<R>(c.eax);
}
template <class R = u32> R call(u32 function, Word self, std::initializer_list<Word> arguments = {}) { return callRegisters<R>(function, self, 0, arguments); }
inline float callFloat(u32 function, Word self, std::initializer_list<Word> arguments = {}) {
    Cpu& c = cpu();
    call(function, self, arguments);
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return static_cast<float>(result);
}
inline float callFloatRegisters(u32 function, Word self, Word second, std::initializer_list<Word> arguments = {}) {
    Cpu& c = cpu();
    callRegisters(function, self, second, arguments);
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return static_cast<float>(result);
}
// function number slot of the object's table (slot 0 is nearly always "delete": argument 1 = free the memory, too)
template <class R = u32> R callVirtual(const void* object, int slot, std::initializer_list<Word> arguments = {}) {
    return call<R>(x32::m32(*static_cast<const u32*>(object) + 4 * slot), object, arguments);
}
inline float callVirtualFloat(const void* object, int slot, std::initializer_list<Word> arguments = {}) {
    return callFloat(x32::m32(*static_cast<const u32*>(object) + 4 * slot), object, arguments);
}

template <class T> void setRef(Ref<T>& place, T* to) { place.address = addressOf(to); }

// ---- tables of replaced functions
template <x32::Conv CONVENTION, auto FUNCTION> constexpr x32::Fn entryOf() {
    static_assert(!x32::FnT<decltype(FUNCTION)>::kStructByValue, "a structure larger than 8 bytes by value: take it by reference (const T&), see by_address in entry.h");
    return &x32::FnT<decltype(FUNCTION)>::template adapt<CONVENTION, FUNCTION>;
}
// a member function of a C++ struct: references and structs by value are allowed.   {0x812090, "units", "velocity", GAME_METHOD(&Unit::velocity)}
namespace detail {
template <class P> using Passed = std::conditional_t<std::is_reference_v<P>, std::remove_reference_t<P>*, std::conditional_t<std::is_class_v<P>, P&, P>>;
template <class P> P pass(Passed<P> p) { if constexpr (std::is_reference_v<P>) return *p; else return p; }
template <auto F> struct Method;
template <class R, class T, class... P, R (T::*F)(P...)> struct Method<F> { static R run(T* self, Passed<P>... p) { return (self->*F)(pass<P>(p)...); } };
template <class R, class T, class... P, R (T::*F)(P...) const> struct Method<F> { static R run(const T* self, Passed<P>... p) { return (self->*F)(pass<P>(p)...); } };
}  // namespace detail
#define GAME_METHOD(F) game::entryOf<x32::CC_THISCALL, &game::detail::Method<F>::run>()
#define GAME_MEMBER(F) game::entryOf<x32::CC_THISCALL, &F>()                // object in ecx, the rest on the stack, the function pops it
#define GAME_REGISTERS(F) game::entryOf<x32::CC_FASTCALL, &F>()             // ecx, edx, then the stack
#define GAME_STDCALL(F) game::entryOf<x32::CC_STDCALL, &F>()                // all on the stack, the function pops it
#define GAME_CDECL(F) game::entryOf<x32::CC_CDECL, &F>()                    // all on the stack, the caller pops it
template <size_t N> bool install(x32::Rep (&rows)[N]) {
    for (x32::Rep& row : rows) rep_own(&row);
    return true;
}
}  // namespace game
