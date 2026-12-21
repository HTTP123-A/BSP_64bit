// xplanes6d4370e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/planes/airframe.h"
#include "own/auto/checked_iterators.h"
#include "xplanes6d4370e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes6d4370e {
namespace {
// 6D4370
void AirOpsStockSnapshot_Destruct(AirOpsStockSnapshot* self) {
    self->field_0 = kTable_SessionMessage;
    auto* child_1C = self->field_1C.get();
    if (child_1C) exe::free(child_1C);
    self->field_1C.address = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    auto* child_C = self->field_C.get();
    if (child_C) exe::free(child_C);
    self->field_C.address = 0;
    self->field_10 = 0;
    self->field_14 = 0;
}

// 6D44F0
// to polish: 8 places without a name
void AirOpsStockSnapshot_Write(AirOpsStockSnapshot* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_4, 6);
    auto* child_C = self->field_C.get();
    u32 value{};
    if (!child_C) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_10 - s32(addressOf(child_C))) / 12;
        value = value2;
    }
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value, 6);
    const s32 value3 = 0;
    for (u32 i = 0u; i < value; ++i) {
        checked::checkIndex<12>(advance(self, 8), i);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(self->field_C, s32(i) * 12), 10);
        checked::checkIndex<12>(advance(self, 8), i);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(self->field_C, s32(i) * 12 + 4), 8);
        checked::checkIndex<12>(advance(self, 8), i);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(self->field_C, s32(i) * 12 + 8), 3);
    }
    auto* child_1C = self->field_1C.get();
    u32 value4{};
    if (!child_1C) {
        value4 = 0u;
    }
    else {
        const u32 value5 = (self->field_20 - s32(addressOf(child_1C))) / 20;
        value4 = value5;
    }
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value4, 6);
    const s32 value6 = 0;
    for (u32 j = 0u; j < value4; ++j) {
        checked::checkIndex<20>(advance(self, 24), j);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(self->field_1C, s32(j) * 20), 10);
        checked::checkIndex<20>(advance(self, 24), j);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(self->field_1C, s32(j) * 20 + 4), 6);
        checked::checkIndex<20>(advance(self, 24), j);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(self->field_1C, s32(j) * 20 + 8), 4);
        checked::checkIndex<20>(advance(self, 24), j);
        exe::BitCursor_WriteWordBits(bitCursor, at<u16>(self->field_1C, s32(j) * 20 + 12), 12);
        checked::checkIndex<20>(advance(self, 24), j);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(self->field_1C, s32(j) * 20 + 16), 3);
    }
}

// 6E3520
s32 function_6E3520(Object_5* self) {
    return self->field_488;
}

// 746A00
// to polish: 10 places without a name
void RefMemberSet_Release(RefMemberSet* self) {
    auto* child_24 = self->field_24.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_24) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_24, 4)}) == 0) callVirtual(child_24, 0);
        self->field_24.address = 0;
    }
    auto* child_20 = self->field_20.get();
    if (child_20) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_20, 4)}) == 0) callVirtual(child_20, 0);
        self->field_20.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    auto* child_18 = self->field_18.get();
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_14 = self->field_14.get();
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_C = self->field_C.get();
    if (child_C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_C, 4)}) == 0) callVirtual(child_C, 0);
        self->field_C.address = 0;
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_8, 4)}) == 0) callVirtual(child_8, 0);
        self->field_8.address = 0;
    }
    auto* child_4 = self->field_4.get();
    if (child_4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_4, 4)}) == 0) callVirtual(child_4, 0);
        self->field_4.address = 0;
    }
    auto* child_0 = self->field_0.get();
    if (child_0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
        self->field_0.address = 0;
    }
}

// 749D20
void landing_ship_create_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_SHIP_CREATE_Read(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_12C, 13);
    exe::BitCursor_ReadWordBits(bitCursor, advance(&self->field_12C, 2), 12);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_130, 4);
}

// 74E0F0
ReconPlaneUnitInstance* ReconPlaneUnitInstance_Construct(ReconPlaneUnitInstance* self, s32 arg1) {
    exe::PlaneUnitInstance_Construct(self, arg1, 0);
    self->field_0 = game::exe::var::rdata::rdata_D00070;
    self->field_10 = kTable_ReconPlaneUnitInstance;
    self->field_24 = kTable_ReconPlaneUnitInstance_;
    self->field_170 = kTable_ReconPlaneUnitInstance__;
    self->field_1E4 = kTable_ReconPlaneUnitInstance___;
    self->field_310 = kTable_ReconPlaneUnitInstance____;
    self->field_38C = kTable_ReconPlaneUnitInstance_____;
    self->field_72C = kTable_ReconPlaneUnitInstance______;
    self->field_C4 = 20;
    self->field_AAC = 11;
    return self;
}

