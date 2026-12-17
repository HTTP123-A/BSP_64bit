// by hand: fix_network, 15.12.2026; the judge: proven
#include "x_live_session_arbitration_register_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_x_live_session_arbitration_register {
namespace {
// A49A50
s32 XLiveSession_ArbitrationRegister(XLiveSession* self) {
    self->field_110 = 0;
    self->field_114 = 0;
    self->field_118 = 0;
    self->field_11C = 0;
    self->field_120 = 0;
    self->field_124 = 0;
    self->field_128 = 0;
    const s32 value_10C = self->field_10C;
    const s32 value_108 = self->field_108;
    const s32 value_12C = self->field_12C;
    s32 local{};
    local = 0;
    exe::XSessionArbitrationRegister(value_12C, 0, value_108, value_10C, &local, 0, 0);
    const s32 new_ = exe::operator_new(local);
    s32 result{};
    if (exe::XSessionArbitrationRegister(self->field_12C, 0, self->field_108, self->field_10C, &local, new_, 0) == 0) {
        result = 0;
    }
    else {
        result = exe::function_A4D422(0);
    }
    exe::free(new_);
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveSession_ArbitrationRegister), "net_x_live_session_arbitration_register", "XLiveSession_ArbitrationRegister", GAME_MEMBER(XLiveSession_ArbitrationRegister)},
};
extern "C" const x32::Fn k3a_00A49A50 = GAME_MEMBER(XLiveSession_ArbitrationRegister); extern "C" void k3_00A49A50(x32::Cpu& c) { k3a_00A49A50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
