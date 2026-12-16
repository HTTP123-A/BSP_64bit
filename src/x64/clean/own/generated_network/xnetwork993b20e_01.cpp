// xnetwork993b20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork993b20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork993b20e {
namespace {
// 993B20
void function_993B20(Object_1* self, XLiveStatsBlock* xLiveStatsBlock, XLiveStatsBlock* xLiveStatsBlock2) {
    exe::function_993990(xLiveStatsBlock, xLiveStatsBlock2, self, xLiveStatsBlock2);
}

// 993B70
XLiveStatsBlock* function_993B70(Object_1* self, XLiveStatsBlock* xLiveStatsBlock, Object_1* object, XLiveStatsBlock* xLiveStatsBlock2, Object_1* object2, XLiveStatsBlock* xLiveStatsBlock3) {
    if (xLiveStatsBlock2 != xLiveStatsBlock3) {
        auto* result = exe::function_993540(xLiveStatsBlock3, self->xLiveStatsBlock_8, xLiveStatsBlock2);
        exe::function_993990(result, self->xLiveStatsBlock_8, self, xLiveStatsBlock);
        self->xLiveStatsBlock_8.address = addressOf(result);
    }
    xLiveStatsBlock->vtable00.address = addressOf(object);
    xLiveStatsBlock->xLiveStatsBlock_4.address = addressOf(xLiveStatsBlock2);
    return xLiveStatsBlock;
}

// 993C90
void function_993C90(Object_1* self) {
    auto* xLiveStatsBlock_8 = self->xLiveStatsBlock_8.get();
    auto* xLiveStatsBlock_4 = self->xLiveStatsBlock_4.get();
    XLiveStatsBlock xLiveStatsBlock{};
    exe::function_993B70(self, &xLiveStatsBlock, self, xLiveStatsBlock_4, self, xLiveStatsBlock_8);
}

// 993CD0
// to polish: 7 places without a name
void function_993CD0(Object_1* self, u32, XLiveStatsBlock* xLiveStatsBlock, u32 arg3, s32 arg4) {
    struct { XLiveStatRecord part; u8 rest[4]; } xLiveStatRecord_{};
    XLiveStatRecord& xLiveStatRecord = xLiveStatRecord_.part;
    xLiveStatRecord.field_54.address = addressOf(self);
    exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord, arg4);
    auto* xLiveStatsBlock_4 = self->xLiveStatsBlock_4.get();
    u32 value{};
    if (!xLiveStatsBlock_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->xLiveStatsBlock_C.address - addressOf(xLiveStatsBlock_4)) / 80;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!xLiveStatsBlock_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->xLiveStatsBlock_8.address - addressOf(xLiveStatsBlock_4)) / 80;
            value3 = value4;
        }
        if (u32(s32(maxItems(80)) - value3) < arg3) exe::function_993850();
        s32 value5{};
        if (!xLiveStatsBlock_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->xLiveStatsBlock_8.address - addressOf(xLiveStatsBlock_4)) / 80;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* xLiveStatsBlock_8 = self->xLiveStatsBlock_8.get();
            const u32 value7 = s32(addressOf(xLiveStatsBlock_8) - addressOf(xLiveStatsBlock)) / 80;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 80;
                XLiveStatsBlock* xLiveStatsBlock2 = pointer<XLiveStatsBlock>(s32(addressOf(xLiveStatsBlock_8)) - value8);
                self->xLiveStatsBlock_8.address = addressOf(exe::function_993C20(self, xLiveStatsBlock2, xLiveStatsBlock_8, xLiveStatsBlock_8));
                exe::function_9938C0(xLiveStatsBlock, xLiveStatsBlock2, xLiveStatsBlock_8);
                exe::function_9935A0(xLiveStatsBlock, advance(xLiveStatsBlock, value8), &xLiveStatRecord);
            }
            else {
                const s32 value9 = arg3 * 80;
                exe::function_993C20(self, xLiveStatsBlock, xLiveStatsBlock_8, advance(xLiveStatsBlock, value9));
                auto* xLiveStatsBlock_82 = self->xLiveStatsBlock_8.get();
                const s32 value10 = s32(addressOf(xLiveStatsBlock_82) - addressOf(xLiveStatsBlock)) / 80;
                exe::function_993AE0(self, xLiveStatsBlock_82, s32(arg3) - value10, &xLiveStatRecord);
                self->xLiveStatsBlock_8.address = addressOf(advance(self->xLiveStatsBlock_8.get(), value9));
                exe::function_9935A0(xLiveStatsBlock, s32(self->xLiveStatsBlock_8.address) - value9, &xLiveStatRecord);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(80)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!xLiveStatsBlock_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->xLiveStatsBlock_8.address - addressOf(xLiveStatsBlock_4)) / 80;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_992B10(self) + s32(arg3));
            }
            auto* result = exe::function_992C90(bad_alloc_std);
            auto* xLiveStatsBlock_42 = self->xLiveStatsBlock_4.get();
            xLiveStatRecord.field_50 = 0;
            auto* result2 = exe::function_993AE0(self, exe::function_9937B0(xLiveStatsBlock_42, xLiveStatsBlock, result, self, result, at<s32>(&xLiveStatRecord, 80)), arg3, &xLiveStatRecord);
            auto* xLiveStatsBlock_83 = self->xLiveStatsBlock_8.get();
            xLiveStatRecord.field_50 = 0;
            exe::function_9937B0(xLiveStatsBlock, xLiveStatsBlock_83, result2, self, result2, at<s32>(&xLiveStatRecord, 80));
            auto* xLiveStatsBlock_43 = self->xLiveStatsBlock_4.get();
            s32 value14{};
            if (!xLiveStatsBlock_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->xLiveStatsBlock_8.address - addressOf(xLiveStatsBlock_43)) / 80;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (xLiveStatsBlock_43) {
                exe::function_993990(xLiveStatsBlock_43, self->xLiveStatsBlock_8, self, result2);
                exe::free(self->xLiveStatsBlock_4);
            }
            self->xLiveStatsBlock_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 80));
            self->xLiveStatsBlock_8.address = addressOf(advance(result, value16 * 80));
            self->xLiveStatsBlock_4.address = addressOf(result);
        }
    }
    xLiveStatRecord.field_8.destroy();
}

