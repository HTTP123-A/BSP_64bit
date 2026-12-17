// by hand: fix_rest, 15.12.2026; the judge: proven
#include "unit_clear_inferior_failure_property_calls.h"

namespace game::ships_unit_clear_inferior_failure_property {
namespace {
// 953EA0
bool Unit_ClearInferiorFailureProperty(DummyTargetVehicle* self, Object_2* object, u32) {
    const s32 value_4 = object->field_4;
    if (value_4 == 0 || exe::stricmp(value_4, game::exe::var::text::InferiorFailure) != 0) return false;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 126);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.entries = 256.0f;
    sessionMessage.vtable = game::exe::var::rdata::rdata_D1A590;
    exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::units::endFailure), "ships_unit_clear_inferior_failure_property", "Unit_ClearInferiorFailureProperty", GAME_MEMBER(Unit_ClearInferiorFailureProperty)},
};
const bool installed = install(rows);
}  // namespace
}
