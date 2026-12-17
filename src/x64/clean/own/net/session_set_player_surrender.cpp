// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_set_player_surrender_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_session_set_player_surrender {
namespace {
// 770750
// to polish: 6 places without a name
void Session_SetPlayerSurrender(Session* self, s32 arg1, s32 arg2) {
    const s32 value = u8(arg2);
    Object_3* object = pointer<Object_3>(arg1 * 280 + g_E188A8 + 1864);
    struct { String part; u8 rest[32]; } string_{};
    String& string = string_.part;
    if (g_F8A0C4) {
        const s32 value2 = u8(value) != 0 ? game::exe::var::text::surrender : game::exe::var::text::notsurrender;
        exe::NativeString_Assign(&string, value2);
        exe::WarningManager_DispatchPlayerChannel(g_F8A0C4, object->field_20, &string);
        string.destroy();
    }
    object->field_1B = u8(value);
    if (self->role != 1) return;
    exe::SessionMessage_ConstructBase(advance(&string, 8), 32);
    at<s32>(&string, 12) = 1;
    at<s32>(&string, 8) = game::exe::var::rdata::rdata_D03124;
    at<s32>(&string, 32) = arg1;
    at<u8>(&string, 36) = u8(value);
    exe::SessionTransport_BroadcastExcept(self->transport, advance(&string, 8), 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_Session_SetPlayerSurrender), "net_session_set_player_surrender", "Session_SetPlayerSurrender", GAME_MEMBER(Session_SetPlayerSurrender)},
};
extern "C" const x32::Fn k3a_00770750 = GAME_MEMBER(Session_SetPlayerSurrender); extern "C" void k3_00770750(x32::Cpu& c) { k3a_00770750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
