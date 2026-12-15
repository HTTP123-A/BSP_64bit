// xmenu426250e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu426250e {
#pragma pack(push, 1)
struct ProfileHintsOwner;
struct StringBuilder;
struct Object_4;
struct Object_6;
struct VehicleClassRegistry;
struct Bad_alloc_std;
struct Exception_std;
struct Camera;
struct Object_10;
struct Object_11;
struct MainMenu;
struct FixedStringBuilder;
struct Text;
struct HudObserverSet;
struct CharacterString;
struct Logic_error_std;

struct ProfileHintsOwner {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x8];
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
};
static_assert(sizeof(ProfileHintsOwner) == 0x4C);
struct StringBuilder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringBuilder) == 0x4);
struct Object_4 {
    u8 unknown_0[0x1C0];
    float field_1C0;
};
static_assert(sizeof(Object_4) == 0x1C4);
struct Object_6 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct VehicleClassRegistry {
    u8 unknown_0[0x2010];
    Object_6 field_2010;
};
static_assert(sizeof(VehicleClassRegistry) == 0x2018);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_10 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct MainMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenu) == 0x4);
struct FixedStringBuilder {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(FixedStringBuilder) == 0x8);
struct Text {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Text) == 0x4);
struct HudObserverSet {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x8];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(HudObserverSet) == 0x1C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
#pragma pack(pop)
}
