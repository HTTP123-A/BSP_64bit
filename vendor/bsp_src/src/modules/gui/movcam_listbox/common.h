// common.h - library pieces: strings, vectors
#pragma once
#include "../gui_common.h"

namespace gui::movcam_listbox {

// ---------------------------------------------------------------- library pieces

// std::string of the game's library
struct LibraryString {
    uint32_t allocator;
    char inlineText[16];             // a pointer to the text when capacity >= 16
    uint32_t length, capacity;

    char* memory() const { return *reinterpret_cast<const Ptr32<char>*>(inlineText); }
    void makeEmpty() { capacity = 15; length = 0; inlineText[0] = 0; }
    void destroy() {
        if (capacity >= 16) freeMemory(memory());
        makeEmpty();
    }
    const char* characters() const { return capacity >= 16 ? memory() : inlineText; }
};
static_assert(offsetof(LibraryString, length) == 0x14 && offsetof(LibraryString, capacity) == 0x18 && sizeof(LibraryString) == 0x1C);

}  // namespace gui::movcam_listbox
