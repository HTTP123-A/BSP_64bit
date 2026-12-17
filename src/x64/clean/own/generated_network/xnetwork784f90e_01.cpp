// xnetwork784f90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork784f90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork784f90e {
namespace {
// 784F90
MNetwork* MNetwork_Construct(MNetwork* self, Object_3* object) {
    auto* length_error_std = &self->field_8;
    self->field_0 = kTable_MNetwork;
    self->field_4.address = addressOf(object);
    length_error_std->field_4.address = addressOf(exe::function_784040());
    length_error_std->field_8 = 0;
    auto* length_error_std2 = &self->field_18;
    length_error_std2->field_4.address = addressOf(exe::function_784040());
    length_error_std2->field_8 = 0;
    auto* length_error_std3 = &self->field_28;
    length_error_std3->field_4.address = addressOf(exe::function_784040());
    length_error_std3->field_8 = 0;
    auto* length_error_std4 = &self->field_38;
    length_error_std4->field_4.address = addressOf(exe::function_7840B0());
    length_error_std4->field_8 = 0;
    self->field_14 = 0;
    part<u8>(self->items_8C, 8) = 1;
    self->field_34.address = addressOf(exe::CriticalSection_Create());
    self->field_24.address = addressOf(exe::CriticalSection_Create());
    self->field_44.address = addressOf(exe::CriticalSection_Create());
    self->items_8C[1] = 0;
    self->items_8C[0] = 0;
    self->field_48 = 0.0f;
    self->field_50 = 0;
    self->field_4C = 0;
    self->field_58 = 0;
    self->field_54 = 0;
    self->field_60 = 0;
    self->field_5C = 0;
    self->field_68 = 0;
    self->field_64 = 0;
    self->field_70 = 0;
    self->field_6C = 0;
    self->field_78 = 0;
    self->field_74 = 0;
    self->field_80 = 0;
    self->field_7C = 0;
    self->field_88 = 0;
    self->field_84 = 0;
    return self;
}

// 7850E0
// to polish: block left with break
void MNetworkClient_CheckServerSilence(MNetworkClient* self, float seconds) {
    if (self->field_9C >= 7) {
        float result{};
        do {
            if (self->field_10 != 0) {
                auto* child_C = self->field_C.get();
                auto* child_C2 = (*child_C).get();
                const s32 value_8 = child_C2->field_8;
                if (value_8 != 0) {
                    result = exe::NetworkConsoleSend_SecondsSinceChannelTimeByIpv4(g_F8ABDC, value_8 + 3444);
                    break;
                }
            }
            result = 999.0f;
        } while (false);
        auto* game2 = g_E188A8.get();
        if (game2 && result > 1.2f) {
            exe::Game_ShowHighLatencyWarning(game2);
            if (result > seconds) callVirtual(g_E188A8->field_207C.get(), 15);
        }
    }
}

// 785170
void MNetworkClient_ClearHostLists(MNetworkClient* self) {
    auto* child_C0 = self->field_C0.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_C0});
    ++child_C0->field_18;
    auto* child_4 = self->field_A0.field_4.get();
    auto* object = &self->field_A0;
    for (;;) {
        auto* child_8 = object->field_8.get();
        if (child_4 == child_8) break;
        auto* child_0 = child_4->items_0[0].get();
        if (child_0) callVirtual(child_0, 0, {1});
        child_4 = advance(child_4, 4);
    }
    auto* child_82 = object->field_8.get();
    auto* child_42 = object->field_4.get();
    if (child_42 != child_82) {
        const s32 value = s32(object->field_8.address - addressOf(child_82)) >> 2;
        const s32 value2 = value * 4;
        auto* object2 = advance(child_42, value2);
        if (value > 0) exe::memmove_s(child_42, value2, child_82, value2);
        object->field_8.address = addressOf(object2);
    }
    auto* child_43 = self->field_B0.field_4.get();
    auto* pointerVector = &self->field_B0;
    for (;;) {
        auto* child_83 = pointerVector->field_8.get();
        if (child_43 == child_83) break;
        auto* child_02 = child_43->field_0.get();
        if (child_02) callVirtual(child_02, 0, {1});
        child_43 = advance(child_43, 4);
    }
    auto* child_84 = pointerVector->field_8.get();
    auto* child_44 = pointerVector->field_4.get();
    if (child_44 != child_84) {
        const s32 value3 = s32(pointerVector->field_8.address - addressOf(child_84)) >> 2;
        const s32 value4 = value3 * 4;
        auto* object3 = advance(child_44, value4);
        if (value3 > 0) exe::memmove_s(child_44, value4, child_84, value4);
        pointerVector->field_8.address = addressOf(object3);
    }
    auto* child_C02 = self->field_C0.get();
    --child_C02->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_C02});
}

