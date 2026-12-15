#pragma once
#include "../auto/auto_support.h"

namespace game::h65a740 {
#pragma pack(push, 1)
struct Widget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Widget) == 0x4);
struct PayloadNode {
    Ref<PayloadNode> next;
    Ref<PayloadNode> previous;
    s32 value;
};
static_assert(sizeof(PayloadNode) == 0xC);
struct PayloadList {
    u8 unknown_0[0x4];
    Ref<PayloadNode> end;
    u32 count;
};
static_assert(sizeof(PayloadList) == 0xC);
struct HudSupportManagerScreen {
    u8 unknown_0[0x8C];
    Ref<Widget> icons[4];
    Ref<Widget> frames[4];
    u8 unknown_AC[0x20];
    Ref<Widget> cursors[4];
    u8 unknown_DC[0x208];
    PayloadList field_2E4;
    u8 unknown_2F0[0x20];
    s32 field_310;
    s32 field_314;
    u8 unknown_318[0x64];
    PayloadList field_37C;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x388);
#pragma pack(pop)
}
