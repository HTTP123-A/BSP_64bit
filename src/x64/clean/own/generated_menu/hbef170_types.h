#pragma once
#include "../auto/auto_support.h"

namespace game::hbef170 {
#pragma pack(push, 1)
struct TextScanner {
    u8 unknown_0[0x1];
    u8 peekedToken[0x400];
    u8 token[0x400];
    u8 tokenPeeked;
    u8 unknown_802[0x2];
};
static_assert(sizeof(TextScanner) == 0x804);
#pragma pack(pop)
}
