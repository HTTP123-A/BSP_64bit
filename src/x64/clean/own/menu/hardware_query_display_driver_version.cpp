// by hand: fix_rest, 15.12.2026; the judge: proven
#include "hardware_query_display_driver_version_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hardware_query_display_driver_version {
namespace {
// 991EF0
void Hardware_QueryDisplayDriverVersion(Hardware* self) {
    DisplayMode mode{};
    DisplaySize size{};
    auto* result = exe::function_CE18C0(self, 32);
    AdapterIdentifier adapter{};
    callInterface(result, 5, {0, 0, &adapter});
    const u32 value_220 = adapter.driverVersionLow;
    const u32 value_224 = adapter.driverVersionHigh;
    exe::sprintf(&self->field_B34, game::exe::var::text::d_d_d_d, value_224 >> 16, u16(value_224), value_220 >> 16, u16(value_220));
    exe::sprintf(&self->field_A34, game::exe::var::rdata::rdata_CEB484, adapter.description);
    self->field_28 = -1;
    const KnownCard* cards = &global<KnownCard>(game::exe::var::data::data_E0CFF4);
    for (s32 i = 0; cards[i].name != 0; ++i) {
        if (cards[i].deviceId == adapter.deviceId) self->field_28 = i;
    }
    const s32 result2 = callInterface<s32>(result, 6, {0, 22});
    for (s32 i = 0; i < result2; ++i) {
        if (callInterface<s32>(result, 7, {0, 22, i, &mode}) == 0) {
            const u32 value_10 = mode.width;
            if (value_10 >= 640u) {
                const u32 value_14 = mode.height;
                if (value_14 >= 480u && !exe::HardwareInfo_SupportsDisplayMode(self, value_10, value_14)) {
                    size.width = mode.width;
                    size.height = mode.height;
                    exe::function_991C20(self, &size);
                }
            }
        }
    }
    u32 qualityLevels{};
    s32 value2 = 2;
    do {
        if (callInterface<s32>(result, 11, {0, 1, 21, 0, value2, &qualityLevels}) == 0) {
            const s32 value_4 = self->field_10.field_4;
            auto* object2 = &self->field_10;
            const u32 value3 = value_4 != 0 ? u32(s32(object2->field_8.address) - value_4 >> 2) : 0u;
            if (value_4 != 0 && value3 < u32(object2->field_C - value_4 >> 2)) {
                auto* child_8 = object2->field_8.get();
                child_8->field_0 = value2;
                object2->field_8.address = addressOf(&child_8->field_4);
            }
            else {
                auto* child_82 = object2->field_8.get();
                u32 inserted[2]{};
                exe::function_441F30(object2, inserted, object2, child_82, &value2);
            }
        }
        ++value2;
    } while (value2 < 16);
    struct { Object_5 part; u8 rest[96]; } local3_{};
    Object_5& local3 = local3_.part;
    callInterface(result, 14, {0, 1, &local3});
    const s32 value_22C2 = adapter.deviceId;
    Object_4 local2{};
    local2.items_0[0] = 769;
    local2.items_0[1] = 770;
    local2.items_0[2] = 785;
    local2.items_0[3] = 786;
    local2.items_0[4] = 787;
    local2.items_0[5] = 788;
    local2.items_0[6] = 800;
    local2.items_0[7] = 801;
    local2.items_0[8] = 802;
    local2.items_0[9] = 803;
    local2.items_0[10] = 806;
    local2.items_0[11] = 807;
    local2.items_0[12] = 833;
    local2.items_0[13] = 834;
    local2.items_0[14] = 835;
    local2.items_0[15] = 836;
    self->field_24 = (u16(local3.field_CC) >= 512) + 1;
    u32 value4 = 0u;
    for (;;) {
        if (value_22C2 == local2.items_0[s32(value4)]) self->field_24 = 1;
        ++value4;
        if (value4 >= 16u) {
            callInterface(result, 2, {});
            return;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Hardware_QueryDisplayDriverVersion), "menu_hardware_query_display_driver_version", "Hardware_QueryDisplayDriverVersion", GAME_MEMBER(Hardware_QueryDisplayDriverVersion)},
};
extern "C" const x32::Fn k3a_00991EF0 = GAME_MEMBER(Hardware_QueryDisplayDriverVersion); extern "C" void k3_00991EF0(x32::Cpu& c) { k3a_00991EF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