// 74E160
s32 PlaneUnit_VSlot1C0_Get808(PlaneUnit* self) {
    return self->field_808;
}

// 74E1A0
s32 PlaneUnit_VSlot10C(PlaneUnit* self) {
    if (!(callVirtualFloat(self, 14) > 3.0f)) return 0;
    return 1;
}

// 74E1C0
u8 function_74E1C0(Object_20* self) {
    return self->field_968;
}

// 74E1E0
void Plane_SetForwardSpeed_VtableThunk(Plane* self, float x1) {
    exe::PlaneFlightController_SetForwardSpeed(&self->field_AB0, x1);
}

// 74E200
void function_74E200(s32 value, s32 arg1) {
    exe::PlaneFlightController_SetWorldVelocity(value + 2736, arg1);
}

// 74E210
bool PlaneControlMode_IsFreeFlight(ReconPlaneUnitInstance* self) {
    constexpr u32 kModeInPlane = 0x72C;                                   // self is the control mode, a part of the plane
    return game::planes::statusAt(addressOf(self) - kModeInPlane).state == 7;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::AirOpsStockSnapshot_Destruct), "auto_planes", "AirOpsStockSnapshot_Destruct", GAME_MEMBER(AirOpsStockSnapshot_Destruct)},
    {EXE_ROW(fn::other::BSP_AirOpsStockSnapshot_Write), "auto_planes", "AirOpsStockSnapshot_Write", GAME_MEMBER(AirOpsStockSnapshot_Write)},
    {EXE_ROW(fn::planes::fn_6E3520), "auto_planes", "function_6E3520", GAME_MEMBER(function_6E3520)},
    {EXE_ROW(fn::other::BSP_RefMemberSet_Release_00746a00), "auto_planes", "RefMemberSet_Release", GAME_MEMBER(RefMemberSet_Release)},
    {EXE_ROW(fn::planes::landing_ship_create_read), "auto_planes", "landing_ship_create_read", GAME_MEMBER(landing_ship_create_read)},
    {EXE_ROW(fn::planes::BSP_ReconPlaneUnitInstance_Construct), "auto_planes", "ReconPlaneUnitInstance_Construct", GAME_MEMBER(ReconPlaneUnitInstance_Construct)},
    {EXE_ROW(fn::planes::PlaneUnit_VSlot1C0_Get808), "auto_planes", "PlaneUnit_VSlot1C0_Get808", GAME_MEMBER(PlaneUnit_VSlot1C0_Get808)},
    {EXE_ROW(fn::planes::PlaneUnit_VSlot10C), "auto_planes", "PlaneUnit_VSlot10C", GAME_MEMBER(PlaneUnit_VSlot10C)},
    {EXE_ROW(fn::planes::function_74E1C0), "auto_planes", "function_74E1C0", GAME_MEMBER(function_74E1C0)},
    {EXE_ROW(fn::planes::Plane_SetForwardSpeed_VtableThunk), "auto_planes", "Plane_SetForwardSpeed_VtableThunk", GAME_MEMBER(Plane_SetForwardSpeed_VtableThunk)},
    {EXE_ROW(fn::planes::function_74E200), "auto_planes", "function_74E200", GAME_MEMBER(function_74E200)},
    {EXE_ROW(fn::planes::PlaneControlMode_IsFreeFlight), "auto_planes", "PlaneControlMode_IsFreeFlight", GAME_MEMBER(PlaneControlMode_IsFreeFlight)},
};
extern "C" const x32::Fn k3a_006D44F0 = GAME_MEMBER(AirOpsStockSnapshot_Write); extern "C" void k3_006D44F0(x32::Cpu& c) { k3a_006D44F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00746A00 = GAME_MEMBER(RefMemberSet_Release); extern "C" void k3_00746A00(x32::Cpu& c) { k3a_00746A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074E0F0 = GAME_MEMBER(ReconPlaneUnitInstance_Construct); extern "C" void k3_0074E0F0(x32::Cpu& c) { k3a_0074E0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E3520 = GAME_MEMBER(function_6E3520); extern "C" void k3_006E3520(x32::Cpu& c) { k3a_006E3520(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
