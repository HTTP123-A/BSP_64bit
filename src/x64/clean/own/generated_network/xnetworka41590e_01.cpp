// xnetworka41590e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka41590e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka41590e {
namespace {
// A41590
s32* MNetworkClientXLive_GetHostInfo(MNetworkClientXLive* self) {
    return &self->field_9D8;
}

// A415A0
void MNetworkClientXLive_SetState2(MNetworkClientXLive* self) {
    at<s32>(self, -180) = 2;
}

// A415B0
void MNetworkClientXLive_Destruct(MNetworkClientXLive* self) {
    auto* bsp = &self->field_C8;
    self->field_0 = kTable_MNetworkClientXLive;
    bsp->model = kTable_MNetworkClientXLive_;
    exe::MNetworkClient_ClearHostLists(self);
    if (self->field_948 != 0) self->field_948 = 0;
    if (self->field_961 != 0) {
        exe::function_A4D488(&self->field_959);
        self->field_961 = 0;
    }
    self->field_9D8 = kTable_CG;
    exe::cNetworkClient_Destruct(bsp);
    exe::MNetworkClient_Destruct(self);
}

// A41660
void MNetworkClientXLive_Open(MNetworkClientXLive* self) {
    exe::cNetworkClient_Open(&self->field_C8, 1000);
    self->field_14 = 1;
    auto* object_4 = g_F8A2FC.get();
    if (object_4 && callVirtual<bool>(object_4, 102)) {
        auto* object = as<Object_7>(as<Object_6>(g_E188A8->items_650));
        object->field_59 = u8(callVirtual<s32>(g_F8A2FC.get(), 12));
    }
}

// A416B0
// to be polished: plain form, because: argument nobody takes at A4183C
void enter_A416B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    word1C = ebx;
    word20 = ebp;
    word24 = esi;
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0x948), right = 0, result = u8(left - right); zero = result == 0; }
    word28 = edi;
    if (zero) goto atA416F3;
    if (memory<u8>(esi + 0x961) == 0) goto atA416EC;
    edi = esi + 0x959;
    word2C = edi;
    word30 = game::exe::var::text::x_x_x_x_x_x_x_x_Unreg_key_MNetworkClient;
    enter(c, entry - 0x30, game::exe::fn::planes::complain, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x2C);
    word2C = edi;
    enter(c, entry - 0x2C, game::exe::fn::network::fn_A4D488, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x35);
    memory<u8>(esi + 0x961) = u8(0);
atA416EC:
    memory<u8>(esi + 0x948) = u8(0);
