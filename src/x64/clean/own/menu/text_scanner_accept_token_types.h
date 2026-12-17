#pragma once
#include "../auto/auto_support.h"

namespace game::menu_text_scanner_accept_token {
#pragma pack(push, 1)
struct Object_2;
struct TextScanner;

struct Object_2 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_2) == 0x8);
struct TextScanner {
    u8 unknown_0[0x1];
    u8 peekedToken[5];
    u8 unknown_6[0x3FB];
    u32 token;
    u8 unknown_405[0x3FC];
    u8 tokenPeeked;
    u8 unknown_802[0x2];
};
static_assert(sizeof(TextScanner) == 0x804);
#pragma pack(pop)
}
