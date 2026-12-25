// wide_string.h - the text the game draws: as String (strings.h), but with 16-bit characters.
#pragma once
#include "memory.h"

namespace game {
struct WideString {
    s32 length;
    Ref<u16> characters;                                                  // one 0 behind the last; null while empty

    void resize(s32 newLength, bool keepText);                            // strings.cpp. New characters are not set, only the end is
};
static_assert(sizeof(WideString) == 8);
}  // namespace game
