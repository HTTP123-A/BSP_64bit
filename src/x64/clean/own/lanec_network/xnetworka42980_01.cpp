// xnetworka42980_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka42980_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka42980 {
namespace {
// A42980
void XLiveSystem_Nop_Slot160(u32, u32, u32, u32) {

}

// A42990
bool XLiveSystem_ReturnFalse_Slot164() {
    return false;
}

// A42AA0
bool XLiveSystem_ReturnTrue_Slot30() {
    return true;
}

// A43300
void XLiveSystem_Nop_Slot50() {

}

// A43460
bool XLiveSystem_HostRefreshSessionInfo_Copy(XLiveSystem* self, u32) {
    if (self->field_2210->field_1FE4 == 1 && callVirtual<bool>(self, 102 /* IsLiveMode */)) {
        const s32 value_21F0 = self->field_21F0;
        auto* xLiveSessionInfo = &self->field_2098;
        if (value_21F0 == 4 || value_21F0 == 2) {
            exe::XLiveSessionInfo_FillFromGameSetup(xLiveSessionInfo, 0, &self->field_2210->field_1FF0);
            if (exe::XLiveSession_FlagRestart_Provisional(xLiveSessionInfo) >= 0) return true;
        }
    }
    return false;
}

// A44340
void function_A44340(Object_4* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::free(self->field_4);
    self->field_4.address = 0;
}

// A446A0
Object_6* function_A446A0(Object_6* self) {
    self->field_4 = exe::STL_ParticipantPairList_AllocateSentinel();
    self->field_8 = 0;
    return self;
}

// A44820
void XLiveSystem_IgnoreString_Slot9C(u32, s32 arg2, u32, u32, u32, u32, u32 arg7, u32, u32, u32, u32, u32, u32, u32, u32, u32) {
    if (arg7 >= 16u) exe::free(arg2);
}

// A449A0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A449A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg20 = memory<u32>(entry + 0x50), &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10);
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::fn_A449A0;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    word18 = ebp;
    word1C = esi;
    word20 = edi;
    esi = edx;
    word10 = ecx;
    eax = esi - 1;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    ebp = eax;
    ebp = u32(s32(ebp) >> 1);
    { const u32 left = arg1, right = esi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word4 = 0;
    if (!less) goto atA44A5C;
atA449E0:
    edx = arg20;
    eax = ebp + ebp * 4;
    eax = eax << 4;
    { const u32 left = memory<u32>(eax + ecx + 0x48), right = edx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ebx = eax + ecx;
    if (less || zero) goto atA44A5C;
    eax = memory<u32>(ebx);
    edi = esi + esi * 4;
    edi = edi << 4;
    edi += ecx;
    memory<u32>(edi) = eax;
    ecx = memory<u32>(ebx + 4);
    memory<u32>(edi + 4) = ecx;
    esi = ebx + 8;
    ecx = edi + 8;
    if (ecx == esi) goto atA44A33;
    eax = memory<u32>(esi);
    word24 = 1;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_A449A0 + 0x7A);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atA44A33;
    eax = memory<u32>(edi + 8);
    edx = memory<u32>(esi + 4);
    word24 = eax;
    eax = memory<u32>(edi + 0xC);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_A449A0 + 0x90);  // _memcpy
atA44A33:
    ecx = memory<u32>(ebx + 0x10);
    memory<u32>(edi + 0x10) = ecx;
    eax = ebp - 1;
    edx = u32(s32(eax) >> 31);
    edi += 0x18u;
    esi = ebx + 0x18;
    ecx = 0xEu;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = word10;
    eax -= edx;
    esi = ebp;
    eax = u32(s32(eax) >> 1);
    { const u32 left = arg1, right = esi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ebp = eax;
    if (less) goto atA449E0;
atA44A5C:
    edx = arg2;
    eax = arg3;
    ebx = arg5;
    ebp = arg4;
    esi = esi + esi * 4;
    esi = esi << 4;
    esi += ecx;
    edi = esi + 8;
    ecx = entry + 0x10;
    { const u32 left = edi, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = edx;
    memory<u32>(esi + 4) = eax;
    if (zero) goto atA44AA2;
    word24 = 1;
    word28 = ebp;
    ecx = edi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_A449A0 + 0xEE);  // NativeString_Resize
    if (ebp == 0) goto atA44AA2;
    eax = memory<u32>(edi);
    edx = memory<u32>(edi + 4);
    word24 = eax;
    word28 = ebx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_A449A0 + 0xFF);  // _memcpy
atA44AA2:
    { const u32 result = u32(ebx); zero = result == 0; }
    eax = arg6;
    memory<u32>(esi + 0x10) = eax;
    edi = esi + 0x18;
    ecx = 0xEu;
    esi = entry + 0x20;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atA44AD6;
    word24 = 1;
    ebp += 1;
    word28 = ebp;
    word2C = ebx;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_A449A0 + 0x12F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_A449A0 + 0x136);  // SizedStoragePool_ReturnBlock
