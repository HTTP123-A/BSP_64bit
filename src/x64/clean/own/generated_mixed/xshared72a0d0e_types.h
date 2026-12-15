// xshared72a0d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared72a0d0e {
#pragma pack(push, 1)
struct TurningGunBase;
struct Object_2;
struct SessionMessage;
struct ShotCommandBase;
struct ObserverLink;
struct TorpedoShotCommand;
struct MpkgProviderFactory;
struct SingletonLifetime;
struct Object_9;
struct Object_10;
struct AppPointerVector;
struct Application;
struct SizedStoragePool;
struct GuiManager;
struct Object_16;
struct Game;
struct NetworkClient;
struct Object_19;
struct Object_20;
struct Singleton;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct FileStore;
struct FileStoreFactory;
struct Object_35;
struct Object_36;
struct Object_37;

struct TurningGunBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TurningGunBase) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    float entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
struct ShotCommandBase {
    s32 field_0;
};
static_assert(sizeof(ShotCommandBase) == 0x4);
struct ObserverLink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverLink) == 0x4);
struct TorpedoShotCommand {
    s32 field_0;
    u8 unknown_4[0x8];
    ObserverLink field_C;
};
static_assert(sizeof(TorpedoShotCommand) == 0x10);
struct MpkgProviderFactory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MpkgProviderFactory) == 0x4);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_9> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct AppPointerVector {
    Ref<Ref<Object_16>> field_0;
};
static_assert(sizeof(AppPointerVector) == 0x4);
struct Application {
    s32 field_0;
    u8 unknown_4[0x4];
    AppPointerVector field_8;
    u32 field_C;
    s32 field_10;
    Ref<Game> game_14;
    u8 field_18;
    u8 field_19;
    u8 field_1A;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(Application) == 0x1C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
struct NetworkClient {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkClient) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Singleton {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Singleton) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct FileStore {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStore) == 0x4);
struct FileStoreFactory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStoreFactory) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
#pragma pack(pop)
}
