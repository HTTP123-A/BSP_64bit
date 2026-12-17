#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_record_vector_insert_n {
#pragma pack(push, 1)
struct SessionRecordVector;
struct SessionRecord;
struct Bad_alloc_std;

struct SessionRecordVector {
    u8 unknown_0[0x4];
    Ref<SessionRecord> sessionRecord_4;
    Ref<SessionRecord> sessionRecord_8;
    s32 field_C;
};
static_assert(sizeof(SessionRecordVector) == 0x10);
struct SessionRecord {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
    u8 unknown_24[0x7C];
    Ref<SessionRecordVector> sessionRecordVector_A0;
    u8 field_A4;
    u8 unknown_A5[0x3];
};
static_assert(sizeof(SessionRecord) == 0xA8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
#pragma pack(pop)
}
