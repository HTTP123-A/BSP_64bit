// xnetworka42980_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka42980_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayouta42980 {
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
    {EXE_ROW(fn::network::fn_A446A0), "lanec_network", "function_A446A0", GAME_MEMBER(function_A446A0)},
    {EXE_ROW(fn::network::XLiveSystem_IgnoreString_Slot9C), "lanec_network", "XLiveSystem_IgnoreString_Slot9C", GAME_STDCALL(XLiveSystem_IgnoreString_Slot9C)},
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
