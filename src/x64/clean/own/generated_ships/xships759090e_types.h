// xships759090e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships759090e {
#pragma pack(push, 1)
struct SessionMessage;
struct VehicleClass;
struct CharacterString;
struct Object_5;
struct Object_4;
struct GameResource;

struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x50];
    Ref<GameResource> gameResource_50;
    u8 unknown_54[0x7B4];
    float isHeavyCruiser;
    float field_80C;
    float field_810;
    float field_814;
    float field_818;
    float field_81C;
};
static_assert(sizeof(VehicleClass) == 0x820);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Vec3> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_4 {
    u8 unknown_0[0x44];
    Object_5 field_44;
};
static_assert(sizeof(Object_4) == 0x4C);
struct GameResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameResource) == 0x4);
#pragma pack(pop)
}
