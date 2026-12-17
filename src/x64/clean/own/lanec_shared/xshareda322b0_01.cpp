// xshareda322b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda322b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshareda322b0 {
namespace {
// A322B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A322B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8);
    ecx = arg2;
    word4 = esi;
    esi = arg1;
    edx = ecx;
    edx -= esi;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = arg3;
    eax = eax + eax * 2;
    eax += eax;
    eax += eax;
    word8 = edi;
    edi = eax;
    eax = edx;
    eax -= edi;
    if (esi == ecx) goto atA32300;
    edx -= ecx;
atA322E5:
    edi = memory<u32>(ecx - 0xC);
    ecx -= 0xCu;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(edx + ecx) = edi;
    edi = memory<u32>(ecx + 4);
    memory<u32>(edx + ecx + 4) = edi;
    edi = memory<u32>(ecx + 8);
    memory<u32>(edx + ecx + 8) = edi;
    if (!zero) goto atA322E5;
atA32300:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A329D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A329D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_AiController_DestructBody, game::exe::fn::shared::fn_A329D0 + 0x8);  // AiController_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto atA329E8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_A329D0 + 0x15);  // _free_00bf6989
atA329E8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// A33470
Object_1* function_A33470(Object_1* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    return self;
}

// A3A340
void NetworkConsoleSlot_Destroy() {

}

// A3A3E0
void NetworkConsoleQueue82c_Destroy() {

}

// A3A520
void NetworkConsoleQueue820_Destroy() {

}

// A3DA20
Object_2* function_A3DA20(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_2>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// A3F750
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A3F750(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    eax = arg2;
    edx = arg1;
    eax -= edx;
    word4 = esi;
    eax = u32(s32(eax) >> 2);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    word8 = edi;
    edi = arg3;
    ecx = eax * 4;
    esi = ecx + edi;
    if (less || zero) goto atA3F77D;
    wordC = ecx;
    word10 = edx;
    word14 = ecx;
    word18 = edi;
    enter(c, entry - 0x18, game::exe::fn::other::memmove_s, game::exe::fn::shared::fn_A3F750 + 0x2A);  // _memmove_s
atA3F77D:
    edi = word8;
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// A3F910
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A3F910(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20);
    word4 = ebp;
    ebp = arg2;
    { const u32 result = u32(ebp); zero = result == 0; }
    word8 = esi;
    wordC = edi;
    edi = ecx;
    if (zero) goto atA3F923;
    if (ebp == arg4) goto atA3F928;
atA3F923:
    enter(c, entry - 0xC, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_A3F910 + 0x18);  // LIBCRT_unmatched_00bf6713
atA3F928:
    esi = arg3;
    edx = arg5;
    if (esi == edx) goto atA3F95B;
    eax = memory<u32>(edi + 8);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax * 4;
    word10 = ebx;
    ebx = ecx + esi;
    if (less || zero) goto atA3F957;
    word14 = ecx;
    word18 = edx;
    word1C = ecx;
    word20 = esi;
    enter(c, entry - 0x20, game::exe::fn::other::memmove_s, game::exe::fn::shared::fn_A3F910 + 0x44);  // _memmove_s
atA3F957:
    memory<u32>(edi + 8) = ebx;
    ebx = word10;
atA3F95B:
    eax = arg1;
    edi = wordC;
    memory<u32>(eax + 4) = esi;
    esi = word8;
    memory<u32>(eax) = ebp;
    ebp = word4;
    c.esp = entry + 0x18; return;
}

// A3FD20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A3FD20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    wordC = ebx;
    word10 = esi;
    esi = ecx;
    ebx = memory<u32>(esi + 8);
    { const u32 left = memory<u32>(esi + 4), right = ebx, result = u32(left - right); carry = left < right; zero = result == 0; }
    word14 = edi;
    if (carry || zero) goto atA3FD35;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_A3FD20 + 0x15);  // LIBCRT_unmatched_00bf6713
atA3FD35:
    edi = memory<u32>(esi + 4);
    if (edi <= memory<u32>(esi + 8)) goto atA3FD42;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_A3FD20 + 0x22);  // LIBCRT_unmatched_00bf6713
atA3FD42:
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    word24 = esi;
    eax = entry - 8;
    word28 = eax;
    ecx = esi;
    enter(c, entry - 0x28, game::exe::fn::shared::fn_A3F910, game::exe::fn::shared::fn_A3FD20 + 0x32);
    edi = word14;
    esi = word10;
    ebx = wordC;
    c.esp = entry + 4; return;
}

