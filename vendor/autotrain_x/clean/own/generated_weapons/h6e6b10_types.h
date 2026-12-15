#pragma once
#include "../auto/auto_support.h"

namespace game::h6e6b10 {
#pragma pack(push, 1)
struct SaveReader;
struct Object_2;
struct Observer;
struct Object_4;
struct Object_5;

struct SaveReader {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(SaveReader) == 0x1C);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
#pragma pack(pop)
}
