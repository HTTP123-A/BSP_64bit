// xnetwork76d7d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork76d7d0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork76d7d0e {
namespace {
// 76D7D0
// to polish: 3 places without a name
PlayerRecord* Session_FindPlayerByXuid(s32 arg1, s32 arg2) {
    auto* object = as<Object_5>(advance(g_E188A8.get(), 1992));
    s32 value = 0;
    for (;;) {
        auto* playerRecord = as<PlayerRecord>(advance(object, -128));
        if (at<u8>(object, -120) != 0 && object->field_0 == arg1 && object->field_4 == arg2) return playerRecord;
        ++value;
        object = advance(object, 280);
        if (value >= 8) return nullptr;
    }
}

// 76D840
void Session_ClientReceiveAddRemoteVoice(s32 extra, Object_7* object, u32) {
    exe::function_4254B0(extra, kText_P2P_VOICE___ClientReceiveAddRemoteVoice);
    auto* playerByXuid = exe::Session_FindPlayerByXuid(object->field_18, object->field_1C);
    if (playerByXuid) playerByXuid->field_89 = 1;
    callVirtual(g_F8A2FC.get(), 43, {object->field_18, object->field_1C});
}

// 76D890
void Session_ClientReceiveRemoveRemoteVoice(s32 extra, Object_8* object, u32) {
    exe::function_4254B0(extra, kText_P2P_VOICE___ClientReceiveRemoveRemoteVoi);
    auto* playerByXuid = exe::Session_FindPlayerByXuid(object->field_18, object->field_1C);
    if (playerByXuid) playerByXuid->field_89 = 0;
    callVirtual(g_F8A2FC.get(), 44, {object->field_18, object->field_1C});
}

// 76D8E0
void Session_ReceiveMuteRemoteVoice(Session* self, Object_11* object, u32) {
    const s32 value_1C = object->field_1C;
    const s32 value_18 = object->field_18;
    const s32 value_24 = object->field_24;
    const s32 value_20 = object->field_20;
    auto* voiceMuteTable = &self->field_190;
    if (object->field_28 == 0) {
        exe::VoiceMuteTable_ClearMuted(voiceMuteTable, value_18, value_1C, value_20, value_24);
    }
    else {
        exe::VoiceMuteTable_SetMuted(voiceMuteTable, value_18, value_1C, value_20, value_24);
    }
    if (self->transport) {
        const s32 value_182 = object->field_18;
        const s32 value_202 = object->field_20;
        const s32 value_1C2 = object->field_1C;
        const s32 value_242 = object->field_24;
        if (value_182 != value_202 || value_1C2 != value_242) {
            struct { SessionMessage40 part; u8 rest[37]; } sessionMessage40_{};
            SessionMessage40& sessionMessage40 = sessionMessage40_.part;
            auto* buildMuteRemoteVoice = exe::SessionMessage40_BuildMuteRemoteVoice(&sessionMessage40, value_182, value_1C2, value_202, value_242, object->field_28);
            exe::SessionTransport_BroadcastExcept(self->transport, buildMuteRemoteVoice, 0);
            sessionMessage40.field_0 = kTable_SessionMessageRoot;
        }
    }
    exe::function_778800();
}

// 76D9C0
void Session_ReceiveVoiceData(Object_14* object, u32) {
    const s32 value = addressOf(&object->field_18);
    auto* playerByXuid = exe::Session_FindPlayerByXuid(object->field_18, object->field_1C);
    if (!playerByXuid) {
        exe::function_4254B0(playerByXuid, kText_WOICE_ERROR);
        return;
    }
    exe::PlayerRecord_StampVoiceTime(playerByXuid, 1);
    callVirtual(g_F8A2FC.get(), 42, {value});
}

// 76DA10
void Session_ReceiveVoiceChange(Session* self, Object_13* object, u32) {
    auto* playerByXuid = exe::Session_FindPlayerByXuid(object->field_20, object->field_24);
    if (playerByXuid) {
        playerByXuid->field_89 = object->field_18;
        if (self->role == 1) exe::SessionTransport_BroadcastExcept(self->transport, object, playerByXuid->field_50);
    }
}

// 76DA60
// to polish: 3 places without a name
void Session_PurgeNetEntityMessages(Session* self) {
    auto* transport = self->transport.get();
    auto* sessionTransport = transport ? transport : self->fallbackTransport.get();
    if (sessionTransport) {
        if (!transport) transport = self->fallbackTransport.get();
        exe::GamePeer_FlushMatchingRecords(transport);
    }
    auto* child_24C = self->field_24C.get();
    Object_16* object{};
    while (child_24C != advance(self->field_24C.get(), s32(self->field_250) * 4)) {
        auto* child_0 = as<Object_18>(child_24C->items_0[0].get());
        if (!callVirtual<bool>(child_0, 3, {70})) {
            child_24C = advance(child_24C, 4);
        }
        else {
            callVirtual(child_0, 0, {1});
            auto* object2 = advance(self->field_24C.get(), s32(self->field_250) * 4 + -4);
            if (child_24C != object2) {
                auto* object3 = child_24C;
                do {
                    object3->items_0[0].address = object3->field_4.address;
                    object3 = advance(object3, 4);
                    object = advance(self->field_24C.get(), s32(self->field_250) * 4 + -4);
                } while (object3 != object);
            }
            --self->field_250;
        }
    }
}

// 76DBE0
void SessionInfo_RecountSlots(SessionInfo* self) {
    self->field_2A = 0;
    self->field_28 = 0;
    s32 value = 0;
    for (;;) {
        auto* object_1 = g_E188A8.get();
        auto* object = as<Object_20>(advance(object_1, value + 1864));
        if (object_1->items_750[value] != 0) {
            self->field_28 = u8(self->field_28 + 1);
            auto* child_50 = object->field_50.get();
            if (child_50) {
                auto* child_8 = child_50->field_8.get();
                if (child_8 && child_8->field_58 != 0) self->field_2A = u8(self->field_2A + 1);
            }
        }
        auto* object_12 = g_E188A8.get();
        auto* object2 = as<Object_2>(advance(object_12, value + 2144));
        if (object_12->items_868[value] != 0) {
            self->field_28 = u8(self->field_28 + 1);
            auto* child_502 = object2->field_50.get();
            if (child_502) {
                auto* child_82 = child_502->field_8.get();
                if (child_82 && child_82->field_58 != 0) self->field_2A = u8(self->field_2A + 1);
            }
        }
        auto* object_13 = g_E188A8.get();
        auto* object3 = as<Object_3>(advance(object_13, value + 2424));
        if (object_13->items_980[value] != 0) {
            self->field_28 = u8(self->field_28 + 1);
            auto* child_503 = object3->field_50.get();
            if (child_503) {
                auto* child_83 = child_503->field_8.get();
                if (child_83 && child_83->field_58 != 0) self->field_2A = u8(self->field_2A + 1);
            }
        }
        auto* object_14 = g_E188A8.get();
        auto* object4 = as<Object_4>(advance(object_14, value + 2704));
        if (object_14->items_A98[value] != 0) {
            self->field_28 = u8(self->field_28 + 1);
            auto* child_504 = object4->field_50.get();
            if (child_504) {
                auto* child_84 = child_504->field_8.get();
                if (child_84 && child_84->field_58 != 0) self->field_2A = u8(self->field_2A + 1);
            }
        }
        value += 1120;
        if (value >= 2240) return;
    }
}

// 76E340
s32 Session_ResetAllSlots(Session* self) {
    s32 value = 0;
    for (;;) {
        const s32 result = callVirtual<s32>(self, 85, {value, 8});
        ++value;
        if (value >= 9) return result;
    }
}

// 76E3C0
s32 SessionHostInfo_AppendBlob(GameEmbeddedState* self, s32 arg1) {
    const u32 value_254 = self->field_254;
    if (self->field_250 == value_254) {
        const u32 value = value_254 * 2 + 2;
        if (value > self->field_254) {
            self->field_254 = value;
            auto* new_ = exe::operator_new((highProductUnsigned(value, 4u) != 0u ? -1 : 0) | value * 4);
            if (self->field_24C) {
                for (u32 i = 0u; i < self->field_250; ++i) new_[i] = self->field_24C.get()[i];
                exe::free(self->field_24C);
            }
            self->field_24C.address = addressOf(new_);
        }
    }
    self->field_24C.get()[s32(self->field_250)] = arg1;
    ++self->field_250;
    return arg1;
}

// 76E470
s32 Session_AppendOutgoingMessagePointer(GameEmbeddedState* self, s32 arg1) {
    const u32 value_264 = self->field_264;
    if (self->field_260 == value_264) {
        const u32 value = value_264 * 2 + 2;
        if (value > self->field_264) {
            self->field_264 = value;
            auto* new_ = exe::operator_new((highProductUnsigned(value, 4u) != 0u ? -1 : 0) | value * 4);
            if (self->field_25C) {
                for (u32 i = 0u; i < self->field_260; ++i) new_[i] = self->field_25C.get()[i];
                exe::free(self->field_25C);
            }
            self->field_25C.address = addressOf(new_);
        }
    }
    self->field_25C.get()[s32(self->field_260)] = arg1;
    ++self->field_260;
    return arg1;
}

// 76E520
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_76E520(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, overflow = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_Session_EnqueueIncomingMessage);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x428u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = memory<u32>(esp + 0x448);
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 4);
    eax = esp + 0x38;
    esi = ecx;
    ecx = eax;
    memory<u32>(esp + 0x28) = eax;
    eax = esp + 0x28;
    ebx = 0;
    memory<u32>(esp + 0x30) = ecx;
    ebp = 0x400u;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x38) = ebx;
    memory<u8>(esp + 0x3C) = u8(u8(ebx));
    enter(c, esp, edx, game::exe::fn::network::BSP_Session_EnqueueIncomingMessage + 0x57);
    eax = esp + 0x38;
    ecx = eax;
    memory<u32>(esp + 0x14) = eax;
    memory<u32>(esp + 0x18) = ebp;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x1C) = ecx;
    memory<u32>(esp + 0x10) = game::exe::var::rdata::rdata_D0385C;
    memory<u8>(esp + 0x24) = u8(u8(ebx));
    ecx = esp + 0x10;
    memory<u32>(esp + 0x440) = ebx;
    enter(c, esp, game::exe::fn::files::BSP_SessionMessage_CreateFromBitStream, game::exe::fn::network::BSP_Session_EnqueueIncomingMessage + 0x89);  // SessionMessage_CreateFromBitStream
    edx = memory<u32>(esp + 0x44C);
    ebp = eax;
    setWord(eax, memory<u16>(edx + 0x174));
    memory<u16>(ebp + 0x18) = u16(u16(eax));
    ecx = memory<u32>(game::exe::var::stepNumber);
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::network::fn_782790, game::exe::fn::network::BSP_Session_EnqueueIncomingMessage + 0xAB);
    edx = memory<u32>(edi + 0x14);
    memory<u32>(ebp + 0x14) = edx;
    if (memory<u32>(esi + 0x258) != ebx) goto at76E5F5;
    eax = esi + 0x250;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::network::BSP_Session_EnqueueIncomingMessage + 0xC6);
    ecx = memory<u32>(esi + 0x24C);
    memory<u32>(ecx + eax * 4 - 4) = ebp;
    goto at76E6D6;