// A40B40
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A40B40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    eax = 0;
    word8 = edi;
    edi = arg1;
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    esi = ecx;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = eax;
    memory<u32>(esi + 0xC) = eax;
    if (!zero) goto atA40B5E;
    edi = word8;
    setLow(eax, 0);
    esi = word4;
    c.esp = entry + 8; return;
atA40B5E:
    if (edi <= 0x3FFFFFFFu) goto atA40B6B;
    enter(c, entry - 8, game::exe::fn::scene::fn_A40AD0, game::exe::fn::shared::fn_A40B40 + 0x2B);
atA40B6B:
    edx = 0;
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::other::fn_A3E910, game::exe::fn::shared::fn_A40B40 + 0x34);
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = eax;
    eax = eax + edi * 4;
    memory<u32>(esi + 0xC) = eax;
    edi = word8;
    setLow(eax, 1);
    esi = word4;
    c.esp = entry + 8; return;
}

// A41130
void SessionTransport_ClientStepReturn() {

}

// A41300
s32 MNetworkServer_StartHostingAndSetState2(MNetworkServerXLive* self) {
    const s32 result = callVirtual<s32>(self, 10);
    self->field_9C = 2;
    return result;
}

// A41320
bool MNetworkXLive_ReturnTrue() {
    return true;
}

// A41BA0
float MNetworkClientXLive_GetPeerLatency(s32 arg1) {
    s32 local{};
    local = arg1;
    const s32 local2 = local;
    if (local2 != 0) return exe::NetworkConsoleSend_EstimateLatencyByIpv4(g_F8ABDC, local2 + 3444, &local);
    return 1.0f;
}

// A41BD0
float MNetworkClientXLive_GetPeerProfileValue(s32 arg1) {
    if (arg1 != 0) return exe::NetworkConsoleSend_GetProfileValueByIpv4(g_F8ABDC, arg1 + 3444);
    return 1.0f;
}

// A41C00
s32 MNetworkClientXLive_GetPeerPendingCount(s32 arg1) {
    if (arg1 != 0) return exe::NetworkConsoleSend_GetPendingCountByIpv4(g_F8ABDC, arg1 + 3444);
    return 100;
}

// A421E0
void STL_ListInt_RemoveValue(Object_4* self, s32* value) {
    auto* child_4 = self->field_4.get();
    const s32 value2 = *value;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        if (child_0 == child_4) return;
        if (child_0->field_8 == value2) {
            auto* child_02 = child_0->field_0.get();
            if (child_0 != self->field_4.get()) {
                (*child_0->field_4.get()).address = addressOf(child_02);
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free(child_0);
                --self->field_8;
            }
            child_0 = child_02;
        }
        else {
            child_0 = child_0->field_0.get();
        }
    }
}

// A42280
Object_6* STL_inst(MNetworkServerXLive* self) {
    auto* child_C = self->field_C.get();
    auto* child_0 = child_C->field_0.get();
    for (;;) {
        child_0 = child_0->field_0.get();
        if (child_0 == self->field_C.get()) return child_C;
        child_0->field_8->field_D4C = 0.04f;
    }
}

// A42520
s32 XLiveTaskStub_ReturnZero() {
    return 0;
}

// A426E0
void XLiveSystem_Nop_SlotA0() {

}

// A426F0
void XLiveSystem_Nop_Slot60() {

}

// A42700
bool XLiveSystem_ReturnFalse_Slot70(u32, u32, u32) {
    return false;
}

// A42860
bool XLiveSystem_ReturnFalse_SlotC0(u32) {
    return false;
}