atA44AD6:
    ecx = wordC;
    edi = word20;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x58; return;
}

// A47350
Object_7* STL_XLiveStatRecordVector_Assign(Object_7* self, Object_7* source) {
    if (self != source) {
        const s32 value_4 = source->field_4;
        if (value_4 != 0) {
            const s32 value_8 = source->field_8;
            const u32 value = (value_8 - value_4) / 80;
            const u32 value2 = value;
            if (value2 != 0u) {
                const s32 value_42 = self->field_4;
                u32 value3{};
                if (value_42 == 0) {
                    value3 = 0u;
                }
                else {
                    const u32 value4 = (self->field_8 - value_42) / 80;
                    value3 = value4;
                }
                if (value2 <= value3) {
                    const s32 result = exe::function_993540(source->field_4, value_8, value_42);
                    exe::function_993990(result, self->field_8, self, addressOf(source) & 0xFFFFFF00u);
                    const s32 value_43 = source->field_4;
                    if (value_43 == 0) {
                        self->field_8 = value_43 * 80 + self->field_4;
                        return self;
                    }
                    const s32 value5 = (source->field_8 - value_43) / 80;
                    self->field_8 = value5 * 80 + self->field_4;
                    return self;
                }
                u32 value6{};
                if (value_42 == 0) {
                    value6 = 0u;
                }
                else {
                    const u32 value7 = (self->field_C - value_42) / 80;
                    value6 = value7;
                }
                if (value2 <= value6) {
                    const s32 result2 = exe::function_992B10(self);
                    const s32 value_44 = source->field_4;
                    const s32 value8 = result2 * 80 + value_44;
                    exe::function_9936D0(value_44, value8, value_42);
                    self->field_8 = exe::function_A467D0(self, value8, source->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) {
                    exe::function_993B20(self, value_42, self->field_8);
                    exe::free(self->field_4);
                }
                if (exe::function_993A00(self, exe::function_992B10(source))) {
                    self->field_8 = exe::function_A467D0(self, source->field_4, source->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_993C90(self);
    }
    return self;
}

// A478F0
bool XLiveSystem_ReturnTrue_Slot1A8(u32) {
    return true;
}

// A47930
void XLiveSystem_Nop_SlotF8(u32) {

}

// A47940
void XLiveSystem_Nop_SlotFC(u32) {

}

// A47950
void XLiveSystem_Nop_Slot100(u32, u32, u32) {

}

// A47960
void XLiveSystem_Nop_Slot104(u32) {

}

// A47970
bool XLiveSystem_ReturnFalse_Slot10C(u32) {
    return false;
}

// A47980
bool XLiveSystem_ReturnFalse_Slot110(u32) {
    return false;
}

// A47990
float XLiveSystem_ReturnZeroFloat_Slot108(u32) {
    return 0.0f;
}

// A479A0
bool XLiveSystem_ReturnFalse_Slot114(u32, u32, u32) {
    return false;
}

// A479B0
bool XLiveSystem_ReturnFalse_Slot11C(u32, u32, u32) {
    return false;
}

// A479C0
void XLiveSystem_Nop_Slot118(u32, u32, u32) {

}

// A479D0
bool XLiveSystem_ReturnTrue_SlotE8() {
    return true;
}

// A479E0
void XLiveSystem_Nop_SlotF0(u32) {

}

// A47A00
bool XLiveSystem_ReturnTrue_Slot134(u32, u32) {
    return true;
}

// A47A10
bool XLiveSystem_ReturnTrue_Slot138(u32) {
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_Nop_Slot160), "lanec_network", "XLiveSystem_Nop_Slot160", GAME_STDCALL(XLiveSystem_Nop_Slot160)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnFalse_Slot164), "lanec_network", "XLiveSystem_ReturnFalse_Slot164", GAME_STDCALL(XLiveSystem_ReturnFalse_Slot164)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnTrue_Slot30), "lanec_network", "XLiveSystem_ReturnTrue_Slot30", GAME_STDCALL(XLiveSystem_ReturnTrue_Slot30)},
    {EXE_ROW(fn::network::XLiveSystem_Nop_Slot50), "lanec_network", "XLiveSystem_Nop_Slot50", GAME_STDCALL(XLiveSystem_Nop_Slot50)},
    {EXE_ROW(fn::network::XLiveSystem_HostRefreshSessionInfo_Copy), "lanec_network", "XLiveSystem_HostRefreshSessionInfo_Copy", GAME_MEMBER(XLiveSystem_HostRefreshSessionInfo_Copy)},
    {EXE_ROW(fn::network::fn_A44340), "lanec_network", "function_A44340", GAME_MEMBER(function_A44340)},
    {EXE_ROW(fn::network::fn_A446A0), "lanec_network", "function_A446A0", GAME_MEMBER(function_A446A0)},
    {EXE_ROW(fn::network::XLiveSystem_IgnoreString_Slot9C), "lanec_network", "XLiveSystem_IgnoreString_Slot9C", GAME_STDCALL(XLiveSystem_IgnoreString_Slot9C)},
    {s32(game::exe::fn::shared::fn_A449A0), "lanec_network", "sub_A449A0", enter_A449A0},
    {EXE_ROW(fn::network::STL_XLiveStatRecordVector_Assign_00a47350), "lanec_network", "STL_XLiveStatRecordVector_Assign", GAME_MEMBER(STL_XLiveStatRecordVector_Assign)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnTrue_Slot1A8), "lanec_network", "XLiveSystem_ReturnTrue_Slot1A8", GAME_STDCALL(XLiveSystem_ReturnTrue_Slot1A8)},
    {EXE_ROW(fn::network::XLiveSystem_Nop_SlotF8), "lanec_network", "XLiveSystem_Nop_SlotF8", GAME_STDCALL(XLiveSystem_Nop_SlotF8)},
    {EXE_ROW(fn::network::XLiveSystem_Nop_SlotFC), "lanec_network", "XLiveSystem_Nop_SlotFC", GAME_STDCALL(XLiveSystem_Nop_SlotFC)},
    {EXE_ROW(fn::network::XLiveSystem_Nop_Slot100), "lanec_network", "XLiveSystem_Nop_Slot100", GAME_STDCALL(XLiveSystem_Nop_Slot100)},
    {EXE_ROW(fn::network::XLiveSystem_Nop_Slot104), "lanec_network", "XLiveSystem_Nop_Slot104", GAME_STDCALL(XLiveSystem_Nop_Slot104)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnFalse_Slot10C), "lanec_network", "XLiveSystem_ReturnFalse_Slot10C", GAME_STDCALL(XLiveSystem_ReturnFalse_Slot10C)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnFalse_Slot110), "lanec_network", "XLiveSystem_ReturnFalse_Slot110", GAME_STDCALL(XLiveSystem_ReturnFalse_Slot110)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnZeroFloat_Slot108), "lanec_network", "XLiveSystem_ReturnZeroFloat_Slot108", GAME_STDCALL(XLiveSystem_ReturnZeroFloat_Slot108)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnFalse_Slot114), "lanec_network", "XLiveSystem_ReturnFalse_Slot114", GAME_STDCALL(XLiveSystem_ReturnFalse_Slot114)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnFalse_Slot11C), "lanec_network", "XLiveSystem_ReturnFalse_Slot11C", GAME_STDCALL(XLiveSystem_ReturnFalse_Slot11C)},
    {EXE_ROW(fn::network::XLiveSystem_Nop_Slot118), "lanec_network", "XLiveSystem_Nop_Slot118", GAME_STDCALL(XLiveSystem_Nop_Slot118)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnTrue_SlotE8), "lanec_network", "XLiveSystem_ReturnTrue_SlotE8", GAME_STDCALL(XLiveSystem_ReturnTrue_SlotE8)},
    {EXE_ROW(fn::network::XLiveSystem_Nop_SlotF0), "lanec_network", "XLiveSystem_Nop_SlotF0", GAME_STDCALL(XLiveSystem_Nop_SlotF0)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnTrue_Slot134), "lanec_network", "XLiveSystem_ReturnTrue_Slot134", GAME_STDCALL(XLiveSystem_ReturnTrue_Slot134)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnTrue_Slot138), "lanec_network", "XLiveSystem_ReturnTrue_Slot138", GAME_STDCALL(XLiveSystem_ReturnTrue_Slot138)},
};
extern "C" const x32::Fn k3a_00A47350 = GAME_MEMBER(STL_XLiveStatRecordVector_Assign); extern "C" void k3_00A47350(x32::Cpu& c) { k3a_00A47350(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
