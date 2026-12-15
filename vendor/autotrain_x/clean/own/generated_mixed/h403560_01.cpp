// by hand: fix_network, 15.12.2026; the judge: proven
#include "h403560_calls.h"

namespace game::h403560 {
namespace {
// 403560
// calls the constructor for `count` things of `size` bytes that lie one behind the other
void vector_constructor_iterator(s32 thing, s32 size, s32 count, u32 constructor) {
    for (; count > 0; --count, thing += size) call(constructor, thing);
}

x32::Rep rows[] = {
    {0x403560, "auto_mixed", "vector_constructor_iterator", GAME_STDCALL(vector_constructor_iterator)},
};
const bool installed = install(rows);
}  // namespace
}
