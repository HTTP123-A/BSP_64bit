#pragma once
#include "../auto/auto_support.h"

namespace game::h503510 {
#pragma pack(push, 1)
struct FrontEndPreview;
struct Matrix;
struct Point4;
struct ScreenSize;
struct HdrParams;
struct Game;
struct PointHolder;
struct Transform;
struct Object_9;
struct Object_10;
struct Camera;
struct Node;
struct Screen;
struct Viewport;
struct Environment;
struct Object_20;
struct Object_21;
struct ShadowMap;
struct Scene;
struct Light;
struct SceneRenderer;

struct ScreenSize {
    s32 width;
    s32 height;
};
static_assert(sizeof(ScreenSize) == 0x8);
struct FrontEndPreview {
    u8 unknown_0[0xC];
    Ref<Scene> scene_C;
    Ref<Camera> camera_10;
    u8 unknown_14[0x68];
    float distance;
    u8 unknown_80[0x10];
    s32 field_90;
    u8 unknown_94[0x394];
    Ref<Ref<Node>> rotors;
    s32 rotorsEnd;
    u8 unknown_430[0x88];
    Ref<Environment> environment_4B8;
    u8 unknown_4BC[0x10];
    u8 raised;
    u8 unknown_4CD[0xF];
    Ref<Object_9> field_4DC;
    u8 unknown_4E0[0x94];
    Ref<PointHolder> firstPoint;
    Ref<PointHolder> secondPoint;
};
static_assert(sizeof(FrontEndPreview) == 0x57C);
struct Matrix {
    float m[16];
};
static_assert(sizeof(Matrix) == 0x40);
struct Point4 {
    float x, y, z, w;
};
static_assert(sizeof(Point4) == 0x10);
struct HdrParams {
    float values[9];
    u8 flag_24;
    u8 unknown_25[0x3];
    float field_28;
};
static_assert(sizeof(HdrParams) == 0x2C);
struct Game {
    u8 unknown_0[0x64C];
    float seconds;
};
static_assert(sizeof(Game) == 0x650);
struct PointHolder {
    u8 unknown_0[0x4C];
    Ref<Transform> transform_4C;
};
static_assert(sizeof(PointHolder) == 0x50);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    Vec3 place;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_9 {
    u8 unknown_0[0xF0];
    Ref<Object_10> field_F0;
};
static_assert(sizeof(Object_9) == 0xF4);
struct Object_10 {
    u8 unknown_0[0x18];
    Ref<Camera> camera_18;
};
static_assert(sizeof(Object_10) == 0x1C);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Node {
    u32 vtable;
};
static_assert(sizeof(Node) == 0x4);
struct Screen {
    u8 unknown_0[0x10];
    s32 aspectRatio;
    u8 unknown_14[0x10];
    ScreenSize size;
};
static_assert(sizeof(Screen) == 0x2C);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
struct Environment {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Environment) == 0x4);
struct Object_20 {
    u8 unknown_0[0x1C];
    Ref<Ref<Object_21>> field_1C;
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_21 {
    u8 unknown_0[0x8];
    Ref<Light> light_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct ShadowMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowMap) == 0x4);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct Light {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Light) == 0x4);
struct SceneRenderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRenderer) == 0x4);
#pragma pack(pop)
}
