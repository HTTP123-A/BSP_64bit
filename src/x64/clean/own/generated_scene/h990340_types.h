#pragma once
#include "../auto/auto_support.h"

namespace game::h990340 {
#pragma pack(push, 1)
struct StdConverter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StdConverter) == 0x4);
struct StdFile;
struct StdBasicStreambuf {
    u8 unknown_0[0x24];
    Ref<Ref<char>> field_24;        // where the next letter goes
    u8 unknown_28[0xC];
    Ref<s32> field_34;        // how many letters still have a place
    u8 unknown_38[0x4];
    Ref<StdConverter> converter;
    u8 unknown_40[0x1];
    u8 wroteSome;
    u8 unknown_42[0x2];
    u32 state;
    u8 unknown_48[0x4];
    Ref<StdFile> file;
};
static_assert(sizeof(StdBasicStreambuf) == 0x50);
struct LegacySboString {
    u32 proxy;
    union {
        char own[16];
        Ref<char> outside;
    };
    u32 length;
    u32 capacity;
    char* characters() { return capacity >= 16 ? outside.get() : own; }
};
static_assert(sizeof(LegacySboString) == 0x1C);
#pragma pack(pop)
}
