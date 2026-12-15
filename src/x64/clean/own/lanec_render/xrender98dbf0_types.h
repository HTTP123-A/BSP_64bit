// xrender98dbf0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender98dbf0 {
#pragma pack(push, 1)
struct Facet_locale_std;
struct Vtable_D1D210;
struct Object_3;
struct Object_4;
struct StdBasicStreambuf;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_11;
struct Vtable_D1D46C;
struct Vtable_D1D474;
struct StdCodecvt;
struct Object_15;
struct DownloadManager;
struct Object_16;
struct SizedStoragePool;
struct XenonSystemManager;

struct Facet_locale_std {
    s32 field_0;
};
static_assert(sizeof(Facet_locale_std) == 0x4);
struct Vtable_D1D210 {
    s32 field_0;
};
static_assert(sizeof(Vtable_D1D210) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct StdBasicStreambuf {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StdBasicStreambuf) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_11 {
    Ref<Object_11> field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct Vtable_D1D46C {
    u8 unknown_0[0x10];
    Object_11 field_10;
    u8 unknown_14[0x10];
    u32 field_24;
};
static_assert(sizeof(Vtable_D1D46C) == 0x28);
struct Vtable_D1D474 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
};
static_assert(sizeof(Vtable_D1D474) == 0x34);
struct StdCodecvt {
    s32 field_0;
};
static_assert(sizeof(StdCodecvt) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct DownloadManager {
    u8 unknown_0[0x4];
    s32 directories20;
    s32 packages2c;
    u8 unknown_C[0x2C];
    u8 items_38[1];
    u8 unknown_39[0x7FF];
    u32 field_838;
    u32 field_83C;
    s32 field_840;
};
static_assert(sizeof(DownloadManager) == 0x844);
struct Object_16 {
    u32 field_0;
    s32 field_4;
    Ref<Object_15> field_8;
    s32 field_C;
    u32 field_10;
    String field_14;
    s32 field_1C;
    s32 field_20;
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 field_27;
    s32 field_28;
    s32 field_2C;
    String field_30;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x2C];
    u16 field_70;
    u8 unknown_72[0x2];
};
static_assert(sizeof(Object_16) == 0x74);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
