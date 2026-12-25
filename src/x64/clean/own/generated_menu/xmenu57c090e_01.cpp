// xmenu57c090e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu57c090e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu57c090e {
namespace {
// 57C090
void SingletonCEF260_Destruct(SingletonCEF260* self) {
    self->field_0 = kTable_LoadingScreen;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    auto* loadingScreen = g_E194B4.get();
    const s32 value = !loadingScreen ? 0 : s32(addressOf(loadingScreen) + u32(offsetof(LoadingScreen, singletonVtable)));
    exe::SingletonLifetime_Unregister(exe::SingletonLifetime_GetManager(), value);
    g_E194B4.address = 0;
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    self->field_0 = kText_A;
}

// 57CA00
void LoadingScreen_WorkerTick(LoadingScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_wave_Icon));
    auto* childByName = exe::GuiWidget_FindChildByName(self, &string, 1);
    string.destroy();
    Object_13 local{};
    callVirtual(g_1090AB0.get(), 8, {&local});
    float x = float(double(std::int64_t(local.field_0)) / double(std::int64_t(local.field_8))) * 1e+03f - g_E194BC;
    if (!(x > 0.0f)) x = -0.0f - x;
    callVirtual(childByName, 16, {x / 1e+03f});
    auto* loadingScreen = g_E194B4.get();
    g_E194BC = float(double(std::int64_t(local.field_0)) / double(std::int64_t(local.field_8))) * 1e+03f;
    if (loadingScreen) exe::LoadingScreen_TickHint(loadingScreen);
}

// 57D350
u8 set_fields(BSP* self, s32 arg1, s32 arg2, s32 arg3) {
    self->field_9C = arg1;
    const s32 value = u8(arg3);
    self->field_A0 = arg2;
    self->field_A4 = u8(value);
    return u8(value);
}

// 57D3E0
bool function_57D3E0(u32, u32) {
    return false;
}

// 580650
s32 function_580650() {
    auto* child_5C = g_E198AC->field_5C.get();
    auto* object = &child_5C->field_14;
    const s32 global_E194D8 = g_E194D8;
    checked::checkIndex<52>(object, global_E194D8);
    return global_E194D8 * 52 + object->field_4;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_SingletonCEF260_Destruct), "auto_menu", "SingletonCEF260_Destruct", GAME_MEMBER(SingletonCEF260_Destruct)},
    {EXE_ROW(fn::menu::LoadingScreen_WorkerTick), "auto_menu", "LoadingScreen_WorkerTick", GAME_MEMBER(LoadingScreen_WorkerTick)},
    {EXE_ROW(fn::menu::set_fields), "auto_menu", "set_fields", GAME_MEMBER(set_fields)},
    {EXE_ROW(fn::menu::function_57D3E0), "auto_menu", "function_57D3E0", GAME_STDCALL(function_57D3E0)},
    {EXE_ROW(fn::menu::fn_580650), "auto_menu", "function_580650", GAME_STDCALL(function_580650)},
};
extern "C" const x32::Fn k3a_0057C090 = GAME_MEMBER(SingletonCEF260_Destruct); extern "C" void k3_0057C090(x32::Cpu& c) { k3a_0057C090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00580650 = GAME_STDCALL(function_580650); extern "C" void k3_00580650(x32::Cpu& c) { k3a_00580650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
