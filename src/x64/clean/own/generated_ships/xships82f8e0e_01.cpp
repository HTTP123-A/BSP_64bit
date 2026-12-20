// xships82f8e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships82f8e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships82f8e0e {
namespace {
// 82F8E0
void ShipClass_ResizeIdleRecords(ShipClass* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    ShipIdleRecord& shipIdleRecord = argumentObject<ShipIdleRecord>(2);
    const s32 maxRotAngleChangeRatio = self->maxRotAngleChangeRatio;
    u32 value{};
    if (maxRotAngleChangeRatio == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->maxSpeed - maxRotAngleChangeRatio;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (value >= arg1) {
        if (maxRotAngleChangeRatio != 0) {
            const s32 maxSpeed = self->maxSpeed;
            const s32 value4 = maxSpeed - maxRotAngleChangeRatio;
            const u32 value5 = value4 / 28;
            if (arg1 < value5) {
                checked::checkIteratorRange(maxRotAngleChangeRatio, maxSpeed);
                const s32 maxRotAngleChangeRatio2 = self->maxRotAngleChangeRatio;
                checked::checkIteratorRange(maxRotAngleChangeRatio2, at<u32>(self, 8));
                Object_2 local{};
                local.field_4 = maxRotAngleChangeRatio2;
                const s32 value6 = s32(u32(maxRotAngleChangeRatio2) + arg1 * 28);
                checked::checkIteratorPoint(self, value6);
                exe::function_82F3C0(self, &local, self, value6, self, maxSpeed);
            }
        }
    }
    else {
        s32 value7{};
        if (maxRotAngleChangeRatio == 0) {
            value7 = 0;
        }
        else {
            const s32 value8 = self->maxSpeed - maxRotAngleChangeRatio;
            const s32 value9 = value8 / 28;
            value7 = value9;
        }
        const s32 maxSpeed2 = self->maxSpeed;
        checked::checkIteratorRange(maxRotAngleChangeRatio, maxSpeed2);
        exe::STL_Vector_InsertN(self, self, maxSpeed2, s32(arg1) - value7, &shipIdleRecord);
    }
    exe::ShipIdleRecord_Destruct(&shipIdleRecord);
}

// 82FD20
void ShipClass_ResizeTrafficRecords(ShipClass* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21) {
    TrafficRecord& trafficRecord = argumentObject<TrafficRecord>(2);
    const s32 maxRotAngleChangeRatio = self->maxRotAngleChangeRatio;
    u32 value{};
    if (maxRotAngleChangeRatio == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->maxSpeed - maxRotAngleChangeRatio) / 80;
        value = value2;
    }
    if (value >= arg1) {
        if (maxRotAngleChangeRatio != 0) {
            const s32 maxSpeed = self->maxSpeed;
            const u32 value3 = (maxSpeed - maxRotAngleChangeRatio) / 80;
            if (arg1 < value3) {
                checked::checkIteratorRange(maxRotAngleChangeRatio, maxSpeed);
                const s32 maxRotAngleChangeRatio2 = self->maxRotAngleChangeRatio;
                checked::checkIteratorRange(maxRotAngleChangeRatio2, at<u32>(self, 8));
                const s32 value4 = s32(u32(maxRotAngleChangeRatio2) + arg1 * 80);
                Object_4 local{};
                local.field_4 = maxRotAngleChangeRatio2;
                checked::checkIteratorPoint(self, value4);
                exe::function_82F4E0(self, &local, self, value4, self, maxSpeed);
            }
        }
    }
    else {
        s32 value5{};
        if (maxRotAngleChangeRatio == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->maxSpeed - maxRotAngleChangeRatio) / 80;
            value5 = value6;
        }
        const s32 maxSpeed2 = self->maxSpeed;
        checked::checkIteratorRange(maxRotAngleChangeRatio, maxSpeed2);
        exe::STL_Vector_InsertN_82FA00(self, self, maxSpeed2, s32(arg1) - value5, &trafficRecord);
    }
    exe::TrafficRecord_Destruct(&trafficRecord);
}

// 843020
s32 function_843020(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 32u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 32)));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipClass_ResizeIdleRecords), "auto_ships", "ShipClass_ResizeIdleRecords", GAME_MEMBER(ShipClass_ResizeIdleRecords)},
    {EXE_ROW(fn::ships::BSP_ShipClass_ResizeTrafficRecords), "auto_ships", "ShipClass_ResizeTrafficRecords", GAME_MEMBER(ShipClass_ResizeTrafficRecords)},
    {EXE_ROW(fn::ships::fn_843020), "auto_ships", "function_843020", GAME_MEMBER(function_843020)},
};
extern "C" const x32::Fn k3a_00843020 = GAME_MEMBER(function_843020); extern "C" void k3_00843020(x32::Cpu& c) { k3a_00843020(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