// 785330
s32 MNetworkClient_ClearHostsAndBeginLanSearch(MNetworkClient* self, s32 arg1, s32 arg2) {
    exe::MNetworkClient_ClearHostLists(self);
    return callVirtual<s32>(self, 11, {arg1, arg2});
}

// 7853F0
void function_7853F0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 785790
void MNetwork_QueueIncomingPeer(MNetwork* self, SessionTarget* sessionTarget) {
    Ref<SessionTarget> local{};
    local.address = addressOf(sessionTarget);
    auto* child_34 = self->field_34.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_34});
    ++child_34->field_18;
    auto* child_4 = self->field_28.field_4.get();
    auto* result = exe::function_76EA10(child_4, child_4->field_4, &local);
    exe::function_773600(&self->field_28, 1);
    child_4->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
    auto* child_342 = self->field_34.get();
    --child_342->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_342});
}

// 7857F0
void MNetwork_QueuePeerRemoval(MNetwork* self, SessionTarget* sessionTarget) {
    Ref<SessionTarget> local{};
    local.address = addressOf(sessionTarget);
    auto* child_0 = self->field_8.field_4->field_0.get();
    for (;;) {
        if (child_0 == self->field_8.field_4.get()) return;
        if (child_0->sessionTarget_8.get() == local.get()) break;
        child_0 = child_0->field_0.get();
    }
    auto* child_24 = self->field_24.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_24});
    ++child_24->field_18;
    auto* child_02 = self->field_18.field_4->field_0.get();
    auto* length_error_std = &self->field_18;
    bool leave = false;
    for (;;) {
        auto* child_4 = length_error_std->field_4.get();
        if (child_02 == child_4) {
            leave = true;
            break;
        }
        if (child_02->sessionTarget_8.get() == local.get()) break;
        child_02 = child_02->field_0.get();
    }
    Object_5* child_242{};
    if (!leave) {
        child_242 = self->field_24.get();
        --child_242->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_242});
        return;
    }
    auto* child_42 = length_error_std->field_4.get();
    auto* result = exe::function_76EA10(child_42, child_42->field_4, &local);
    exe::function_773600(length_error_std, 1);
    child_42->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
    self->field_48 = 3e+01f;
    child_242 = self->field_24.get();
    --child_242->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_242});
}

