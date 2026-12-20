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
    const s32 value = !loadingScreen ? 0 : s32(addressOf(&loadingScreen->singletonVtable));
    exe::SingletonLifetime_Unregister(exe::SingletonLifetime_GetManager(), value);
    g_E194B4.address = 0;
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    self->field_0 = kText_A;
}

// 57C1C0
LoadingScreen* LoadingScreen_Construct(LoadingScreen* self) {
    exe::FrontEndScreen_Construct(self);
    auto* loadingScreen = as<LoadingScreen>(&self->singletonVtable);
    exe::LoadingScreen_RegisterSingleton(loadingScreen);
    loadingScreen->vtable = kTable_LoadingScreen_;
    self->vtable = kTable_LoadingScreen__;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_44 = 0;
    self->field_40 = 1;
    return self;
}

// 57C2E0
void LoadingScreen_Destruct(LoadingScreen* self) {
    auto* loadingScreen = as<LoadingScreen>(&self->singletonVtable);
    self->vtable = kTable_LoadingScreen__;
    loadingScreen->vtable = kTable_LoadingScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->page);
    g_E188A8->field_719E = 1;
    exe::SingletonCEF260_Destruct(loadingScreen);
    exe::FrontEndScreen_Destruct(self);
}

// 57C360
void LoadingScreen_AdvanceHint(LoadingScreen* self, s32 extra) {
    const s32 global_E08784 = g_E08784;
    const s32 value = global_E08784 != 0 ? g_E08788 - global_E08784 >> 3 : 0;
    if (g_E0877C < value - 1) {
        ++g_E0877C;
        u32 local2[4]{};
        auto* result = callVirtual<Object_9*>(g_1090AB0.get(), 8, {local2});
        self->field_38 = result->field_0;
        self->field_3C = result->field_4;
        self->field_40 = result->field_8;
        self->field_44 = result->field_C;
        Object_8 local{};
        local.field_0 = 0;
        local.field_4.address = 0;
        s32 global_E087842 = g_E08784;
        const s32 global_E0877C = g_E0877C;
        if (global_E087842 == 0 || u32(global_E0877C) >= u32(g_E08788 - global_E087842 >> 3)) {
            checked::checkIterator(false);
            global_E087842 = g_E08784;
        }
        exe::Localization_ResolveKeyList(g_F8BC4C, &local, global_E087842 + global_E0877C * 8);
        float x = float(local.field_0);
        if (local.field_0 < 0) x += 4.2949673e+09f;
        self->field_48 = x * 0.0625f;
        s32 global_E087843 = g_E08784;
        const s32 global_E0877C2 = g_E0877C;
        if (global_E087843 == 0 || u32(global_E0877C2) >= u32(g_E08788 - global_E087843 >> 3)) {
            checked::checkIterator(false);
            global_E087843 = g_E08784;
        }
        exe::GuiText_SetLocalisedSource(at<s32>(self, 24), extra, global_E087843 + global_E0877C2 * 8, 1);
        auto* child_4 = local.field_4.get();
        if (child_4) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_0 * 2 + 2);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, child_4, sizedStoragePool, 1);
        }
    }
}

// 57C4C0
void LoadingScreen_TickHint(LoadingScreen* self) {
    if (self->refresh - self->field_50 > self->field_4C) {
        u32 local[4]{};
        u32 local2[4]{};
        auto* subtract = exe::Timestamp_Subtract(callVirtual<Timestamp*>(g_1090AB0.get(), 8, {local2}), local, &self->field_38);
        if (float(double(std::int64_t(subtract->field_0)) / double(std::int64_t(subtract->field_8))) > self->field_48) {
            exe::LoadingScreen_AdvanceHint(self);
            self->field_50 = self->refresh;
        }
    }
}

// 57C990
void LoadingScreen_ResetHints(LoadingScreen* self) {
    self->refresh = 0.0f;
    self->blackMovieIcon = -1;
    self->field_50 = 0.0f;
    const s32 global_E08784 = g_E08784;
    float x{};
    if (global_E08784 != 0) {
        const s32 value = g_E08788 - global_E08784 >> 3;
        if (value != 0) {
            float x2 = float(value);
            if (value < 0) x2 += 4.2949673e+09f;
            x = 1.0f / x2;
            self->field_4C = x;
            g_E0877C = -1;
            exe::LoadingScreen_AdvanceHint(self);
            exe::LoadingScreen_TickHint(self);
            return;
        }
    }
    x = 2e+02f;
    self->field_4C = x;
    g_E0877C = -1;
    exe::LoadingScreen_AdvanceHint(self);
    exe::LoadingScreen_TickHint(self);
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
    exe::OnlineStats_UpdateWrite(g_E188A8);
}

