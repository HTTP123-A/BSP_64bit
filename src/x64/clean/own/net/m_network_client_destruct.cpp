// by hand: fix_menu, 15.12.2026; the judge: proven
#include "m_network_client_destruct_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_m_network_client_destruct {
namespace {
// 784D60
void MNetworkClient_Destruct(MNetworkClient* self) {
    auto* child_C0 = self->field_C0.get();
    self->field_0 = game::exe::var::rdata::rdata_D042A0;
    if (child_C0) {
        if (child_C0->field_18 > 0) {
            const s32 global_CE2210 = g_CE2210;
            do {
                --child_C0->field_18;
                call(u32(global_CE2210), 0, {child_C0});
            } while (child_C0->field_18 > 0);
        }
        call(imported(game::exe::var::scene::endLock), 0, {child_C0});
        exe::free(child_C0);
    }
    const s32 value_B4 = self->field_B4;
    if (value_B4 != 0) exe::free(value_B4);
    self->field_B4 = 0;
    self->field_B8 = 0;
    self->field_BC = 0;
    const s32 value_A4 = self->field_A4;
    if (value_A4 != 0) exe::free(value_A4);
    self->field_A4 = 0;
    self->field_A8 = 0;
    self->field_AC = 0;
    exe::MNetwork_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MNetworkClient_Destruct), "net_m_network_client_destruct", "MNetworkClient_Destruct", GAME_MEMBER(MNetworkClient_Destruct)},
};
extern "C" const x32::Fn k3a_00784D60 = GAME_MEMBER(MNetworkClient_Destruct); extern "C" void k3_00784D60(x32::Cpu& c) { k3a_00784D60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
