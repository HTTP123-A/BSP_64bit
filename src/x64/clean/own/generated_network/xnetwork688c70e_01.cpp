// xnetwork688c70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork688c70e_calls.h"
#include "../auto/plain_support.h"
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_6890B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    esp -= 0x24u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(game::exe::var::networkSession);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, edi);
    memory<u32>(esp + 0x10) = 0;
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x1D);
    ecx = memory<u32>(game::exe::var::networkSession);
    memory<u8>(esp + 0xF) = u8(u8(eax));
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x74);
    edx = esp + 0x14;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x33);
    if (memory<u32>(eax + 0x14) == 0) goto at6890F3;
    if (memory<u32>(esi + 0x20) == 0x1Bu) goto at6890F3;
    setLow(ebx, 1);
    goto at6890F5;
at6890F3:
    setLow(ebx, 0);
at6890F5:
    if (memory<u32>(esp + 0x2C) < 0x10u) goto at689109;
    ecx = memory<u32>(esp + 0x18);
    push(c, ecx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x56);  // _free
    esp += 4;
at689109:
    if (u8(ebx) == 0) goto at689183;
    if (memory<u32>(game::exe::var::view) == 0) goto at689123;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    enter(c, esp, game::exe::fn::units::endScene, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x73);  // Game_EndScene
at689123:
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x19C);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x83);
    if (u8(eax) != 0) goto at68913E;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x8E);  // MultiMenu_LeaveToMainInterface
at68913E:
    push(c, 0x1Bu);
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::pushNetworkScreen, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x97);  // MultiMenu_PushRequestInterfaceLogged
    ecx = memory<u32>(game::exe::var::users);
    if (memory<u8>(ecx + 0x128) == 0) goto at689163;
    edx = memory<u32>(game::exe::var::menus::network);
    ecx = memory<u32>(edx + 0x50);
    push(c, 6);
    goto at68916D;
at689163:
    eax = memory<u32>(game::exe::var::menus::network);
    ecx = memory<u32>(eax + 0x50);
    push(c, 1);
at68916D:
    enter(c, esp, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0xC2);  // MultiErrorScreen_SetErrorCode
    if (memory<u8>(esi + 0x3C) != 0) goto at6891D0;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0xD1);
    goto at6891D0;
at689183:
    if (memory<u8>(esp + 0xF) != 0) goto at6891D0;
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(ecx + 0x218C) != 0) goto at6891D0;
    edx = memory<u32>(game::exe::var::menus::network);
    ecx = memory<u32>(edx + 0x50);
    push(c, 5);
    enter(c, esp, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0xF9);  // MultiErrorScreen_SetErrorCode
    if (memory<u32>(esi + 0x20) == 0x1Bu) goto at6891B8;
    push(c, 0x1Bu);
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::pushNetworkScreen, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x108);  // MultiMenu_PushRequestInterfaceLogged
at6891B8:
    if (memory<u8>(esi + 0x3C) != 0) goto at6891D0;
    if (memory<u32>(game::exe::var::view) == 0) goto at6891D0;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x120);
at6891D0:
    eax = memory<u32>(game::exe::var::theGame);
    { const u32 left = memory<u32>(eax + 0x1FE4), right = 0, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 0x54);
    if (zero) goto at6891ED;
    if (memory<u8>(eax + 4) != 0) goto at6891F7;
    memory<u8>(eax + 4) = u8(1);
    goto at6891F7;
at6891ED:
    if (memory<u8>(eax + 4) == 0) goto at6891F7;
    memory<u8>(eax + 4) = u8(0);
at6891F7:
    ecx = memory<u32>(game::exe::var::users);
    edi = ecx;
    enter(c, esp, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x154);  // XenonSystemManager_HasSelectedUser
    if (u8(eax) == 0) goto at689218;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x15F);  // XenonSystemManager_GetSelectedSignInState
    if (eax == 2) goto at6892C3;
at689218:
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x198);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x178);
    if (u8(eax) == 0) goto at6892C3;
    if (memory<u32>(esi + 0x20) == 0x1Bu) goto at6892C3;
    edi = 0;
    esp = esp;
at689240:
    ecx = memory<u32>(esi + 0x5C);
    if (ecx == 0) goto at689276;
    eax = memory<u32>(esi + 0x60);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at689276;
    if (ecx == 0) goto at689263;
    eax = memory<u32>(esi + 0x60);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at689268;
at689263:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x1B8);  // LIBCRT_unmatched_00bf6713
at689268:
    ecx = memory<u32>(esi + 0x5C);
    if (memory<u32>(ecx + edi * 4) == 0x1Bu) goto at6892C3;
    edi += 1;
    goto at689240;
at689276:
    edi = memory<u32>(esi + 0x20);
    push(c, 0xFu);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_MultiMenu_PopRequestInterfaceUpTo, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x1D2);  // MultiMenu_PopRequestInterfaceUpTo
    if (edi == 0x1Bu) goto at6892A4;
    edx = memory<u32>(game::exe::var::users);
    { const u8 left = memory<u8>(edx + 0x128), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x50);
    if (zero) goto at68929D;
    push(c, 6);
    goto at68929F;
at68929D:
    push(c, 1);
at68929F:
    enter(c, esp, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x1F4);  // MultiErrorScreen_SetErrorCode
at6892A4:
    push(c, 0x1Bu);
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::pushNetworkScreen, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x1FD);  // MultiMenu_PushRequestInterfaceLogged
    if (memory<u32>(game::exe::var::view) == 0) goto at6892C3;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x10u);
    enter(c, esp, game::exe::fn::menu::requestState, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface + 0x213);  // Game_RequestState
at6892C3:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0x24u;
    c.esp = esp + 4; return;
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
    {EXE_ROW(fn::hud::BSP_MultiMenu_UpdateOnlineInterface), "auto_network", "MultiMenu_UpdateOnlineInterface", enter_6890B0},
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
extern "C" const x32::Fn k3a_006890B0 = enter_6890B0; extern "C" void k3_006890B0(x32::Cpu& c) { k3a_006890B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00695C50 = GAME_MEMBER(function_695C50); extern "C" void k3_00695C50(x32::Cpu& c) { k3a_00695C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00695E40 = GAME_MEMBER(Observer_PurgeLocked); extern "C" void k3_00695E40(x32::Cpu& c) { k3a_00695E40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
