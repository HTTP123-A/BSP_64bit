// by hand: fix_scene, 15.12.2026; the judge: proven
#include "function_43d410_calls.h"

namespace game::scene_function_43d410 {
namespace {
// 43D410
// destroys the items from first to last
void function_43D410(NamedItem* first, NamedItem* last, u32, u32) {
    for (; first != last; ++first) first->name.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_43D410), "scene_function_43d410", "function_43D410", GAME_REGISTERS(function_43D410)},
};
const bool installed = install(rows);
}  // namespace
}
