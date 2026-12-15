#pragma once
#include "../auto/auto_support.h"

namespace game::h43ea00 {
#pragma pack(push, 1)
struct StringVector {
    Ref<String> items;
    s32 count;
};
#pragma pack(pop)
}
