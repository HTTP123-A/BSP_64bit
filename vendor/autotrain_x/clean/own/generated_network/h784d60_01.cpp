// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h784d60_calls.h"

namespace game::h784d60 {
namespace {
// 784D60
void MNetworkClient_Destruct(MNetworkClient* self) {
    auto* child_C0 = self->field_C0.get();
    self->field_0 = kTable_MNetworkClient;
    if (child_C0) {
        if (child_C0->field_18 > 0) {
            const s32 global_CE2210 = g_CE2210;
            do {
                --child_C0->field_18;
                call(u32(global_CE2210), 0, {child_C0});
            } while (child_C0->field_18 > 0);
        }
        call(imported(kImport_DeleteCriticalSection), 0, {child_C0});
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
    {0x784D60, "auto_network", "MNetworkClient_Destruct", GAME_MEMBER(MNetworkClient_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
