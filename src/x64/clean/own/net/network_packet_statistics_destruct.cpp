// by hand: fix_network, 15.12.2026; the judge: proven
#include "network_packet_statistics_destruct_calls.h"

namespace game::net_network_packet_statistics_destruct {
namespace {
// 78C280
void NetworkPacketStatistics_Destruct(NetworkPacketStatistics* self) {
    self->field_0 = game::exe::var::rdata::rdata_D04388;
    auto* child_7628FC = self->field_7628FC.get();
    if (child_7628FC) {
        if (child_7628FC->field_18 > 0) {
            const s32 global_CE2210 = g_CE2210;
            do {
                --child_7628FC->field_18;
                call(u32(global_CE2210), 0, {child_7628FC});
            } while (child_7628FC->field_18 > 0);
        }
        call(imported(game::exe::var::scene::endLock), 0, {child_7628FC});
        exe::free(child_7628FC);
    }
    self->field_7649AC.destroy();
    const s32 value_4 = self->field_762920.field_4;
    auto* object = &self->field_762920;
    if (value_4 != 0) {
        exe::function_78BA70(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_42 = self->field_762910.field_4;
    auto* object2 = &self->field_762910;
    if (value_42 != 0) {
        exe::function_78BA70(value_42, object2->field_8, object2, self);
        exe::free(object2->field_4);
    }
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    auto* child_4 = self->field_762904.field_4.get();
    auto* object3 = &self->field_762904;
    u32 local[2]{};
    exe::function_78BDB0(object3, local, object3, *child_4, object3, child_4);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    exe::NetworkPacketStatistics_DestructSingletonBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::NetworkPacketStatistics_Destruct), "net_network_packet_statistics_destruct", "NetworkPacketStatistics_Destruct", GAME_MEMBER(NetworkPacketStatistics_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
