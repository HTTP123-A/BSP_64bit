// xnetwork9d6650e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork9d6650e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork9d6650e {
namespace {
// 9D6650
SessionMessage9D* SessionMessage9D_Construct(SessionMessage9D* self, float x1, float x2, float x3, float x4, s32 arg5) {
    exe::SessionMessage_ConstructBase(self, 157);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage;
    self->field_24 = x1;
    self->field_28 = x2;
    self->field_2C = x3;
    self->field_1C = arg5;
    self->field_20 = x4;
    return self;
}

// 9FFF60
s32 function_9FFF60(Object_2* self) {
    return self->field_134;
}

// A38DA0
// to polish: 5 places without a name
void Session_SpawnPlayerVehicles(Session* self) {
    if (u8(addressOf(self)) == 0) {
        g_F8AB6A = 0;
        exe::function_652A50(g_E198C4->field_BC, 0);
        exe::function_652A40(g_E198C4->field_BC, 0);
        return;
    }
    g_F8AB6A = 1;
    exe::function_652A50(g_E198C4->field_BC, 1);
    const bool result = exe::function_652A40(g_E198C4->field_BC, 1);
    exe::InGameInterface_CollapseLevel3WhenSpectating(g_E198C4, result);
    auto* game2 = g_E188A8.get();
    if (game2->sessionMode != 2 && exe::Game_GetEffectiveGameMode(game2) == 4) {
        s32 value = 0;
        struct { Object_5 part; u8 rest[4]; } local_{};
        Object_5& local = local_.part;
        u8 hasUnit[8]{};                                                      // memreview: the exe keeps these in front of the list; here they are their own
        do {
            s32 value2{};
            if (exe::SpawnManager_SumRequestValue(g_F89B3C, value) > 0.0f) {
                value2 = 1;
            }
            else {
                value2 = 0;
            }
            hasUnit[value] = u8(value2);
            ++value;
        } while (value < 8);
        auto* child_34 = g_E188A8->world->field_34.get();
        while (child_34) {
            const u32 lossCountingSlot = exe::Unit_LossCountingSlot(child_34->unit_8);
            if (lossCountingSlot <= 7u) hasUnit[lossCountingSlot] = 1;
            child_34 = child_34->field_4.get();
        }
        s32 value3 = 0;
        s32 value4 = 6348;
        struct { String part; u8 rest[8]; } string_{};
        String& string = string_.part;
        do {
            if (hasUnit[value3] == 0) {
                Object_10* object = pointer<Object_10>(at<s32>(g_E188A8, value4));
                if (object->field_8 != 0 && (object->field_9 == 0 || object->field_A != 0)) {
                    local.field_4.address = addressOf(exe::function_6599C0());
                    local.field_8 = 0;
                    exe::SupportSites_CollectNonEmpty(object->supportSites_28, &local, value3);
                    if (local.field_8 != 0) {
                        auto* child_4 = local.field_4.get();
                        auto* child_42 = (*child_4).get();
                        if (child_42->field_14 != 0) {
                            auto* child_10 = child_42->field_10.get();
                            auto* child_102 = (*child_10).get();
                            auto* supportSite_8 = child_102->supportSite_8.get();
                            exe::SupportSite_BuildSupplyClassList(supportSite_8, &local.field_C, object->supportSites_28, 0);
                            if (local.field_14 != 0) {
                                auto* child_103 = local.field_10.get();
                                auto* child_1032 = (*child_103).get();
                                auto* orCreate = exe::VehicleClass_GetOrCreate(child_1032->vehicleClass_8, 1, value3);
                                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                                const s32 result2 = exe::function_9FFF60(orCreate);
                                exe::spawn_manager_send_single(g_F89B3C, value3, orCreate, supportSite_8, 3, result2, 3, 0, &string);
                                string.destroy();
                            }
                            exe::function_4E8150(&local.field_C);
                        }
                    }
                    exe::STL_List_ClearNested(&local);
                    exe::free(local.field_4);
                    local.field_4.address = 0;
                }
            }
            value4 += 4;
            ++value3;
        } while (value4 < 6380);
    }
}

// A39050
void function_A39050(Session* self) {
    self->mode = kTable_Session;
    exe::SessionTarget_Destroy(self);
}

// A39060
void NetworkConsoleBase_HandlePacket(NetworkConsoleBase* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg2 >= 5 && arg2 <= 6) callVirtual(self, 2, {arg1, arg3, arg4});
}

// A390B0
NetworkConsoleBase* NetworkConsoleBase_Construct(NetworkConsoleBase* self) {
    self->table = kTable_NetworkConsoleBase;
    self->field_804 = 0;
    self->field_818 = 0;
    self->field_819 = 0;
    self->field_81A = 0;
    return self;
}

// A390E0
BSP* cNetworkConsole_Construct(BSP* self) {
    exe::NetworkConsoleBase_Construct(self);
    self->field_860 = 0;
    self->field_861 = 0;
    self->field_858 = -1;
    self->field_85C = -1;
    self->table = kTable_BSP;
    return self;
}

// A39110
bool cNetworkConsole_IsEthernetLinkUp() {
    return exe::function_A4D4CA() != 0;
}

// A39120
void SessionTransport_EnqueueDirect(SessionTransport* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg1 == 5) exe::NetworkConsoleSend_EnqueuePacket(g_F8ABDC, self->field_858, arg2 + 3444, 5, arg3, arg4, 1);
}

// A39160
void SessionTransport_EnqueueNormal(SessionTransport* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    exe::NetworkConsoleSend_EnqueuePacket(g_F8ABDC, self->field_858, arg2 + 3444, arg1, arg3, arg4, 0);
}

