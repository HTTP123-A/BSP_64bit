#pragma once
#include "../auto/auto_support.h"

namespace game::h4da780 {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct ParentList;
struct Session;
struct Object_8;
struct Game;
struct Object_10;
struct EngineMovie;
struct AvoidZoneManager;
struct InputManager;
struct Object_14;
struct GuiManager;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct MissionEntity;
struct Node;
struct SceneDatabase;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct LuaMachine;
struct Object_28;
struct Object_29;
struct ResourceManager;
struct MainMenuCommandOwner;
struct Object_32;
struct Dyn;
struct GameDynamicsList;
struct StreamedDialogManager;
struct InputDeviceTable;
struct Object_37;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 field_0;
    u8 unknown_1[0x2];
    u16 field_3;
    u8 unknown_5[0x6];
    u8 field_B;
    u8 unknown_C[0x2];
    u8 field_E;
    u8 unknown_F[0xF4];
    s32 field_103;
    u8 unknown_107[0x11];
    u32 field_118;
};
static_assert(sizeof(Object_4) == 0x11C);
struct Object_5 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct ParentList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ParentList) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Game {
    u8 unknown_0[0x18];
    Ref<Dyn> dyn_18;
    u8 unknown_1C[0x14];
    Ref<GameDynamicsList> dynamics;
    u8 unknown_34[0x4];
    Ref<EngineMovie> engineMovie_38;
    u8 unknown_3C[0x574];
    Object_2 field_5B0;
    Object_3 field_5BC;
    u8 unknown_5C8[0xC];
    s32 state;
    u8 unknown_5D8[0x17D];
    Object_4 field_755;
    u8 unknown_871[0x107F];
    Object_5 chosenClasses;
    u8 unknown_18F8[0x6C];
    ParentList field_1964;
    u8 unknown_1968[0x8];
    ParentList field_1970;
    u8 unknown_1974[0x8];
    ParentList field_197C;
    u8 unknown_1980[0x8];
    ParentList field_1988;
    u8 unknown_198C[0x8];
    ParentList field_1994;
    u8 unknown_1998[0x8];
    ParentList field_19A0;
    u8 unknown_19A4[0x8];
    ParentList field_19AC;
    u8 unknown_19B0[0x8];
    ParentList allUnits;
    u8 unknown_19BC[0x18];
    Ref<Object_16> field_19D4;
    u8 unknown_19D8[0x4];
    Ref<Object_17> field_19DC;
    Ref<Object_18> field_19E0;
    u8 unknown_19E4[0x18];
    Ref<Node> camera;
    u8 unknown_1A00[0x8];
    Ref<Object_26> scriptHost;
    u8 unknown_1A0C[0x4C8];
    Ref<MissionEntity> missionEntity_1ED4;
    u8 unknown_1ED8[0x18];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x90];
    Ref<Object_24> field_2078;
    Ref<Object_25> field_207C;
    u8 unknown_2080[0x510C];
    Object_8 field_718C;
};
static_assert(sizeof(Game) == 0x7198);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
};
static_assert(sizeof(Object_10) == 0x80);
struct EngineMovie {
    u8 unknown_0[0x60];
    s32 field_60;
};
static_assert(sizeof(EngineMovie) == 0x64);
struct AvoidZoneManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneManager) == 0x4);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct SceneDatabase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneDatabase) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_24) == 0xA0);
struct Object_25 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_25) == 0xA0);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_28 {
    Ref<Object_28> field_0;
    Ref<Object_28> field_4;
    Ref<Object_28> field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_29 {
    Ref<Object_29> field_0;
    Ref<Object_29> field_4;
    Ref<Object_29> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_29) == 0x1C);
struct ResourceManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ResourceManager) == 0x4);
struct MainMenuCommandOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandOwner) == 0x4);
struct Object_32 {
    u8 unknown_0[0x8];
    Ref<Object_32> field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Dyn) == 0x4);
struct GameDynamicsList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameDynamicsList) == 0x4);
struct StreamedDialogManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamedDialogManager) == 0x4);
struct InputDeviceTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputDeviceTable) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
#pragma pack(pop)
}
