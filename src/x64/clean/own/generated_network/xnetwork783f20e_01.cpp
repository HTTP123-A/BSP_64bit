// xnetwork783f20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/shared/containers.h"
#include "own/auto/checked_iterators.h"
#include "xnetwork783f20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork783f20e {
namespace {
// 783F20
void function_783F20(Object_1* self, s32 index) {
    callVirtual(self, 17, {self->field_A4.get()[index]});
}

// 7844E0
// to be polished: plain form, because: plain form asked for
void enter_7844E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MNetwork_Destruct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = ebp;
    ebx = ecx;
    word20 = esi;
    word24 = edi;
    word10 = ebx;
    memory<u32>(ebx) = game::exe::var::rdata::rdata_D04274;
    eax = memory<u32>(ebx + 0xC);
    esi = memory<u32>(eax);
    edi = ebx + 8;
    word4 = 3;
    word14 = edi;
at784520:
    { const u32 left = edi, right = edi, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(edi + 4);
    if (zero) goto at78452C;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MNetwork_Destruct + 0x4C);  // LIBCRT_unmatched_00bf6713
at78452C:
    if (esi == ebp) goto at784557;
    if (esi != memory<u32>(edi + 4)) goto at78453A;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MNetwork_Destruct + 0x5A);  // LIBCRT_unmatched_00bf6713
at78453A:
    ecx = memory<u32>(esi + 8);
    if (ecx == 0) goto at784549;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    word28 = 1;
    enter(c, entry - 0x28, eax, game::exe::fn::network::BSP_MNetwork_Destruct + 0x69);
at784549:
    if (esi != memory<u32>(edi + 4)) goto at784553;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MNetwork_Destruct + 0x73);  // LIBCRT_unmatched_00bf6713
at784553:
    esi = memory<u32>(esi);
    goto at784520;
at784557:
    ecx = memory<u32>(edi + 4);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(edi + 4);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(edi + 8) = 0;
    if (zero) goto at784582;
at784570:
    esi = memory<u32>(eax);
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x98);  // _free
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto at784570;
at784582:
    ecx = memory<u32>(ebx + 0x3C);
    edi = memory<u32>(ecx);
    esi = ebx + 0x38;
    ebx = ebx;
at784590:
    { const u32 left = esi, right = esi, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esi + 4);
    if (zero) goto at78459C;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MNetwork_Destruct + 0xBC);  // LIBCRT_unmatched_00bf6713
at78459C:
    if (edi == ebp) goto at7845C7;
    if (edi != memory<u32>(esi + 4)) goto at7845AA;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MNetwork_Destruct + 0xCA);  // LIBCRT_unmatched_00bf6713
at7845AA:
    ecx = memory<u32>(edi + 8);
    if (ecx == 0) goto at7845B9;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    word28 = 1;
    enter(c, entry - 0x28, eax, game::exe::fn::network::BSP_MNetwork_Destruct + 0xD9);
at7845B9:
    if (edi != memory<u32>(esi + 4)) goto at7845C3;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MNetwork_Destruct + 0xE3);  // LIBCRT_unmatched_00bf6713
at7845C3:
    edi = memory<u32>(edi);
    goto at784590;
at7845C7:
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(esi + 4);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 8) = 0;
    if (zero) goto at7845F2;
at7845E0:
    edi = memory<u32>(eax);
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x108);  // _free
    { const u32 left = edi, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    eax = edi;
    if (!zero) goto at7845E0;
at7845F2:
    edi = memory<u32>(ebx + 0x44);
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = memory<u32>(game::exe::var::imports::leaveCriticalSection);
    if (zero) goto at784622;
    if (s32(memory<u32>(edi + 0x18)) <= 0) goto at784612;
at784605:
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word28 = edi;
    enter(c, entry - 0x28, ebp, game::exe::fn::network::BSP_MNetwork_Destruct + 0x12C);
    if (s32(memory<u32>(edi + 0x18)) > 0) goto at784605;
at784612:
    word28 = edi;
    enter(c, entry - 0x28, memory<u32>(game::exe::var::scene::endLock), game::exe::fn::network::BSP_MNetwork_Destruct + 0x139);
    word28 = edi;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x13F);  // _free