// A42930
bool XLiveSystem_ReturnFalse_Slot130(u32, u32, u32) {
    return false;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_A322B0), "lanec_shared", "sub_A322B0", enter_A322B0},
    {s32(game::exe::fn::shared::fn_A329D0), "lanec_shared", "sub_A329D0", enter_A329D0},
    {EXE_ROW(fn::AI::fn_A33470), "lanec_shared", "function_A33470", GAME_MEMBER(function_A33470)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSlot_Destroy), "lanec_shared", "NetworkConsoleSlot_Destroy", GAME_STDCALL(NetworkConsoleSlot_Destroy)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleQueue82c_Destroy), "lanec_shared", "NetworkConsoleQueue82c_Destroy", GAME_STDCALL(NetworkConsoleQueue82c_Destroy)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleQueue820_Destroy), "lanec_shared", "NetworkConsoleQueue820_Destroy", GAME_STDCALL(NetworkConsoleQueue820_Destroy)},
    {EXE_ROW(fn::network::fn_A3DA20), "lanec_shared", "function_A3DA20", GAME_STDCALL(function_A3DA20)},
    {s32(game::exe::fn::shared::fn_A3F750), "lanec_shared", "sub_A3F750", enter_A3F750},
    {s32(game::exe::fn::shared::fn_A3F910), "lanec_shared", "sub_A3F910", enter_A3F910},
    {s32(game::exe::fn::shared::fn_A3FD20), "lanec_shared", "sub_A3FD20", enter_A3FD20},
    {s32(game::exe::fn::shared::fn_A40B40), "lanec_shared", "sub_A40B40", enter_A40B40},
    {EXE_ROW(fn::shared::SessionTransport_ClientStepReturn), "lanec_shared", "SessionTransport_ClientStepReturn", GAME_STDCALL(SessionTransport_ClientStepReturn)},
    {EXE_ROW(fn::shared::MNetworkServer_StartHostingAndSetState2), "lanec_shared", "MNetworkServer_StartHostingAndSetState2", GAME_MEMBER(MNetworkServer_StartHostingAndSetState2)},
    {EXE_ROW(fn::shared::MNetworkXLive_ReturnTrue), "lanec_shared", "MNetworkXLive_ReturnTrue", GAME_STDCALL(MNetworkXLive_ReturnTrue)},
    {EXE_ROW(fn::shared::MNetworkClientXLive_GetPeerLatency), "lanec_shared", "MNetworkClientXLive_GetPeerLatency", GAME_STDCALL(MNetworkClientXLive_GetPeerLatency)},
    {EXE_ROW(fn::shared::MNetworkClientXLive_GetPeerProfileValue), "lanec_shared", "MNetworkClientXLive_GetPeerProfileValue", GAME_STDCALL(MNetworkClientXLive_GetPeerProfileValue)},
    {EXE_ROW(fn::shared::MNetworkClientXLive_GetPeerPendingCount), "lanec_shared", "MNetworkClientXLive_GetPeerPendingCount", GAME_STDCALL(MNetworkClientXLive_GetPeerPendingCount)},
    {EXE_ROW(fn::other::STL_ListInt_RemoveValue), "lanec_shared", "STL_ListInt_RemoveValue", GAME_MEMBER(STL_ListInt_RemoveValue)},
    {EXE_ROW(fn::shared::STL_inst), "lanec_shared", "STL_inst", GAME_MEMBER(STL_inst)},
    {EXE_ROW(fn::shared::XLiveTaskStub_ReturnZero), "lanec_shared", "XLiveTaskStub_ReturnZero", GAME_STDCALL(XLiveTaskStub_ReturnZero)},
    {EXE_ROW(fn::shared::XLiveSystem_Nop_SlotA0), "lanec_shared", "XLiveSystem_Nop_SlotA0", GAME_STDCALL(XLiveSystem_Nop_SlotA0)},
    {EXE_ROW(fn::shared::XLiveSystem_Nop_Slot60), "lanec_shared", "XLiveSystem_Nop_Slot60", GAME_STDCALL(XLiveSystem_Nop_Slot60)},
    {EXE_ROW(fn::shared::XLiveSystem_ReturnFalse_Slot70), "lanec_shared", "XLiveSystem_ReturnFalse_Slot70", GAME_STDCALL(XLiveSystem_ReturnFalse_Slot70)},
    {EXE_ROW(fn::shared::XLiveSystem_ReturnFalse_SlotC0), "lanec_shared", "XLiveSystem_ReturnFalse_SlotC0", GAME_STDCALL(XLiveSystem_ReturnFalse_SlotC0)},
    {EXE_ROW(fn::shared::XLiveSystem_ReturnFalse_Slot130), "lanec_shared", "XLiveSystem_ReturnFalse_Slot130", GAME_STDCALL(XLiveSystem_ReturnFalse_Slot130)},
};
extern "C" const x32::Fn k3a_00A3DA20 = GAME_STDCALL(function_A3DA20); extern "C" void k3_00A3DA20(x32::Cpu& c) { k3a_00A3DA20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A421E0 = GAME_MEMBER(STL_ListInt_RemoveValue); extern "C" void k3_00A421E0(x32::Cpu& c) { k3a_00A421E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A3F750 = &::game::xshareda322b0::enter_A3F750; extern "C" void k3_00A3F750(x32::Cpu& c) { k3a_00A3F750(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A3FD20 = &::game::xshareda322b0::enter_A3FD20; extern "C" void k3_00A3FD20(x32::Cpu& c) { k3a_00A3FD20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A40B40 = &::game::xshareda322b0::enter_A40B40; extern "C" void k3_00A40B40(x32::Cpu& c) { k3a_00A40B40(c); }   // K3 direct target (batch 6: adapter of this module)
