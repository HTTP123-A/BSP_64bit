#pragma once
#include "../auto/auto_support.h"

namespace game::hbe4460 {
#pragma pack(push, 1)
struct MemoryStream;

struct MemoryStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MemoryStream) == 0x4);
#pragma pack(pop)
}
