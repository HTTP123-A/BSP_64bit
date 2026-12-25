// xmenu466020e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu466020e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu466020e {
namespace {
// 4B46B0
void AllocatorList_TrimAll() {
    auto* object_4 = g_E188B4.get();
    while (object_4) {
        callVirtual(object_4, 0);
        object_4 = object_4->field_8.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_AllocatorList_TrimAll), "auto_menu", "AllocatorList_TrimAll", GAME_STDCALL(AllocatorList_TrimAll)},
};
extern "C" const x32::Fn k3a_004B46B0 = GAME_STDCALL(AllocatorList_TrimAll); extern "C" void k3_004B46B0(x32::Cpu& c) { k3a_004B46B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
