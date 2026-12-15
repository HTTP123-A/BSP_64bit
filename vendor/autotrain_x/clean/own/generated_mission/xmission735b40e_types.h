// xmission735b40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission735b40e {
#pragma pack(push, 1)
struct Application;
struct Object_2;
struct Object_6;
struct Object_5;
struct LegacySboString;
struct CharacterString;
struct Object_3;
struct Object_8;
struct Object_9;
struct AutoTest;
struct MetricsStaticPool;
struct ZMemoryPooledObject_iostdnet;
struct CriticalSection;
struct GameEmbedded;
struct GamePeer;
struct Object_16;
struct GamePeerRows;
struct GamePeerPairs;
struct GameEmbeddedState;
struct OrdnanceKind;
struct CommandRegistry;
struct Object_22;
struct Object_23;
struct CommandRecord;
struct Object_25;

struct Application {
    u8 unknown_0[0x1A];
    u8 field_1A;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(Application) == 0x1C);
struct Object_2 {
    Ref<Object_3> field_0;
    Ref<LegacySboString> legacySboString_4;
    Ref<Application> application_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_6 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 unknown_0[0x3];
    u8 items_3[5];
    u8 unknown_8[0x2];
    u32 field_A;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_5) == 0x10);
struct LegacySboString {
    u8 unknown_0[0x4];
    Object_5 field_4;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
};
static_assert(sizeof(LegacySboString) == 0x20);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<LegacySboString> legacySboString_4;
    Ref<LegacySboString> legacySboString_8;
    u8 unknown_C[0x4];
    LegacySboString field_10;
    u8 unknown_30[0x4];
    CharacterString field_34;
    u8 field_38;
    u8 unknown_39[0xF];
    s32 field_48;
    u32 field_4C;
    LegacySboString field_50;
    u8 unknown_70[0x4];
    u32 field_74;
    u8 unknown_78[0x4];
    u32 field_7C;
};
static_assert(sizeof(Object_3) == 0x80);
struct Object_8 {
    Ref<Object_8> field_0;
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Object_8 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct MetricsStaticPool {
    s32 field_0;
};
static_assert(sizeof(MetricsStaticPool) == 0x4);
struct ZMemoryPooledObject_iostdnet {
    s32 field_0;
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0x4);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct GameEmbedded {
    s32 field_0;
    u8 unknown_4[0x184];
    Ref<GamePeer> gamePeer_188;
    Ref<GamePeer> gamePeer_18C;
    u8 unknown_190[0x94];
    s32 field_224;
    u8 unknown_228[0xC];
    s32 field_234;
    u32 field_238;
    u8 unknown_23C[0x10];
    Ref<Ref<Object_16>> field_24C;
    s32 field_250;
    u8 unknown_254[0x8];
    s32 field_25C;
    u8 unknown_260[0x38];
    CriticalSection field_298;
};
static_assert(sizeof(GameEmbedded) == 0x29C);
struct GamePeer {
    u8 unknown_0[0x94];
    u8 field_94;
    u8 unknown_95[0x3];
};
static_assert(sizeof(GamePeer) == 0x98);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct GamePeerRows {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GamePeerRows) == 0x4);
struct GamePeerPairs {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GamePeerPairs) == 0x4);
struct GameEmbeddedState {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    GamePeerRows field_8;
    u8 unknown_C[0xE8];
    s32 field_F4;
    s32 field_F8;
    u8 unknown_FC[0x4];
    u8 field_100;
    u8 unknown_101[0x24];
    u8 field_125;
    u8 unknown_126[0x1];
    u8 field_127;
    u8 field_128;
    u8 field_129;
    u8 field_12A;
    u8 field_12B;
    u8 field_12C;
    u8 field_12D;
    u8 unknown_12E[0x3A];
    u8 field_168;
    u8 unknown_169[0x1];
    u8 field_16A;
    u8 unknown_16B[0x5];
    s32 field_170;
    s32 field_174;
    u8 unknown_178[0x10];
    s32 field_188;
    s32 field_18C;
    GamePeerPairs field_190;
    u8 unknown_194[0x90];
    u8 field_224;
    u8 unknown_225[0xF];
    s32 field_234;
    s32 field_238;
    s32 field_23C;
    float field_240;
    u16 field_244;
    u8 unknown_246[0x2];
    s32 field_248;
    Ref<s32> field_24C;
    u32 field_250;
    u32 field_254;
    s32 field_258;
    s32 field_25C;
    s32 field_260;
    s32 field_264;
    u8 unknown_268[0xC];
    u8 field_274;
    u8 unknown_275[0x3];
    float field_278;
    u8 field_27C;
    u8 field_27D;
    u8 unknown_27E[0x2];
    s32 field_280;
    s32 field_284;
    s32 field_288;
    s32 field_28C;
    u8 field_290;
    u8 unknown_291[0x3];
    float field_294;
    s32 field_298;
    u8 field_29C;
    u8 unknown_29D[0x3];
};
static_assert(sizeof(GameEmbeddedState) == 0x2A0);
struct OrdnanceKind {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(OrdnanceKind) == 0xC);
struct CommandRegistry {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(CommandRegistry) == 0x24);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    Ref<Object_23> field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct CommandRecord {
    s32 field_0;
    u16 field_4;
    u16 field_6;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(CommandRecord) == 0x1C);
struct Object_25 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_25) == 0x18);
#pragma pack(pop)
}
