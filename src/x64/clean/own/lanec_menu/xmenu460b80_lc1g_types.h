// xmenu460b80_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu460b80_lc1g {
#pragma pack(push, 1)
struct EngineMovie;
struct MovieActionType;

struct EngineMovie {
    float field_0;
    float field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    u8 unknown_64[0x4];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
};
static_assert(sizeof(EngineMovie) == 0x74);
struct MovieActionType {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieActionType) == 0x4);
#pragma pack(pop)
}
