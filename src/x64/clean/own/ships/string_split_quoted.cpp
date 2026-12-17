// by hand: fix_rest, 15.12.2026; the judge: proven
#include "string_split_quoted_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ships_string_split_quoted {
namespace {
// 94EDC0
const char* textOf(const Object_2* text) { return text->field_18 < 16u ? text->inside : text->outside.get(); }

// cuts the text at the separators and appends the parts; between quotes a separator is a letter like any other
void String_SplitQuoted(void* parts, Object_2* line, s32 separators) {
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
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_String_SplitQuoted), "ships_string_split_quoted", "String_SplitQuoted", GAME_REGISTERS(String_SplitQuoted)},
};
extern "C" const x32::Fn k3a_0094EDC0 = GAME_REGISTERS(String_SplitQuoted); extern "C" void k3_0094EDC0(x32::Cpu& c) { k3a_0094EDC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