at784622:
    edi = memory<u32>(ebx + 0x24);
    if (edi == 0) goto at78464D;
    if (s32(memory<u32>(edi + 0x18)) <= 0) goto at78463D;
at784630:
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word28 = edi;
    enter(c, entry - 0x28, ebp, game::exe::fn::network::BSP_MNetwork_Destruct + 0x157);
    if (s32(memory<u32>(edi + 0x18)) > 0) goto at784630;
at78463D:
    word28 = edi;
    enter(c, entry - 0x28, memory<u32>(game::exe::var::scene::endLock), game::exe::fn::network::BSP_MNetwork_Destruct + 0x164);
    word28 = edi;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x16A);  // _free
at78464D:
    edi = memory<u32>(ebx + 0x34);
    if (edi == 0) goto at78467D;
    if (s32(memory<u32>(edi + 0x18)) <= 0) goto at78466D;
    ebx = ebx;
at784660:
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word28 = edi;
    enter(c, entry - 0x28, ebp, game::exe::fn::network::BSP_MNetwork_Destruct + 0x187);
    if (s32(memory<u32>(edi + 0x18)) > 0) goto at784660;
at78466D:
    word28 = edi;
    enter(c, entry - 0x28, memory<u32>(game::exe::var::scene::endLock), game::exe::fn::network::BSP_MNetwork_Destruct + 0x194);
    word28 = edi;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x19A);  // _free
at78467D:
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(esi + 4);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 8) = 0;
    if (zero) goto at7846A8;
at784696:
    edi = memory<u32>(eax);
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x1BE);  // _free
    { const u32 left = edi, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    eax = edi;
    if (!zero) goto at784696;
at7846A8:
    ecx = memory<u32>(esi + 4);
    word28 = ecx;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x1D1);  // _free
    ebp = 0;
    memory<u32>(esi + 4) = ebp;
    ecx = memory<u32>(ebx + 0x2C);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(ebx + 0x2C);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(ebx + 0x2C), result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx + 0x30) = ebp;
    if (zero) goto at7846E2;
    edi = edi;
at7846D0:
    esi = memory<u32>(eax);
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x1F8);  // _free
    { const u32 left = esi, right = memory<u32>(ebx + 0x2C), result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto at7846D0;
at7846E2:
    edx = memory<u32>(ebx + 0x2C);
    word28 = edx;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x20B);  // _free
    memory<u32>(ebx + 0x2C) = ebp;
    ecx = memory<u32>(ebx + 0x1C);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(ebx + 0x1C);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(ebx + 0x1C), result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx + 0x20) = ebp;
    if (zero) goto at784718;
at784706:
    esi = memory<u32>(eax);
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x22E);  // _free
    { const u32 left = esi, right = memory<u32>(ebx + 0x1C), result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto at784706;
at784718:
    eax = memory<u32>(ebx + 0x1C);
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x241);  // _free
    edi = word14;
    memory<u32>(ebx + 0x1C) = ebp;
    ecx = memory<u32>(edi + 4);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(edi + 4);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(edi + 8) = ebp;
    if (zero) goto at784752;
at784740:
    esi = memory<u32>(eax);
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x268);  // _free
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto at784740;
at784752:
    ecx = memory<u32>(edi + 4);
    word28 = ecx;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_MNetwork_Destruct + 0x27B);  // _free
    ecx = wordC;
    memory<u32>(edi + 4) = ebp;
    edi = word24;
    esi = word20;
    ebp = word1C;
    ebx = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 784790
