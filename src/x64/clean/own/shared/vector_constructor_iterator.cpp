// by hand: fix_network, 15.12.2026; the judge: proven
#include "vector_constructor_iterator_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_vector_constructor_iterator {
namespace {
// 403560
// calls the constructor for `count` things of `size` bytes that lie one behind the other
void vector_constructor_iterator(s32 thing, s32 size, s32 count, u32 constructor) {
    for (; count > 0; --count, thing += size) call(constructor, thing);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::vector_constructor_iterator), "shared_vector_constructor_iterator", "vector_constructor_iterator", GAME_STDCALL(vector_constructor_iterator)},
};
extern "C" const x32::Fn k3a_00403560 = GAME_STDCALL(vector_constructor_iterator); extern "C" void k3_00403560(x32::Cpu& c) { k3a_00403560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
