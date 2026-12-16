// xnetwork688c70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork688c70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork688c70e {
namespace {
// 688C70
void MultiMenu_LeaveToMainInterface(MultiMenu* self) {
    if (self->board == 25) {
        exe::MultiMenu_PopRequestInterfaceUpTo(self, 25);
    }
    else {
        u32 value = 0u;
        bool leave = false;
        u32 value2{};
        s32* child_5C{};
        u32 value3{};
        s32* child_5C2{};
        s32* child_5C3{};
        u32 value4{};
        s32* child_5C4{};
        for (;;) {
            auto* child_5C5 = self->field_5C.get();
            if (!child_5C5 || value >= u32(self->field_60 - s32(addressOf(child_5C5)) >> 2)) {
                if (self->board == 18) {
                    exe::MultiMenu_PopRequestInterfaceUpTo(self, 18);
                    leave = true;
                    break;
                }
                u32 value5 = 0u;
                for (;;) {
                    child_5C3 = self->field_5C.get();
                    if (!child_5C3 || value5 >= u32(self->field_60 - s32(addressOf(child_5C3)) >> 2)) {
                        if (self->board == 17) {
                            exe::MultiMenu_PopRequestInterfaceUpTo(self, 17);
                            leave = true;
                            break;
                        }
                        value3 = 0u;
                        for (;;) {
                            child_5C2 = self->field_5C.get();
                            if (!child_5C2 || value3 >= u32(self->field_60 - s32(addressOf(child_5C2)) >> 2)) {
                                if (self->board == 16) {
                                    exe::MultiMenu_PopRequestInterfaceUpTo(self, 16);
                                    leave = true;
                                    break;
                                }
                                value2 = 0u;
                                for (;;) {
                                    child_5C = self->field_5C.get();
                                    if (!child_5C || value2 >= u32(self->field_60 - s32(addressOf(child_5C)) >> 2)) {
                                        if (self->board == 15) {
                                            exe::MultiMenu_PopRequestInterfaceUpTo(self, 15);
                                            leave = true;
                                            break;
                                        }
                                        value4 = 0u;
                                        for (;;) {
                                            child_5C4 = self->field_5C.get();
                                            if (!child_5C4 || value4 >= u32(self->field_60 - s32(addressOf(child_5C4)) >> 2)) {
                                                if (self->board != 20 || g_E188A8->paused != 0) {
                                                    leave = true;
                                                    break;
                                                }
                                                exe::FrontEndManager_PushInterfaceRequest(self, 15, 0);
                                                leave = true;
                                                break;
                                            }
                                            if (self->field_5C.get()[s32(value4)] == 15) break;
                                            ++value4;
                                        }
                                        if (leave) break;
                                        exe::MultiMenu_PopRequestInterfaceUpTo(self, 15);
                                        leave = true;
                                        break;
                                    }
                                    if (self->field_5C.get()[s32(value2)] == 16) break;
                                    ++value2;
                                }
                                if (leave) break;
                                exe::MultiMenu_PopRequestInterfaceUpTo(self, 16);
                                leave = true;
                                break;
                            }
                            if (self->field_5C.get()[s32(value3)] == 17) break;
                            ++value3;
                        }
                        if (leave) break;
                        exe::MultiMenu_PopRequestInterfaceUpTo(self, 17);
                        leave = true;
                        break;
                    }
                    if (self->field_5C.get()[s32(value5)] == 18) break;
                    ++value5;
                }
                if (leave) break;
                exe::MultiMenu_PopRequestInterfaceUpTo(self, 18);
                leave = true;
                break;
            }
            if (self->field_5C.get()[s32(value)] == 25) break;
            ++value;
        }
        if (!leave) exe::MultiMenu_PopRequestInterfaceUpTo(self, 25);
    }
    if (g_E198C4) exe::Game_RequestState(g_E188A8, 16);
}

// 689030
void MultiMenu_OpenPauseInterface(MultiMenu* self) {
    exe::InGameInterface_CollapseOverlays(g_E198C4, 0, 0);
    callVirtual(g_E198C4.get(), 3 /* Deactivate */);
    exe::GuiManager_SetEnabled(exe::GuiManager_GetOrCreate(0), 1);
    const s32 global_E08D34 = g_E08D34;
    exe::function_4254B0(global_E08D34, kText_GVMultiMenu_PushRequestInterface_req_s_s, table_E08CD8[self->board], global_E08D34);
    s32 local{};
    local = self->board;
    exe::function_688830(&self->field_58, &local);
    exe::FrontEndManager_PushInterfaceRequest(self, 23, 0);
    callVirtual(self, 2 /* Activate */);
}

// 6890B0
void MultiMenu_UpdateOnlineInterface(MultiMenu* self) {
    const u32 value = u8(callVirtual<s32>(g_F8A2FC.get(), 5)) * 0x1000000;
    Object_6 local{};
    auto* result = callVirtual<Object_7*>(g_F8A2FC.get(), 29, {&local});
    const bool yes = result->field_14 != 0 && self->board != 27;
    if (local.field_18 >= 16u) exe::free(local.field_4);
    if (!yes) {
        if (value >> 24 == 0u && g_E188A8->paused == 0) {
            exe::MultiErrorScreen_SetErrorCode(g_E198B4->multiErrorScreen_50, 5);
            if (self->board != 27) exe::MultiMenu_PushRequestInterfaceLogged(self, 27);
            if (self->field_3C == 0 && g_E198C4) callVirtual(self, 2 /* Activate */);
        }
    }
    else {
        if (g_E198C4) exe::Game_EndScene(g_E188A8, 0);
        if (!callVirtual<bool>(g_F8A2FC.get(), 103)) exe::MultiMenu_LeaveToMainInterface(self);
        exe::MultiMenu_PushRequestInterfaceLogged(self, 27);
        s32 value2{};
        MultiErrorScreen* multiErrorScreen_50{};
        if (g_F8ABE8->field_128 == 0) {
            multiErrorScreen_50 = g_E198B4->multiErrorScreen_50.get();
            value2 = 1;
        }
        else {
            multiErrorScreen_50 = g_E198B4->multiErrorScreen_50.get();
            value2 = 6;
        }
        exe::MultiErrorScreen_SetErrorCode(multiErrorScreen_50, value2);
        if (self->field_3C == 0) callVirtual(self, 2 /* Activate */);
    }
    auto* child_54 = self->field_54.get();
    if (g_E188A8->sessionMode == 0) {
        if (child_54->field_4 != 0) child_54->field_4 = 0;
    }
    else if (child_54->field_4 == 0) child_54->field_4 = 1;
    auto* xenonSystemManager = g_F8ABE8.get();
    if ((exe::XenonSystemManager_HasSelectedUser(xenonSystemManager) && exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) == 2) || !callVirtual<bool>(g_F8A2FC.get(), 102) || self->board == 27) {
        return;
    }
    u32 value3 = 0u;
    for (;;) {
        auto* child_5C = self->field_5C.get();
        if (!child_5C || value3 >= u32(self->field_60 - s32(addressOf(child_5C)) >> 2)) break;
        if (self->field_5C.get()[s32(value3)] == 27) return;
        ++value3;
    }
    const s32 board = self->board;
    exe::MultiMenu_PopRequestInterfaceUpTo(self, 15);
    if (board != 27) {
        auto* multiErrorScreen_502 = self->multiErrorScreen_50.get();
        const s32 value4 = g_F8ABE8->field_128 == 0 ? 1 : 6;
        exe::MultiErrorScreen_SetErrorCode(multiErrorScreen_502, value4);
    }
    exe::MultiMenu_PushRequestInterfaceLogged(self, 27);
    if (g_E198C4) exe::Game_RequestState(g_E188A8, 16);
}

