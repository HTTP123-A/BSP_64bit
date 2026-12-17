#pragma once
#include "../auto/auto_support.h"

namespace game::menu_tactical_library_receive_dlc_list {
#pragma pack(push, 1)
struct Object_2;
struct TacticalLibrary;
struct DlcNumber;
struct SizedStoragePool;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct TacticalLibrary {
    u8 unknown_0[0x47C];
    Object_2 field_47C;
};
static_assert(sizeof(TacticalLibrary) == 0x488);
struct DlcNumber {
    u16 number;
};
static_assert(sizeof(DlcNumber) == 0x2);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
