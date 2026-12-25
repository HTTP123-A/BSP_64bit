// xrender4ccbd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xrender4ccbd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/script/dead_unit.h"

namespace game::xrender4ccbd0 {
namespace {
// 4CCBD0
bool Game_RenderFoliageAndShadows(Game* self, s32 extra) {
    auto* child_A8 = self->sea->field_A8.get();
    const s32 value = child_A8->field_CC == 0 ? child_A8->field_C8 : child_A8->field_D0;
    exe::FoliageGroups_BuildVisibleSet(g_F8C274, extra, self->camera, value);
    auto* foliageGroups = g_F8C274.get();
    ++foliageGroups->field_20;
    if (self->field_34 == 0 && exe::RenderCommandQueue_GetRetentionControl(exe::RenderCommandQueue_GetSingleton(0)) == 0) {
        callVirtual(g_F8D394.get(), 3);
        self->field_34 = 1;
    }
    callVirtual(g_F88C20.get(), 3, {0});
    callVirtual(g_F88C20.get(), 1);
    const s32 camera = self->camera;
    exe::ShadowMap_UpdateViewFromCamera(exe::Light_GetShadowMapOwner(self->light_19F8), camera);
    exe::Game_SubmitMainSceneRender();
    exe::Game_FinishRenderFrame(self);
    return true;
}

// 4D3730
Object_7* STL_GameVectorHeader_InitializeEmpty(Object_7* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    return self;
}

// 4D6EA0
Object_9* STL_LocalisedEntryVector_EraseRange(Object_8* self, Object_9* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 result = exe::function_4CC7A0(arg5, self->field_8, arg3);
        exe::function_4D0B80(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 4DC2C0
void STL_LocalisedEntryVector_Resize(Object_10* self, u32 arg1, s32 arg2, s32 arg3, SizedStoragePool* sizedStoragePool, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25) {
    Object_13& local2 = argumentObject<Object_13>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 96;
        value = value2;
    }
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            const u32 value3 = (value_8 - value_4) / 96;
            if (arg1 < value3) {
                checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(value_42, self->field_8);
                const s32 value4 = s32(arg1 * 96) + value_42;
                Object_12 local{};
                local.field_4 = value_42;
                checked::checkIteratorPoint(self, value4);
                exe::STL_LocalisedEntryVector_EraseRange(self, &local, self, value4, self, value_8);
            }
        }
    }
    else {
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 96;
            value5 = value6;
        }
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(value_4, value_82);
        exe::function_4D9E80(self, self, value_82, s32(arg1) - value5, &local2);
    }
    const s32 value_C = local2.field_C;
    if (value_C != 0) {
        auto* sizedStoragePool_8 = local2.sizedStoragePool_8.get();
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_8);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_C, s32(addressOf(sizedStoragePool_8)) * 2 + 2, 1);
    }
}

// 4E5970
s32 function_4E5970() {
    return 18;
}

// 4E5B00
void function_4E5B00() {

}

// 4E5BA0
void function_4E5BA0() {

}

// 4E6470
void function_4E6470(u32) {

}

// 4E6560
void function_4E6560() {

}

// 4E6630
GameEntity* function_4E6630(MovieCamLookat* self, s32 extra, u32 arg1) {
    auto* gameEntity = as<GameEntity>(advance(self, -16));
    exe::GameEntity_Destruct(gameEntity, extra);
    if (arg1 & 1) exe::free(gameEntity);
    return gameEntity;
}

// 4E6660
s32 function_4E6660(s32 value, s32 arg1) {
    return exe::PathEntity_SaveEntityAndPoints(value - 484, arg1);
}

// 4E6680
GameEntity* function_4E6680(NavPoint* self, s32 extra, u32 arg1) {
    auto* gameEntity = as<GameEntity>(advance(self, -36));
    exe::GameEntity_Destruct(gameEntity, extra);
    if (arg1 & 1) exe::free(gameEntity);
    return gameEntity;
}

