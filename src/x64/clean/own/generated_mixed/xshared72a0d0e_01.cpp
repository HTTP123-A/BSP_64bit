// xshared72a0d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared72a0d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared72a0d0e {
namespace {
// 72A0D0
bool function_72A0D0(TurningGunBase* self, Object_2* object, u32) {
    const s32 value_4 = object->field_4;
    if (value_4 == 0 || exe::stricmp(value_4, kText_destroyed) != 0) return false;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 105);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.entries = 256.0f;
    sessionMessage.vtable = kTable_SessionMessage105;
    exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
    return true;
}

// 730B60
ShotCommandBase* function_730B60(ShotCommandBase* self, u32 arg1) {
    self->field_0 = kTable_ShotCommandBase;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 731380
TorpedoShotCommand* function_731380(TorpedoShotCommand* self, u32 arg1) {
    self->field_0 = kTable_TorpedoShotCommand;
    exe::ObserverLink_DestroyBase(&self->field_C);
    self->field_0 = kTable_ShotCommandBase;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 735D00
s32 MpkgFactory_SecondaryDeletingDestructor(MpkgProviderFactory* self, s32 arg1) {
    return exe::MpkgFactory_DeletingDestructor(advance(self, -4), arg1);
}

// 736930
void Singleton_Destroy() {
    if (g_F8D420) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_F8D420) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_F8D420);
            auto* object_10 = g_F8D420.get();
            if (object_10) callVirtual(object_10, 0, {1});
            g_F8D420.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 7369E0
void Singleton_Destroy_01090490() {
    if (g_1090490) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_1090490) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_1090490);
            auto* object_10 = g_1090490.get();
            if (object_10) callVirtual(object_10, 0, {1});
            g_1090490.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 7378B0
