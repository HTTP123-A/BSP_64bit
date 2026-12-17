#pragma once
#include "../auto/auto_support.h"

namespace game::menu_gui_line_create_geometry {
#pragma pack(push, 1)
struct GuiLine;
struct GeneratedModel;
struct MeshObject;
struct Geometry;
struct Object_6;
struct Object_7;
struct Object_8;
struct DrawSection;
struct Material;
struct Object_11;
struct Object_12;

struct GuiLine {
    u8 unknown_0[0x4C];
    Ref<GeneratedModel> sceneNode;
};
static_assert(sizeof(GuiLine) == 0x50);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    s32 threshold;
    u8 unknown_10[0x4];
    s32 actualFileTypeIds0109db58;
};
static_assert(sizeof(DrawSection) == 0x18);
struct Material {
    u8 unknown_0[0x4];
    s32 references;
};
static_assert(sizeof(Material) == 0x8);
struct Object_11 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
