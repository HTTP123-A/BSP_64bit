// xrender44bcb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xrender44bcb0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrender44bcb0e {
namespace {
// 44BCB0
void NativeString_ConstructCopy(String* self, String* string) {
    if (self) {
        self->length = 0;
        self->characters.address = 0;
        self->assign(*string);
    }
}

// 475A20
void cloud_mark_dirty(CloudEntity* self) {
    self->field_1A8 = 1;
}

// 4B6800
LightingConfiguration* LightingConfiguration_ConstructDefault(LightingConfiguration* self) {
    self->ambientF48 = 0x3f000000;
    self->ambientMode3F58 = 0x3f000000;
    self->ambientCubeF68 = 0x3f000000;
    self->baseDiffuseFc8 = 0x3f800000;
    self->diffuseMode3Fd8 = 0x3f000000;
    self->baseSpecularFe8 = 0x3f000000;
    self->diffuseScaleFfc = 0x3f000000;
    self->specularScale1000 = 0x3f800000;
    self->field_80 = 0x3f800000;
    self->field_84 = 0x3f800000;
    self->field_88 = 0x3f800000;
    self->field_8C = 0x3f800000;
    self->field_90 = 0x3f800000;
    self->field_94 = 0x3f800000;
    self->field_98 = 0x3f800000;
    self->field_9C = 0x3f800000;
    self->field_A0 = 0x3f800000;
    self->field_A4 = 0x3f800000;
    self->field_A8 = 0x3f800000;
    self->field_AC = 0x3f800000;
    self->field_BC = 0.6108653f;
    self->field_C0 = 0.6108653f;
    self->field_B4 = 1.0f;
    return self;
}

// 4B9FF0
RenderAliasIterator* RenderAliasIterator_Next(RenderAliasIterator* self) {
    checked::checkIteratorNode(at<u32>(self, 0), self->field_4.address);
    self->field_4.address = self->field_4->field_0.address;
    return self;
}

// 4BACD0
void Lighting_ApplyConfiguration(Lighting* self, Light* directional, Object_8* configuration) {
    if (configuration) {
        Lighting lighting{};
        Object_9 local{};
        if (g_F88A0C == 0) {
            const s32 value_F4C = bitsOf(configuration->field_F4C);
            const s32 value_F50 = bitsOf(configuration->field_F50);
            local.field_0 = bitsOf(configuration->field_F48);
            const s32 value_F54 = bitsOf(configuration->field_F54);
            local.field_4 = value_F4C;
            local.field_8 = value_F50;
            local.field_C = value_F54;
        }
        else {
            const float x_F54 = configuration->field_F54;
            lighting.field_0 = configuration->field_F48 * x_F54;
            const float x_F4C = configuration->field_F4C;
            local.field_0 = bitsOf(lighting.field_0);
            lighting.field_4 = x_F4C * x_F54;
            const float x_F50 = configuration->field_F50;
            local.field_4 = bitsOf(lighting.field_4);
            lighting.field_8 = x_F50 * x_F54;
            local.field_8 = bitsOf(lighting.field_8);
            lighting.field_C = x_F54 * x_F54;
            local.field_C = bitsOf(lighting.field_C);
        }
        local.field_C = bitsOf(1.0f);
        exe::AmbientLight_SetAmbient(self, &local);
        exe::AmbientLight_SetMode3Ambient(self, &configuration->field_F58);
        auto* object = &configuration->field_F70;
        s32 value = 0;
        do {
            const float x_4 = object->field_4;
            lighting.field_0 = at<float>(object, -8) * x_4;
            const float x = at<float>(object, -4);
            local.field_0 = bitsOf(lighting.field_0);
            lighting.field_4 = x * x_4;
            const float x_0 = object->field_0;
            local.field_4 = bitsOf(lighting.field_4);
            lighting.field_8 = x_0 * x_4;
            local.field_8 = bitsOf(lighting.field_8);
            lighting.field_C = x_4 * object->field_4;
            local.field_C = bitsOf(lighting.field_C);
            local.field_C = bitsOf(1.0f);
            exe::AmbientLight_SetCubeFace(self, &local, value);
            ++value;
            object = advance(object, 16);
        } while (value < 6);
        exe::Light_SetBaseDiffuse(directional, &configuration->field_FC8);
        directional->field_1B4 = configuration->field_FD8;
        directional->field_1B8 = configuration->field_FDC;
        directional->field_1BC = configuration->field_FE0;
        directional->field_1C0 = configuration->field_FE4;
        auto* directionFromAngles = exe::Lighting_DirectionFromAngles(&lighting, configuration->field_1008, configuration->field_1004);
        directional->field_1E0 = directionFromAngles->x;
        directional->field_1E4 = directionFromAngles->y;
        directional->field_1E8 = directionFromAngles->z;
        directional->field_1C4 = configuration->field_FE8;
        directional->field_1C8 = configuration->field_FEC;
        directional->field_1CC = configuration->field_FF0;
        directional->field_1D0 = configuration->field_FF4;
        exe::Light_SetDiffuseScale(directional, configuration->field_FFC);
        exe::Light_SetSpecularScale(directional, configuration->field_1000);
        return;
    }
    s32 value2 = 0;
    do {
        if (!(g_E18B18 & 1)) {
            global<u32>(game::exe::var::data::data_E18B18) |= 1;
            g_E18B08.field_0 = bitsOf(0.5f);
            g_E18B08.field_4 = bitsOf(0.5f);
            g_E18B08.field_8 = bitsOf(0.5f);
            g_E18B08.field_C = bitsOf(1.0f);
        }
        exe::AmbientLight_SetCubeFace(self, &g_E18B08, value2);
        ++value2;
    } while (value2 < 6);
    if (!(g_E18B18 & 1)) {
        global<u32>(game::exe::var::data::data_E18B18) |= 1;
        g_E18B08.field_0 = bitsOf(0.5f);
        g_E18B08.field_4 = bitsOf(0.5f);
        g_E18B08.field_8 = bitsOf(0.5f);
        g_E18B08.field_C = bitsOf(1.0f);
    }
    exe::AmbientLight_SetAmbient(self, &g_E18B08);
    if (!(g_E18B18 & 1)) {
        global<u32>(game::exe::var::data::data_E18B18) |= 1;
        g_E18B08.field_0 = bitsOf(0.5f);
        g_E18B08.field_4 = bitsOf(0.5f);
        g_E18B08.field_8 = bitsOf(0.5f);
        g_E18B08.field_C = bitsOf(1.0f);
    }
    exe::AmbientLight_SetMode3Ambient(self, &g_E18B08);
    if (!(g_E18B18 & 1)) {
        global<u32>(game::exe::var::data::data_E18B18) |= 1;
        g_E18B08.field_0 = bitsOf(0.5f);
        g_E18B08.field_4 = bitsOf(0.5f);
        g_E18B08.field_8 = bitsOf(0.5f);
        g_E18B08.field_C = bitsOf(1.0f);
    }
    const s32 value3 = g_E18B04 & 1;
    directional->field_1B4 = g_E18B08.field_0;
    directional->field_1B8 = g_E18B08.field_4;
    directional->field_1BC = g_E18B08.field_8;
    directional->field_1C0 = g_E18B08.field_C;
    if (value3 == 0) {
        global<u32>(game::exe::var::data::data_E18B04) |= 1;
        g_E18AF4 = 1.0f;
        g_E18AF8 = 1.0f;
        g_E18AFC = 1.0f;
        g_E18B00 = 1.0f;
    }
    exe::Light_SetBaseDiffuse(directional, game::exe::var::data::data_E18AF4);
    const s32 value4 = g_E18AF0 & 1;
    directional->field_1E0 = g_F8758C;
    directional->field_1E4 = g_F87590;
    directional->field_1E8 = g_F87594;
    if (value4 == 0) {
        global<u32>(game::exe::var::data::data_E18AF0) |= 1;
        g_E18AE0 = 0.0f;
        g_E18AE4 = 0.0f;
        g_E18AE8 = 0.0f;
        g_E18AEC = 1.0f;
    }
    directional->field_1C4 = global<s32>(game::exe::var::data::data_E18AE0);
    directional->field_1C8 = global<s32>(game::exe::var::data::data_E18AE4);
    directional->field_1CC = global<s32>(game::exe::var::data::data_E18AE8);
    directional->field_1D0 = global<s32>(game::exe::var::data::data_E18AEC);
}

// 4C6C30
bool Game_TryBeginRenderFrame(Game* self) {
    if (self->field_34 == 0) {
        if (exe::RenderCommandQueue_GetRetentionControl(exe::RenderCommandQueue_GetSingleton(self)) != 0) return false;
        callVirtual(g_F8D394.get(), 3);
        self->field_34 = 1;
    }
    return true;
}

// 4C9EC0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_4C9EC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::ensureDefaultLighting;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word68 = ebx;
    word6C = ebp;
    word70 = esi;
    esi = ecx;
    ebx = 0;
    word64 = ebx;
    ecx = memory<u32>(esi + 0x19EC);
    word74 = edi;
    enter(c, entry - 0x74, game::exe::fn::render::BSP_Scene_GetLightingOwner, game::exe::fn::scene::ensureDefaultLighting + 0x2F);  // Scene_GetLightingOwner
    ebp = eax;
    if (ebp != 0) goto at4C9F92;
    word78 = 0x3Cu;
    enter(c, entry - 0x78, game::exe::fn::crt::newMemory, game::exe::fn::scene::ensureDefaultLighting + 0x40);  // operator_new_00bf681b
    edi = eax;
    word60 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at4C9F3D;
    word78 = game::exe::var::text::AllLights;  // "AllLights"
    ecx = entry - 0x5C;
    enter(c, entry - 0x78, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::scene::ensureDefaultLighting + 0x5F);  // NativeString_Assign
    eax = entry - 0x5C;
    ebx = 1;
    word78 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(1);
    word64 = ebx;
    enter(c, entry - 0x78, game::exe::fn::files::BSP_SceneResource_Construct, game::exe::fn::scene::ensureDefaultLighting + 0x79);  // SceneResource_Construct
    edi = eax;
    goto at4C9F3F;
at4C9F3D:
    edi = 0;
at4C9F3F:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    ebp = edi;
    word4 = 0xFFFFFFFFu;
    if (zero) goto at4C9F70;
    ecx = word58;
    ebx &= 0xFFFFFFFEu;
    if (ecx == 0) goto at4C9F70;
    eax = word5C;
    word78 = 1;
    eax += 1;
    word7C = eax;
    word80 = ecx;
    enter(c, entry - 0x80, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::scene::ensureDefaultLighting + 0xA9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x80, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::scene::ensureDefaultLighting + 0xB0);  // SizedStoragePool_ReturnBlock
at4C9F70:
    ecx = memory<u32>(esi + 0x19EC);
    word78 = edi;
    enter(c, entry - 0x78, game::exe::fn::files::BSP_Scene_SetSceneResource, game::exe::fn::scene::ensureDefaultLighting + 0xBC);  // Scene_SetSceneResource
    ecx = edi + 4;
    word78 = ecx;
    enter(c, entry - 0x78, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::scene::ensureDefaultLighting + 0xC6);
    if (eax != 0) goto at4C9F92;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x74, eax, game::exe::fn::scene::ensureDefaultLighting + 0xD2);
