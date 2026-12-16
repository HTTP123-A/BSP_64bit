// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "h953da0_calls.h"

namespace game::h953da0 {
namespace {
// 953DA0
bool Unit_SetInferiorFailureProperty(DummyTargetVehicle* self, Object_2* object, u32) {
    const s32 value_4 = object->field_4;
    if (value_4 == 0 || exe::stricmp(value_4, kText_InferiorFailure) != 0) return false;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 125);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.entries = 256.0f;
    sessionMessage.vtable = kTable_SessionScalar98Message7D;
    exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::units::beginFailure), "auto_ships", "Unit_SetInferiorFailureProperty", GAME_MEMBER(Unit_SetInferiorFailureProperty)},
};
const bool installed = install(rows);
}  // namespace
}