at76E5F5:
    edi = memory<u32>(esi + 0x258);
    edi -= memory<u32>(esi + 0x24C);
    eax = memory<u32>(esi + 0x254);
    edx = memory<u32>(esi + 0x250);
    edi = u32(s32(edi) >> 2);
    if (edx != eax) goto at76E68E;
    eax = memory<u32>(esi + 0x254);
    eax = eax + eax + 2;
    if (eax <= memory<u32>(esi + 0x254)) goto at76E68E;
    ecx = 0;
    memory<u32>(esi + 0x254) = eax;
    edx = 4;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    push(c, ecx);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::network::BSP_Session_EnqueueIncomingMessage + 0x122);  // operator_new
    esp += 4;
    { const u32 left = memory<u32>(esi + 0x24C), right = 0, result = u32(left - right); zero = result == 0; }
    ebx = eax;
    if (zero) goto at76E688;
    ecx = memory<u32>(esi + 0x250);
    eax = 0;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    if (carry || zero) goto at76E679;
    esp = esp;
at76E660:
    edx = memory<u32>(esi + 0x24C);
    ecx = memory<u32>(edx + eax * 4);
    memory<u32>(ebx + eax * 4) = ecx;
    edx = memory<u32>(esi + 0x250);
    eax += 1;
    if (eax < edx) goto at76E660;
