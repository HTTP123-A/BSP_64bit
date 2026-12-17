// by hand: fix_menu, 15.12.2026; the judge: proven
#include "function_5f1a90_calls.h"

namespace game::menu_function_5f1a90 {
namespace {
// 5F1A90
void function_5F1A90(String* pair, String* end, String* value) {
    for (; pair != end; pair += 2) {
        pair[0].assign(value[0]);
        pair[1].assign(value[1]);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_5F1A90), "menu_function_5f1a90", "function_5F1A90", GAME_CDECL(function_5F1A90)},
};
const bool installed = install(rows);
}  // namespace
}
