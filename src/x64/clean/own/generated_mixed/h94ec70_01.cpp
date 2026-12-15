// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h94ec70_calls.h"

namespace game::h94ec70 {
namespace {
// 94EC70
const char* textOf(const Object_2* text) { return text->field_18 < 16u ? text->inside : text->outside.get(); }

// cuts the text at the separators; between quotes a separator is a letter like any other
Object_1* split_command_line(Object_1* parts, Object_2* line, s32 separators) {
    parts->field_4 = 0;
    parts->field_8 = 0;
    parts->field_C = 0;
    bool quoted = false;
    s32 start = -1;
    for (u32 i = 0; i <= line->length; ++i) {
        if (textOf(line)[i] == '"') quoted = !quoted;
        if (start == -1) {
            if (i < line->length && (exe::strchr(separators, textOf(line)[i]) == 0 || quoted)) start = i;
            continue;
        }
        if (i != line->length && (exe::strchr(separators, textOf(line)[i]) == 0 || quoted)) continue;
        Object_2 part;
        exe::function_849170(parts, exe::STL_LegacySboString_ConstructSubstring(line, &part, start, i - start));
        if (part.field_18 >= 16u) exe::free(part.outside);
        start = -1;
    }
    return parts;
}

x32::Rep rows[] = {
    {0x94EC70, "auto_mixed", "split_command_line", GAME_REGISTERS(split_command_line)},
};
const bool installed = install(rows);
}  // namespace
}