atA416F3:
    edi = arg1;
    eax = edi + 0x2C;
    word2C = eax;
    ebp = edi + 0x24;
    word30 = ebp;
    enter(c, entry - 0x30, game::exe::fn::other::XNetRegisterKey, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x54);  // XNetRegisterKey
    ecx = entry - 0x18;
    word2C = ecx;
    word30 = ebp;
    ebx = edi + 0x3C;
    word34 = ebx;
    enter(c, entry - 0x34, game::exe::fn::network::fn_A4D48E, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x63);
    if (eax != 0) goto atA41830;
    setLow(ebx, 1);
    memory<u8>(esi + 0x948) = u8(u8(ebx));
    edx = memory<u32>(ebp);
    memory<u32>(esi + 0x959) = edx;
    eax = memory<u32>(ebp + 4);
    memory<u32>(esi + 0x95D) = eax;
    ecx = memory<u8>(esi + 0x960);
    edx = memory<u8>(esi + 0x95F);
    eax = memory<u8>(esi + 0x95E);
    word2C = ecx;
    ecx = memory<u8>(esi + 0x95D);
    word30 = edx;
    edx = memory<u8>(esi + 0x95C);
    word34 = eax;
    eax = memory<u8>(esi + 0x95B);
    word38 = ecx;
    ecx = memory<u8>(esi + 0x95A);
    word3C = edx;
    edx = memory<u8>(esi + 0x959);
    word40 = eax;
    word44 = ecx;
    word48 = edx;
    word4C = game::exe::var::text::x_x_x_x_x_x_x_x_RegiseterKey_MNetworkCli;
    memory<u8>(esi + 0x961) = u8(u8(ebx));
    enter(c, entry - 0x4C, game::exe::fn::planes::complain, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0xD5);
    eax = 0;
    word10 = eax;
    wordC = eax;
    word8 = eax;
    word4 = eax;
    eax = word18;
    word2C = 0x3E8u;
    part<u16>(word10, 0) = u16(2);
    wordC = eax;
    enter(c, entry - 0x2C, game::exe::fn::network::fn_A4D494, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x103);
    ecx = entry - 0x10;
    edi = esi + 0xC8;
    word2C = ecx;
    ecx = edi;
    part<u16>(word10, 2) = u16(u16(eax));
    enter(c, entry - 0x2C, game::exe::fn::network::BSP_cNetworkClient_SetServerAddress, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x11A);  // cNetworkClient_SetServerAddress
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0xC);
    eax = entry - 0x14;
    word2C = eax;
    eax = entry + 4;
    word30 = eax;
    enter(c, entry - 0x30, edx, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x12E);
    eax = word14;
    ecx = arg1;
    word2C = eax;
    word30 = ecx;
    ecx = edi;
    enter(c, entry - 0x30, game::exe::fn::network::BSP_cNetworkClient_SendConnect, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x13F);  // cNetworkClient_SendConnect
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x30);
    ecx = esi;
    enter(c, entry - 0x28, eax, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x148);
    ecx = arg1;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::crt::free, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x152);  // _free_00bf6989
    edx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(edx + 0x207C);
    ecx = 6;
    if (memory<u32>(eax + 0x9C) == ecx) goto atA41824;
    memory<u32>(eax + 0x9C) = ecx;
atA41824:
    edi = word28;
    esi = word24;
    ebp = word20;
    setLow(eax, u8(ebx));
    ebx = word1C;
    c.esp = entry + 8; return;
atA41830:
    eax = memory<u8>(edi + 0x4B);
    ecx = memory<u8>(edi + 0x4A);
    edx = memory<u8>(edi + 0x49);
    word2C = eax;
    eax = memory<u8>(edi + 0x48);
    word30 = ecx;
    ecx = memory<u8>(edi + 0x47);
    word34 = edx;
    edx = memory<u8>(edi + 0x46);
    word38 = eax;
    eax = memory<u8>(edi + 0x3F);
    word3C = ecx;
    ecx = memory<u8>(edi + 0x3E);
    word40 = edx;
    edx = memory<u8>(edi + 0x3D);
    word44 = eax;
    eax = memory<u8>(ebx);
    word48 = ecx;
    word4C = edx;
    word50 = eax;
    word54 = game::exe::var::text::NETWORK_ConnectToServerInner_To_d_d_d_d;
    enter(c, entry - 0x54, game::exe::fn::planes::complain, game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner + 0x1BB);
    edi = word28;
    esi = word24;
    ebp = word20;
    setLow(eax, 0);
    ebx = word1C;
    c.esp = entry + 8; return;
}

// A41880
// to polish: 2 places without a name
XLiveHostInfo* XLiveHostInfo_Assign(XLiveHostInfo* self, Object_11* source) {
    self->field_4 = source->field_4;
    self->field_8 = source->field_8;
    self->field_C = source->field_C;
    self->field_10 = source->field_10;
    self->field_14 = source->field_14;
    self->field_18 = source->field_18;
    std::memcpy(&self->field_1C, &source->field_1C, 36u);
    auto* object = as<Object_9>(self->items_40);
    const s32 value = s32(addressOf(source) - addressOf(self));
    s32 value2 = 20;
    for (;;) {
        object->field_0 = at<u16>(object, value);
        object = advance(object, 2);
        const s32 value3 = value2 - 1;
        if (value2 == 1) break;
        value2 = value3;
    }
    auto* object2 = as<Object_10>(self->items_68);
    s32 value4 = 16;
    for (;;) {
        object2->field_0 = at<u16>(object2, value);
        object2 = advance(object2, 2);
        const s32 value5 = value4 - 1;
        if (value4 == 1) return self;
        value4 = value5;
    }
}