// 993FD0
// to polish: 2 places without a name
Object_8* function_993FD0(Object_1* self, Object_8* object, s32 arg2, XLiveStatsBlock* xLiveStatsBlock, s32 arg4) {
    auto* xLiveStatsBlock_4 = self->xLiveStatsBlock_4.get();
    XLiveStatsBlock* xLiveStatsBlock2{};
    s32 value{};
    XLiveStatsBlock* xLiveStatsBlock_42{};
    if (xLiveStatsBlock_4) {
        auto* xLiveStatsBlock_8 = self->xLiveStatsBlock_8.get();
        const s32 value2 = s32(addressOf(xLiveStatsBlock_8) - addressOf(xLiveStatsBlock_4)) / 80;
        if (value2 != 0) {
            const s32 value3 = s32(addressOf(xLiveStatsBlock) - addressOf(xLiveStatsBlock_4)) / 80;
            value = value3;
            exe::function_993CD0(self, arg2, xLiveStatsBlock, 1, arg4);
            xLiveStatsBlock_42 = self->xLiveStatsBlock_4.get();
            xLiveStatsBlock2 = advance(xLiveStatsBlock_42, value * 80);
            object->xLiveStatsBlock_4.address = addressOf(xLiveStatsBlock2);
            object->field_0.address = addressOf(self);
            return object;
        }
    }
    value = 0;
    exe::function_993CD0(self, arg2, xLiveStatsBlock, 1, arg4);
    xLiveStatsBlock_42 = self->xLiveStatsBlock_4.get();
    xLiveStatsBlock2 = advance(xLiveStatsBlock_42, value * 80);
    object->xLiveStatsBlock_4.address = addressOf(xLiveStatsBlock2);
    object->field_0.address = addressOf(self);
    return object;
}

// 994080
XLiveStatsBlock* XLiveStatsBlock_Construct(XLiveStatsBlock* self) {
    self->vtable00.address = addressOf(pointer<Object_1>(kTable_XLiveStatsBlock));
    self->field_20 = 15u;
    self->field_1C = 0;
    self->field_C = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_40 = 0;
    self->field_41 = 0;
    self->field_42 = 1;
    self->field_43 = 0;
    self->field_50.sessionRecord_4.address = 0;
    self->field_50.field_8 = 0;
    self->field_50.field_C = 0;
    self->field_64.xLiveStatsBlock_4.address = 0;
    self->field_64.xLiveStatsBlock_8.address = 0;
    self->field_64.xLiveStatsBlock_C.address = 0;
    self->field_4C = 0;
    self->field_4D = 0;
    self->field_60 = 2;
    return self;
}

// 994100
bool XLiveSystem_IsLiveMode(XLiveStatsBlock* self) {
    return self->field_60 == 0;
}

// 994110
bool XLiveSystem_IsSystemLinkMode(XLiveStatsBlock* self) {
    return self->field_60 == 1;
}

