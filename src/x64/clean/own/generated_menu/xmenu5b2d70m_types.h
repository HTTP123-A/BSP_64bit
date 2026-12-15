// xmenu5b2d70m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5b2d70m {
#pragma pack(push, 1)
struct CallbackOwner;
struct Out_of_range_std;
struct HudMapScreen;
struct Transform;
struct Object_6;
struct Object_7;
struct MeshObject;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct SceneNode;
struct OwnedObjectList;
struct Object_30;
struct VoiceSlot;
struct VoiceOwner;
struct Object_32;
struct Object_33;
struct Object_34;
struct Observer;
struct Node;
struct Object_37;
struct SzurkeNyil;
struct Object_39;

struct CallbackOwner {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Observer> observer_14;
};
static_assert(sizeof(CallbackOwner) == 0x18);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<char> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct HudMapScreen {
    u8 unknown_0[0x64];
    CallbackOwner unitObserver;
    u8 unknown_7C[0x10];
    Ref<Object_6> field_8C;
    u8 unknown_90[0x420];
    s32 field_4B0;
    u8 unknown_4B4[0x4];
    Ref<Ref<Ref<SceneNode>>> field_4B8;
    s32 field_4BC;
    u8 unknown_4C0[0x4];
    u32 field_4C4;
    u8 unknown_4C8[0x4];
    Ref<Ref<SceneNode>> field_4CC;
    s32 field_4D0;
    u8 unknown_4D4[0x4];
    s32 field_4D8;
    u8 unknown_4DC[0x4];
    Ref<Ref<SceneNode>> field_4E0;
    s32 field_4E4;
    u8 unknown_4E8[0x4];
    s32 field_4EC;
    u8 unknown_4F0[0x4];
    Out_of_range_std field_4F4;
    u8 unknown_500[0x3C];
    s32 selectedUnit;
    float selectedValue;
    u8 unknown_544[0x54];
    u8 field_598;
    u8 unknown_599[0x13];
    float field_5AC;
    u8 unknown_5B0[0x50];
    Out_of_range_std field_600;
};
static_assert(sizeof(HudMapScreen) == 0x60C);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x3];
};
static_assert(sizeof(Transform) == 0x60);
struct Object_6 {
    u8 unknown_0[0x4C];
    Ref<Node> node_4C;
};
static_assert(sizeof(Object_6) == 0x50);
struct Object_7 {
    u8 unknown_0[0x34];
    float field_34;
};
static_assert(sizeof(Object_7) == 0x38);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_9 {
    u8 unknown_0[0x18CC];
    Ref<Object_37> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0xDC];
    Ref<Object_10> field_19CC;
    u8 unknown_19D0[0x7D4];
    Ref<SzurkeNyil> szurkeNyil_21A4[1];
};
static_assert(sizeof(Object_9) == 0x21A8);
struct Object_10 {
    u8 unknown_0[0x16C];
    Ref<Object_11> field_16C;
};
static_assert(sizeof(Object_10) == 0x170);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x63];
    s32 field_C4;
    u8 unknown_C8[0x308];
    Ref<Object_18> field_3D0;
    u8 unknown_3D4[0x164];
    Ref<Object_17> field_538;
};
static_assert(sizeof(Object_12) == 0x53C);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<Object_16> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x438];
    s32 items_438[1];
};
static_assert(sizeof(Object_14) == 0x43C);
struct Object_15 {
    u8 unknown_0[0x54];
    Ref<Object_14> field_54;
};
static_assert(sizeof(Object_15) == 0x58);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x17C];
    s32 field_17C;
    u8 unknown_180[0x688];
    u8 field_808;
    u8 unknown_809[0x3];
};
static_assert(sizeof(Object_17) == 0x80C);
struct Object_18 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 unknown_5D[0x3];
};
static_assert(sizeof(Object_18) == 0x60);
struct Object_19 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_22) == 0x64);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    Ref<Object_24> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    Ref<Object_26> field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct OwnedObjectList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OwnedObjectList) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_34> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct VoiceSlot {
    u8 unknown_0[0x18];
    CallbackOwner field_18;
};
static_assert(sizeof(VoiceSlot) == 0x30);
struct VoiceOwner {
    u8 unknown_0[0x8];
    u8 items_8[72];
    u8 unknown_50[0x4];
    OwnedObjectList field_54;
    Ref<Object_32> field_58;
    u8 unknown_5C[0x8];
    Object_30 field_64;
};
static_assert(sizeof(VoiceOwner) == 0x70);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
    Ref<Object_33> field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_33) == 0x1C);
struct Object_34 {
    Ref<Object_34> field_0;
    Ref<Object_34> field_4;
    Ref<VoiceSlot> voiceSlot_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_37 {
    u8 unknown_0[0x30];
    Ref<Object_39> field_30;
};
static_assert(sizeof(Object_37) == 0x34);
struct SzurkeNyil {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SzurkeNyil) == 0x4);
struct Object_39 {
    u8 unknown_0[0xDDC];
    Ref<Object_20> field_DDC;
    u8 unknown_DE0[0x8];
    Ref<Object_23> field_DE8;
    u8 unknown_DEC[0x8];
    Ref<Object_25> field_DF4;
    u8 unknown_DF8[0x14];
    Ref<Object_13> field_E0C;
};
static_assert(sizeof(Object_39) == 0xE10);
#pragma pack(pop)
}