at76E679:
    eax = memory<u32>(esi + 0x24C);
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::network::BSP_Session_EnqueueIncomingMessage + 0x165);  // _free_00bf6989
    esp += 4;
at76E688:
    memory<u32>(esi + 0x24C) = ebx;
at76E68E:
    eax = memory<u32>(esi + 0x250);
    if (eax <= edi) goto at76E6B6;
    goto at76E6A0;
at76E6A0:
    ecx = memory<u32>(esi + 0x24C);
    edx = memory<u32>(ecx + eax * 4 - 4);
    ecx = ecx + eax * 4;
    eax -= 1;
    { const u32 left = eax, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(ecx) = edx;
    if (!carry && !zero) goto at76E6A0;
at76E6B6:
    eax = memory<u32>(esi + 0x24C);
    memory<u32>(eax + edi * 4) = ebp;
    memory<u32>(esi + 0x250) += 1;
    ecx = memory<u32>(esi + 0x24C);
    edx = ecx + edi * 4 + 4;
    memory<u32>(esi + 0x258) = edx;
at76E6D6:
    { const u8 left = memory<u8>(esp + 0x24), right = 0, result = u8(left - right); zero = result == 0; }
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(esp + 4) = game::exe::var::rdata::rdata_D0385C;
    ebx = pop(c);
    if (zero) goto at76E6F6;
    eax = memory<u32>(esp + 4);
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_Session_EnqueueIncomingMessage + 0x1D3);  // _free
    esp += 4;