void SessionTransport_BroadcastExcept(SessionTransport* self, SessionMessage* sessionMessage, Object_5* object) {
    auto* child_4 = self->field_8.field_4.get();
    auto* object2 = &self->field_8;
    auto* child_0 = child_4->field_0.get();
    checked::checkIterator(child_0 != child_4);
    auto* child_02 = child_0->field_0.get();
    for (;;) {
        auto* child_42 = object2->field_4.get();
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_02 == child_42) return;
        checked::checkIterator(child_02 != object2->field_4.get());
        auto* child_8 = child_02->field_8.get();
        if (object) checked::checkIterator(child_02 != object2->field_4.get());
        if (!object || object != child_02->field_8.get()) {
            auto* child_43 = child_8->field_4.get();
            call(imported(kImport_EnterCriticalSection), 0, {child_43});
            ++child_43->field_18;
            exe::SessionTransport_SerializeMessage(self, child_8, sessionMessage);
            auto* child_44 = child_8->field_4.get();
            --child_44->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_44});
        }
        checked::checkIterator(child_02 != object2->field_4.get());
        child_02 = child_02->field_0.get();
    }
}

// 784830
void SessionTransport_BroadcastMessage(SessionTransport* self, SessionMessage* sessionMessage) {
    auto* child_0 = self->field_8.field_4->field_0.get();
    auto* object = &self->field_8;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return;
        auto* child_8 = child_0->field_8.get();
        auto* child_42 = child_8->field_4.get();
        call(imported(kImport_EnterCriticalSection), 0, {child_42});
        ++child_42->field_18;
        exe::SessionTransport_SerializeMessage(self, child_8, sessionMessage);
        auto* child_43 = child_8->field_4.get();
        --child_43->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_43});
        child_0 = child_0->field_0.get();
    }
}

// 7848F0
void SessionTransport_FlushPeerBuffers(SessionTransport* self) {
    auto* child_0 = self->field_8.field_4->field_0.get();
    u8* child_03{};
    Object_9* child_02{};
    for (;;) {
        auto* child_4 = self->field_8.field_4.get();
        if (child_0 == child_4) return;
        auto* child_8 = child_0->field_8.get();
        auto* child_42 = child_8->field_4.get();
        call(imported(kImport_EnterCriticalSection), 0, {child_42});
        ++child_42->field_18;
        auto* object = &child_8->field_D40;
        s32 value2 = 0;
        do {
            child_02 = object->field_0.get();
            const bool partialByte = (child_02->field_C & 7) != 0;
            if (elementAt(child_02->field_8, partialByte) != child_02->field_0.get()) {
                callVirtual(self, 8, {child_8, child_02, value2});
                child_03 = child_02->field_0.get();
                child_02->field_8.address = addressOf(child_03);
                child_02->field_C = 0u;
                *child_03 = 0;
            }
            ++value2;
            object = advance(object, 4);
        } while (value2 < 3);
        auto* child_43 = child_8->field_4.get();
        --child_43->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_43});
        child_0 = child_0->field_0.get();
    }
}

// 7849C0
// to polish: 10 places without a name
void GamePeer_FlushMatchingRecords(GamePeer* self) {
    auto* child_44 = self->field_44.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_44});
    ++child_44->field_18;
    auto* child_0 = self->field_8.field_4->field_0.get();
    auto* object = &self->field_8;
    s32 value = 0;
    Object_13 local{};
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) break;
        at<s32>(&local.items_0[value], 0) = child_0->field_8;
        child_0 = child_0->field_0.get();
        ++value;
    }
    if (value < 8) std::memset(&local.items_0[value], 0, u32((8 - value) * 4));
    auto* child_02 = self->field_38.field_4->field_0.get();
    const s32 value2 = at<s32>(&local.items_0[7], 0);
    auto* object2 = &self->field_38;
    for (;;) {
        auto* child_42 = object2->field_4.get();
        if (child_02 == child_42) break;
        const s32 value_8 = child_02->field_8->field_8;
        if (value_8 != 0 && (value_8 == at<s32>(&local.items_0[0], 0) || value_8 == at<s32>(&local.items_0[1], 0) || value_8 == at<s32>(&local.items_0[2], 0) || value_8 == at<s32>(&local.items_0[3], 0) || value_8 == at<s32>(&local.items_0[4], 0) || value_8 == at<s32>(&local.items_0[5], 0) || value_8 == at<s32>(&local.items_0[6], 0) || value_8 == value2)) {
            callVirtual(self->field_4.get(), 1, {child_02->field_8});
        }
        child_02 = child_02->field_0.get();
    }
    auto* child_43 = object2->field_4.get();
    auto* child_03 = child_43->field_0.get();
    child_43->field_0.address = addressOf(child_43);
    auto* child_45 = object2->field_4.get();
    child_45->field_4.address = addressOf(child_45);
    object2->field_8 = 0;
    if (child_03 != object2->field_4.get()) {
        for (;;) {
            auto* child_04 = child_03->field_0.get();
            exe::free(child_03);
            if (child_04 == object2->field_4.get()) break;
            child_03 = child_04;
        }
    }
    auto* child_442 = self->field_44.get();
    --child_442->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_442});
}

