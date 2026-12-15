// by hand: fix_ai, 15.12.2026; the judge: proven
#include "ha03e60_calls.h"

namespace game::ha03e60 {
namespace {
// A03E60
Object_A03E60* function_A03E60(void*, Object_A03E60* first, s32 count, const Object_A03E60* value) {
    exe::function_A01A00(first, count, value);
    return first + count;
}

x32::Rep rows[] = {
    {0xA03E60, "auto_ai", "function_A03E60", GAME_MEMBER(function_A03E60)},
};
const bool installed = install(rows);
}  // namespace
}
