// xscene7fd1c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7fd1c0e {
#pragma pack(push, 1)
struct Out_of_range_std;
struct Object_2;
struct MissionScorePair;
struct Object_3;
struct CharacterString;
struct Logic_error_std;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct PathComponent;
struct EntityPath;
struct Object_14;
struct Object_15;
struct TrafficRecord;
struct Object_16;
struct WeaponDirectorBase;
struct Object_18;
struct WeaponDirector;
struct Object_20;
struct EntityOrder;
struct EntityOrderMessage;
struct CommandTarget;
struct Entity;
struct RainEmitter;
struct WorldAtmosphere;
struct Node;
struct Object_29;
struct Object_28;
struct Color;
struct Object_31;
struct Camera;
struct CloudManager;
struct BSP;
struct Atmosphere;
struct SystemFogOwner;

struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_2 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct MissionScorePair {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScorePair) == 0x4);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    MissionScorePair field_C;
    u8 unknown_10[0x28C];
    u8 field_29C;
    u8 field_29D;
    u8 unknown_29E[0x2];
};
static_assert(sizeof(Object_3) == 0x2A0);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_7 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<Object_10> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct PathComponent {
    s32 vtable00;
};
static_assert(sizeof(PathComponent) == 0x4);
struct EntityPath {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    PathComponent field_170;
};
static_assert(sizeof(EntityPath) == 0x174);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct TrafficRecord {
    s32 unit;
    s32 timer108;
    s32 dir10c;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    s32 heading118;
    float distance11c;
    float weight120;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    Object_14 field_34;
    u8 unknown_3C[0x4];
    Object_15 field_40;
};
static_assert(sizeof(TrafficRecord) == 0x48);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    Object_14 field_34;
    u8 unknown_3C[0x4];
    Object_15 field_40;
};
static_assert(sizeof(Object_16) == 0x48);
struct WeaponDirectorBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirectorBase) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct EntityOrder {
    u8 unknown_0[0x7A0];
    Ref<WeaponDirector> weaponDirector_7A0;
};
static_assert(sizeof(EntityOrder) == 0x7A4);
struct EntityOrderMessage {
    u8 unknown_0[0x24];
    u16 targetObject;
    u16 field_26;
    s32 position;
    float field_2C;
    float field_30;
    float trailing;
    float field_38;
};
static_assert(sizeof(EntityOrderMessage) == 0x3C);
struct CommandTarget {
    u16 isUnit;
    u16 unitId;
    s32 unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x10FC];
    float field_1200;
    float field_1204;
};
static_assert(sizeof(Entity) == 0x1208);
struct RainEmitter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RainEmitter) == 0x4);
struct WorldAtmosphere {
    u8 unknown_0[0x4];
    RainEmitter field_4;
    u8 unknown_8[0x4];
    float field_C;
    u8 unknown_10[0x8];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x8];
    s32 field_34;
    Ref<Node> node_38;
};
static_assert(sizeof(WorldAtmosphere) == 0x3C);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_29 {
    u8 unknown_0[0x10];
    u32 field_10;
};
static_assert(sizeof(Object_29) == 0x14);
struct Object_28 {
    u8 unknown_0[0x60];
    u8 field_60;
    u8 unknown_61[0x3];
    s32 field_64;
    float field_68;
    float field_6C;
    float field_70;
    s32 field_74;
    float field_78;
    float field_7C;
    u32 field_80;
    u8 unknown_84[0xC];
    Object_29 field_90;
    u8 unknown_A4[0x2C];
    s32 field_D0;
    s32 field_D4;
    s32 field_D8;
    s32 field_DC;
    s32 field_E0;
    u8 unknown_E4[0x178];
    u8 field_25C;
    u8 unknown_25D[0x3];
};
static_assert(sizeof(Object_28) == 0x260);
struct Color {
    Ref<Object_28> field_0;
};
static_assert(sizeof(Color) == 0x4);
struct Object_31 {
    u8 unknown_0[0x19E8];
    Ref<Atmosphere> atmosphere_19E8;
    u8 unknown_19EC[0x10];
    Ref<Camera> camera_19FC;
};
static_assert(sizeof(Object_31) == 0x1A00);
struct Camera {
    u8 unknown_0[0x184];
    Ref<SystemFogOwner> systemFogOwner_184;
};
static_assert(sizeof(Camera) == 0x188);
struct CloudManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudManager) == 0x4);
struct BSP {
    s32 model;
    s32 order;
    s32 field_8;
    s32 particles;
    s32 capacity;
};
static_assert(sizeof(BSP) == 0x14);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct SystemFogOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SystemFogOwner) == 0x4);
#pragma pack(pop)
}