// 784B10
void SessionTransport_KickPeer(SessionTransport* self, Object_5* object, s32 arg2) {
    Object_18& local = argumentObject<Object_18>(1);
    auto* child_0 = self->field_8.field_4->field_0.get();
    auto* object2 = &self->field_8;
    auto* child_02 = local.field_0.get();
    for (;;) {
        auto* child_4 = object2->field_4.get();
        if (child_0 == child_4 || child_0->field_8.get() == child_02) break;
        child_0 = child_0->field_0.get();
    }
    auto* child_42 = object2->field_4.get();
    if (child_0 == child_42) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 20);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage20;
    sessionMessage.name = local.field_4;
    auto* child_43 = child_02->field_4.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_43});
    ++child_43->field_18;
    exe::SessionTransport_SerializeMessage(self, child_02, &sessionMessage);
    auto* child_44 = child_02->field_4.get();
    --child_44->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_44});
    sessionMessage.vtable = kTable_SessionMessageRoot;
    exe::SessionTransport_FlushTargetBuffers(self, child_02);
    local.field_0.address = addressOf(pointer<Object_5>(0xFADEBABE));
    callVirtual(self, 11, {child_02, &local, 4});
}

// 784C40
void MNetworkServer_KickTimedOutPeers(MNetworkServer* self, float seconds) {
    if (self->field_10 > 1u) {
        auto* child_4 = self->field_8.field_4.get();
        auto* child_0 = child_4->field_0.get();
        auto* object = &self->field_8;
        for (;;) {
            child_0 = child_0->field_0.get();
            auto* child_42 = object->field_4.get();
            if (child_0 == child_42) break;
            if (exe::NetworkConsoleSend_SecondsSinceChannelTimeByIpv4(g_F8ABDC, advance(child_0->field_8.get(), 3444)) > seconds) {
                exe::SessionTransport_KickPeer(self, child_0->field_8, 0);
            }
        }
    }
}

// 784CD0
bool MNetwork_ConsumeSinglePeerFlag1A(MNetwork* self) {
    auto* child_0 = self->field_8.field_4->field_0.get();
    auto* object = &self->field_8;
    s32 value = 0;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) break;
        auto* child_8 = child_0->field_8.get();
        if (child_8) {
            auto* child_D50 = child_8->field_D50.get();
            if (child_D50 && child_D50->field_1A != 0) ++value;
        }
        child_0 = child_0->field_0.get();
    }
    if (value != 1) return false;
    auto* child_42 = object->field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_02->field_8->field_D50->field_1A = 0;
    return true;
}

// 784E00
void LanHostRecord_Destruct(LanHostRecord* self) {
    self->field_0 = kText__0Ox;
    const s32 value_20 = self->field_20;
    if (value_20 != 0) {
        exe::free(value_20);
        self->field_20 = 0;
    }
    if (self->field_1C >= 16u) exe::free(self->field_8);
    self->field_1C = 15u;
    self->field_18 = 0;
    part<u8>(self->field_8, 0) = 0;
}

