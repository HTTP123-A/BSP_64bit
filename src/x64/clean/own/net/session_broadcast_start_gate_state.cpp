// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_broadcast_start_gate_state_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_session_broadcast_start_gate_state {
namespace {
// 76FEC0
void Session_BroadcastStartGateState(Session* self) {
    if (self->role == 1) {
        auto* child_34 = g_E188A8->field_19CC->field_34.get();
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        while (child_34) {
            auto* child_8 = child_34->field_8.get();
            if (child_8->field_15C != 0) {
                const s32 result = callVirtual<s32>(child_8, 5);
                string.construct(pointer<char>(result));
                callVirtual(child_8, 3, {&string, 0});
                string.destroy();
            }
            child_34 = child_34->field_4.get();
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_BroadcastStartGateState), "net_session_broadcast_start_gate_state", "Session_BroadcastStartGateState", GAME_MEMBER(Session_BroadcastStartGateState)},
};
extern "C" const x32::Fn k3a_0076FEC0 = GAME_MEMBER(Session_BroadcastStartGateState); extern "C" void k3_0076FEC0(x32::Cpu& c) { k3a_0076FEC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
