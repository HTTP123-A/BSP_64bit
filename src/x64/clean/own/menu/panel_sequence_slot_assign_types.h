#pragma once
#include "../auto/auto_support.h"

namespace game::menu_panel_sequence_slot_assign {
#pragma pack(push, 1)
struct PanelSequenceSlot;
struct Object_3;

struct PanelSequenceSlot {
    u8 active00;
    u8 unknown_1[0x3];
    String field_4;
    String field_C;
};
static_assert(sizeof(PanelSequenceSlot) == 0x14);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0xB];
    String field_C;
};
static_assert(sizeof(Object_3) == 0x14);
#pragma pack(pop)
}
