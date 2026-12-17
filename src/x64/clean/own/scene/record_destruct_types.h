#pragma once
#include "../auto/auto_support.h"

namespace game::scene_record_destruct {
#pragma pack(push, 1)
struct SceneRecordHeader;
struct RawStringTree;
struct EffectHandleVector;
struct Unknown;
struct PodPointerArray;
struct SoundRecordSet;
struct SceneRecord;

struct OwnedRecord {
    u8 unknown_0[0x8];
    String name;
};
struct SceneRecordHeader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecordHeader) == 0x4);
struct RawStringTree {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(RawStringTree) == 0xC);
struct EffectHandleVector {
    s32 field_0;
};
static_assert(sizeof(EffectHandleVector) == 0x4);
struct Unknown {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unknown) == 0x4);
struct PodPointerArray {
    s32 data;
};
static_assert(sizeof(PodPointerArray) == 0x4);
struct SoundRecordSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundRecordSet) == 0x4);
struct SceneRecord {
    s32 missionId;
    u32 field_4;
    u8 unknown_8[0x904];
    String scenePath;
    u8 unknown_914[0x4];
    String field_918;
    String field_920;
    u32 scriptNames;
    u8 unknown_92C[0x54];
    String localeTableList;
    u8 unknown_988[0x8];
    SceneRecordHeader field_990;
    u8 unknown_994[0x284];
    Ref<OwnedRecord> field_C18;
    Ref<OwnedRecord> field_C1C;
    u8 unknown_C20[0x4];
    String field_C24;
    String field_C2C;
    String field_C34;
    String field_C3C;
    u8 unknown_C44[0x10];
    String field_C54;
    u8 unknown_C5C[0x8];
    String field_C64;
    s32 field_C6C;
    u8 unknown_C70[0x8];
    RawStringTree field_C78;
    u8 unknown_C84[0xCC];
    EffectHandleVector field_D50;
    u8 unknown_D54[0x8];
    Unknown field_D5C;
    u8 unknown_D60[0x2E4];
    String field_1044;
    String field_104C;
    u8 unknown_1054[0x4];
    PodPointerArray field_1058;
    u8 unknown_105C[0x8];
    SoundRecordSet field_1064;
};
static_assert(sizeof(SceneRecord) == 0x1068);
#pragma pack(pop)
}
