#pragma once
#include "../auto/auto_support.h"

namespace game::h6cf0a0 {
#pragma pack(push, 1)
struct SaveReader;
struct Object_2;
struct Observer;

struct SaveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveReader) == 0x4);
struct Object_2 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
#pragma pack(pop)
}
