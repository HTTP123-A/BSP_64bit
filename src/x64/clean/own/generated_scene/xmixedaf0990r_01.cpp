// xmixedaf0990r_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmixedaf0990r_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmixedaf0990r {
namespace {
// AF0990
Object_1* GraphicsSingleton_00f8c278_Get() {
    auto* object_1 = g_F8C278.get();
    if (object_1) return object_1;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_F8C278) {
        auto* allocate2 = as<Object_1>(allocate(8u));
        if (!allocate2) {
            g_F8C278.address = 0;
        }
        else {
            allocate2->field_4 = kTable_GraphicsSingleton;
            allocate2->field_0 = kTable_GraphicsSingleton_;
            allocate2->field_4 = kTable_GraphicsSingleton__;
            g_F8C278.address = addressOf(allocate2);
        }
        auto* object_12 = g_F8C278.get();
        auto* p = !object_12 ? nullptr : &object_12->field_4;
        exe::SingletonLifetime_Register(exe::SingletonLifetime_GetManager(), p);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* object_13 = g_F8C278.get();
    return object_13;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_GraphicsSingleton_00f8c278_Get), "auto_scene", "GraphicsSingleton_00f8c278_Get", GAME_STDCALL(GraphicsSingleton_00f8c278_Get)},
};
extern "C" const x32::Fn k3a_00AF0990 = GAME_STDCALL(GraphicsSingleton_00f8c278_Get); extern "C" void k3_00AF0990(x32::Cpu& c) { k3a_00AF0990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