// A39300
// to polish: 3 places without a name
void cNetworkConsole_OpenSockets(BSP* self) {
    const s32 value_858 = self->field_858;
    Object_19 local{};
    local.field_0 = 1;
    if (value_858 == -1) {
        at<s32>(&local.field_8, 2) = 0;
        local.field_E = 0;
        local.field_8.field_0 = 2;
        at<s32>(&local.field_8, 4) = 0;
        local.field_8.field_2 = u16(exe::function_A4D494(1000));
        const s32 xSocketCreate = exe::XSocketCreate(2, 2, 254);
        self->field_858 = xSocketCreate;
        if (xSocketCreate == -1) exe::XSocketWSAGetLastError();
        if (exe::function_A4D4E2(self->field_858, &local.field_8, 16) != 0) exe::XSocketWSAGetLastError();
        const s32 value_8582 = self->field_858;
        local.field_0 = 1;
        if (exe::function_A4D4DC(value_8582, -0x7FFB9982, &local) != 0) exe::XSocketWSAGetLastError();
    }
    if (self->field_861 == 0 && self->field_85C == -1) {
        const s32 xSocketCreate2 = exe::XSocketCreate(2, 2, 17);
        self->field_85C = xSocketCreate2;
        if (xSocketCreate2 == -1) exe::XSocketWSAGetLastError();
        local.field_8.field_0 = 2;
        at<s32>(&local.field_8, 4) = 0;
        const s32 result = exe::function_A4D494(1003);
        const s32 value_85C = self->field_85C;
        local.field_8.field_2 = u16(result);
        if (exe::function_A4D4E2(value_85C, &local.field_8, 16) != 0) exe::XSocketWSAGetLastError();
        const s32 value_85C2 = self->field_85C;
        local.field_0 = 1;
        if (exe::function_A4D4DC(value_85C2, -0x7FFB9982, &local) != 0) exe::XSocketWSAGetLastError();
        const s32 value_85C3 = self->field_85C;
        local.field_4 = 1;
        if (exe::function_A4D4D6(value_85C3, 65535, 32, &local.field_4, 4) != 0) exe::XSocketWSAGetLastError();
    }
    void* p = &self->field_81C;
    for (;;) {
        if (exe::function_A4D4D0(p) != 0) return;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage9D_Construct), "auto_network", "SessionMessage9D_Construct", GAME_MEMBER(SessionMessage9D_Construct)},
    {EXE_ROW(fn::network::fn_9FFF60), "auto_network", "function_9FFF60", GAME_MEMBER(function_9FFF60)},
    {EXE_ROW(fn::session::spawnPlayerVehicles), "auto_network", "Session_SpawnPlayerVehicles", GAME_MEMBER(Session_SpawnPlayerVehicles)},
    {EXE_ROW(fn::network::function_A39050), "auto_network", "function_A39050", GAME_MEMBER(function_A39050)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleBase_HandlePacket), "auto_network", "NetworkConsoleBase_HandlePacket", GAME_MEMBER(NetworkConsoleBase_HandlePacket)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleBase_Construct), "auto_network", "NetworkConsoleBase_Construct", GAME_MEMBER(NetworkConsoleBase_Construct)},
    {EXE_ROW(fn::network::BSP_cNetworkConsole_Construct), "auto_network", "cNetworkConsole_Construct", GAME_MEMBER(cNetworkConsole_Construct)},
    {EXE_ROW(fn::network::cNetworkConsole_IsEthernetLinkUp), "auto_network", "cNetworkConsole_IsEthernetLinkUp", GAME_STDCALL(cNetworkConsole_IsEthernetLinkUp)},
    {EXE_ROW(fn::network::BSP_SessionTransport_EnqueueDirect), "auto_network", "SessionTransport_EnqueueDirect", GAME_MEMBER(SessionTransport_EnqueueDirect)},
    {EXE_ROW(fn::network::BSP_SessionTransport_EnqueueNormal), "auto_network", "SessionTransport_EnqueueNormal", GAME_MEMBER(SessionTransport_EnqueueNormal)},
    {EXE_ROW(fn::network::BSP_cNetworkConsole_OpenSockets), "auto_network", "cNetworkConsole_OpenSockets", GAME_MEMBER(cNetworkConsole_OpenSockets)},
};
extern "C" const x32::Fn k3a_00A38DA0 = GAME_MEMBER(Session_SpawnPlayerVehicles); extern "C" void k3_00A38DA0(x32::Cpu& c) { k3a_00A38DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39060 = GAME_MEMBER(NetworkConsoleBase_HandlePacket); extern "C" void k3_00A39060(x32::Cpu& c) { k3a_00A39060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A390E0 = GAME_MEMBER(cNetworkConsole_Construct); extern "C" void k3_00A390E0(x32::Cpu& c) { k3a_00A390E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39120 = GAME_MEMBER(SessionTransport_EnqueueDirect); extern "C" void k3_00A39120(x32::Cpu& c) { k3a_00A39120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39160 = GAME_MEMBER(SessionTransport_EnqueueNormal); extern "C" void k3_00A39160(x32::Cpu& c) { k3a_00A39160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39300 = GAME_MEMBER(cNetworkConsole_OpenSockets); extern "C" void k3_00A39300(x32::Cpu& c) { k3a_00A39300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FFF60 = GAME_MEMBER(function_9FFF60); extern "C" void k3_009FFF60(x32::Cpu& c) { k3a_009FFF60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A390B0 = GAME_MEMBER(NetworkConsoleBase_Construct); extern "C" void k3_00A390B0(x32::Cpu& c) { k3a_00A390B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