// 784F30
MNetworkClient* function_784F30(MNetworkClient* self, u32 arg1) {
    self->field_0 = kText__0Ox;
    const s32 value_20 = self->field_20;
    if (value_20 != 0) {
        exe::free(value_20);
        self->field_20 = 0;
    }
    if (self->field_1C >= 16u) exe::free(self->field_8);
    self->field_1C = 15u;
    self->field_18 = 0;
    part<u8>(self->field_8, 0) = 0;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_783F20), "auto_network", "function_783F20", GAME_MEMBER(function_783F20)},
    {s32(game::exe::fn::network::BSP_MNetwork_Destruct), "auto_network", "MNetwork_Destruct", enter_7844E0},
    {EXE_ROW(fn::network::BSP_SessionTransport_BroadcastExcept), "auto_network", "SessionTransport_BroadcastExcept", GAME_MEMBER(SessionTransport_BroadcastExcept)},
    {EXE_ROW(fn::network::BSP_SessionTransport_BroadcastMessage), "auto_network", "SessionTransport_BroadcastMessage", GAME_MEMBER(SessionTransport_BroadcastMessage)},
    {EXE_ROW(fn::network::BSP_SessionTransport_FlushPeerBuffers), "auto_network", "SessionTransport_FlushPeerBuffers", GAME_MEMBER(SessionTransport_FlushPeerBuffers)},
    {EXE_ROW(fn::network::BSP_GamePeer_FlushMatchingRecords), "auto_network", "GamePeer_FlushMatchingRecords", GAME_MEMBER(GamePeer_FlushMatchingRecords)},
    {EXE_ROW(fn::network::BSP_SessionTransport_KickPeer), "auto_network", "SessionTransport_KickPeer", GAME_MEMBER(SessionTransport_KickPeer)},
    {EXE_ROW(fn::network::BSP_MNetworkServer_KickTimedOutPeers), "auto_network", "MNetworkServer_KickTimedOutPeers", GAME_MEMBER(MNetworkServer_KickTimedOutPeers)},
    {EXE_ROW(fn::network::BSP_MNetwork_ConsumeSinglePeerFlag1A), "auto_network", "MNetwork_ConsumeSinglePeerFlag1A", GAME_MEMBER(MNetwork_ConsumeSinglePeerFlag1A)},
    {EXE_ROW(fn::network::LanHostRecord_Destruct), "auto_network", "LanHostRecord_Destruct", GAME_MEMBER(LanHostRecord_Destruct)},
    {EXE_ROW(fn::network::function_784F30), "auto_network", "function_784F30", GAME_MEMBER(function_784F30)},
};
extern "C" const x32::Fn k3a_007849C0 = GAME_MEMBER(GamePeer_FlushMatchingRecords); extern "C" void k3_007849C0(x32::Cpu& c) { k3a_007849C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00783F20 = GAME_MEMBER(function_783F20); extern "C" void k3_00783F20(x32::Cpu& c) { k3a_00783F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00784790 = GAME_MEMBER(SessionTransport_BroadcastExcept); extern "C" void k3_00784790(x32::Cpu& c) { k3a_00784790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00784830 = GAME_MEMBER(SessionTransport_BroadcastMessage); extern "C" void k3_00784830(x32::Cpu& c) { k3a_00784830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007848F0 = GAME_MEMBER(SessionTransport_FlushPeerBuffers); extern "C" void k3_007848F0(x32::Cpu& c) { k3a_007848F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00784B10 = GAME_MEMBER(SessionTransport_KickPeer); extern "C" void k3_00784B10(x32::Cpu& c) { k3a_00784B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00784C40 = GAME_MEMBER(MNetworkServer_KickTimedOutPeers); extern "C" void k3_00784C40(x32::Cpu& c) { k3a_00784C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00784CD0 = GAME_MEMBER(MNetwork_ConsumeSinglePeerFlag1A); extern "C" void k3_00784CD0(x32::Cpu& c) { k3a_00784CD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007844E0 = &::game::xnetwork783f20e::enter_7844E0; extern "C" void k3_007844E0(x32::Cpu& c) { k3a_007844E0(c); }   // K3 direct target (batch 6: adapter of this module)
