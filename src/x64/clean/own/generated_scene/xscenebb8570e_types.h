// xscenebb8570e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebb8570e {
#pragma pack(push, 1)
struct StreamBuffer;
struct Object_2;
struct Object_3;
struct Object_5;
struct Object_4;
struct MPKG;
struct Object_7;
struct Stream;
struct Object_9;
struct Substream;
struct RawInflateStream;
struct Object_12;
struct Object_13;
struct MpkgProvider;
struct Crc32;
struct Object_16;
struct MsarProvider;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct MSARFile;
struct Object_24;
struct Object_26;
struct Object_25;
struct Object_27;

struct StreamBuffer {
    s32 field_0;
};
static_assert(sizeof(StreamBuffer) == 0x4);
struct Object_2 {
    Ref<Object_4> field_0;
    u32 field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u16 field_A;
    u16 field_C;
    u16 field_E;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u16 field_20;
    u16 field_22;
    u16 field_24;
    u16 field_26;
    u16 field_28;
    u8 unknown_2A[0x2];
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_3) == 0x34);
struct Object_5 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_5) == 0x2);
struct Object_4 {
    u8 field_0;
    u8 field_1;
    Object_5 field_2;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct MPKG {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x4];
    Ref<Stream> stream_C;
    u8 unknown_10[0x18];
    Ref<Object_13> field_28;
    s32 field_2C;
};
static_assert(sizeof(MPKG) == 0x30);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    u16 field_14;
    u8 unknown_16[0x2];
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct Stream {
    u8 unknown_0[0x4];
    s32 actual;
};
static_assert(sizeof(Stream) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Substream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Substream) == 0x4);
struct RawInflateStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RawInflateStream) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 items_0[1];
};
static_assert(sizeof(Object_13) == 0x1);
struct MpkgProvider {
    u8 unknown_0[0x14];
    Ref<MPKG> mpkg_14;
};
static_assert(sizeof(MpkgProvider) == 0x18);
struct Crc32 {
    u32 field_0;
};
static_assert(sizeof(Crc32) == 0x4);
struct Object_16 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_16) == 0x8);
struct MsarProvider {
    u8 unknown_0[0x14];
    Ref<Stream> stream_14;
    u8 unknown_18[0x4];
    Ref<Object_21> field_1C;
    s32 field_20;
};
static_assert(sizeof(MsarProvider) == 0x24);
struct Object_18 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 field_7;
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 field_B;
    u8 field_C;
    u8 field_D;
    u8 field_E;
    u8 field_F;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0xD643B7];
    u8 field_D643BC;
    u8 unknown_D643BD[0x3];
};
static_assert(sizeof(Object_20) == 0xD643C0);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x8];
    u32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
};
static_assert(sizeof(Object_22) == 0x18);
struct MSARFile {
    u8 unknown_0[0x1C];
    Ref<Object_25> field_1C;
    s32 field_20;
};
static_assert(sizeof(MSARFile) == 0x24);
struct Object_24 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_25 {
    u8 items_0[1];
};
static_assert(sizeof(Object_25) == 0x1);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
#pragma pack(pop)
}
