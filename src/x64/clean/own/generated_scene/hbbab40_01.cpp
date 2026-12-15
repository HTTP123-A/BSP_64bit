// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hbbab40_calls.h"

namespace game::hbbab40 {
namespace {
// BBAB40
// std::fill: every record from first to last gets the value
void function_BBAB40(NamedRecord* first, NamedRecord* last, const NamedRecord* value) {
    for (; first != last; ++first) {
        first->name.assign(value->name);
        first->field_8 = value->field_8;
        first->field_C = value->field_C;
        first->field_10 = value->field_10;
        first->field_14 = value->field_14;
    }
}

x32::Rep rows[] = {
    {0xBBAB40, "auto_scene", "function_BBAB40", GAME_CDECL(function_BBAB40)},
};
const bool installed = install(rows);
}  // namespace
}
