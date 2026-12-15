// xscriptac6600e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptac6600e {
#pragma pack(push, 1)
struct GuiLayer;
struct LuaObject;
struct GuiScreen;
struct LuaObjectVector;
struct LuaStateOwner;
struct LuaReader;
struct RendererLuaOwner;
struct RendererLua;
struct LuaGlobals;
struct Object_11;
struct SizedStoragePool;
struct Node;

struct GuiLayer {
    u32 table;
    u8 unknown_4[0x1C];
    float size;
    float opacity;
    u8 unknown_28[0x24];
    Ref<Node> sceneNode;
    u8 unknown_50[0x9C];
    s32 sceneRoot;
    s32 cameraStore;
    u8 unknown_F4[0x1];
    u8 sharesCamera;
    u8 unknown_F6[0x2];
    float field_F8;
    s32 priority;
    String name;
    s32 field_108;
    float nearPlane;
    float farPlane;
    float field_114;
    s32 currentPriority;
    float renderOrder;
    u8 field_120;
    u8 field_121;
    u8 unknown_122[0x2];
};
static_assert(sizeof(GuiLayer) == 0x124);
struct LuaObject {
    s32 words;
    s32 kind;
    String index;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct GuiScreen {
    Ref<String> field_0;
};
static_assert(sizeof(GuiScreen) == 0x4);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaReader {
    u32 table;
    LuaObjectVector field_4;
    u8 unknown_8[0xC];
    Ref<GuiLayer> guiLayer_14;
    LuaStateOwner field_18;
};
static_assert(sizeof(LuaReader) == 0x1C);
struct RendererLuaOwner {
    s32 field_0;
    LuaStateOwner field_4;
};
static_assert(sizeof(RendererLuaOwner) == 0x8);
struct RendererLua {
    u8 unknown_0[0x4];
    LuaStateOwner field_4;
};
static_assert(sizeof(RendererLua) == 0x8);
struct LuaGlobals {
    u8 unknown_0[0x4];
    LuaStateOwner field_4;
};
static_assert(sizeof(LuaGlobals) == 0x8);
struct Object_11 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
#pragma pack(pop)
}
