// xships850930e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships850930e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships850930e {
namespace {
// 850930
void StationaryClassMap_DestroyAll() {
    auto* child_0 = g_F87554->field_0.get();
    Object_1 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0 = game::exe::var::data::data_F87550;
    for (;;) {
        auto* object_2 = g_F87554.get();
        checked::checkIteratorOwner(local.field_0, game::exe::var::data::data_F87550);
        if (child_0 == object_2) break;
        checked::checkIteratorNode(local.field_0, addressOf(child_0));
        auto* child_14 = child_0->field_14.get();
        if (child_14) {
            callVirtual(child_14, 0, {1});
            child_0->field_14.address = 0;
        }
        exe::function_84EE80(&local);
        child_0 = local.field_4.get();
    }
    exe::function_8501D0(game::exe::var::data::data_F87550, g_F87554->field_4);
    auto* object_22 = g_F87554.get();
    object_22->field_4.address = addressOf(object_22);
    auto* object_23 = g_F87554.get();
    g_F87558 = 0;
    object_23->field_0.address = addressOf(object_23);
    auto* object_24 = g_F87554.get();
    object_24->field_8.address = addressOf(object_24);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_StationaryClassMap_DestroyAll), "auto_ships", "StationaryClassMap_DestroyAll", GAME_STDCALL(StationaryClassMap_DestroyAll)},
};
extern "C" const x32::Fn k3a_00850930 = GAME_STDCALL(StationaryClassMap_DestroyAll); extern "C" void k3_00850930(x32::Cpu& c) { k3a_00850930(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