// 689510
s32 MultiMenu_Activate(MultiMenu* self) {
    exe::FrontEndManager_Activate(self);
    const s32 result = callVirtual<s32>(g_F8A2FC.get(), 26);
    if (u8(result) == 0) return result;
    return exe::MultiMenu_RefreshOnlinePlayerList();
}

// 689540
// to polish: 4 places without a name, block left with break
void MultiMenu_Init(MultiMenu* self) {
    String string2{};
    string2.construct(pointer<char>(kText_GVMultiMenu_Init));
    struct { FileBlock part; u8 rest[24]; } fileBlock_{};
    FileBlock& fileBlock = fileBlock_.part;
    exe::FileBlock_Construct(&fileBlock, &string2, 1);
    string2.destroy();
    exe::MultiLobbyOptionRegistry_GetSingleton(0);
    if (g_F88950 != 0) exe::Singleton_Destroy(0);
    exe::MultiGlobals_LoadLobbyTables(exe::MultiLobbyOptionRegistry_GetSingleton(0));
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 0, 1);
    auto* characters = string.characters.get();
    MultiMainMenuScreen* length2 = pointer<MultiMainMenuScreen>(string.length);
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), addressOf(advance(length2, 1)));
    do {
        auto* object = &g_E188A8->onlineName;
        if (!characters) {
            if (object) {
                auto* object2 = advance(object, 1);
                Object_4* object3{};
                for (;;) {
                    object3 = advance(object, 1);
                    if (object->field_0 == 0) break;
                    object = object3;
                }
                if (object3 != object2) break;
            }
        }
        else {
            bool yes{};
            if (!object) {
                yes = !length2;
            }
            else {
                yes = exe::stricmp(characters, object) == 0;
            }
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, advance(length2, 1), 1);
            if (!yes) break;
        }
        exe::Session_RefreshFromOnlineSession(&g_E188A8->session);
    } while (false);
    g_E198B4.address = addressOf(self);
    auto* allocate2 = as<MultiMainMenuScreen>(allocate(248u));
    string.length = addressOf(allocate2);
    Object_16* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MultiMainMenuScreen_Construct(allocate2);
    }
    self->field_40.address = addressOf(construct);
    callVirtual(construct, 4);
    auto* allocate3 = as<MultiMainMenuScreen>(allocate(256u));
    string.length = addressOf(allocate3);
    Object_17* construct2{};
    if (!allocate3) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MultiModeSelectorScreen_Construct(allocate3);
    }
    self->field_44.address = addressOf(construct2);
    callVirtual(construct2, 4);
    auto* allocate4 = as<MultiMainMenuScreen>(allocate(768u));
    string.length = addressOf(allocate4);
    Object_18* construct3{};
    if (!allocate4) {
        construct3 = nullptr;
    }
    else {
        construct3 = exe::MultiGameLobbyScreen_Construct(allocate4);
    }
    self->field_48.address = addressOf(construct3);
    callVirtual(construct3, 4);
    auto* allocate5 = as<MultiMainMenuScreen>(allocate(720u));
    string.length = addressOf(allocate5);
    Object_19* construct4{};
    if (!allocate5) {
        construct4 = nullptr;
    }
    else {
        construct4 = exe::MultiSessionBrowserScreen_Construct(allocate5);
    }
    self->field_4C.address = addressOf(construct4);
    callVirtual(construct4, 4);
    auto* allocate6 = as<MultiMainMenuScreen>(allocate(92u));
    string.length = addressOf(allocate6);
    MultiErrorScreen* construct5{};
    if (!allocate6) {
        construct5 = nullptr;
    }
    else {
        construct5 = exe::MultiErrorScreen_Construct(allocate6);
    }
    self->multiErrorScreen_50.address = addressOf(construct5);
    callVirtual(construct5, 4 /* Empty10 */);
    auto* allocate7 = as<MultiMainMenuScreen>(allocate(144u));
    string.length = addressOf(allocate7);
    Object_10* construct6{};
    if (!allocate7) {
        construct6 = nullptr;
    }
    else {
        construct6 = exe::MultiChatScreen_Construct(allocate7);
    }
    self->field_54.address = addressOf(construct6);
    callVirtual(construct6, 4);
    exe::FrontEndManager_ApplyInterfaceRequest(self, 15, 0);
    exe::FileBlock_Destroy(&fileBlock);
}

