// copy_word.h - a word of a text file (up to 1023 letters, the tokenizer's room) into a block of the exe's size: what does not fit is cut, with a line in the log.
#pragma once
#include "own/hot.h"
#include <cstring>

namespace game {
inline void copyWord(char* to, uint32_t room, const char* from) {
    const size_t length = strnlen(from, room);
    if (length == room) x32::glog("text: a word of %u letters or more is cut there: \"%.40s...\"", room, from);
    const size_t kept = length < room ? length : room - 1;
    std::memcpy(to, from, kept);
    to[kept] = 0;
}
}  // namespace game
