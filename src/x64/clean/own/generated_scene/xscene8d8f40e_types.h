// xscene8d8f40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8d8f40e {
#pragma pack(push, 1)
struct CString;
struct Object_3;
struct SceneTokenizer;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct ObjectiveSet;
struct Object_14;
struct Object_15;
struct Shipyard;
struct SessionMessage57;
struct Object_16;
struct Session;
struct Object_18;
struct Object_20;
struct Object_21;
struct Object_22;

struct CString {
    u8 items_0[1];
    u8 unknown_1[0x3];
};
static_assert(sizeof(CString) == 0x4);
struct Object_3 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_3) == 0x8);
struct SceneTokenizer {
    s32 base;
    u8 reported;
    u8 items_5[1];
    u8 unknown_6[0x3FF];
    u8 items_405[5];
    u8 unknown_40A[0x3FB];
    u8 field_805;
    u8 field_806;
    u8 field_807;
    u8 field_808;
    u8 field_809;
    u8 field_80A;
    u8 unknown_80B[0x1];
    s32 field_80C;
    s32 field_810;
    s32 field_814;
    Ref<Object_8> field_818;
    s32 field_81C;
    String field_820;
    Ref<Object_9> field_828;
    s32 field_82C;
    s32 field_830;
    s32 field_834;
};
static_assert(sizeof(SceneTokenizer) == 0x838);
struct Object_5 {
    Ref<CString> cString_0;
    Ref<CString> cString_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    u8 unknown_0[0x8];
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x8];
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u32 items_0[1];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u32 items_0[1];
};
static_assert(sizeof(Object_11) == 0x4);
struct ObjectiveSet {
    u8 unknown_0[0x14];
    s32 side;
};
static_assert(sizeof(ObjectiveSet) == 0x18);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    Ref<Shipyard> shipyard_0;
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Shipyard {
    u8 unknown_0[0x394];
    Object_14 field_394;
    u8 unknown_3A0[0x2C];
    s32 field_3CC;
    Object_15 field_3D0;
};
static_assert(sizeof(Shipyard) == 0x3D8);
struct SessionMessage57 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage57) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Ref<Shipyard>> field_4;
    s32 field_8;
    s32 field_C;
    SessionMessage57 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_18 {
    u8 unknown_0[0x18CC];
    Ref<Object_20> items_18CC[393];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_18) == 0x1FE8);
struct Object_20 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_20) == 0x54);
struct Object_21 {
    Ref<Shipyard> shipyard_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
#pragma pack(pop)
}