// A41900
void MNetworkClientXLive_Disconnect(MNetworkClientXLive* self, s32 extra) {
    exe::function_4254B0(extra);
    exe::function_4254B0(extra);
    exe::cNetworkClient_DisconnectFromServer(&self->field_C8);
    self->field_14 = 1;
    if (self->field_948 == 0 || self->field_961 == 0) return;
    const s32 value_95E = self->field_95E;
    const s32 value_95D = self->field_95D;
    const s32 value_3 = self->field_959.field_3;
    const s32 value_2 = self->field_959.field_2;
    const s32 value_1 = self->field_959.field_1;
    const s32 value_0 = self->field_959.field_0;
    exe::function_4254B0_9(value_1, kText_x_x_x_x_x_x_x_x_Unregister_Key_by_MNetwo, value_0, value_1, value_2, value_3, value_95D, value_95E, self->field_95F, self->field_960);
    exe::function_A4D488(&self->field_959);
    self->field_961 = 0;
}

// A419B0
// to polish: 8 places without a name
void SessionTransport_DeliverClient(MNetworkClientXLive* self, Object_12* object, Object_13* object2, s32 arg3) {
    if (arg3 == 0) {
        const s32 value_0 = object2->field_0;
        const s32 value = ((object2->field_C & 7) != 0) - value_0 + object2->field_8;
        exe::SessionTransport_EnqueueNormal(&self->field_C8, 5, self->field_93C, value_0, value);
        const s32 value_D6C = object->field_D6C;
        const s32 value2 = ((object2->field_C & 7) != 0) - object2->field_0 + object2->field_8;
        at<s32>(self, value_D6C * 8 + 76) += value2;
        return;
    }
    const s32 value3 = arg3 - 1;
    if (arg3 != 1) {
        if (value3 == 1) {
            const s32 value_02 = object2->field_0;
            const s32 value4 = ((object2->field_C & 7) != 0) + object2->field_8 - value_02;
            exe::SessionTransport_EnqueueDirect(&self->field_C8, 5, object, value_02, value4);
        }
        return;
    }
    const s32 value_03 = object2->field_0;
    const s32 value5 = ((object2->field_C & 7) != 0) - value_03 + object2->field_8;
    exe::SessionTransport_EnqueueNormal(&self->field_C8, 6, self->field_93C, value_03, value5);
    const s32 value_D6C2 = object->field_D6C;
    const s32 value6 = ((object2->field_C & 7) != 0) - object2->field_0 + object2->field_8;
    at<s32>(self, value_D6C2 * 8 + 80) += value6;
}

// A41AB0
// to polish: 8 places without a name
void SessionTransport_DeliverHost(MNetworkServerXLive* self, Object_12* object, Object_16* object2, s32 arg3) {
    if (arg3 == 0) {
        const s32 value_0 = object2->field_0;
        const s32 value = ((object2->field_C & 7) != 0) - value_0 + object2->field_8;
        exe::SessionTransport_EnqueueNormal(&self->field_A4, 5, object, value_0, value);
        const s32 value_D6C = object->field_D6C;
        const s32 value2 = ((object2->field_C & 7) != 0) - object2->field_0 + object2->field_8;
        at<s32>(self, value_D6C * 8 + 76) += value2;
        return;
    }
    const s32 value3 = arg3 - 1;
    if (arg3 != 1) {
        if (value3 == 1) {
            const s32 value_02 = object2->field_0;
            const s32 value4 = ((object2->field_C & 7) != 0) + object2->field_8 - value_02;
            exe::SessionTransport_EnqueueDirect(&self->field_A4, 5, object, value_02, value4);
        }
        return;
    }
    const s32 value_03 = object2->field_0;
    const s32 value5 = ((object2->field_C & 7) != 0) - value_03 + object2->field_8;
    exe::SessionTransport_EnqueueNormal(&self->field_A4, 6, object, value_03, value5);
    const s32 value_D6C2 = object->field_D6C;
    const s32 value6 = ((object2->field_C & 7) != 0) - object2->field_0 + object2->field_8;
    at<s32>(self, value_D6C2 * 8 + 80) += value6;
}

