// xnetworka42010e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka42010e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka42010e {
namespace {
// A42010
bool MNetworkClientXLive_ConnectToServer(MNetworkClientXLive* self, s32 extra, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    exe::function_4254B0(extra, kText_MNetworkClientXLive_ConnectToServerInner);
    exe::XLiveHostInfo_Assign(&self->field_9D8, local2);
    auto* object = &self->field_9DC;
    self->field_961 = 0;
    Object_5 local{};
    const s32 result = exe::function_A4D48E(&self->field_9F4, object, &local);
    const s32 value_4 = object->field_4;
    const s32 value_0 = local.field_0;
    self->field_908 = object->field_0;
    part<s32>(local.items_8, 2) = 0;
    local.field_E = 0;
    self->field_90C = value_4;
    local.field_12 = 0;
    local.field_16 = 0;
    part<u16>(local.items_8, 0) = 2;
    at<s32>(&local, 12) = value_0;
    part<u16>(local.items_8, 2) = u16(exe::function_A4D494(1000));
    if (result != 0) return false;
    auto* bsp = &self->field_C8;
    self->field_948 = 1;
    exe::cNetworkClient_SetServerAddress(bsp, as<Object_6>(local.items_8));
    callVirtual(self->field_4.get(), 3, {&local2, &local.field_4});
    exe::cNetworkClient_SendConnect(bsp, local2, local.field_4);
    exe::free(local2);
    return true;
}

// A42170
void MNetworkServerXLive_Create(MNetworkServerXLive* self, Ref<Object_9>* to, u32, u32, u32) {
    auto* allocate2 = as<MNetworkServerXLive>(allocate(2336u));
    Object_9* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MNetworkServerXLive_Construct(allocate2, self);
    }
    (*to).address = addressOf(construct);
    callVirtual(construct, 1);
}

// A422C0
void MNetworkServerXLive_RemovePeer(MNetworkServerXLive* self, s32 arg1) {
    s32 local{};
    local = arg1;
    const s32 local2 = local;
    local = local2;
    exe::STL_ListInt_RemoveValue(&self->field_90C, &local);
    exe::MNetwork_QueuePeerRemoval(self, local2);
}

// A422F0
// to polish: 6 places without a name
Object_10* MNetworkServerXLive_DisconnectPeers(MNetworkServerXLive* self, s32 arg1) {
    if (arg1 != 0) {
        const s32 result = callVirtual<s32>(self, 1 /* StartHostingAndSetState2 */, {arg1});
        return call<Object_10*>(u32(at<s32>(pointer<u8>(at<s32>(self, -164)), 8)), advance(self, -164), {result});
    }
    auto* child_0 = self->field_868.field_4->field_0.get();
    auto* object = &self->field_868;
    self->field_874.address = addressOf(object);
    self->field_878.address = addressOf(child_0);
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (self->field_878.get() == child_4) break;
        call(u32(at<s32>(pointer<u8>(at<s32>(self, -164)), 8)), advance(self, -164), {self->field_878->field_8});
        self->field_878.address = self->field_878->field_0.address;
    }
    auto* child_42 = object->field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    object->field_8 = 0;
    Object_10* child_03{};
    if (child_02 == object->field_4.get()) {
        child_03 = child_02;
    }
    else {
        for (;;) {
            child_03 = child_02->field_0.get();
            exe::free_BF65AC(child_02);
            if (child_03 == object->field_4.get()) break;
            child_02 = child_03;
        }
    }
    self->field_81A = 1;
    return child_03;
}

