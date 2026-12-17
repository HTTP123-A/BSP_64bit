#pragma once
#include "../auto/auto_support.h"

namespace game::planes_plane_unit_instance_destruct {
#pragma pack(push, 1)
struct Object {
    u32 table;
};
static_assert(sizeof(Object) == 0x4);
struct List {
    u32 unknown_0;
    u32 first;
    u32 last;
    u32 end;
};
static_assert(sizeof(List) == 0x10);
struct PlaneUnitInstance {
    u32 table;
    u8 unknown_4[0xC];
    u32 table_10;
    u8 unknown_14[0x10];
    u32 table_24;
    u8 unknown_28[0x148];
    u32 table_170;
    u8 unknown_174[0x70];
    u32 table_1E4;
    u8 unknown_1E8[0x128];
    u32 table_310;
    u8 unknown_314[0x78];
    u32 table_38C;
    u8 unknown_390[0x39C];
    u32 shotTable;
    u8 unknown_730[0xD4];
    u32 body;
    u8 unknown_808[0x228];
    u32 effects;
    u8 unknown_A34[0x8];
    List firstList;
    List secondList;
    u8 places[4][0x10];
    u8 unknown_A9C[0x8];
    Ref<Object> part;
    u8 unknown_AA8[0x8];
    u32 ownedHolder;
    u8 unknown_AB4[0x1E4];
    u32 effectComponent;
    u8 unknown_C9C[0x100];
    u32 blocks[4][4];
    s32 blockCounts[4];
    u8 unknown_DEC[0x94];
    u32 effectSlot;
};
static_assert(sizeof(PlaneUnitInstance) == 0xE84);
struct Game {
    u8 unknown_0[0x18];
    u32 physics;
};
static_assert(sizeof(Game) == 0x1C);
#pragma pack(pop)
}
