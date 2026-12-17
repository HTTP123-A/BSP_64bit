#pragma once
#include "../auto/auto_containers.h"

namespace game::ships_unit_game_object_destruct {
#pragma pack(push, 1)
struct GunNode { Ref<GunNode> previous, next; };
struct GunCategoryList { s32 count; Ref<GunNode> first, last; };
struct UnitGameObject {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0x78];
    s32 field_38C;
    u8 unknown_390[0x4];
    GunCategoryList gunsOfCategory[12];
    GunCategoryList guns;
    u8 unknown_430[0x74];
    Ref<CountedObject> field_4A4;
    u8 unknown_4A8[0x90];
    Ref<CountedObject> field_538;
    u8 observers[10][24];
    u8 unknown_62C[0x38];
    s32 field_664;
    s32 field_668;
    s32 field_66C;
    Ref<CountedObject> field_670;
    u8 unknown_674[0x58];
    String field_6CC;
    u8 unknown_6D4[0x20];
    Ref<void> field_6F4;
    u8 unknown_6F8[0x1C];
    String field_714;
    u8 unknown_71C[0x8];
    Ref<void> field_724;
};
static_assert(sizeof(UnitGameObject) == 0x728);
#pragma pack(pop)
}
