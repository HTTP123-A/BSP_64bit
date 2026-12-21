// xscene6d4420e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene6d4420e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout6d4420e {
namespace {
// 6DB2F0
void MarkerClasses_Clear() {
    auto* child_0 = g_E19978->field_0.get();
    Object_9 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0 = game::exe::var::data::data_E19974;
    for (;;) {
        auto* object_10 = g_E19978.get();
        if (child_0 == object_10) break;
        auto* child_14 = child_0->field_14.get();
        if (child_14) {
            callVirtual(child_14, 0, {1});
            child_0->field_14.address = 0;
        }
        exe::function_6D7C10(&local);
        child_0 = local.field_4.get();
    }
    exe::MarkerClassRegistry_FullRootKeyDestruction(game::exe::var::data::data_E19974, g_E19978->field_4);
    auto* object_102 = g_E19978.get();
    object_102->field_4.address = addressOf(object_102);
    auto* object_103 = g_E19978.get();
    g_E1997C = 0;
    object_103->field_0.address = addressOf(object_103);
    auto* object_104 = g_E19978.get();
    object_104->field_8.address = addressOf(object_104);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MarkerClasses_Clear), "auto_shared_scene", "MarkerClasses_Clear", GAME_STDCALL(MarkerClasses_Clear)},
};
extern "C" const x32::Fn k3a_006DB2F0 = GAME_STDCALL(MarkerClasses_Clear); extern "C" void k3_006DB2F0(x32::Cpu& c) { k3a_006DB2F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
