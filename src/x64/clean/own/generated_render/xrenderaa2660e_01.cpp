// xrenderaa2660e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xrenderaa2660e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderaa2660e {
namespace {
// AA2660
Object_5* GUI_ResolveTextureAndAtlasUV(String* string, Object_2* object, Object_3* object2, float x4) {
    auto* characters = string->characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_F8BC60);
    auto* item = exe::TextureAtlas_FindItem(g_F8C26C, characters);
    if (!item) return callVirtual<Object_5*>(g_F8D394.get(), 25, {string, 0});
    const bool yes = 0.0f > object->field_8 - object->field_0;
    const bool yes2 = 0.0f > object->field_C - object->field_4;
    object->field_0 = item->field_14;
    object->field_4 = item->field_18;
    object->field_8 = item->field_1C;
    object->field_C = item->field_20;
    if (yes) {
        const float x_0 = object->field_0;
        object->field_0 = object->field_8;
        object->field_8 = x_0;
    }
    if (yes2) {
        const float x_4 = object->field_4;
        object->field_4 = object->field_C;
        object->field_C = x_4;
    }
    if (object2->field_0 == 0.0f && object2->field_4 == 0.0f) {
        const s32 result = callVirtual<s32>(item->field_8.get(), 15);
        float x = float(result);
        if (result < 0) x += 4.2949673e+09f;
        const s32 result2 = callVirtual<s32>(item->field_8.get(), 16);
        float x2 = float(result2);
        if (result2 < 0) x2 += 4.2949673e+09f;
        const float x3 = std::fabs(object->field_8 - object->field_0) * x / 9.6e+02f * x4;
        object2->field_0 = x3;
        const float x5 = x4 * std::fabs(object->field_C - object->field_4) * x2 / 7.2e+02f;
        object2->field_4 = x5;
    }
    hold(item->field_8.get());
    return item->field_8.get();
}

// AA2B30
Object_5* GUI_PreloadTexture(String* string) {
    Object_2 local2{};
    local2.field_0 = 0.0f;
    local2.field_4 = 0.0f;
    local2.field_8 = 1.0f;
    local2.field_C = 1.0f;
    Object_3 local{};
    return exe::GUI_ResolveTextureAndAtlasUV(string, &local2, &local, 1.0f);
}

// AA4040
void RenderMode_PrepareAndStartWorker(RenderMode* self, s32 extra, Object_7* object, s32 arg2, s32 arg3, RenderCommandQueue* renderCommandQueue) {
    exe::RenderCommandQueue_SetMode(exe::RenderCommandQueue_GetSingleton(self), 1);
    exe::GuiManager_SubmitLayerPass(extra, object->field_EC, object->field_F0->field_18);
    exe::RenderCommandQueue_SetMode(exe::RenderCommandQueue_GetSingleton(0), 2);
    exe::RenderCommandQueue_GetSingleton(renderCommandQueue);
    exe::RenderCommandQueue_StartWorker(arg2, arg3, renderCommandQueue);
}