// A41C70
void MNetworkClientXLive_Create(MNetworkClientXLive* self, Ref<Object_17>* to, u32, u32) {
    auto* allocate2 = as<MNetworkClientXLive>(allocate(2656u));
    Object_17* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MNetworkClientXLive_Construct(allocate2, self);
    }
    (*to).address = addressOf(construct);
    callVirtual(construct, 1);
}

// A41CE0
MNetworkServerXLive* MNetworkServerXLive_Construct(MNetworkServerXLive* self, s32 argument2) {
    exe::MNetwork_Construct(self, argument2);
    self->field_0 = kTable_MNetworkServerXLive;
    if (self->field_9C != 1) self->field_9C = 1;
    self->field_A0 = 0;
    auto* sessionTransport = &self->field_A4;
    exe::cNetworkServer_Construct(sessionTransport);
    sessionTransport->field_0 = kTable_MNetworkServerXLive_;
    self->field_0 = kTable_MNetworkServerXLive__;
    return self;
}

// A41D80
// to polish: 8 places without a name
void MNetworkServerXLive_StartHosting(MNetworkServerXLive* self) {
    exe::cNetworkServer_Open(&self->field_A4, 8, 1000);
    auto* allocate2 = as<Object_19>(allocate(152u));
    auto* object_5 = g_E188A8.get();
    auto* object = as<Object_20>(advance(object_5, 1696));
    if (part<s32>(object_5->items_650, 80) == 0) object = as<Object_20>(advance(object_5, 1676));
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_F8AC00;
    exe::strncpy(allocate2, value_4, 32);
    u32 global_F88A34 = g_F88A34;
    if (global_F88A34 >= 5u) global_F88A34 = 5u;
    s32 global_F88A38 = g_F88A38;
    if (global_F88A38 == 0) global_F88A38 = game::exe::var::data::data_F8AC00;
    exe::strncpy(allocate2->items_20, global_F88A38, global_F88A34);
    allocate2->items_20[s32(global_F88A34)] = 0;
    allocate2->field_1F = 0;
    auto* object_52 = g_E188A8.get();
    const s32 value = part<s32>(object_52->items_650, 76);
    part<s32>(allocate2->items_20, 8) = part<s32>(object_52->items_650, 72);
    part<s32>(allocate2->items_20, 12) = value;
    allocate2->field_59 = u8(g_E188A8->items_650[89]);
    auto* object_4 = g_F8A2FC.get();
    if (object_4 && callVirtual<bool>(object_4, 102)) {
        allocate2->field_59 = u8(callVirtual<s32>(g_F8A2FC.get(), 12));
        auto* object2 = as<Object_6>(g_E188A8->items_650);
        object2->field_59 = u8(callVirtual<s32>(g_F8A2FC.get(), 12));
    }
    allocate2->field_58 = 0;
    const u32 value_73C = g_E188A8->field_73C;
    auto* sessionTarget_358 = g_F8ABE8->sessionTarget_358.get();
    Object_18 local{};
    local.field_0 = value_73C;
    local.sessionTarget_4.address = addressOf(sessionTarget_358);
    auto* object3 = addressOf(sessionTarget_358) < value_73C ? &local : as<Object_18>(&local.sessionTarget_4);
    allocate2->field_50 = object3->field_0;
    auto* sessionTarget_740 = g_E188A8->sessionTarget_740.get();
    const u32 value_35C = g_F8ABE8->field_35C;
    local.sessionTarget_4.address = addressOf(sessionTarget_740);
    local.field_0 = value_35C;
    auto* object4 = value_35C < addressOf(sessionTarget_740) ? as<Object_18>(&local.sessionTarget_4) : &local;
    allocate2->field_54 = object4->field_0;
    exe::strncpy(&allocate2->field_32, exe::GameSettings_GetLanguageName(game::exe::var::settingsObject), 16);
    auto* object_53 = g_E188A8.get();
    const s32 value_72C = object_53->field_72C;
    allocate2->field_48 = object_53->field_728;
    allocate2->field_4C = value_72C;
    auto* allocate3 = as<SessionTarget>(allocate(3520u));
    local.sessionTarget_4.address = addressOf(allocate3);
    if (!allocate3) {
        allocate3 = nullptr;
    }
    else {
        exe::SessionTarget_Construct(allocate3, allocate2, 152);
        allocate3->field_0 = kTable_Session;
    }
    local.field_E = 0;
    local.field_12 = 0;
    local.field_16 = 0;
    local.field_1A = 0;
    exe::function_A4D48E(&self->field_8C0, &self->field_8E4, &local.field_8);
    const s32 value_8 = local.field_8;
    local.field_C = 2;
    const s32 result = exe::function_A4D494(1000);
    const s32 value2 = at<s32>(&local, 24);
    part<u16>(local.field_E, 0) = u16(result);
    const s32 value3 = at<s32>(&local, 20);
    allocate3->field_D74 = at<s32>(&local, 12);
    allocate3->field_D78 = value_8;
    allocate3->field_D7C = value3;
    allocate3->field_D80 = value2;
    exe::MNetwork_QueueIncomingPeer(self, allocate3);
}

