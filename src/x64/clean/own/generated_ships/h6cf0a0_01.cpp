// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h6cf0a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h6cf0a0 {
namespace {
// 6CF0A0
void SaveReader_ReadObserverRef(SaveReader* self, Object_2* object, s32 arg1, s32 arg2) {
    Ref<Observer> local{};
    callVirtual(self, 4, {arg1, arg2, 4, &local});
    auto* local2 = local.get();
    auto* observer_14 = object->observer_14.get();
    if (observer_14 != local2) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = addressOf(local2);
        if (local2) exe::Observer_RegisterPair(local2, object);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SaveReader_ReadObserverRef), "auto_ships", "SaveReader_ReadObserverRef", GAME_REGISTERS(SaveReader_ReadObserverRef)},
};
extern "C" const x32::Fn k3a_006CF0A0 = GAME_REGISTERS(SaveReader_ReadObserverRef); extern "C" void k3_006CF0A0(x32::Cpu& c) { k3a_006CF0A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