// AB2690
void GUI_SetStateTextureAndUV(GUI* self, s32 state, Object_5* texture, Object_2* uv) {
    checked::checkIndexShift<6>(advance(self, 0xF0), u32(state));
    Object_11* object = pointer<Object_11>(self->field_F4 + (u32(state) << 6));
    auto* child_0 = object->field_0.get();
    if (child_0 != texture) {
        object->field_0.address = addressOf(texture);
        hold(texture);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    const s32 value_4 = bitsOf(uv->field_4);
    const s32 value_8 = bitsOf(uv->field_8);
    const s32 value_C = bitsOf(uv->field_C);
    object->field_C = uv->field_0;
    object->field_10 = floatOf(value_4);
    object->field_14 = floatOf(value_8);
    object->field_18 = floatOf(value_C);
    if (object->field_20 == 1.0f && object->field_28 == 0.0f) {
        const float x_10 = object->field_10;
        object->field_10 = object->field_18;
        object->field_18 = x_10;
    }
    if (object->field_1C == 1.0f && object->field_24 == 0.0f) {
        const float x_C = object->field_C;
        object->field_C = object->field_14;
        object->field_14 = x_C;
    }
    if (state == s16(self->field_EC)) callVirtual(self, 32, {state});
}

// AB44B0
void GUI_SetStateTexture(GUI* self, s32 state, String* path, Object_12* uv) {
    checked::checkIndexShift<6>(advance(self, 0xF0), u32(state));
    Object_13* object = pointer<Object_13>(self->field_F4 + (u32(state) << 6));
    auto* string = as<String>(advance(object, 4));
    string->assign(*path);
    object->field_1C = uv->field_0;
    object->field_20 = uv->field_4;
    auto* guiManager_8 = uv->guiManager_8.get();
    object->guiManager_24.address = addressOf(guiManager_8);
    object->field_28 = uv->field_C;
    if (self->field_101 == 0) {
        Object_2 local2{};
        local2.field_0 = 0.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 1.0f;
        local2.field_C = 1.0f;
        exe::GuiManager_GetOrCreate(guiManager_8);
        Object_3 local{};
        auto* result = exe::GUI_ResolveTextureAndAtlasUV(path, &local2, &local, 1.0f);
        exe::GUI_SetStateTextureAndUV(self, state, result, &local2);
        letGo(result);
    }
}

// AD57E0
s32 FoliageSystem_GetBushNormalTexture(FoliageSystem* self) {
    return self->field_A0;
}

// AD7440
void ShadowOwner_DispatchEntryPass(ShadowOwner* self) {
    auto* object = &self->field_64;
    u32 value_4 = object->field_4;
    checked::checkIteratorRange(value_4, object->field_8);
    for (;;) {
        const s32 value_8 = object->field_8;
        checked::checkIteratorRange(object->field_4, value_8);
        checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (value_4 == value_8) break;
        checked::checkIterator(addressOf(object) != 0);
        checked::checkIterator(value_4 < u32(object->field_8));
        (void)*pointer<volatile u32>(value_4);
        exe::ShadowEntry_Return();
        checked::checkIterator(value_4 < u32(object->field_8));
        value_4 += 4;
    }
    u32 value_42 = self->field_54.field_4;
    auto* object2 = &self->field_54;
    checked::checkIteratorRange(value_42, object2->field_8);
    for (;;) {
        const s32 value_82 = object2->field_8;
        checked::checkIteratorRange(object2->field_4, value_82);
        checked::checkIteratorOwner(addressOf(object2), addressOf(object2));
        if (value_42 == value_82) return;
        checked::checkIterator(addressOf(object2) != 0);
        checked::checkIterator(value_42 < u32(object2->field_8));
        (void)*pointer<volatile u32>(value_42);
        exe::ShadowEntry_Return_AE0750();
        checked::checkIterator(value_42 < u32(object2->field_8));
        value_42 += 4;
    }
}

// AD9C40
TerrainRenderBlock* TerrainRenderObject_CreateBlock_Provisional(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<TerrainRenderBlock>(allocate(56u));
    if (!allocate2) return nullptr;
    exe::TerrainRenderBlock_Construct(allocate2, arg1, arg2, arg3);
    allocate2->field_0 = kTable_TerrainRenderObject;
    return allocate2;
}

// AD9E90
void TerrainRenderObject_DestroyBase(TerrainRenderObject* self) {
    exe::TerrainRenderObject_DestroyBase(self);
}

// AD9EC0
// to polish: 4 places without a name
void TerrainRenderObject_Destroy(TerrainRenderObject* self) {
    self->field_0 = kTable_TerrainRenderObject_;
    auto* child_4 = self->field_4.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_4, 4)}) == 0) callVirtual(child_4, 0);
        self->field_4.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_8, 4)}) == 0) callVirtual(child_8, 0);
        self->field_8.address = 0;
    }
    auto* child_C = self->field_C.get();
    if (child_C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_C, 4)}) == 0) callVirtual(child_C, 0);
        self->field_C.address = 0;
    }
    exe::TerrainRenderObject_DestroyBase(self);
}

// AD9F90
TerrainRenderObject* TerrainRenderObject_ConstructSingleton_Provisional(TerrainRenderObject* self) {
    exe::TerrainRenderObject_ConstructBase(self);
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C.address = 0;
    self->field_10.address = 0;
    self->field_0 = kTable_TerrainRenderObject_;
    return self;
}

