// library_string.h - std::string and std::wstring as the game's old C++ library lays them out (28 bytes). A short text lies inside the object, a longer one in a block of the heap.
// The game itself uses String and WideString; these two come from its third-party parts: command line, online service, error reports.
#pragma once
#include "own/menu/menu.h"

namespace text {
using namespace ::game;
namespace exe = ::game::exe;

template <class C> struct LibraryString {
    static constexpr u32 kInside = 16 / sizeof(C);                        // characters inside the object, the 0 among them
    static constexpr u32 kMost = 0xFFFFFFFFu / sizeof(C) - 1;             // the library refuses longer texts
    static constexpr u32 kAll = 0xFFFFFFFFu;                              // as a count: to the end

    u32 allocator;
    union { C inside[kInside]; Ref<C> block; };
    u32 length, room;                                                     // room without the 0

    bool isInside() const { return room < kInside; }
    C* text() { return isInside() ? inside : block.get(); }
    void setLength(u32 to) { length = to; text()[to] = 0; }

    void construct() { room = kInside - 1; length = 0; inside[0] = 0; }   // for raw memory
    void destroy() { if (!isInside()) release(block.get()); construct(); }
    void erase(u32 at, u32 count);
    void assign(const C* from, u32 count);                                // from may be a part of this string
    void assign(LibraryString& from, u32 at, u32 count);
    void grow(u32 wanted, u32 kept);                                      // a larger block; the first kept characters stay
    void makeRoom(u32 count);
    static C* allocateCharacters(u32 count);
};
static_assert(sizeof(LibraryString<char>) == 0x1C && sizeof(LibraryString<u16>) == 0x1C);
static_assert(offsetof(LibraryString<char>, block) == 4 && offsetof(LibraryString<char>, length) == 0x14 && offsetof(LibraryString<char>, room) == 0x18);
using ByteString = LibraryString<char>;
using Utf16String = LibraryString<u16>;
}  // namespace text
