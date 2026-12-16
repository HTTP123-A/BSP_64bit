// xshared6f5850e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6f5850e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared6f5850e {
namespace {
// 6F5850
CommandBuilding* function_6F5850(CommandBuilding* self, s32 extra, u32 arg1) {
    auto* commandBuilding = advance(self, -16);
    exe::CommandBuilding_Destruct(commandBuilding, extra);
    if (arg1 & 1) exe::free(commandBuilding);
    return commandBuilding;
}

// 6F5860
CommandBuilding* function_6F5860(CommandBuilding* self, s32 extra, u32 arg1) {
    auto* commandBuilding = advance(self, -36);
    exe::CommandBuilding_Destruct(commandBuilding, extra);
    if (arg1 & 1) exe::free(commandBuilding);
    return commandBuilding;
}

// 6F5870
CommandBuilding* function_6F5870(CommandBuilding* self, s32 extra, u32 arg1) {
    auto* commandBuilding = advance(self, -1836);
    exe::CommandBuilding_Destruct(commandBuilding, extra);
    if (arg1 & 1) exe::free(commandBuilding);
    return commandBuilding;
}

// 6F5880
CommandBuilding* function_6F5880(CommandBuilding* self, s32 extra, u32 arg1) {
    auto* commandBuilding = advance(self, -784);
    exe::CommandBuilding_Destruct(commandBuilding, extra);
    if (arg1 & 1) exe::free(commandBuilding);
    return commandBuilding;
}

// 6F58D0
float land_fort_constant_million() {
    return 1e+06f;
}

// 6F9AB0
s32 function_6F9AB0() {
    return g_E19AA4;
}

// 6FAC20
Object_2* TypeId_GetCounterSingleton() {
    auto* object_2 = g_109DB7C.get();
    if (object_2) return object_2;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_109DB7C) {
        auto* allocate2 = as<Object_2>(allocate(8u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = kTable_TypeId;
            allocate2->field_4 = 0;
        }
        g_109DB7C.address = addressOf(allocate2);
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_109DB7C);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* object_22 = g_109DB7C.get();
    return object_22;
}

// 6FB9F0
void UnitDebugInspector_Destruct(UnitDebugInspector* self) {
    self->field_0 = 1.907656e-38f;
    self->field_14 = kTable_UnitDebugInspector;
    auto* child_20 = self->field_20.get();
    if (child_20) callVirtual(child_20, 0, {1});
    g_E19AAC = 0;
    self->field_14 = kText_A;
    exe::CallbackOwner_Destroy(self);
}

// 6FBBC0
void UnitDebugInspector_FrameCallback(UnitDebugInspector* self) {
    auto* orCreate = exe::Singleton00E19AAC_GetOrCreate(self);
    if (orCreate->field_18 != 0) {
        auto* child_1C = orCreate->field_1C.get();
        if (child_1C && callVirtual<bool>(child_1C, 23, {4})) {
            UnitDebugInspector unitDebugInspector{};
            unitDebugInspector.field_0 = 0.0f;
            unitDebugInspector.field_4 = 0.0f;
            exe::UnitDebugInspector_PrintUnitPanel(&unitDebugInspector, child_1C);
        }
    }
}

// 6FBC10
void Vt00CF88F8_Destruct(Vt00CF88F8* self) {
    self->field_0 = kTable_CG;
}

// 6FE8B0
void Dummy2D_Destruct(Dummy2D* self) {
    exe::TargetObserver_Destruct(&self->field_488);
    exe::ObserverMember9348_Destruct(&self->field_468);
    exe::BombProjectile_Destruct(self);
}

// 6FEB00
s32 Dummy2D_GetName(Dummy2D* self) {
    s32 value_14{};
    if (self->field_15C == 0) {
        value_14 = self->field_314->field_14;
    }
    else {
        value_14 = self->field_160;
    }
    if (value_14 != 0) return value_14;
    return s32(game::exe::var::data::data_E19AB4);
}

// ---- functions whose arguments come in registers
void enter_6F5850(Cpu& c) { enterPrivate(c, 1, [&] { return function_6F5850(incoming<CommandBuilding*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_6F5860(Cpu& c) { enterPrivate(c, 1, [&] { return function_6F5860(incoming<CommandBuilding*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_6F5870(Cpu& c) { enterPrivate(c, 1, [&] { return function_6F5870(incoming<CommandBuilding*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_6F5880(Cpu& c) { enterPrivate(c, 1, [&] { return function_6F5880(incoming<CommandBuilding*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_6F5850), "auto_mixed", "function_6F5850", enter_6F5850},
    {s32(game::exe::fn::shared::fn_6F5860), "auto_mixed", "function_6F5860", enter_6F5860},
    {s32(game::exe::fn::shared::fn_6F5870), "auto_mixed", "function_6F5870", enter_6F5870},
    {s32(game::exe::fn::shared::fn_6F5880), "auto_mixed", "function_6F5880", enter_6F5880},
    {EXE_ROW(fn::mixed::land_fort_constant_million), "auto_mixed", "land_fort_constant_million", GAME_STDCALL(land_fort_constant_million)},
    {EXE_ROW(fn::mixed::function_6F9AB0), "auto_mixed", "function_6F9AB0", GAME_STDCALL(function_6F9AB0)},
    {EXE_ROW(fn::scene::typeCounter), "auto_mixed", "TypeId_GetCounterSingleton", GAME_STDCALL(TypeId_GetCounterSingleton)},
    {EXE_ROW(fn::other::BSP_UnitDebugInspector_Destruct), "auto_mixed", "UnitDebugInspector_Destruct", GAME_MEMBER(UnitDebugInspector_Destruct)},
    {EXE_ROW(fn::mixed::UnitDebugInspector_FrameCallback), "auto_mixed", "UnitDebugInspector_FrameCallback", GAME_MEMBER(UnitDebugInspector_FrameCallback)},
    {EXE_ROW(fn::mixed::Vt00CF88F8_Destruct), "auto_mixed", "Vt00CF88F8_Destruct", GAME_MEMBER(Vt00CF88F8_Destruct)},
    {EXE_ROW(fn::other::BSP_Dummy2D_Destruct), "auto_mixed", "Dummy2D_Destruct", GAME_MEMBER(Dummy2D_Destruct)},
    {EXE_ROW(fn::mixed::Dummy2D_GetName), "auto_mixed", "Dummy2D_GetName", GAME_MEMBER(Dummy2D_GetName)},
};
extern "C" const x32::Fn k3a_006FAC20 = GAME_STDCALL(TypeId_GetCounterSingleton); extern "C" void k3_006FAC20(x32::Cpu& c) { k3a_006FAC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FB9F0 = GAME_MEMBER(UnitDebugInspector_Destruct); extern "C" void k3_006FB9F0(x32::Cpu& c) { k3a_006FB9F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FE8B0 = GAME_MEMBER(Dummy2D_Destruct); extern "C" void k3_006FE8B0(x32::Cpu& c) { k3a_006FE8B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