// 4E6690
GameEntity* function_4E6690(MovieCamLookat* self, s32 extra, u32 arg1) {
    auto* gameEntity = as<GameEntity>(advance(self, -36));
    exe::GameEntity_Destruct(gameEntity, extra);
    if (arg1 & 1) exe::free(gameEntity);
    return gameEntity;
}

// 4E66B0
GameEntity* function_4E66B0(MovieCamPos* self, s32 extra, u32 arg1) {
    auto* gameEntity = as<GameEntity>(advance(self, -16));
    exe::GameEntity_Destruct(gameEntity, extra);
    if (arg1 & 1) exe::free(gameEntity);
    return gameEntity;
}

// 4E9900
void SceneAirField_RegisterStock(SceneAirField* self, s32 extra) {
    exe::SceneUnit_RegisterLaunchStock(self, extra);
    exe::AirOps_RegisterPartyPlaneStock(self);
}

// 4F0790
SceneUnit* SceneUnit_CreateLandingShipGen(s32 extra, s32 extra2, s32 arg1, s32 arg2, ScenePropertyBag* scenePropertyBag, u32) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type);
    auto* unitClass = find ? exe::VehicleClass_GetOrCreate(find->vehicleClass_C, 1, extra2) : nullptr;
    if (::script::gone(unitClass, "landing ship of a scene", "its Type is no class")) return nullptr;   // memreview
    auto* result = callVirtual<SceneUnit*>(unitClass, 10, {0});
    auto* singleton = exe::FrameJobPool_GetSingleton(0);
    if (!call<bool>(u32(singleton->field_4->field_10), &singleton->field_4)) {
        callVirtual(result, 38, {arg1, g_E188A8->field_19CC, arg2});
    }
    else {
        exe::SceneUnit_DeferHierarchyToProperties(scenePropertyBag, arg1, arg2);
    }
    auto* string = &result->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string->length));
    exe::SceneUnit_ApplyCommandProperty(result, scenePropertyBag);
    return result;
}

// 4F0860
SceneUnit* SceneUnit_CreateMotherShipGen(s32 extra, s32 extra2, s32 arg1, s32 arg2, ScenePropertyBag* scenePropertyBag, u32) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type);
    auto* unitClass = find ? exe::VehicleClass_GetOrCreate(find->vehicleClass_C, 1, extra2) : nullptr;
    if (::script::gone(unitClass, "mother ship of a scene", "its Type is no class")) return nullptr;   // memreview
    auto* result = callVirtual<SceneUnit*>(unitClass, 10, {0});
    auto* singleton = exe::FrameJobPool_GetSingleton(0);
    if (!call<bool>(u32(singleton->field_4->field_10), &singleton->field_4)) {
        callVirtual(result, 38, {arg1, g_E188A8->field_19CC, arg2});
    }
    else {
        exe::SceneUnit_DeferHierarchyToProperties(scenePropertyBag, arg1, arg2);
    }
    auto* string = &result->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string->length));
    exe::SceneUnit_ApplyCommandProperty(result, scenePropertyBag);
    return result;
}

// 4F0930
SceneUnit* SceneUnit_CreateAirField(s32 extra, s32 extra2, s32 arg1, s32 arg2, ScenePropertyBag* scenePropertyBag, u32) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type);
    auto* unitClass = find ? exe::VehicleClass_GetOrCreate(find->vehicleClass_C, 1, extra2) : nullptr;
    if (::script::gone(unitClass, "airfield of a scene", "its Type is no class")) return nullptr;   // memreview
    auto* result = callVirtual<SceneUnit*>(unitClass, 10, {0});
    auto* singleton = exe::FrameJobPool_GetSingleton(0);
    if (!call<bool>(u32(singleton->field_4->field_10), &singleton->field_4)) {
        callVirtual(result, 38, {arg1, g_E188A8->field_19CC, arg2});
    }
    else {
        exe::SceneUnit_DeferHierarchyToProperties(scenePropertyBag, arg1, arg2);
    }
    auto* string = &result->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string->length));
    exe::SceneUnit_ApplyCommandProperty(result, scenePropertyBag);
    return result;
}