at76E6F6:
    ecx = memory<u32>(esp + 0x428);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x434u;
    c.esp = esp + 0xC; return;
}

// ---- functions whose arguments come in registers
void enter_76D840(Cpu& c) { enterPrivate(c, 2, [&] { return Session_ClientReceiveAddRemoteVoice(incoming<s32>(c.eax), incomingArgument<Object_7*>(c, 0), incomingArgument<u32>(c, 1)); }); }
void enter_76D890(Cpu& c) { enterPrivate(c, 2, [&] { return Session_ClientReceiveRemoveRemoteVoice(incoming<s32>(c.eax), incomingArgument<Object_8*>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_FindPlayerByXuid), "auto_network", "Session_FindPlayerByXuid", GAME_STDCALL(Session_FindPlayerByXuid)},
    {s32(game::exe::fn::sound::BSP_Session_ClientReceiveAddRemoteVoice), "auto_network", "Session_ClientReceiveAddRemoteVoice", enter_76D840},
    {s32(game::exe::fn::sound::BSP_Session_ClientReceiveRemoveRemoteVoice), "auto_network", "Session_ClientReceiveRemoveRemoteVoice", enter_76D890},
    {EXE_ROW(fn::sound::BSP_Session_ReceiveMuteRemoteVoice), "auto_network", "Session_ReceiveMuteRemoteVoice", GAME_MEMBER(Session_ReceiveMuteRemoteVoice)},
    {EXE_ROW(fn::sound::BSP_Session_ReceiveVoiceData), "auto_network", "Session_ReceiveVoiceData", GAME_STDCALL(Session_ReceiveVoiceData)},
    {EXE_ROW(fn::sound::BSP_Session_ReceiveVoiceChange), "auto_network", "Session_ReceiveVoiceChange", GAME_MEMBER(Session_ReceiveVoiceChange)},
    {EXE_ROW(fn::network::BSP_Session_PurgeNetEntityMessages), "auto_network", "Session_PurgeNetEntityMessages", GAME_MEMBER(Session_PurgeNetEntityMessages)},
    {EXE_ROW(fn::network::BSP_SessionInfo_RecountSlots), "auto_network", "SessionInfo_RecountSlots", GAME_MEMBER(SessionInfo_RecountSlots)},
    {EXE_ROW(fn::network::Session_ResetAllSlots), "auto_network", "Session_ResetAllSlots", GAME_MEMBER(Session_ResetAllSlots)},
    {EXE_ROW(fn::network::SessionHostInfo_AppendBlob), "auto_network", "SessionHostInfo_AppendBlob", GAME_MEMBER(SessionHostInfo_AppendBlob)},
    {EXE_ROW(fn::network::Session_AppendOutgoingMessagePointer), "auto_network", "Session_AppendOutgoingMessagePointer", GAME_MEMBER(Session_AppendOutgoingMessagePointer)},
    {EXE_ROW(fn::network::BSP_Session_EnqueueIncomingMessage), "auto_network", "Session_EnqueueIncomingMessage", enter_76E520},
};
extern "C" const x32::Fn k3a_0076DBE0 = GAME_MEMBER(SessionInfo_RecountSlots); extern "C" void k3_0076DBE0(x32::Cpu& c) { k3a_0076DBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076E520 = enter_76E520; extern "C" void k3_0076E520(x32::Cpu& c) { k3a_0076E520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D8E0 = GAME_MEMBER(Session_ReceiveMuteRemoteVoice); extern "C" void k3_0076D8E0(x32::Cpu& c) { k3a_0076D8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D9C0 = GAME_STDCALL(Session_ReceiveVoiceData); extern "C" void k3_0076D9C0(x32::Cpu& c) { k3a_0076D9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076DA10 = GAME_MEMBER(Session_ReceiveVoiceChange); extern "C" void k3_0076DA10(x32::Cpu& c) { k3a_0076DA10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076DA60 = GAME_MEMBER(Session_PurgeNetEntityMessages); extern "C" void k3_0076DA60(x32::Cpu& c) { k3a_0076DA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D7D0 = GAME_STDCALL(Session_FindPlayerByXuid); extern "C" void k3_0076D7D0(x32::Cpu& c) { k3a_0076D7D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0076D840 = &::game::xnetwork76d7d0e::enter_76D840; extern "C" void k3_0076D840(x32::Cpu& c) { k3a_0076D840(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0076D890 = &::game::xnetwork76d7d0e::enter_76D890; extern "C" void k3_0076D890(x32::Cpu& c) { k3a_0076D890(c); }   // K3 direct target (batch 6: adapter of this module)
