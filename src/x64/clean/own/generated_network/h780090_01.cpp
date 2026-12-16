// by hand: fix_network, 15.12.2026; the judge: proven
#include "h780090_calls.h"

namespace game::h780090 {
namespace {
// 780090
void Session_DispatchEntityMessageToMember(Session* self, Object_2* message) {
    if (message->field_20 != 0) {
        callVirtual(self, 81, {message->field_28});
        exe::Session_DispatchEntityKindMessage(self, message, 0);
        return;
    }
    if (message->field_30 != 0) callVirtual(self, 82, {message->field_24, message->field_28});
    const s32 value_24 = message->field_24;
    if (message->field_2C != 1) {
        callVirtual(self, 84, {value_24, 8});
        exe::Session_DispatchEntityKindMessage(self, message, 0);
        return;
    }
    callVirtual(self, 84, {value_24, message->field_28});
    exe::Session_DispatchEntityKindMessage(self, message, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::Session_DispatchEntityMessageToMember), "auto_network", "Session_DispatchEntityMessageToMember", GAME_MEMBER(Session_DispatchEntityMessageToMember)},
};
const bool installed = install(rows);
}  // namespace
}
