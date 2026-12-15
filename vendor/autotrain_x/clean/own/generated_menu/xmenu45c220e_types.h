// xmenu45c220e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu45c220e {
#pragma pack(push, 1)
struct Bad_alloc_std;
struct Exception_std;
struct EngineMovie;
struct Object_4;
struct MovieEntityTrack;
struct MovieTrack;
struct SizedStoragePool;
struct CutscenePlayer;
struct Object_10;
struct Object_11;
struct SceneTokenizer;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct CString;
struct VoiceManager;

struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct EngineMovie {
    float field_0;
    float field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x10];
    Ref<Object_4> field_68;
    Ref<Object_4> field_6C;
};
static_assert(sizeof(EngineMovie) == 0x70);
struct Object_4 {
    Ref<MovieEntityTrack> movieEntityTrack_0[1];
};
static_assert(sizeof(Object_4) == 0x4);
struct MovieEntityTrack {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x117];
    s32 field_11C;
};
static_assert(sizeof(MovieEntityTrack) == 0x120);
struct MovieTrack {
    u8 unknown_0[0x120];
    String entityName;
};
static_assert(sizeof(MovieTrack) == 0x128);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct CutscenePlayer {
    u8 unknown_0[0x58];
    String field_58;
    u8 unknown_60[0x8];
    Ref<Object_10> field_68;
    Ref<Object_10> field_6C;
    s32 field_70;
};
static_assert(sizeof(CutscenePlayer) == 0x74);
struct Object_10 {
    Ref<MovieEntityTrack> movieEntityTrack_0[1];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0xA4];
    Ref<VoiceManager> voiceManager_A4;
};
static_assert(sizeof(Object_11) == 0xA8);
struct SceneTokenizer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneTokenizer) == 0x4);
struct Object_13 {
    Ref<SceneTokenizer> sceneTokenizer_0;
    Ref<MovieTrack> movieTrack_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x4];
    String field_18;
    float field_20;
    float field_24;
    float field_28;
    String field_2C;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_15) == 0x40);
struct Object_16 {
    u8 unknown_0[0x1];
    SizedStoragePool field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_16) == 0x8);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct VoiceManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceManager) == 0x4);
#pragma pack(pop)
}
