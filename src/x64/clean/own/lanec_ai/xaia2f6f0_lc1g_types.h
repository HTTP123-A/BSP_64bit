// xaia2f6f0_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia2f6f0_lc1g {
#pragma pack(push, 1)
struct AiGroup;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct PlaneSquadron;
struct Object_8;
struct WeaponDirector;
struct AiCommand;

struct AiGroup {
    u8 unknown_0[0x5634];
    s32 field_5634;
    s32 field_5638;
    u8 unknown_563C[0x4];
    Ref<Ref<Object_6>> field_5640;
    s32 field_5644;
    u8 field_5648;
    u8 unknown_5649[0x3];
    Ref<AiCommand> aiCommand_564C;
    u8 unknown_5650[0x4];
    Ref<Object_5> field_5654;
    u8 unknown_5658[0x4];
    u8 field_565C;
    u8 unknown_565D[0x3];
};
static_assert(sizeof(AiGroup) == 0x5660);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x8];
    Ref<PlaneSquadron> planeSquadron_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct PlaneSquadron {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSquadron) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct AiCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiCommand) == 0x4);
#pragma pack(pop)
}
