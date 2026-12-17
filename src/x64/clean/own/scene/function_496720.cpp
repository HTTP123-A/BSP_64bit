// by hand: fix_scene, 15.12.2026; the judge: proven
#include "function_496720_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_function_496720 {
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
    {EXE_ROW(fn::scene::fn_496720), "scene_function_496720", "function_496720", GAME_CDECL(function_496720)},
};
extern "C" const x32::Fn k3a_00496720 = GAME_CDECL(function_496720); extern "C" void k3_00496720(x32::Cpu& c) { k3a_00496720(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
