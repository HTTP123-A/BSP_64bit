#pragma once
#include "../auto/auto_support.h"

namespace game::ships_mother_ship_init_all {
#pragma pack(push, 1)
struct AirOpsBlock;
struct Matrix;
struct MotherShip;
struct LuaReader;
struct Object_6;
struct Object_7;
struct Model;
struct Node;
struct Object_10;

struct AirOpsBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsBlock) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct MotherShip {
    u8 unknown_0[0xC0];
    Ref<Object_10> field_C0;
    u8 unknown_C4[0x29C];
    Ref<Object_7> field_360;
    u8 unknown_364[0x1D4];
    Ref<Object_6> field_538;
    u8 unknown_53C[0xC4C];
    AirOpsBlock field_1188;
    u8 unknown_118C[0x1C];
    s32 field_11A8;
    u8 unknown_11AC[0xD8];
    Ref<Node> node_1284;
    Matrix field_1288;
};
static_assert(sizeof(MotherShip) == 0x128C);
struct LuaReader {
    u8 unknown_0[0x14];
};
static_assert(sizeof(LuaReader) == 0x14);
struct Object_6 {
    u8 unknown_0[0x814];
    Vec3 field_814;
    float field_820;
    float field_824;
};
static_assert(sizeof(Object_6) == 0x828);
struct Object_7 {
    u8 unknown_0[0x160];
    Ref<Model> model_160;
};
static_assert(sizeof(Object_7) == 0x164);
struct Model {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Model) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
#pragma pack(pop)
}