// AD9FD0
String* Terrain_GetShaderName(String* string) {
    exe::NativeString_Assign(string, kText_Terrain_mshd);
    return string;
}

// ---- functions whose arguments come in registers
void enter_AA4040(Cpu& c) { enterPrivate(c, 4, [&] { return RenderMode_PrepareAndStartWorker(incoming<RenderMode*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<Object_7*>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<RenderCommandQueue*>(c, 3)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::gui::textureOf), "auto_render", "GUI_ResolveTextureAndAtlasUV", GAME_STDCALL(GUI_ResolveTextureAndAtlasUV)},
    {EXE_ROW(fn::render::BSP_GUI_PreloadTexture), "auto_render", "GUI_PreloadTexture", GAME_STDCALL(GUI_PreloadTexture)},
    {s32(game::exe::fn::gui::addWorker), "auto_render", "RenderMode_PrepareAndStartWorker", enter_AA4040},
    {EXE_ROW(fn::render::BSP_GUI_SetStateTextureAndUV), "auto_render", "GUI_SetStateTextureAndUV", GAME_MEMBER(GUI_SetStateTextureAndUV)},
    {EXE_ROW(fn::render::BSP_GUI_SetStateTexture), "auto_render", "GUI_SetStateTexture", GAME_MEMBER(GUI_SetStateTexture)},
    {EXE_ROW(fn::render::BSP_FoliageSystem_GetBushNormalTexture), "auto_render", "FoliageSystem_GetBushNormalTexture", GAME_MEMBER(FoliageSystem_GetBushNormalTexture)},
    {EXE_ROW(fn::render::ShadowOwner_DispatchEntryPass), "auto_render", "ShadowOwner_DispatchEntryPass", GAME_MEMBER(ShadowOwner_DispatchEntryPass)},
    {EXE_ROW(fn::render::TerrainRenderObject_CreateBlock_Provisional), "auto_render", "TerrainRenderObject_CreateBlock_Provisional", GAME_STDCALL(TerrainRenderObject_CreateBlock_Provisional)},
    {EXE_ROW(fn::render::TerrainRenderObject_DestroyBase), "auto_render", "TerrainRenderObject_DestroyBase", GAME_MEMBER(TerrainRenderObject_DestroyBase)},
    {EXE_ROW(fn::render::TerrainRenderObject_Destroy), "auto_render", "TerrainRenderObject_Destroy", GAME_MEMBER(TerrainRenderObject_Destroy)},
    {EXE_ROW(fn::render::BSP_TerrainRenderObject_ConstructSingleton_Provi), "auto_render", "TerrainRenderObject_ConstructSingleton_Provisional", GAME_MEMBER(TerrainRenderObject_ConstructSingleton_Provisional)},
    {EXE_ROW(fn::render::Terrain_GetShaderName), "auto_render", "Terrain_GetShaderName", GAME_STDCALL(Terrain_GetShaderName)},
};
extern "C" const x32::Fn k3a_00AA2660 = GAME_STDCALL(GUI_ResolveTextureAndAtlasUV); extern "C" void k3_00AA2660(x32::Cpu& c) { k3a_00AA2660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA2B30 = GAME_STDCALL(GUI_PreloadTexture); extern "C" void k3_00AA2B30(x32::Cpu& c) { k3a_00AA2B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB2690 = GAME_MEMBER(GUI_SetStateTextureAndUV); extern "C" void k3_00AB2690(x32::Cpu& c) { k3a_00AB2690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB44B0 = GAME_MEMBER(GUI_SetStateTexture); extern "C" void k3_00AB44B0(x32::Cpu& c) { k3a_00AB44B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD9F90 = GAME_MEMBER(TerrainRenderObject_ConstructSingleton_Provisional); extern "C" void k3_00AD9F90(x32::Cpu& c) { k3a_00AD9F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD57E0 = GAME_MEMBER(FoliageSystem_GetBushNormalTexture); extern "C" void k3_00AD57E0(x32::Cpu& c) { k3a_00AD57E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00AA4040 = &::game::xrenderaa2660e::enter_AA4040; extern "C" void k3_00AA4040(x32::Cpu& c) { k3a_00AA4040(c); }   // K3 direct target (batch 6: adapter of this module)
