// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h6cf0a0_calls.h"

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
    {0x6CF0A0, "auto_ships", "SaveReader_ReadObserverRef", GAME_REGISTERS(SaveReader_ReadObserverRef)},
};
const bool installed = install(rows);
}  // namespace
}