// 994120
s32 XLiveSystem_SetNetworkMode(XLiveStatsBlock* self, s32 mode) {
    self->field_60 = mode;
    return mode;
}

// 994130
void XLiveSystemBase_SetString_Slot18(XLiveStatsBlock* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16) {
    Object_9& local = argumentObject<Object_9>(1);
    exe::OnlinePlayerInfo_Assign(&self->field_8, &local);
    if (local.field_18 >= 16u) exe::free(local.field_4);
}

// 994180
void XLiveStatsBlock_Destruct(XLiveStatsBlock* self) {
    self->vtable00.address = addressOf(pointer<Object_1>(kTable_XLiveStatsBlock));
    auto* xLiveStatsBlock_4 = self->field_64.xLiveStatsBlock_4.get();
    auto* object = &self->field_64;
    if (xLiveStatsBlock_4) {
        exe::function_993990(xLiveStatsBlock_4, object->xLiveStatsBlock_8, object, self);
        exe::free(object->xLiveStatsBlock_4);
    }
    object->xLiveStatsBlock_4.address = 0;
    object->xLiveStatsBlock_8.address = 0;
    object->xLiveStatsBlock_C.address = 0;
    auto* sessionRecord_4 = self->field_50.sessionRecord_4.get();
    auto* object2 = &self->field_50;
    if (sessionRecord_4) {
        exe::SessionRecord_DestroyRange(sessionRecord_4, object2->field_8, object2, self);
        exe::free(object2->sessionRecord_4);
    }
    object2->sessionRecord_4.address = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    if (self->field_20 >= 16u) exe::free(at<s32>(self, 12));
    self->field_1C = 0;
    self->field_20 = 15u;
    self->field_C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_993B20), "auto_network", "function_993B20", GAME_MEMBER(function_993B20)},
    {EXE_ROW(fn::network::fn_993B70), "auto_network", "function_993B70", GAME_MEMBER(function_993B70)},
    {EXE_ROW(fn::network::fn_993C90), "auto_network", "function_993C90", GAME_MEMBER(function_993C90)},
    {EXE_ROW(fn::network::fn_993CD0), "auto_network", "function_993CD0", GAME_MEMBER(function_993CD0)},
    {EXE_ROW(fn::network::function_993FD0), "auto_network", "function_993FD0", GAME_MEMBER(function_993FD0)},
    {EXE_ROW(fn::network::BSP_XLiveStatsBlock_Construct), "auto_network", "XLiveStatsBlock_Construct", GAME_MEMBER(XLiveStatsBlock_Construct)},
    {EXE_ROW(fn::network::XLiveSystem_IsLiveMode), "auto_network", "XLiveSystem_IsLiveMode", GAME_MEMBER(XLiveSystem_IsLiveMode)},
    {EXE_ROW(fn::network::XLiveSystem_IsSystemLinkMode), "auto_network", "XLiveSystem_IsSystemLinkMode", GAME_MEMBER(XLiveSystem_IsSystemLinkMode)},
    {EXE_ROW(fn::network::XLiveSystem_SetNetworkMode), "auto_network", "XLiveSystem_SetNetworkMode", GAME_MEMBER(XLiveSystem_SetNetworkMode)},
    {EXE_ROW(fn::network::XLiveSystemBase_SetString_Slot18), "auto_network", "XLiveSystemBase_SetString_Slot18", GAME_MEMBER(XLiveSystemBase_SetString_Slot18)},
    {EXE_ROW(fn::network::BSP_XLiveStatsBlock_Destruct), "auto_network", "XLiveStatsBlock_Destruct", GAME_MEMBER(XLiveStatsBlock_Destruct)},
};
extern "C" const x32::Fn k3a_00993B20 = GAME_MEMBER(function_993B20); extern "C" void k3_00993B20(x32::Cpu& c) { k3a_00993B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993B70 = GAME_MEMBER(function_993B70); extern "C" void k3_00993B70(x32::Cpu& c) { k3a_00993B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993C90 = GAME_MEMBER(function_993C90); extern "C" void k3_00993C90(x32::Cpu& c) { k3a_00993C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993CD0 = GAME_MEMBER(function_993CD0); extern "C" void k3_00993CD0(x32::Cpu& c) { k3a_00993CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994180 = GAME_MEMBER(XLiveStatsBlock_Destruct); extern "C" void k3_00994180(x32::Cpu& c) { k3a_00994180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994080 = GAME_MEMBER(XLiveStatsBlock_Construct); extern "C" void k3_00994080(x32::Cpu& c) { k3a_00994080(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