// 7858C0
// to polish: block left with break
void MNetwork_ReceivePacket(MNetwork* self, SessionTarget* sessionTarget, s32 arg2, u32 arg3) {
    Object_21& local2 = argumentObject<Object_21>(2);
    auto* child_0 = self->field_8.field_4->field_0.get();
    auto* length_error_std = &self->field_8;
    Object_18 local{};
    local.mNetwork_8.address = addressOf(self);
    auto* child_02 = child_0;
    for (;;) {
        auto* child_4 = length_error_std->field_4.get();
        if (child_02 == child_4) return;
        if (child_02->sessionTarget_8.get() == sessionTarget) break;
        child_02 = child_02->field_0.get();
    }
    const u32 value_4 = local2.field_4;
    const s32 value_0 = local2.field_0;
    exe::function_786C90(child_0, sessionTarget, value_0, value_4);
    local.field_14.field_0 = value_0;
    local.field_18 = value_4;
    local.field_20 = 0u;
    local.field_1C = value_0;
    local.field_10.vtable = kTable_Session;
    local.field_24 = 0;
    exe::BitCursor_ReadUnsignedWord(&local.field_14, &local.field_4, 16);
    exe::BitCursor_ReadUnsignedWord(&local.field_14, &local, 3);
    const s32 value_02 = local.field_0;
    if (u16(value_02) == 0) {
        exe::SessionTarget_UpdateTickHistory(sessionTarget, local.field_4);
    }
    else if (u16(value_02) == 1) {
        auto* game2 = g_E188A8.get();
        ++game2->field_2178;
    }
    const u32 value = u8(local.field_20);
    const bool yes = local.field_0 == 1;
    self->items_8C[yes] += s32(value_4);
    s32 value_03 = local.field_14.field_0;
    if (u32(((value & 7) != 0) - value_03 + local.field_1C) < value_4) {
        Object_17* result{};
        s32 value_04{};
        bool leave{};
        s32 value2{};
        Object_4* child_42{};
        Object_22* fromBitStream{};
        Object_3* child_43{};
        Object_5* child_44{};
        Length_error_std* length_error_std2{};
        s32 global_F876B0{};
        Object_4* child_45{};
        Object_4* child_03{};
        Object_5* child_442{};
        do {
            do {
                fromBitStream = exe::SessionMessage_CreateFromBitStream(&local.field_10);
                if (self->field_48 > 0.0f) {
                    child_03 = self->field_8.field_4->field_0.get();
                    leave = false;
                    for (;;) {
                        child_42 = self->field_8.field_4.get();
                        if (child_03 == child_42) {
                            leave = true;
                            break;
                        }
                        if (sessionTarget == child_03->sessionTarget_8.get()) break;
                        child_03 = child_03->field_0.get();
                        self = local.mNetwork_8.get();
                    }
                    if (leave) {
                        if (fromBitStream) callVirtual(fromBitStream, 0, {1});
                        self = local.mNetwork_8.get();
                        break;
                    }
                    self = local.mNetwork_8.get();
                }
                fromBitStream->sessionTarget_8.address = addressOf(sessionTarget);
                global_F876B0 = g_F876B0;
                value2 = local.field_4 - u16(global_F876B0);
                if (value2 <= 32768) {
                    if (value2 < -32768) value2 += 65536;
                }
                else {
                    value2 -= 65536;
                }
                fromBitStream->field_C = value2 + global_F876B0;
                child_43 = self->field_4.get();
                local2.field_0 = 0;
                callVirtual(child_43, 0, {fromBitStream, &local2});
                value_04 = local2.field_0;
                if (value_04 == 2) {
                    callVirtual(fromBitStream, 0, {1});
                }
                else if (value_04 == 0) {
                    child_44 = self->field_44.get();
                    call(imported(kImport_EnterCriticalSection), 0, {child_44});
                    ++child_44->field_18;
                    length_error_std2 = &self->field_38;
                    local.field_C.address = addressOf(fromBitStream);
                    child_45 = length_error_std2->field_4.get();
                    result = exe::function_7841A0(child_45, child_45->field_4, &local.field_C);
                    exe::function_785350(length_error_std2, 1);
                    child_45->field_4.address = addressOf(result);
                    (*result->field_4.get()).address = addressOf(result);
                    child_442 = self->field_44.get();
                    --child_442->field_18;
                    call(imported(kImport_LeaveCriticalSection), 0, {child_442});
                }
            } while (false);
            value_03 = local.field_14.field_0;
        } while (u32(((local.field_20 & 7) != 0) - value_03 + local.field_1C) < local2.field_4);
    }
    local.field_10.vtable = kTable_Session;
    if (local.field_24 != 0) exe::free(value_03);
}

