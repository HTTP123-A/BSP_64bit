// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h496720_calls.h"

namespace game::h496720 {
namespace {
// 496720
// std::copy_backward of a vector<bool>: the three iterators are passed on by value
BitIterator* function_496720(BitIterator* result) {
    const BitIterator& first = argumentObject<BitIterator>(2);
    const BitIterator& last = argumentObject<BitIterator>(5);
    const BitIterator& to = argumentObject<BitIterator>(8);
    exe::function_494850(result, first.container, first.word, first.bit, last.container, last.word, last.bit, to.container, to.word, to.bit);
    return result;
}

x32::Rep rows[] = {
    {0x496720, "auto_scene", "function_496720", GAME_CDECL(function_496720)},
};
const bool installed = install(rows);
}  // namespace
}