// A42480
void MNetworkClientXLive_PostPeerAddressMessage(MNetworkClientXLive* self, s32 arg1, s32 arg2, Object_11* object, Object_12* object2, s32 arg5) {
    auto* allocate2 = as<LanHostRecord>(allocate(100u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_18 = 0;
        allocate2->field_1C = 15;
        allocate2->field_8 = 0;
        allocate2->field_20 = 0;
        allocate2->field_0 = kTable_MNetworkClientXLive;
    }
    allocate2->field_24 = object->field_0;
    allocate2->field_28 = object->field_4;
    allocate2->field_2C = object2->field_0;
    allocate2->field_30 = object2->field_4;
    allocate2->field_34 = object2->field_8;
    allocate2->field_38 = object2->field_C;
    std::memcpy(&allocate2->field_3C, pointer<void>(arg5), 36u);
    exe::MNetworkClient_PushPendingHost(advance(self, -200), allocate2);
    exe::LanHostRecord_SetBlob88(allocate2, arg1, arg2);
}

// A42510
XLiveTaskStub* XLiveTaskStub_Construct(XLiveTaskStub* self) {
    self->field_0 = kTable_XLiveTaskStubPair;
    return self;
}

// A42690
bool XLiveSystem_IsEthernetLinkUp() {
    return exe::function_A4D4CA() != 0;
}

// A426A0
void* XLiveSystem_GetPlayerList(XLiveSystem* self) {
    const bool result = callVirtual<bool>(self, 103 /* IsSystemLinkMode */);
    void* p = &self->field_10C;
    if (result) return p;
    void* p2 = &self->field_100;
    return p2;
}

// A426C0
void* XLiveSystem_GetLanPlayerList(XLiveSystem* self) {
    return &self->field_10C;
}

// A426D0
void* XLiveSystem_GetBlock174(XLiveSystem* self) {
    return &self->field_174;
}

// A42710
bool XLiveSystem_SetQosListen(XLiveSystem* self, s32 arg1) {
    if (callVirtual<bool>(self, 96 /* IsSessionActive */)) {
        if (u8(arg1) == 0) {
            if (self->field_21C8 != 0) {
                callVirtual(self, 21 /* ArmCountdown */);
                const s32 global_E0E3F0 = g_E0E3F0;
                u16* p = pointer<u16>(global_E0E3F0 + 2);
                const s32 value = addressOf(p + 1);
                for (;;) {
                    auto* p2 = p + 1;
                    if (*p == 0) {
                        exe::XLiveSession_StartQosListen(&self->field_2098, global_E0E3F0 + 1, (s32(addressOf(p2)) - value >> 1) * 2, 0);
                        return true;
                    }
                    p = p2;
                }
            }
        }
        else if (self->field_21C8 == 0) {
            exe::XLiveSession_StopQosListen(&self->field_2098);
            return true;
        }
    }
    return false;
}

// A427A0
bool XLiveSystem_DeleteSession(XLiveSystem* self, u32) {
    if (self->field_85 != 0) callVirtual(self, 22 /* OnCountdownExpired */);
    exe::XLiveSession_Delete(&self->field_2098);
    self->field_220E = 0;
    return true;
}

// ---- functions whose arguments come in registers
void enter_A42010(Cpu& c) { enterPrivate(c, 1, [&] { return MNetworkClientXLive_ConnectToServer(incoming<MNetworkClientXLive*>(c.ecx), incoming<s32>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServer), "auto_network", "MNetworkClientXLive_ConnectToServer", enter_A42010},
    {EXE_ROW(fn::network::BSP_MNetworkServerXLive_Create), "auto_network", "MNetworkServerXLive_Create", GAME_REGISTERS(MNetworkServerXLive_Create)},
    {EXE_ROW(fn::network::MNetworkServerXLive_RemovePeer), "auto_network", "MNetworkServerXLive_RemovePeer", GAME_MEMBER(MNetworkServerXLive_RemovePeer)},
    {EXE_ROW(fn::network::MNetworkServerXLive_DisconnectPeers), "auto_network", "MNetworkServerXLive_DisconnectPeers", GAME_MEMBER(MNetworkServerXLive_DisconnectPeers)},
    {EXE_ROW(fn::network::MNetworkClientXLive_PostPeerAddressMessage), "auto_network", "MNetworkClientXLive_PostPeerAddressMessage", GAME_MEMBER(MNetworkClientXLive_PostPeerAddressMessage)},
    {EXE_ROW(fn::ai::BSP_XLiveTaskStub_Construct), "auto_network", "XLiveTaskStub_Construct", GAME_MEMBER(XLiveTaskStub_Construct)},
    {EXE_ROW(fn::network::XLiveSystem_IsEthernetLinkUp), "auto_network", "XLiveSystem_IsEthernetLinkUp", GAME_STDCALL(XLiveSystem_IsEthernetLinkUp)},
    {EXE_ROW(fn::network::XLiveSystem_GetPlayerList), "auto_network", "XLiveSystem_GetPlayerList", GAME_MEMBER(XLiveSystem_GetPlayerList)},
    {EXE_ROW(fn::network::XLiveSystem_GetLanPlayerList), "auto_network", "XLiveSystem_GetLanPlayerList", GAME_MEMBER(XLiveSystem_GetLanPlayerList)},
    {EXE_ROW(fn::network::XLiveSystem_GetBlock174), "auto_network", "XLiveSystem_GetBlock174", GAME_MEMBER(XLiveSystem_GetBlock174)},
    {EXE_ROW(fn::network::XLiveSystem_SetQosListen), "auto_network", "XLiveSystem_SetQosListen", GAME_MEMBER(XLiveSystem_SetQosListen)},
    {EXE_ROW(fn::network::XLiveSystem_DeleteSession), "auto_network", "XLiveSystem_DeleteSession", GAME_MEMBER(XLiveSystem_DeleteSession)},
};
extern "C" const x32::Fn k3a_00A42170 = GAME_REGISTERS(MNetworkServerXLive_Create); extern "C" void k3_00A42170(x32::Cpu& c) { k3a_00A42170(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
