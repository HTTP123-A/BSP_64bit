// xsharedc486c7e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedc486c7e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsharedc486c7e {
namespace {
// C56CF0
s32 function_C56CF0(Object_1* self, s32 arg1) {
    auto* object = as<Object_2>(advance(self, 8));
    std::memcpy(object, pointer<void>(arg1), 48u);
    if (!((u8(self->field_50) >> 3) & 1) || !(part<u8>(self->field_50, 0) & 1)) {
        std::memcpy(pointer<void>(self->field_4 + 132), pointer<void>(arg1), 48u);
        return arg1;
    }
    const float x_38 = self->field_38;
    auto* child_444 = self->field_0->field_444.get();
    Object_5* object2 = pointer<Object_5>(self->field_60 + 4);
    const float x_3C = self->field_3C;
    const float x_40 = self->field_40;
    const float x = (self->field_44 - x_38) * 0.5f;
    const float x2 = (self->field_48 - x_3C) * 0.5f;
    const float x3 = 0.5f * (self->field_4C - x_40);
    const float x_0 = object->field_0;
    const float x4 = (x_38 + self->field_44) * 0.5f;
    const float x5 = (self->field_48 + x_3C) * 0.5f;
    const float x6 = (self->field_4C + x_40) * 0.5f;
    const float x_24 = object->field_24;
    const float x7 = x_0 * x4 + x5 * object->field_C + x6 * object->field_18 + x_24;
    const float x_4 = object->field_4;
    const float x_28 = object->field_28;
    const float x8 = object->field_10 * x5 + x_4 * x4 + object->field_1C * x6 + x_28;
    const float x_8 = object->field_8;
    const float x_2C = object->field_2C;
    const float x9 = x6 * object->field_20 + x4 * x_8 + x5 * object->field_14 + x_2C;
    const float absFloat = exe::Math_AbsFloat(x_0);
    const float absFloat2 = exe::Math_AbsFloat(x_4);
    const float absFloat3 = exe::Math_AbsFloat(x_8);
    const float absFloat4 = exe::Math_AbsFloat(object->field_C);
    const float absFloat5 = exe::Math_AbsFloat(object->field_10);
    const float absFloat6 = exe::Math_AbsFloat(object->field_14);
    const float absFloat7 = exe::Math_AbsFloat(object->field_18);
    const float absFloat8 = exe::Math_AbsFloat(object->field_1C);
    const float absFloat9 = exe::Math_AbsFloat(object->field_20);
    const float x10 = absFloat7 * x3 + absFloat4 * x2 + x * absFloat;
    object2->field_0 = x7 - x10;
    const float x11 = absFloat5 * x2 + absFloat2 * x + absFloat8 * x3;
    object2->field_4 = x8 - x11;
    const float x12 = x3 * absFloat9 + x2 * absFloat6 + x * absFloat3;
    object2->field_8 = x9 - x12;
    object2->field_C = x7 + x10;
    object2->field_10 = x8 + x11;
    object2->field_14 = x9 + x12;
    return callVirtual<s32>(child_444->field_AC.get(), 2, {self->field_60});
}

// CC8A30
s32 PropertyRecordPool_StaticInit() {
    exe::EnumNodePool_Construct14h(game::exe::var::data::data_E175B0);
    return exe::function_BF6FF5(kFunction_PropertyRecordPool_AtExit);
}

// CCE500
s32 CG_command_type_ctor() {
    const s32 value = g_E19A68 + 1;
    g_E19A68 = value;
    g_E08EFC = value;
    exe::CommandList_Append(game::exe::var::data::data_E19A6C, game::exe::var::orders);
    g_E08EF8 = kTable_CommandClass;
    return exe::function_BF6FF5(kFunction_CG_command_type_dtor);
}

// CCF740
void InitializeAux() {
    if (g_E19B51 != 0) return;
    g_E19B51 = 1;
    g_E19B70 = kText_MAux;
    exe::InitializeSceneResource(game::exe::var::data::sceneResourceType);
    auto* typeId = g_1090214.get();
    g_E19B68 = g_1090210;
    g_E19B6C.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_E19B64 = value_4;
}

// CD2710
s32 function_CD2710() {
    call(imported(kImport_InitializeCriticalSection), 0, {game::exe::var::data::data_F87684});
    g_F8769C = 0;
    return exe::function_BF6FF5(kFunction_CDEB70);
}

// CD27C0
s32 function_CD27C0() {
    g_F876C4 = 0;
    g_F876C8 = game::exe::var::data::data_F876F4;
    g_F876FC = 0;
    g_F876F8 = game::exe::var::data::data_F876C0;
    g_F8772C = 0;
    g_F87730 = game::exe::var::data::data_F8775C;
    g_F87764 = 0;
    g_F87760 = game::exe::var::data::data_F87728;
    g_F87794 = 0;
    g_F87798 = game::exe::var::data::data_F877C4;
    g_F877CC = 0;
    g_F877C8 = game::exe::var::data::data_F87790;
    g_F877FC = 0;
    g_F87800 = game::exe::var::data::data_F8782C;
    g_F87834 = 0;
    g_F87830 = game::exe::var::data::data_F877F8;
    g_F87864 = 0;
    g_F87868 = game::exe::var::data::data_F87894;
    g_F8789C = 0;
    g_F87898 = game::exe::var::data::data_F87860;
    return 0;
}

// CD29E0
void function_CD29E0() {
    const float x = float(std::sin(double(0.75f)));
    Vector3f vector3f{};
    vector3f.field_0 = x;
    vector3f.field_4 = -0.41f;
    vector3f.field_8 = 1.0f;
    const float length2 = exe::Vector3f_Length(&vector3f);
    const float x2 = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    g_F878F8 = x2;
    g_F878F0 = x2 * x;
    g_F878F4 = x2 * -0.41f;
}

// CD2D60
s32 GameSettings_RegisterResolutionShutdown() {
    return exe::function_BF6FF5(kFunction_GameSettings_ShutdownResolutions);
}

// CD2D70
s32 GameSettings_RegisterAntialiasShutdown() {
    return exe::function_BF6FF5(kFunction_GameSettings_ShutdownAntialias);
}

// CD2D80
s32 GameSettings_InitializeStatic() {
    exe::GameSettings_Construct(game::exe::var::settingsObject);
    return exe::function_BF6FF5(kFunction_GameSettings_DestroyStatic);
}

// CD35B0
s32 function_CD35B0() {
    auto* result = exe::function_8FDFD0();
    g_F89998.address = addressOf(result);
    result->field_19 = 1;
    auto* object_9 = g_F89998.get();
    object_9->field_4.address = addressOf(object_9);
    auto* object_92 = g_F89998.get();
    object_92->field_0.address = addressOf(object_92);
    auto* object_93 = g_F89998.get();
    object_93->field_8.address = addressOf(object_93);
    g_F8999C = 0;
    return exe::function_BF6FF5(kFunction_CDF2C0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::setPhysicsPose), "auto_mixed", "function_C56CF0", GAME_MEMBER(function_C56CF0)},
    {EXE_ROW(fn::mixed::PropertyRecordPool_StaticInit), "auto_mixed", "PropertyRecordPool_StaticInit", GAME_STDCALL(PropertyRecordPool_StaticInit)},
    {EXE_ROW(fn::mixed::CG_command_type_ctor), "auto_mixed", "CG_command_type_ctor", GAME_STDCALL(CG_command_type_ctor)},
    {EXE_ROW(fn::mixed::InitializeAux), "auto_mixed", "InitializeAux", GAME_STDCALL(InitializeAux)},
    {EXE_ROW(fn::mixed::function_CD2710), "auto_mixed", "function_CD2710", GAME_STDCALL(function_CD2710)},
    {EXE_ROW(fn::mixed::function_CD27C0), "auto_mixed", "function_CD27C0", GAME_STDCALL(function_CD27C0)},
    {EXE_ROW(fn::mixed::function_CD29E0), "auto_mixed", "function_CD29E0", GAME_STDCALL(function_CD29E0)},
    {EXE_ROW(fn::mixed::GameSettings_RegisterResolutionShutdown), "auto_mixed", "GameSettings_RegisterResolutionShutdown", GAME_STDCALL(GameSettings_RegisterResolutionShutdown)},
    {EXE_ROW(fn::mixed::GameSettings_RegisterAntialiasShutdown), "auto_mixed", "GameSettings_RegisterAntialiasShutdown", GAME_STDCALL(GameSettings_RegisterAntialiasShutdown)},
    {EXE_ROW(fn::mixed::GameSettings_InitializeStatic), "auto_mixed", "GameSettings_InitializeStatic", GAME_STDCALL(GameSettings_InitializeStatic)},
    {EXE_ROW(fn::mixed::function_CD35B0), "auto_mixed", "function_CD35B0", GAME_STDCALL(function_CD35B0)},
};
extern "C" const x32::Fn k3a_00C56CF0 = GAME_MEMBER(function_C56CF0); extern "C" void k3_00C56CF0(x32::Cpu& c) { k3a_00C56CF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