at4C9F92:
    if (memory<u32>(esi + 0x19F4) != 0) goto at4C9FD1;
    word78 = 0x98u;
    enter(c, entry - 0x78, game::exe::fn::crt::newMemory, game::exe::fn::scene::ensureDefaultLighting + 0xE5);  // operator_new_00bf681b
    word60 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 3;
    if (zero) goto at4C9FC1;
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::render::BSP_AmbientLight_Construct, game::exe::fn::scene::ensureDefaultLighting + 0xFF);  // AmbientLight_Construct
    goto at4C9FC3;
at4C9FC1:
    eax = 0;
at4C9FC3:
    word4 = 0xFFFFFFFFu;
    memory<u32>(esi + 0x19F4) = eax;
at4C9FD1:
    ecx = memory<u32>(esi + 0x19F4);
    word78 = ecx;
    ecx = ebp;
    enter(c, entry - 0x78, game::exe::fn::render::BSP_SceneResource_SetAmbientLight, game::exe::fn::scene::ensureDefaultLighting + 0x11F);  // SceneResource_SetAmbientLight
    if (memory<u32>(esi + 0x19F8) != 0) goto at4CA060;
    ecx = 0x1ECu;
    enter(c, entry - 0x74, game::exe::fn::render::BSP_DirectionalLightPool_AllocateStaticSlot, game::exe::fn::scene::ensureDefaultLighting + 0x132);  // DirectionalLightPool_AllocateStaticSlot
    edi = eax;
    word60 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 4;
    if (zero) goto at4CA02C;
    word78 = game::exe::var::text::TestDirectionalLight;  // "TestDirectionalLight"
    ecx = entry - 0x54;
    enter(c, entry - 0x78, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::scene::ensureDefaultLighting + 0x152);  // NativeString_Assign
    edx = entry - 0x54;
    ebx |= 2;
    word78 = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(5);
    word64 = ebx;
    enter(c, entry - 0x78, game::exe::fn::render::BSP_DirectionalLight_Construct, game::exe::fn::scene::ensureDefaultLighting + 0x16A);  // DirectionalLight_Construct
    goto at4CA02E;