// 57D060
void LoadingScreen_SetMissionText(LoadingScreen* self) {
    exe::StringVector_Assign(game::exe::var::callFor::object, self);
    auto* string = &self->radarGroup;
    as<String>(&g_E087AC)->assign(*string);
    g_E087B4 = self->hintText;
    exe::LoadingScreen_PublishConfig(game::exe::var::callFor::object);
}

// 57D0D0
LoadingScreen* LoadingScreen_BuildDefaultConfig(LoadingScreen* self) {
    self->field_4 = 0;
    self->singletonVtable = 0;
    self->page = 0;
    self->radarGroup.length = 0;
    self->radarGroup.characters.address = 0;
    self->hintText = 1;
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 13, 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, pointer<void>(kText_mp_loading_24), u32(length2 + 1));
    exe::STL_CheckedNativeStringVector_Append(self, &string);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 13, 1);
    auto* characters2 = string.characters.get();
    const s32 length3 = string.length;
    if (characters2) std::memcpy(characters2, pointer<void>(kText_mp_loading_05), u32(length3 + 1));
    exe::STL_CheckedNativeStringVector_Append(self, &string);
    if (characters2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length3 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 13, 1);
    auto* characters3 = string.characters.get();
    const s32 length4 = string.length;
    if (characters3) std::memcpy(characters3, pointer<void>(kText_mp_loading_12), u32(length4 + 1));
    exe::STL_CheckedNativeStringVector_Append(self, &string);
    if (!characters3) {
        self->hintText = g_E08798;
        return self;
    }
    auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, length4 + 1, 1);
    self->hintText = g_E08798;
    return self;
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

// ---- functions whose arguments come in registers
void enter_57C360(Cpu& c) { enterPrivate(c, 0, [&] { return LoadingScreen_AdvanceHint(incoming<LoadingScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_SingletonCEF260_Destruct), "auto_menu", "SingletonCEF260_Destruct", GAME_MEMBER(SingletonCEF260_Destruct)},
    {EXE_ROW(fn::menu::LoadingScreen_Construct), "auto_menu", "LoadingScreen_Construct", GAME_MEMBER(LoadingScreen_Construct)},
    {EXE_ROW(fn::other::BSP_LoadingScreen_Destruct), "auto_menu", "LoadingScreen_Destruct", GAME_MEMBER(LoadingScreen_Destruct)},
    {s32(game::exe::fn::other::BSP_LoadingScreen_AdvanceHint), "auto_menu", "LoadingScreen_AdvanceHint", enter_57C360},
    {EXE_ROW(fn::other::BSP_LoadingScreen_TickHint), "auto_menu", "LoadingScreen_TickHint", GAME_MEMBER(LoadingScreen_TickHint)},
    {EXE_ROW(fn::menu::LoadingScreen_ResetHints), "auto_menu", "LoadingScreen_ResetHints", GAME_MEMBER(LoadingScreen_ResetHints)},
    {EXE_ROW(fn::menu::LoadingScreen_WorkerTick), "auto_menu", "LoadingScreen_WorkerTick", GAME_MEMBER(LoadingScreen_WorkerTick)},
    {EXE_ROW(fn::script::BSP_LoadingScreen_SetMissionText), "auto_menu", "LoadingScreen_SetMissionText", GAME_MEMBER(LoadingScreen_SetMissionText)},
    {EXE_ROW(fn::other::BSP_LoadingScreen_BuildDefaultConfig), "auto_menu", "LoadingScreen_BuildDefaultConfig", GAME_MEMBER(LoadingScreen_BuildDefaultConfig)},
    {EXE_ROW(fn::menu::set_fields), "auto_menu", "set_fields", GAME_MEMBER(set_fields)},
    {EXE_ROW(fn::menu::function_57D3E0), "auto_menu", "function_57D3E0", GAME_STDCALL(function_57D3E0)},
    {EXE_ROW(fn::menu::fn_580650), "auto_menu", "function_580650", GAME_STDCALL(function_580650)},
};
extern "C" const x32::Fn k3a_0057C090 = GAME_MEMBER(SingletonCEF260_Destruct); extern "C" void k3_0057C090(x32::Cpu& c) { k3a_0057C090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057C4C0 = GAME_MEMBER(LoadingScreen_TickHint); extern "C" void k3_0057C4C0(x32::Cpu& c) { k3a_0057C4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057D060 = GAME_MEMBER(LoadingScreen_SetMissionText); extern "C" void k3_0057D060(x32::Cpu& c) { k3a_0057D060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057D0D0 = GAME_MEMBER(LoadingScreen_BuildDefaultConfig); extern "C" void k3_0057D0D0(x32::Cpu& c) { k3a_0057D0D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00580650 = GAME_STDCALL(function_580650); extern "C" void k3_00580650(x32::Cpu& c) { k3a_00580650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0057C360 = &::game::xmenu57c090e::enter_57C360; extern "C" void k3_0057C360(x32::Cpu& c) { k3a_0057C360(c); }   // K3 direct target (batch 6: adapter of this module)
