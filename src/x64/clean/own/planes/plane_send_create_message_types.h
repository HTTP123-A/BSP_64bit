#pragma once
#include "../auto/auto_support.h"

namespace game::planes_plane_send_create_message {
#pragma pack(push, 1)
struct Plane;
struct SessionMessage;
struct PlaneSquadron;
struct Object_5;

struct Plane {
    u8 unknown_0[0x538];
    Ref<Object_5> field_538;
    u8 unknown_53C[0x17C];
    s32 field_6B8;
    u8 unknown_6BC[0x318];
    Ref<PlaneSquadron> squadron;
    u8 unknown_9D8[0xC8];
    float field_AA0;
    u8 unknown_AA4[0x128];
    Vec3 field_BCC;                                                       // the first three of seven words
    u8 unknown_BD8[0x7C];
    s32 ordnance;
};
static_assert(sizeof(Plane) == 0xC58);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    u32 entries[7];
};
static_assert(sizeof(SessionMessage) == 0x3C);
struct PlaneCreateMessage {
    s32 vtable;
    u8 unknown_4[0x12C];
};
static_assert(sizeof(PlaneCreateMessage) == 0x130);
struct CreateState { s32 values[3]; s32 field_C, field_10; };            // virtual function 13 answers the first three
struct PlaneSquadron {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSquadron) == 0x4);
struct Object_5 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_5) == 0x74);
#pragma pack(pop)
}
