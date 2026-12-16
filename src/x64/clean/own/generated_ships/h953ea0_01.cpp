// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h953ea0_calls.h"

namespace game::h953ea0 {
namespace {
// 953EA0
bool Unit_ClearInferiorFailureProperty(DummyTargetVehicle* self, Object_2* object, u32) {
    const s32 value_4 = object->field_4;
    if (value_4 == 0 || exe::stricmp(value_4, kText_InferiorFailure) != 0) return false;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 126);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.entries = 256.0f;
    sessionMessage.vtable = kTable_Unit;
    exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::units::endFailure), "auto_ships", "Unit_ClearInferiorFailureProperty", GAME_MEMBER(Unit_ClearInferiorFailureProperty)},
};
const bool installed = install(rows);
}  // namespace
}
