#pragma once
#include "../auto/auto_support.h"

namespace game::menu_system_options_read_language_from_options {
#pragma pack(push, 1)
struct StdString {                                                            // std::string
    u32 allocator;
    union {
        u8 inside[16];
        Ref<u8> characters;
    };
    u32 length;
    u32 capacity;

    u8* text() { return capacity >= 16u ? characters.get() : inside; }
};
static_assert(sizeof(StdString) == 0x1C);
struct BaseTable {
    s32 own;
    s32 state;
};
static_assert(sizeof(BaseTable) == 0x8);
struct InputFile {                                                        // std::ifstream
    Ref<BaseTable> table;
    u8 unknown_4[0x54];
    s32 base;
    u8 unknown_5C[0x30];
};
static_assert(sizeof(InputFile) == 0x8C);
#pragma pack(pop)
}
