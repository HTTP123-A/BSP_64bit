// by hand: fix_network, 15.12.2026; the judge: proven
#include "c_network_client_arbitration_register_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_c_network_client_arbitration_register {
namespace {
// A395E0
s32 cNetworkClient_ArbitrationRegister(BSP* self) {
    self->field_8E8 = 0;
    self->field_8EC = 0;
    self->field_8F0 = 0;
    self->field_8F4 = 0;
    self->field_8F8 = 0;
    self->field_8FC = 0;
    self->field_900 = 0;
    const s32 value_8E4 = self->field_8E4;
    const s32 value_8E0 = self->field_8E0;
    const s32 value_904 = self->field_904;
    s32 local{};
    local = 0;
    exe::XSessionArbitrationRegister(value_904, 0, value_8E0, value_8E4, &local, 0, 0);
    const s32 new_ = exe::operator_new(local);
    s32 result{};
    if (exe::XSessionArbitrationRegister(self->field_904, 0, self->field_8E0, self->field_8E4, &local, new_, 0) == 0) {
        result = 0;
    }
    else {
        result = exe::function_A4D422(0);
    }
    exe::free(new_);
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_cNetworkClient_ArbitrationRegister), "net_c_network_client_arbitration_register", "cNetworkClient_ArbitrationRegister", GAME_MEMBER(cNetworkClient_ArbitrationRegister)},
};
extern "C" const x32::Fn k3a_00A395E0 = GAME_MEMBER(cNetworkClient_ArbitrationRegister); extern "C" void k3_00A395E0(x32::Cpu& c) { k3a_00A395E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
