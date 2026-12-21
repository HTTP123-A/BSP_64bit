// xcontainers993b20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers993b20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout993b20e {
namespace {
// 993B20
void StatRecordVector_DestroyRange(Object_1* self, XLiveStatsBlock* xLiveStatsBlock, XLiveStatsBlock* xLiveStatsBlock2) {
    exe::function_993990(xLiveStatsBlock, xLiveStatsBlock2, self, xLiveStatsBlock2);
}

// 993B70
XLiveStatsBlock* StatRecordVector_EraseRange(Object_1* self, XLiveStatsBlock* xLiveStatsBlock, Object_1* object, XLiveStatsBlock* xLiveStatsBlock2, Object_1* object2, XLiveStatsBlock* xLiveStatsBlock3) {
    if (xLiveStatsBlock2 != xLiveStatsBlock3) {
        auto* result = exe::function_993540(xLiveStatsBlock3, self->xLiveStatsBlock_8, xLiveStatsBlock2);
        exe::function_993990(result, self->xLiveStatsBlock_8, self, xLiveStatsBlock);
        self->xLiveStatsBlock_8.address = addressOf(result);
    }
    xLiveStatsBlock->vtable00.address = addressOf(object);
    xLiveStatsBlock->xLiveStatsBlock_4.address = addressOf(xLiveStatsBlock2);
    return xLiveStatsBlock;
}

// 993CD0
// to polish: 7 places without a name
void StatRecordVector_InsertN(Object_1* self, u32, XLiveStatsBlock* xLiveStatsBlock, u32 arg3, s32 arg4) {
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
Object_8* StatRecordVector_Insert(Object_1* self, Object_8* object, s32 arg2, XLiveStatsBlock* xLiveStatsBlock, s32 arg4) {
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


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_993B20), "auto_shared_containers", "StatRecordVector_DestroyRange", GAME_MEMBER(StatRecordVector_DestroyRange)},
    {EXE_ROW(fn::network::fn_993B70), "auto_shared_containers", "StatRecordVector_EraseRange", GAME_MEMBER(StatRecordVector_EraseRange)},
    {EXE_ROW(fn::network::fn_993CD0), "auto_shared_containers", "StatRecordVector_InsertN", GAME_MEMBER(StatRecordVector_InsertN)},
    {EXE_ROW(fn::network::function_993FD0), "auto_shared_containers", "StatRecordVector_Insert", GAME_MEMBER(StatRecordVector_Insert)},
};
extern "C" const x32::Fn k3a_00993B20 = GAME_MEMBER(StatRecordVector_DestroyRange); extern "C" void k3_00993B20(x32::Cpu& c) { k3a_00993B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993B70 = GAME_MEMBER(StatRecordVector_EraseRange); extern "C" void k3_00993B70(x32::Cpu& c) { k3a_00993B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993CD0 = GAME_MEMBER(StatRecordVector_InsertN); extern "C" void k3_00993CD0(x32::Cpu& c) { k3a_00993CD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
