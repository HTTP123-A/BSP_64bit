#pragma once
#include "../auto/auto_support.h"

namespace game::menu_tactical_library_entry_destruct {
#pragma pack(push, 1)
struct TacticalLibraryEntry;
struct Object_3;
struct Object_4;

struct TacticalLibraryEntry {
    Ref<Object_4> picture;
    u8 unknown_4[0x10];
    Ref<Object_3> secondPicture;
    u8 unknown_18[0x10];
    String name;
    String field_30;
    String field_38;
    u8 unknown_40[0xC];
    String field_4C;
    String field_54;
    String field_5C;
    String field_64;
};
static_assert(sizeof(TacticalLibraryEntry) == 0x6C);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