// 695C50
void function_695C50(Object_20* self, Bad_alloc_std* bad_alloc_std) {
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_695940();
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (value >= addressOf(bad_alloc_std)) return;
    const s32 result = exe::function_693830(bad_alloc_std);
    const s32 value_8 = self->field_8;
    const s32 value_42 = self->field_4;
    const s32 value2 = value_8 - value_42 >> 2;
    if (value2 != 0) {
        const s32 value3 = value2 * 4;
        exe::memmove_s(result, value3, value_42, value3);
    }
    const s32 value_43 = self->field_4;
    const s32 value4 = value_43 != 0 ? self->field_8 - value_43 >> 2 : 0;
    if (value_43 != 0) exe::free(value_43);
    self->field_4 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    self->field_8 = result + value4 * 4;
}

// 695E40
void Observer_PurgeLocked(Observer* self) {
    auto* get = exe::ObserverLockOwner_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    exe::function_695C50(g_E198E4, 256);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 6BC3E0
SessionMessage* SessionMessage_AIRBASE_DOLAUNCHSLOT_ConstructForRead(SessionMessage* self) {
    exe::SessionMessage_ConstructBase(self, 137);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage;
    return self;
}

// 6BC410
s32 SessionMessage_AIRBASE_DOLAUNCHSLOT_IsType(s32 arg1) {
    if (arg1 != 137 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6BD800
SessionMessage* SessionMessage_AIRBASE_SETSLOT_Construct(SessionMessage* self, Object_26* object, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 129);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->entries = arg2;
    self->vtable = kTable_SessionMessage_;
    Object_27* object2 = pointer<Object_27>(arg2 * 88 + object->field_4C);
    self->field_24 = exe::VehicleClass_GetRegistryId(object2->vehicleClass_4);
    self->field_28 = object2->field_8;
    self->position = object2->field_10;
    return self;
}

// 6BD890
s32 SessionMessage_AIRBASE_SETSLOT_IsType(s32 arg1) {
    if (arg1 != 129 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6BD8C0
void airbase_set_slot_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 6);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 10);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_28, 6);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->position, 4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_MultiMenu_LeaveToMainInterface), "auto_network", "MultiMenu_LeaveToMainInterface", GAME_MEMBER(MultiMenu_LeaveToMainInterface)},
    {EXE_ROW(fn::hud::BSP_MultiMenu_OpenPauseInterface), "auto_network", "MultiMenu_OpenPauseInterface", GAME_MEMBER(MultiMenu_OpenPauseInterface)},
    {EXE_ROW(fn::hud::BSP_MultiMenu_UpdateOnlineInterface), "auto_network", "MultiMenu_UpdateOnlineInterface", GAME_MEMBER(MultiMenu_UpdateOnlineInterface)},
    {EXE_ROW(fn::network::MultiMenu_Activate), "auto_network", "MultiMenu_Activate", GAME_MEMBER(MultiMenu_Activate)},
    {EXE_ROW(fn::network::MultiMenu_Init), "auto_network", "MultiMenu_Init", GAME_MEMBER(MultiMenu_Init)},
    {EXE_ROW(fn::network::fn_695C50), "auto_network", "function_695C50", GAME_MEMBER(function_695C50)},
    {EXE_ROW(fn::other::BSP_Observer_PurgeLocked_00695e40), "auto_network", "Observer_PurgeLocked", GAME_MEMBER(Observer_PurgeLocked)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_DOLAUNCHSLOT_ConstructFor), "auto_network", "SessionMessage_AIRBASE_DOLAUNCHSLOT_ConstructForRead", GAME_MEMBER(SessionMessage_AIRBASE_DOLAUNCHSLOT_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_DOLAUNCHSLOT_IsType), "auto_network", "SessionMessage_AIRBASE_DOLAUNCHSLOT_IsType", GAME_STDCALL(SessionMessage_AIRBASE_DOLAUNCHSLOT_IsType)},
    {EXE_ROW(fn::planes::slotIsSetMessage), "auto_network", "SessionMessage_AIRBASE_SETSLOT_Construct", GAME_MEMBER(SessionMessage_AIRBASE_SETSLOT_Construct)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_SETSLOT_IsType), "auto_network", "SessionMessage_AIRBASE_SETSLOT_IsType", GAME_STDCALL(SessionMessage_AIRBASE_SETSLOT_IsType)},
    {EXE_ROW(fn::network::airbase_set_slot_write), "auto_network", "airbase_set_slot_write", GAME_MEMBER(airbase_set_slot_write)},
};
extern "C" const x32::Fn k3a_00688C70 = GAME_MEMBER(MultiMenu_LeaveToMainInterface); extern "C" void k3_00688C70(x32::Cpu& c) { k3a_00688C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00689030 = GAME_MEMBER(MultiMenu_OpenPauseInterface); extern "C" void k3_00689030(x32::Cpu& c) { k3a_00689030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006890B0 = GAME_MEMBER(MultiMenu_UpdateOnlineInterface); extern "C" void k3_006890B0(x32::Cpu& c) { k3a_006890B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00695C50 = GAME_MEMBER(function_695C50); extern "C" void k3_00695C50(x32::Cpu& c) { k3a_00695C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00695E40 = GAME_MEMBER(Observer_PurgeLocked); extern "C" void k3_00695E40(x32::Cpu& c) { k3a_00695E40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
