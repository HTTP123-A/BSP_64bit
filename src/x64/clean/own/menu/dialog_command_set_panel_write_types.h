#pragma once
#include "../auto/auto_support.h"

namespace game::menu_dialog_command_set_panel_write {
#pragma pack(push, 1)
struct DialogCommand;
struct Object_2;
struct Object_3;

struct DialogCommand {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
};
static_assert(sizeof(DialogCommand) == 0x18);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
