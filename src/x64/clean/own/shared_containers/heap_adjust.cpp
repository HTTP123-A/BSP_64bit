// by hand: fix_network, 15.12.2026; the judge: proven
#include "heap_adjust_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_containers_heap_adjust {
namespace {
void copy(Found& to, const Found& from) {
    to.field_0 = from.field_0;
    to.field_4 = from.field_4;
    to.name.assign(from.name);
    to.field_10 = from.field_10;
    std::memcpy(to.rest, from.rest, 56);
}

// A44C20
// std::_Adjust_heap: closes the hole from the top down and puts the value (words 2 .. 21) in its place
void Heap_Adjust(Found* first, s32 top, s32 size, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32) {
    Found& value = argumentObject<Found>(2);
    s32 hole = top, child = 2 * top + 2;
    for (; child < size; child = 2 * child + 2) {
        if (first[child].rank > first[child - 1].rank) --child;
        copy(first[hole], first[child]);
        hole = child;
    }
    if (child == size) {
        copy(first[hole], first[size - 1]);
        hole = size - 1;
    }
    {
        const OnGameStack<Found, sizeof(Found)> placed;
        placed.get()->name.construct();
        copy(*placed.get(), value);
        exe::Heap_PushUp(first, hole, top, placed.get());
    }
    value.name.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::Heap_Adjust), "shared_containers_heap_adjust", "Heap_Adjust", GAME_REGISTERS(Heap_Adjust)},
};
extern "C" const x32::Fn k3a_00A44C20 = GAME_REGISTERS(Heap_Adjust); extern "C" void k3_00A44C20(x32::Cpu& c) { k3a_00A44C20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