// 4F0A00
SceneUnit* SceneUnit_CreateShipyard(s32 extra, s32 extra2, s32 arg1, s32 arg2, ScenePropertyBag* scenePropertyBag, u32) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type);
    auto* unitClass = find ? exe::VehicleClass_GetOrCreate(find->vehicleClass_C, 1, extra2) : nullptr;
    if (::script::gone(unitClass, "shipyard of a scene", "its Type is no class")) return nullptr;   // memreview
    auto* result = callVirtual<SceneUnit*>(unitClass, 10, {0});
    auto* singleton = exe::FrameJobPool_GetSingleton(0);
    if (!call<bool>(u32(singleton->field_4->field_10), &singleton->field_4)) {
        callVirtual(result, 38, {arg1, g_E188A8->field_19CC, arg2});
    }
    else {
        exe::SceneUnit_DeferHierarchyToProperties(scenePropertyBag, arg1, arg2);
    }
    auto* string = &result->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string->length));
    exe::SceneUnit_ApplyCommandProperty(result, scenePropertyBag);
    return result;
}

// 4F16F0
void ignore_argument(u32) {

}

// 4F1700
void function_4F1700(u32) {

}

// 4F1710
void ignore_argument_004f16f0(u32) {

}

// 4F1780
void function_4F1780(u32) {

}

// 4F17A0
void function_4F17A0(u32) {

}

