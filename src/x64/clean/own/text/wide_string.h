// wide_string.h - the game's string of 16-bit characters: what the screen shows after a key has been looked up in the language tables.
// Like String (own/shared/strings.h) it is 8 bytes, length and text, and its text lies in the pool of small blocks. No destructor: whoever owns it destroys it.
#pragma once
#include "own/menu/menu.h"

namespace text {
using namespace ::game;
namespace exe = ::game::exe;

struct WideString {
    s32 length;                                                           // characters, without the 0 at the end
    Ref<u16> characters;                                                  // null while empty

    static constexpr u32 bytesFor(s32 length) { return 2 * static_cast<u32>(length) + 2; }
    const u16* text() const { static constexpr u16 kNothing = 0; return characters ? characters.get() : &kNothing; }

    void construct() { length = 0; characters.address = 0; }              // for raw memory: forgets what was there
    void destroy() { if (characters) poolRelease(characters.get(), bytesFor(length)); }                // the fields keep their values, as in the game
    void resize(s32 newLength);                                           // keeps the text; new characters are not set, only the 0 behind them
    void assign(const WideString& from);
    void assign(const u16* from);                                         // up to its 0
    void append(const WideString& more);
};
static_assert(sizeof(WideString) == 8);
inline u32 lengthOf(const u16* text) { u32 n = 0; while (text[n]) ++n; return n; }
}  // namespace text
