// xshared73d410f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared73d410f {
#pragma pack(push, 1)
struct Application;
struct AllocationStats;
struct SizedStoragePool;
struct VFS;
struct FileStoreFactory;
struct FileBlock;
struct InputSettings;
struct ResourceManager;
struct Object_10;
struct Object_11;
struct InputDeviceTable;
struct FoliageSystem;
struct Game;
struct FileStore;
struct Localization;
struct Object_17;
struct TextureAtlas;
struct Object_19;
struct Object_20;

struct Application {
    u8 unknown_0[0x4];
    u8 loaded;
    u8 unknown_5[0xF];
    Ref<Game> game_14;
    u8 field_18;
    u8 field_19;
    u8 field_1A;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(Application) == 0x1C);
struct AllocationStats {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AllocationStats) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct VFS {
    u8 unknown_0[0x8C];
    s32 field_8C;
    s32 field_90;
};
static_assert(sizeof(VFS) == 0x94);
struct FileStoreFactory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStoreFactory) == 0x4);
struct FileBlock {
    s32 words;
    s32 field_4;
    float field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(FileBlock) == 0x1C);
struct InputSettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputSettings) == 0x4);
struct ResourceManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ResourceManager) == 0x4);
struct Object_10 {
    u8 unknown_0[0x218];
    float field_218;
    float field_21C;
};
static_assert(sizeof(Object_10) == 0x220);
struct Object_11 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct InputDeviceTable {
    u8 unknown_0[0xD8];
    s32 field_D8;
};
static_assert(sizeof(InputDeviceTable) == 0xDC);
struct FoliageSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageSystem) == 0x4);
struct Game {
    u8 unknown_0[0x719D];
    u8 field_719D;
    u8 unknown_719E[0x2];
};
static_assert(sizeof(Game) == 0x71A0);
struct FileStore {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStore) == 0x4);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
#pragma pack(pop)
}