at4CA02C:
    eax = 0;
at4CA02E:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    memory<u32>(esi + 0x19F8) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto at4CA060;
    ecx = word50;
    if (ecx == 0) goto at4CA060;
    eax = word54;
    word78 = 1;
    eax += 1;
    word7C = eax;
    word80 = ecx;
    enter(c, entry - 0x80, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::scene::ensureDefaultLighting + 0x199);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x80, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::scene::ensureDefaultLighting + 0x1A0);  // SizedStoragePool_ReturnBlock
at4CA060:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x19F8);
    word4C = x1.u[0];
    word48 = x0.u[0];
    word44 = x0.u[0];
    word40 = x0.u[0];
    word3C = x0.u[0];
    word38 = x1.u[0];
    word34 = x0.u[0];
    word30 = x0.u[0];
    word2C = x0.u[0];
    word28 = x0.u[0];
    word24 = x1.u[0];
    word20 = x0.u[0];
    word1C = x0.u[0];
    word18 = x0.u[0];
    word14 = x0.u[0];
    word10 = x1.u[0];
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x38);
    edx = entry - 0x4C;
    word78 = edx;
    enter(c, entry - 0x78, eax, game::exe::fn::scene::ensureDefaultLighting + 0x21D);
    ecx = memory<u32>(esi + 0x5FC);
    edx = memory<u32>(esi + 0x19F8);
    word78 = ecx;
    ecx = memory<u32>(esi + 0x19F4);
    enter(c, entry - 0x78, game::exe::fn::render::BSP_Lighting_ApplyConfiguration, game::exe::fn::scene::ensureDefaultLighting + 0x235);  // Lighting_ApplyConfiguration
    ecx = memory<u32>(esi + 0x19F8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    word78 = 1;
    word7C = ebp;
    enter(c, entry - 0x7C, eax, game::exe::fn::scene::ensureDefaultLighting + 0x245);
    ecx = wordC;
    edi = word74;
    esi = word70;
    ebp = word6C;
    ebx = word68;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 4CA1F0
void Game_FinishRenderFrame(Game* self, s32 extra) {
    const s32 global_109DB34 = g_109DB34;
    auto* instance = exe::Profiler_GetInstance(self);
    instance->field_24.get()[global_109DB34] = -1;
    exe::Profiler_BeginCounter(exe::Profiler_GetInstance(-1), global_109DB34);
    if (self->field_34 == 2) {
        const s32 retentionControl = exe::RenderCommandQueue_GetRetentionControl(exe::RenderCommandQueue_GetSingleton(0));
        if (retentionControl == 0) {
            if (g_E188AD == u8(retentionControl)) {
                callVirtual(g_F8D394.get(), 5);
            }
            else {
                auto* object_20 = g_F8D394.get();
                struct { Screenshot part; u8 rest[4]; } screenshot_{};
                Screenshot& screenshot = screenshot_.part;
                callVirtual(object_20, 4, {exe::Screenshot_NextFramePath(&screenshot, extra)});
                as<String>(&screenshot)->destroy();
            }
            self->field_34 = 0;
        }
    }
    exe::Profiler_EndCounter(exe::Profiler_GetInstance(0), global_109DB34);
}

// 4CA440
// to polish: block left with break
void Game_Render(Game* self) {
    if (self->field_34 != 1) return;
    self->field_34 = 2;
    callVirtual(g_F88C20.get(), 3, {self->frameSeconds});
    callVirtual(g_F88C20.get(), 1);
    if (!(g_E18B3C & 1)) {
        global<u32>(game::exe::var::data::data_E18B3C) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_GGame_Render);
        auto* characters = string.characters.get();
        g_E18B38 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    do {
        if (self->sessionMode != 1 || self->field_2058 == 0 || self->state != 13) {
            auto* object_21 = g_E198C4.get();
            if (object_21 && self->field_7184 == 0) {
                const s32 global_E08310 = g_E08310;
                if (global_E08310 == 1) {
                    auto* light_19F8 = self->light_19F8.get();
                    if (light_19F8 && exe::Light_GetShadowMapOwner(light_19F8)) {
                        const s32 camera = self->camera;
                        if (camera != 0 && self->field_7184 == 0) {
                            exe::ShadowMap_UpdateViewFromCamera(exe::Light_GetShadowMapOwner(self->light_19F8), camera);
                        }
                    }
                    auto* singleton2 = exe::FrameJobPool_GetSingleton(0);
                    callVirtual(&singleton2->field_4, 1, {exe::RenderWorldViewJob_GetSingleton(0), 0});
                    auto* singleton3 = exe::FrameJobPool_GetSingleton(0);
                    callVirtual(&singleton3->field_4, 1, {exe::RenderCameraUpdateJob_GetSingleton(0), 0});
                    auto* singleton4 = exe::FrameJobPool_GetSingleton(0);
                    call(u32(singleton4->field_4->field_8), &singleton4->field_4, {0});
                    break;
                }
                if (global_E08310 == 2) {
                    exe::InterfaceView_DrawGroundOrtho(object_21->interfaceView_54);
                }
                else if (global_E08310 == 3) exe::InterfaceView_DrawTargetOrtho(object_21->interfaceView_5C);
            }
        }
        exe::SoundFrame_ServiceInline();
    } while (false);
    const s32 state = self->state;
    if (state != 1 && state != 2 && state != 4) {
        auto* singleton5 = exe::InputManager_GetSingleton(0);
        Object_26* object = pointer<Object_26>(singleton5->field_4 + 1392);
        if (object->field_28 != 0 && object->field_24 > 0.0f && (object->field_20 == 0 || !(object->field_1C > 0.0f))) {
            const s32 global_E188AD = g_E188AD;
            const bool yes = u8(global_E188AD) == 0;
            if (yes != u8(global_E188AD)) {
                g_E188AD = yes;
                if (yes) exe::Screenshot_BeginSequence();
            }
        }
    }
    auto* object_27 = g_E198AC.get();
    if (object_27 && object_27->frontEndPreview_70) {
        auto* frontEndPreview_70 = object_27->frontEndPreview_70.get();
        if (frontEndPreview_70->field_5 != 0) exe::FrontEndPreview_Draw(frontEndPreview_70);
    }
    exe::GuiManager_DrawLayers(exe::GuiManager_GetOrCreate(0));
    auto* networkPacketStatistics = g_F871B4.get();
    if (networkPacketStatistics) exe::NetworkPacketStatistics_FrameUpdate(networkPacketStatistics);
    exe::RenderCommandQueue_Execute(exe::RenderCommandQueue_GetSingleton(0));
    exe::DiagnosticSink_GetOrCreate(0);
    if (self->field_2191 != 0) exe::Profiler_DrawOverlay(exe::Profiler_GetInstance(0));
    const s32 state2 = self->state;
    if (state2 != 1 && state2 != 2 && state2 != 4) {
        auto* singleton6 = exe::InputManager_GetSingleton(0);
        Object_31* object2 = pointer<Object_31>(singleton6->field_4 + 1968);
        if (object2->field_28 != 0 && object2->field_24 > 0.0f && (object2->field_20 == 0 || !(object2->field_1C > 0.0f))) {
            g_E18B35 = g_E18B35 == 0;
        }
    }
    auto* light_19F82 = self->light_19F8.get();
    if (light_19F82 && exe::Light_GetShadowMapOwner(light_19F82)) {
        exe::Light_GetShadowMapOwner(self->light_19F8);
        exe::function_A8AC00();
    }
    auto* sea = self->sea.get();
    if (sea) callVirtual(sea->field_A8.get(), 2);
    exe::RenderService_FlushListener(g_F8D39C);
    auto* singleton7 = exe::RenderCommandQueue_GetSingleton(0);
    exe::RenderCommandQueue_DrawWorldLabels(singleton7, self->camera);
}

// 4CE6F0
Object_33* NativeRenderResourceAliasNode_AllocateCopy(s32 arg1, s32 arg2, String* string) {
    auto* allocate2 = as<Object_33>(allocate(16u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::NativeString_ConstructCopy(&allocate2->field_8, string);
    return allocate2;
}

// 4D0950
void Library_RenderAliasListInsertBefore(Library* self, u32, Object_35* object, s32 arg3) {
    auto* allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(object, object->field_4, arg3);
    exe::NativeAliasList_GrowCount(self, 1);
    object->field_4.address = addressOf(allocateCopy);
    (*allocateCopy->field_4.get()).address = addressOf(allocateCopy);
}

// 4D0990
Object_38* RenderAliasList_EraseNode(RenderAliasList* self, Object_38* object, s32 arg2, Object_39* object2) {
    checked::checkIteratorNode(u32(arg2), addressOf(object2));
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        object2->field_8.destroy();
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// ---- functions whose arguments come in registers
void enter_4CA1F0(Cpu& c) { enterPrivate(c, 0, [&] { return Game_FinishRenderFrame(incoming<Game*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NativeString_ConstructCopy), "auto_render", "NativeString_ConstructCopy", GAME_REGISTERS(NativeString_ConstructCopy)},
    {EXE_ROW(fn::render::cloud_mark_dirty), "auto_render", "cloud_mark_dirty", GAME_MEMBER(cloud_mark_dirty)},
    {EXE_ROW(fn::render::BSP_LightingConfiguration_ConstructDefault), "auto_render", "LightingConfiguration_ConstructDefault", GAME_MEMBER(LightingConfiguration_ConstructDefault)},
    {EXE_ROW(fn::render::RenderAliasIterator_Next), "auto_render", "RenderAliasIterator_Next", GAME_MEMBER(RenderAliasIterator_Next)},
    {EXE_ROW(fn::render::BSP_Lighting_ApplyConfiguration), "auto_render", "Lighting_ApplyConfiguration", GAME_REGISTERS(Lighting_ApplyConfiguration)},
    {EXE_ROW(fn::render::BSP_Game_TryBeginRenderFrame), "auto_render", "Game_TryBeginRenderFrame", GAME_MEMBER(Game_TryBeginRenderFrame)},
    {EXE_ROW(fn::scene::ensureDefaultLighting), "auto_render", "Scene_EnsureDefaultLighting", enter_4C9EC0},
    {s32(game::exe::fn::render::BSP_Game_FinishRenderFrame), "auto_render", "Game_FinishRenderFrame", enter_4CA1F0},
    {EXE_ROW(fn::render::BSP_Game_Render), "auto_render", "Game_Render", GAME_MEMBER(Game_Render)},
    {EXE_ROW(fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy), "auto_render", "NativeRenderResourceAliasNode_AllocateCopy", GAME_STDCALL(NativeRenderResourceAliasNode_AllocateCopy)},
    {EXE_ROW(fn::render::Library_RenderAliasListInsertBefore), "auto_render", "Library_RenderAliasListInsertBefore", GAME_MEMBER(Library_RenderAliasListInsertBefore)},
    {EXE_ROW(fn::render::BSP_RenderAliasList_EraseNode), "auto_render", "RenderAliasList_EraseNode", GAME_MEMBER(RenderAliasList_EraseNode)},
};
extern "C" const x32::Fn k3a_004B6800 = GAME_MEMBER(LightingConfiguration_ConstructDefault); extern "C" void k3_004B6800(x32::Cpu& c) { k3a_004B6800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BACD0 = GAME_REGISTERS(Lighting_ApplyConfiguration); extern "C" void k3_004BACD0(x32::Cpu& c) { k3a_004BACD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CE6F0 = GAME_STDCALL(NativeRenderResourceAliasNode_AllocateCopy); extern "C" void k3_004CE6F0(x32::Cpu& c) { k3a_004CE6F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044BCB0 = GAME_REGISTERS(NativeString_ConstructCopy); extern "C" void k3_0044BCB0(x32::Cpu& c) { k3a_0044BCB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C6C30 = GAME_MEMBER(Game_TryBeginRenderFrame); extern "C" void k3_004C6C30(x32::Cpu& c) { k3a_004C6C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0990 = GAME_MEMBER(RenderAliasList_EraseNode); extern "C" void k3_004D0990(x32::Cpu& c) { k3a_004D0990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004CA1F0 = &::game::xrender44bcb0e::enter_4CA1F0; extern "C" void k3_004CA1F0(x32::Cpu& c) { k3a_004CA1F0(c); }   // K3 direct target (batch 6: adapter of this module)