// ---- functions whose arguments come in registers
void enter_4CCBD0(Cpu& c) { enterPrivate(c, 0, [&] { return Game_RenderFoliageAndShadows(incoming<Game*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_4E6630(Cpu& c) { enterPrivate(c, 1, [&] { return function_4E6630(incoming<MovieCamLookat*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_4E6680(Cpu& c) { enterPrivate(c, 1, [&] { return function_4E6680(incoming<NavPoint*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_4E6690(Cpu& c) { enterPrivate(c, 1, [&] { return function_4E6690(incoming<MovieCamLookat*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_4E66B0(Cpu& c) { enterPrivate(c, 1, [&] { return function_4E66B0(incoming<MovieCamPos*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_4E9900(Cpu& c) { enterPrivate(c, 0, [&] { return SceneAirField_RegisterStock(incoming<SceneAirField*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_4F0790(Cpu& c) { enterPrivate(c, 4, [&] { return SceneUnit_CreateLandingShipGen(incoming<s32>(c.edx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<ScenePropertyBag*>(c, 2), incomingArgument<u32>(c, 3)); }); }
void enter_4F0860(Cpu& c) { enterPrivate(c, 4, [&] { return SceneUnit_CreateMotherShipGen(incoming<s32>(c.edx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<ScenePropertyBag*>(c, 2), incomingArgument<u32>(c, 3)); }); }
void enter_4F0930(Cpu& c) { enterPrivate(c, 4, [&] { return SceneUnit_CreateAirField(incoming<s32>(c.edx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<ScenePropertyBag*>(c, 2), incomingArgument<u32>(c, 3)); }); }
void enter_4F0A00(Cpu& c) { enterPrivate(c, 4, [&] { return SceneUnit_CreateShipyard(incoming<s32>(c.edx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<ScenePropertyBag*>(c, 2), incomingArgument<u32>(c, 3)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_Game_RenderFoliageAndShadows), "lanec_render", "Game_RenderFoliageAndShadows", enter_4CCBD0},
    {EXE_ROW(fn::render::STL_GameVectorHeader_InitializeEmpty), "lanec_render", "STL_GameVectorHeader_InitializeEmpty", GAME_MEMBER(STL_GameVectorHeader_InitializeEmpty)},
    {EXE_ROW(fn::other::STL_LocalisedEntryVector_EraseRange_004d6ea0), "lanec_render", "STL_LocalisedEntryVector_EraseRange", GAME_MEMBER(STL_LocalisedEntryVector_EraseRange)},
    {EXE_ROW(fn::other::STL_LocalisedEntryVector_Resize_004dc2c0), "lanec_render", "STL_LocalisedEntryVector_Resize", GAME_MEMBER(STL_LocalisedEntryVector_Resize)},
    {EXE_ROW(fn::render::function_4E5970), "lanec_render", "function_4E5970", GAME_STDCALL(function_4E5970)},
    {EXE_ROW(fn::shared::fn_4E5B00), "lanec_render", "function_4E5B00", GAME_STDCALL(function_4E5B00)},
    {EXE_ROW(fn::shared::fn_4E5BA0), "lanec_render", "function_4E5BA0", GAME_STDCALL(function_4E5BA0)},
    {EXE_ROW(fn::render::function_4E6470), "lanec_render", "function_4E6470", GAME_STDCALL(function_4E6470)},
    {EXE_ROW(fn::render::function_4E6560), "lanec_render", "function_4E6560", GAME_STDCALL(function_4E6560)},
    {s32(game::exe::fn::shared::fn_4E6630), "lanec_render", "function_4E6630", enter_4E6630},
    {EXE_ROW(fn::render::function_4E6660), "lanec_render", "function_4E6660", GAME_MEMBER(function_4E6660)},
    {s32(game::exe::fn::shared::fn_4E6680), "lanec_render", "function_4E6680", enter_4E6680},
    {s32(game::exe::fn::shared::fn_4E6690), "lanec_render", "function_4E6690", enter_4E6690},
    {s32(game::exe::fn::shared::fn_4E66B0), "lanec_render", "function_4E66B0", enter_4E66B0},
    {s32(game::exe::fn::planes::BSP_SceneAirField_RegisterStock), "lanec_render", "SceneAirField_RegisterStock", enter_4E9900},
    {s32(game::exe::fn::planes::BSP_SceneUnit_CreateLandingShipGen), "lanec_render", "SceneUnit_CreateLandingShipGen", enter_4F0790},
    {s32(game::exe::fn::ships::BSP_SceneUnit_CreateMotherShipGen), "lanec_render", "SceneUnit_CreateMotherShipGen", enter_4F0860},
    {s32(game::exe::fn::planes::BSP_SceneUnit_CreateAirField), "lanec_render", "SceneUnit_CreateAirField", enter_4F0930},
    {s32(game::exe::fn::ships::BSP_SceneUnit_CreateShipyard), "lanec_render", "SceneUnit_CreateShipyard", enter_4F0A00},
    {EXE_ROW(fn::render::ignore_argument), "lanec_render", "ignore_argument", GAME_STDCALL(ignore_argument)},
    {EXE_ROW(fn::render::function_4F1700), "lanec_render", "function_4F1700", GAME_STDCALL(function_4F1700)},
    {EXE_ROW(fn::render::ignore_argument_004f16f0), "lanec_render", "ignore_argument_004f16f0", GAME_STDCALL(ignore_argument_004f16f0)},
    {EXE_ROW(fn::render::function_4F1780), "lanec_render", "function_4F1780", GAME_STDCALL(function_4F1780)},
    {EXE_ROW(fn::render::function_4F17A0), "lanec_render", "function_4F17A0", GAME_STDCALL(function_4F17A0)},
};
extern "C" const x32::Fn k3a_004D6EA0 = GAME_MEMBER(STL_LocalisedEntryVector_EraseRange); extern "C" void k3_004D6EA0(x32::Cpu& c) { k3a_004D6EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DC2C0 = GAME_MEMBER(STL_LocalisedEntryVector_Resize); extern "C" void k3_004DC2C0(x32::Cpu& c) { k3a_004DC2C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004F0790 = &::game::xrender4ccbd0::enter_4F0790; extern "C" void k3_004F0790(x32::Cpu& c) { k3a_004F0790(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004F0860 = &::game::xrender4ccbd0::enter_4F0860; extern "C" void k3_004F0860(x32::Cpu& c) { k3a_004F0860(c); }   // K3 direct target (batch 6: adapter of this module)
