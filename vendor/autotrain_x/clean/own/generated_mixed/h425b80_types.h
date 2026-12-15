#pragma once
#include "../auto/auto_support.h"

namespace game::h425b80 {
#pragma pack(push, 1)
struct AutoTest;

struct AutoTest {
    String message;
};
static_assert(sizeof(AutoTest) == 0x8);
#pragma pack(pop)
}
