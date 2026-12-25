// weapon_line.h - the line of the jet's weapon choice as a text the languages can say. The first version of that code (WPNCYCLE5, now
// generated_effects/xeffects60abd0f_01.cpp) writes "WEAPON SELECTED: BOMBS (12) - 1 BOMB 2 AGM 3 AAM" into one buffer: with the name and the number in
// it no table can hold it. apart() turns it into format and values (src/shared/player_text.h): the same line in English.
#pragma once
#include "../../shared/player_text.h"
#include <cstring>
#include <string>

namespace weapon_line {
struct Line { const char* before; const char* after; const char* format; };
// every line that code can write with a name in it (its texts at 12516DD..1251723); one without a name ("WEAPON: NO BOMBS ON BOARD") stays
inline constexpr Line kLines[] = {
    {"WEAPON SELECTED: ", " - 1 BOMB 2 AGM 3 AAM", "WEAPON SELECTED: %1 (%2) - 1 BOMB 2 AGM 3 AAM"},
    {"WEAPON SELECTED: ", "", "WEAPON SELECTED: %1 (%2)"},
    {"WEAPON EMPTY: ", " - PRESS 1/2/3", "WEAPON EMPTY: %1 (%2) - PRESS 1/2/3"},
};
// rewrites the line in its buffer; returns how many characters longer it is
inline int apart(char* buffer, std::size_t size) {
    const std::string line(buffer, strnlen(buffer, size));
    const std::size_t open = line.rfind(" ("), close = open == std::string::npos ? open : line.find(')', open);
    if (close == std::string::npos) return 0;
    for (const Line& l : kLines) {
        const std::size_t name = std::strlen(l.before);
        if (open < name || line.compare(0, name, l.before) != 0 || line.compare(close + 1, std::string::npos, l.after) != 0) continue;
        const std::string out = ::text::playerText(l.format, {line.substr(name, open - name), line.substr(open + 2, close - open - 2)});
        if (out.size() >= size) return 0;
        std::memcpy(buffer, out.c_str(), out.size() + 1);
        return static_cast<int>(out.size()) - static_cast<int>(line.size());
    }
    return 0;
}
}  // namespace weapon_line
