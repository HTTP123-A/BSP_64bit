#pragma once
#include "../auto/auto_support.h"

namespace game::ha4c830 {
#pragma pack(push, 1)
struct MovieDecoder;

struct MovieDecoder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieDecoder) == 0x4);
#pragma pack(pop)
}
