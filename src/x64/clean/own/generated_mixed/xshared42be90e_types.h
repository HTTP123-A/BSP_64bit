// xshared42be90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared42be90e {
#pragma pack(push, 1)
struct Math;
struct FrontEndManager;
struct Object_3;
struct Observer;
struct GlobalConfigStringFields;
struct FourVectorRecord;
struct Object_8;
struct Object_10;
struct GlobalConfigVectorFields;
struct GlobalConfigEffectState;
struct GlobalConfig;
struct VehicleClassRegistry;
struct Object_14;
struct WideString;
struct SizedStoragePool;
struct CString;

struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(FrontEndManager) == 0x18);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct GlobalConfigStringFields {
    s32 field_0;
    s32 field_4;
    String field_8;
    String field_10;
    String field_18;
    String field_20;
    String field_28;
    String field_30;
};
static_assert(sizeof(GlobalConfigStringFields) == 0x38);
struct FourVectorRecord {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(FourVectorRecord) == 0x40);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct GlobalConfigVectorFields {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GlobalConfigVectorFields) == 0x4);
struct GlobalConfigEffectState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GlobalConfigEffectState) == 0x4);
struct GlobalConfig {
    s32 field_0;
    u8 unknown_4[0x8];
    Object_10 field_C;
    GlobalConfigVectorFields field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    u8 unknown_3C[0x4];
    s32 field_40;
    s32 field_44;
    s32 field_48;
    u8 unknown_4C[0x4];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x4C];
    GlobalConfigStringFields limboTexts;
    u8 unknown_E0[0x1E0];
    GlobalConfigEffectState field_2C0;
};
static_assert(sizeof(GlobalConfig) == 0x2C4);
struct VehicleClassRegistry {
    Ref<Ref<Object_14>> slots;
    s32 remap;
    s32 field_8;
};
static_assert(sizeof(VehicleClassRegistry) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct WideString {
    u8 unknown_0[0x4];
    s32 text;
};
static_assert(sizeof(WideString) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct CString {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(CString) == 0x8);
#pragma pack(pop)
}