Application* function_7378B0(Application* self, u32 arg1) {
    self->field_0 = kTable_Application;
    exe::SingletonHolder_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 737970
Application* Application_Construct(Application* self) {
    exe::ApplicationLoop_Construct(self);
    self->field_0 = kTable_Application_;
    self->field_8.field_0.address = 0;
    self->field_C = 0u;
    self->field_10 = 0;
    self->game_14.address = 0;
    self->field_19 = 0;
    self->field_1A = 0;
    self->field_18 = 1;
    return self;
}

// 7379A0
void Application_Destruct(Application* self) {
    auto* appPointerVector = &self->field_8;
    exe::AppPointerVector_Resize(appPointerVector, 0);
    exe::free_BF6989(appPointerVector->field_0);
    exe::function_BEA990(self);
}

// 737C40
Application* Application_CreateFileAccessLog(Application* self, s32 arg1, s32 arg2) {
    exe::FileAccessLogBase_Construct(self);
    self->field_0 = kTable_Application__;
    if (arg2 != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(arg1 + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, arg2, sizedStoragePool, 1);
    }
    return self;
}

// 737E20
Application* Application_ConstructLifetimeSingleton(Application* self) {
    exe::Singleton_Register_0109cf00(self);
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    string.destroy();
    self->field_0 = kTable_Application___;
    return self;
}

// 737F30
void Application_Shutdown(Application* self) {
    exe::GuiManager_ResetScreens(exe::GuiManager_GetOrCreate(self));
    callVirtual(g_F8D394.get(), 3);
    callVirtual(g_F8D394.get(), 5);
    for (u32 i = 0u; i < self->field_C; ++i) {
        auto* child_0 = self->field_8.field_0.get();
        auto* child_02 = child_0[i].get();
        auto* p = as<s32>(child_0 + i);
        if (child_02) {
            letGo(child_02);
            *p = 0;
        }
    }
    exe::Game_OnDestroy(self->game_14);
    auto* game_14 = self->game_14.get();
    if (game_14) {
        callVirtual(game_14, 0 /* ReceiveContactWorldPoints */, {1});
        self->game_14.address = 0;
    }
    auto* networkClient = g_F8ABDC.get();
    if (networkClient) exe::NetworkClient_StopThreads(networkClient);
    auto* object_19 = g_F8ABE8.get();
    if (object_19) callVirtual(object_19, 0, {1});
    exe::function_A4D476();
    auto* object_20 = g_F871B4.get();
    if (object_20) callVirtual(object_20, 0, {1});
    auto* singleton = exe::DebugFeatureOwner_GetSingleton(0);
    exe::DebugFeatureOwner_ShutdownHookRet();
    exe::Singleton_Destroy(singleton);
    auto* object_22 = g_109CECC.get();
    if (object_22) callVirtual(object_22, 0, {1});
    auto* object_10 = g_F8BC4C.get();
    if (object_10) callVirtual(object_10, 0, {1});
    auto* object_23 = g_10909B0.get();
    if (object_23) callVirtual(object_23, 0, {1});
    auto* object_24 = g_F8AEFC.get();
    if (object_24) callVirtual(object_24, 0, {1});
    auto* object_25 = g_F8C218.get();
    if (object_25) callVirtual(object_25, 0, {1});
    auto* object_26 = g_E1AEA0.get();
    if (object_26) callVirtual(object_26, 0, {1});
    auto* object_27 = g_F8C210.get();
    if (object_27) callVirtual(object_27, 0, {1});
    auto* object_28 = g_F8C280.get();
    if (object_28) callVirtual(object_28, 0, {1});
    auto* object_29 = g_F8D39C.get();
    if (object_29) callVirtual(object_29, 0, {1});
    auto* object_30 = g_F8BBF0.get();
    if (object_30) callVirtual(object_30, 0, {1});
    auto* object_31 = g_F8C274.get();
    if (object_31) callVirtual(object_31, 0, {1});
    auto* object_32 = g_F8BBF4.get();
    if (object_32) callVirtual(object_32, 0, {1});
    String string{};
    string.construct(pointer<char>(kText_scripts_datatables_inputs_lua));
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), &string);
    string.destroy();
    string.construct(pointer<char>(kText_scripts_datatables_keyboardsetup_lua));
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), &string);
    string.destroy();
    string.construct(pointer<char>(kText_scripts_datatables_controllerinputnames));
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), &string);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_scripts_datatables_controlpresets_lua));
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), &string2);
    string2.destroy();
    auto* object_35 = g_F8C26C.get();
    if (object_35) callVirtual(object_35, 0, {1});
    exe::Singleton_Destroy_736250(0);
    auto* manager = exe::SingletonLifetime_GetManager();
    exe::SingletonLifetime_Unregister(manager, g_F8BC4C);
    auto* object_102 = g_F8BC4C.get();
    if (object_102) {
        callVirtual(object_102, 0, {1});
        g_F8BC4C.address = 0;
    }
    exe::Singleton_Destroy_736300(0);
    exe::Singleton_Destroy_0109cf14(0);
    exe::GlobalObject_Destroy_01090900();
    exe::Singleton_Destroy_736930(0);
    exe::Singleton_Destroy_01090490(0);
    exe::Singleton_Destroy_7361A0(0);
    exe::function_BB4DB0();
    exe::Trace_MessageStub();
    exe::function_888750();
    auto* object_36 = g_E1AED4.get();
    if (object_36) callVirtual(object_36, 0, {1});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_72A0D0), "auto_mixed", "function_72A0D0", GAME_MEMBER(function_72A0D0)},
    {EXE_ROW(fn::mixed::function_730B60), "auto_mixed", "function_730B60", GAME_MEMBER(function_730B60)},
    {EXE_ROW(fn::mixed::function_731380), "auto_mixed", "function_731380", GAME_MEMBER(function_731380)},
    {EXE_ROW(fn::mixed::MpkgFactory_SecondaryDeletingDestructor), "auto_mixed", "MpkgFactory_SecondaryDeletingDestructor", GAME_MEMBER(MpkgFactory_SecondaryDeletingDestructor)},
    {EXE_ROW(fn::app::BSP_Singleton_Destroy_00f8d420), "auto_mixed", "Singleton_Destroy", GAME_STDCALL(Singleton_Destroy)},
    {EXE_ROW(fn::app::BSP_Singleton_Destroy_01090490), "auto_mixed", "Singleton_Destroy_01090490", GAME_STDCALL(Singleton_Destroy_01090490)},
    {EXE_ROW(fn::mixed::function_7378B0), "auto_mixed", "function_7378B0", GAME_MEMBER(function_7378B0)},
    {EXE_ROW(fn::app::BSP_Application_Construct), "auto_mixed", "Application_Construct", GAME_MEMBER(Application_Construct)},
    {EXE_ROW(fn::app::BSP_Application_Destruct), "auto_mixed", "Application_Destruct", GAME_MEMBER(Application_Destruct)},
    {EXE_ROW(fn::app::BSP_Application_CreateFileAccessLog), "auto_mixed", "Application_CreateFileAccessLog", GAME_MEMBER(Application_CreateFileAccessLog)},
    {EXE_ROW(fn::app::BSP_Application_ConstructLifetimeSingleton), "auto_mixed", "Application_ConstructLifetimeSingleton", GAME_MEMBER(Application_ConstructLifetimeSingleton)},
    {EXE_ROW(fn::app::BSP_Application_Shutdown), "auto_mixed", "Application_Shutdown", GAME_MEMBER(Application_Shutdown)},
};
extern "C" const x32::Fn k3a_00737C40 = GAME_MEMBER(Application_CreateFileAccessLog); extern "C" void k3_00737C40(x32::Cpu& c) { k3a_00737C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00736930 = GAME_STDCALL(Singleton_Destroy); extern "C" void k3_00736930(x32::Cpu& c) { k3a_00736930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007369E0 = GAME_STDCALL(Singleton_Destroy_01090490); extern "C" void k3_007369E0(x32::Cpu& c) { k3a_007369E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00737E20 = GAME_MEMBER(Application_ConstructLifetimeSingleton); extern "C" void k3_00737E20(x32::Cpu& c) { k3a_00737E20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
