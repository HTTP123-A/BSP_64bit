// call_conv.h - how our C++ calls a function of the game program that has no C++ of its own yet. The one home of these helpers;
// the names of what they call are in functions.h, globals.h and vtables.h (made from exe.tsv), so a source file holds no address.
//
//   exe::ship::bindSectionPoints(ship)              a function of the game by name (functions.h)
//   vcall<void, exe::slot::unit::afterPlacing>(u)   a function from the object's class table (the slot from vtables.h)
//   exe::helmDelay() = 4;                           a variable of the game (globals.h)
//
// Every call goes through the runtime (game::callRegisters): the translated code of the game runs there, or our C++ when that address has some.
// When a function gets C++ of its own, call that C++ directly and delete its row in exe.tsv.
#pragma once
#include "../shared/game.h"
#include <type_traits>

namespace script {
// Calls into the game with a checked result type:  thiscall<float, 0x923BE0>(unit)  vcall<void, 0x1AC>(unit, damage). Only exe/*.h use an address here.
template <class R, class... A> R callAt(uint32_t function, const void* self, uint32_t second, A... a) {
    if constexpr (std::is_same_v<R, float>) return game::callFloat(function, self, {game::Word(a)...});
    else return game::callRegisters<R>(function, self, second, {game::Word(a)...});
}
template <class R, uint32_t ADDRESS, class... A> R thiscall(const void* self, A... a) { return callAt<R>(ADDRESS, self, 0, a...); }      // object in ecx
template <class R, uint32_t ADDRESS, class... A> R stdcall_(A... a) { return callAt<R>(ADDRESS, nullptr, 0, a...); }                   // all on the stack
template <class R, uint32_t ADDRESS, class... A> R cdecl_(A... a) { return callAt<R>(ADDRESS, nullptr, 0, a...); }
template <class R, uint32_t ADDRESS, class... A> R fastcall(const void* self, uint32_t second, A... a) { return callAt<R>(ADDRESS, self, second, a...); }   // ecx, edx
template <class R, uint32_t OFFSET, class... A> R vcall(const void* self, A... a) {                                                    // OFFSET: exe::slot::...
    const uint32_t table = *static_cast<const uint32_t*>(self);
    return callAt<R>(*reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(table + OFFSET)), self, 0, a...);
}
}  // namespace script

namespace exe {
using game::s32; using game::u32; using game::u8;
template <class T> T& variable(u32 address) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(address)); }   // only for globals.h
}  // namespace exe