// ---- functions whose arguments come in registers
void enter_A41900(Cpu& c) { enterPrivate(c, 0, [&] { return MNetworkClientXLive_Disconnect(incoming<MNetworkClientXLive*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::MNetworkClientXLive_GetHostInfo), "auto_network", "MNetworkClientXLive_GetHostInfo", GAME_MEMBER(MNetworkClientXLive_GetHostInfo)},
    {EXE_ROW(fn::network::MNetworkClientXLive_SetState2), "auto_network", "MNetworkClientXLive_SetState2", GAME_MEMBER(MNetworkClientXLive_SetState2)},
    {EXE_ROW(fn::network::MNetworkClientXLive_Destruct), "auto_network", "MNetworkClientXLive_Destruct", GAME_MEMBER(MNetworkClientXLive_Destruct)},
    {EXE_ROW(fn::network::MNetworkClientXLive_Open), "auto_network", "MNetworkClientXLive_Open", GAME_MEMBER(MNetworkClientXLive_Open)},
    {s32(game::exe::fn::network::BSP_MNetworkClientXLive_ConnectToServerInner), "auto_network", "MNetworkClientXLive_ConnectToServerInner", enter_A416B0},
    {EXE_ROW(fn::network::BSP_XLiveHostInfo_Assign), "auto_network", "XLiveHostInfo_Assign", GAME_MEMBER(XLiveHostInfo_Assign)},
    {s32(game::exe::fn::network::BSP_MNetworkClientXLive_Disconnect), "auto_network", "MNetworkClientXLive_Disconnect", enter_A41900},
    {EXE_ROW(fn::network::SessionTransport_DeliverClient), "auto_network", "SessionTransport_DeliverClient", GAME_MEMBER(SessionTransport_DeliverClient)},
    {EXE_ROW(fn::network::SessionTransport_DeliverHost), "auto_network", "SessionTransport_DeliverHost", GAME_MEMBER(SessionTransport_DeliverHost)},
    {EXE_ROW(fn::network::BSP_MNetworkClientXLive_Create), "auto_network", "MNetworkClientXLive_Create", GAME_REGISTERS(MNetworkClientXLive_Create)},
    {EXE_ROW(fn::network::BSP_MNetworkServerXLive_Construct), "auto_network", "MNetworkServerXLive_Construct", GAME_MEMBER(MNetworkServerXLive_Construct)},
    {EXE_ROW(fn::network::MNetworkServerXLive_StartHosting), "auto_network", "MNetworkServerXLive_StartHosting", GAME_MEMBER(MNetworkServerXLive_StartHosting)},
};
extern "C" const x32::Fn k3a_00A41C70 = GAME_REGISTERS(MNetworkClientXLive_Create); extern "C" void k3_00A41C70(x32::Cpu& c) { k3a_00A41C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A41CE0 = GAME_MEMBER(MNetworkServerXLive_Construct); extern "C" void k3_00A41CE0(x32::Cpu& c) { k3a_00A41CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A41880 = GAME_MEMBER(XLiveHostInfo_Assign); extern "C" void k3_00A41880(x32::Cpu& c) { k3a_00A41880(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