// 785B80
MNetworkClient* MNetworkClient_Construct(MNetworkClient* self, Object_3* object) {
    exe::MNetwork_Construct(self, object);
    self->table = kTable_MNetworkClient;
    self->field_A0.field_4.address = 0;
    self->field_A0.field_8.address = 0;
    self->field_A0.field_C = 0;
    self->field_B0.field_4.address = 0;
    self->field_B0.field_8.address = 0;
    self->field_BC = 0;
    self->field_C0.address = addressOf(exe::CriticalSection_Create());
    self->field_C4 = 0;
    self->field_9C = 1;
    return self;
}

// 785C10
void MNetwork_AppendPeer(MNetwork* self, SessionTarget* sessionTarget) {
    Ref<SessionTarget> local{};
    local.address = addressOf(sessionTarget);
    auto* child_4 = self->field_8.field_4.get();
    auto* result = exe::function_76EA10(child_4, child_4->field_4, &local);
    exe::function_773600(&self->field_8, 1);
    child_4->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
}

// 785CC0
// to polish: 5 places without a name
void MNetworkClient_MergePendingHosts(MNetworkClient* self) {
    auto* child_C0 = self->field_C0.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_C0});
    ++child_C0->field_18;
    auto* child_4 = self->field_B0.field_4.get();
    auto* pointerVector = &self->field_B0;
    auto* pointerVector2 = pointerVector;
    u32 local[2]{};
    Object_11* child_42{};
    for (;;) {
        auto* child_8 = pointerVector2->field_8.get();
        if (child_4 == child_8) break;
        auto* object = &self->field_A0;
        u32 value = 0u;
        for (;;) {
            child_42 = object->field_4.get();
            if (!child_42 || value >= u32(s32(object->field_8.address - addressOf(child_42)) >> 2)) break;
            if (callVirtual<bool>(self, 13, {at<s32>(object->field_4, s32(value) * 4), child_4->field_0})) break;
            ++value;
        }
        auto* child_43 = object->field_4.get();
        const u32 value2 = child_43 ? u32(s32(object->field_8.address - addressOf(child_43)) >> 2) : 0u;
        if (value == value2) {
            auto* child_44 = object->field_4.get();
            const u32 value3 = child_44 ? u32(s32(object->field_8.address - addressOf(child_44)) >> 2) : 0u;
            if (child_44 && value3 < u32(object->field_C - s32(addressOf(child_44)) >> 2)) {
                auto* child_82 = object->field_8.get();
                child_82->items_0[0].address = child_4->field_0.address;
                object->field_8.address = addressOf(&child_82->field_4);
            }
            else {
                auto* child_83 = object->field_8.get();
                exe::function_785700(object, local, object, child_83, child_4);
            }
        }
        else {
            Object_12* object2 = pointer<Object_12>(at<s32>(object->field_4, s32(value) * 4));
            at<s32>(object->field_4, s32(value) * 4) = child_4->field_0.address;
            if (object2) callVirtual(object2, 0, {1});
        }
        pointerVector2 = &self->field_B0;
        void* p = &child_4->field_4;
        const s32 value4 = s32(self->field_B0.field_8.address - addressOf(p)) >> 2;
        if (value4 > 0) {
            const s32 value5 = value4 * 4;
            exe::memmove_s(child_4, value5, p, value5);
        }
        pointerVector2->field_8.address = addressOf(advance(pointerVector2->field_8.get(), -4));
    }
    auto* child_C02 = self->field_C0.get();
    --child_C02->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_C02});
}

// 785EE0
void MNetworkClient_PushPendingHost(MNetworkClient* self, s32 arg1) {
    s32 local{};
    local = arg1;
    auto* child_C0 = self->field_C0.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_C0});
    ++child_C0->field_18;
    exe::PointerVector_PushBack(&self->field_B0, &local);
    auto* child_C02 = self->field_C0.get();
    --child_C02->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_C02});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MNetwork_Construct), "auto_network", "MNetwork_Construct", GAME_MEMBER(MNetwork_Construct)},
    {EXE_ROW(fn::network::BSP_MNetworkClient_CheckServerSilence), "auto_network", "MNetworkClient_CheckServerSilence", GAME_MEMBER(MNetworkClient_CheckServerSilence)},
    {EXE_ROW(fn::network::BSP_MNetworkClient_ClearHostLists), "auto_network", "MNetworkClient_ClearHostLists", GAME_MEMBER(MNetworkClient_ClearHostLists)},
    {EXE_ROW(fn::network::BSP_MNetworkClient_ClearHostsAndBeginLanSearch), "auto_network", "MNetworkClient_ClearHostsAndBeginLanSearch", GAME_MEMBER(MNetworkClient_ClearHostsAndBeginLanSearch)},
    {EXE_ROW(fn::network::function_7853F0), "auto_network", "function_7853F0", GAME_STDCALL(function_7853F0)},
    {EXE_ROW(fn::network::BSP_MNetwork_QueueIncomingPeer), "auto_network", "MNetwork_QueueIncomingPeer", GAME_MEMBER(MNetwork_QueueIncomingPeer)},
    {EXE_ROW(fn::network::BSP_MNetwork_QueuePeerRemoval), "auto_network", "MNetwork_QueuePeerRemoval", GAME_MEMBER(MNetwork_QueuePeerRemoval)},
    {EXE_ROW(fn::network::BSP_MNetwork_ReceivePacket), "auto_network", "MNetwork_ReceivePacket", GAME_MEMBER(MNetwork_ReceivePacket)},
    {EXE_ROW(fn::network::BSP_MNetworkClient_Construct), "auto_network", "MNetworkClient_Construct", GAME_MEMBER(MNetworkClient_Construct)},
    {EXE_ROW(fn::network::BSP_MNetwork_AppendPeer), "auto_network", "MNetwork_AppendPeer", GAME_MEMBER(MNetwork_AppendPeer)},
    {EXE_ROW(fn::network::BSP_MNetworkClient_MergePendingHosts), "auto_network", "MNetworkClient_MergePendingHosts", GAME_MEMBER(MNetworkClient_MergePendingHosts)},
    {EXE_ROW(fn::network::BSP_MNetworkClient_PushPendingHost), "auto_network", "MNetworkClient_PushPendingHost", GAME_MEMBER(MNetworkClient_PushPendingHost)},
};
extern "C" const x32::Fn k3a_00784F90 = GAME_MEMBER(MNetwork_Construct); extern "C" void k3_00784F90(x32::Cpu& c) { k3a_00784F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007850E0 = GAME_MEMBER(MNetworkClient_CheckServerSilence); extern "C" void k3_007850E0(x32::Cpu& c) { k3a_007850E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00785330 = GAME_MEMBER(MNetworkClient_ClearHostsAndBeginLanSearch); extern "C" void k3_00785330(x32::Cpu& c) { k3a_00785330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007857F0 = GAME_MEMBER(MNetwork_QueuePeerRemoval); extern "C" void k3_007857F0(x32::Cpu& c) { k3a_007857F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00785170 = GAME_MEMBER(MNetworkClient_ClearHostLists); extern "C" void k3_00785170(x32::Cpu& c) { k3a_00785170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00785790 = GAME_MEMBER(MNetwork_QueueIncomingPeer); extern "C" void k3_00785790(x32::Cpu& c) { k3a_00785790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007858C0 = GAME_MEMBER(MNetwork_ReceivePacket); extern "C" void k3_007858C0(x32::Cpu& c) { k3a_007858C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00785B80 = GAME_MEMBER(MNetworkClient_Construct); extern "C" void k3_00785B80(x32::Cpu& c) { k3a_00785B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00785C10 = GAME_MEMBER(MNetwork_AppendPeer); extern "C" void k3_00785C10(x32::Cpu& c) { k3a_00785C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00785CC0 = GAME_MEMBER(MNetworkClient_MergePendingHosts); extern "C" void k3_00785CC0(x32::Cpu& c) { k3a_00785CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00785EE0 = GAME_MEMBER(MNetworkClient_PushPendingHost); extern "C" void k3_00785EE0(x32::Cpu& c) { k3a_00785EE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
