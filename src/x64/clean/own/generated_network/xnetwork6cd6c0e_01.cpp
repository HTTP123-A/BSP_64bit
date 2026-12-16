// xnetwork6cd6c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork6cd6c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork6cd6c0e {
namespace {
// 6CD6C0
bool AirOps_HandleSessionMessage(AirOps* self, UnitHandle* message) {
    const s32 value = message->field_10 - 129;
    switch (value) {
    case 0: {
        exe::AirOps_ApplySlotSetup(self, message);
        return true;
    }
    case 1: {
        exe::AirOps_SlotOrderMessage82(self, message);
        return true;
    }
    case 2: {
        exe::AirOps_LaunchSlotMessage83(self, message->vehicleClass_20, part<u8>(message->field_24, 0));
        return true;
    }
    case 3: {
        exe::AirOps_ApplySlotRecordMessage84(self, message);
        return true;
    }
    case 4: {
        auto* child_0 = self->field_40.field_4->field_0.get();
        auto* object = &self->field_40;
        for (;;) {
            auto* child_4 = object->field_4.get();
            if (child_0 == child_4) return true;
            auto* vehicleClass_20 = message->vehicleClass_20.get();
            const s32 value_8 = child_0->field_8;
            s32 orCreateThunk{};
            if (!vehicleClass_20) {
                orCreateThunk = 0;
            }
            else {
                orCreateThunk = exe::VehicleClass_GetOrCreateThunk(vehicleClass_20);
            }
            if (value_8 == orCreateThunk) {
                const s32 value_24 = message->field_24;
                child_0->field_C = value_24;
            }
            child_0 = child_0->field_0.get();
        }
    }
    case 5: {
        auto* child_3C = self->field_3C.get();
        callVirtual(child_3C, 5, {exe::UnitHandle_Resolve20(message)});
        return true;
    }
    case 7: {
        self->field_E0 = part<u8>(message->vehicleClass_20, 0);
        self->field_E1 = part<u8>(message->vehicleClass_20, 1);
        self->field_E4 = message->field_24;
        return true;
    }
    case 8: {
        exe::AirOps_LaunchStart(self, message->vehicleClass_20, 0);
        return true;
    }
    default: {
        return false;
    }
    }
}

// 6D1550
void SessionScalar98_Read(MotherShip* self, s32 arg1) {
    Object_8 local2{};
    local2.field_0 = arg1;
    const s32 value_0 = local2.field_0;
    exe::SessionMessage_ReadExtendedHeader(self, value_0);
    BitCursor* bitCursor = pointer<BitCursor>(value_0 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadBoolean(bitCursor, &local2);
    if (part<u8>(local2.field_0, 0) == 0) {
        self->field_20 = -1.0f;
        return;
    }
    s32 local{};
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    float x = float(local);
    if (local < 0) x += 4.2949673e+09f;
    self->field_20 = x * 0.25f;
}

// 6D16A0
SessionMessage* SessionMessage_AIRBASE_SET_RUNWAYFAILURE_ConstructForRead(SessionMessage* self) {
    exe::SessionMessage_ConstructBase(self, 114);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->entries = 256.0f;
    self->vtable = kTable_MotherShip;
    return self;
}

// 6D16F0
s32 SessionMessage_AIRBASE_SET_RUNWAYFAILURE_IsType(s32 arg1) {
    if (arg1 != 114 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6D1720
SessionMessage* SessionMessage_AIRBASE_CLEAR_RUNWAYFAILURE_ConstructForRead(SessionMessage* self) {
    exe::SessionMessage_ConstructBase(self, 115);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->entries = 256.0f;
    self->vtable = kTable_BSP;
    return self;
}

// 6D1770
s32 SessionMessage_AIRBASE_CLEAR_RUNWAYFAILURE_IsType(s32 arg1) {
    if (arg1 != 115 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6D17A0
SessionMessage* SessionMessage_AIRBASE_SET_HANGARFAILURE_ConstructForRead(SessionMessage* self) {
    exe::SessionMessage_ConstructBase(self, 116);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->entries = 256.0f;
    self->vtable = kTable_MotherShip_;
    return self;
}

// 6D17F0
s32 SessionMessage_AIRBASE_SET_HANGARFAILURE_IsType(s32 arg1) {
    if (arg1 != 116 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6D1820
SessionMessage* SessionMessage_AIRBASE_CLEAR_HANGARFAILURE_ConstructForRead(SessionMessage* self) {
    exe::SessionMessage_ConstructBase(self, 117);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->entries = 256.0f;
    self->vtable = kTable_BSP_;
    return self;
}

// 6D1870
s32 SessionMessage_AIRBASE_CLEAR_HANGARFAILURE_IsType(s32 arg1) {
    if (arg1 != 117 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6D2F20
void SessionScalar98_Write(MotherShip* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_1C.field_0, 0));
    if (0.1f >= self->field_20) {
        exe::BitCursor_WriteBoolean(bitCursor, 0);
        return;
    }
    exe::BitCursor_WriteBoolean(bitCursor, 1);
    s32 value = s32(self->field_20 * 4.0f);
    if (value < 0) {
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, 0, 8);
        return;
    }
    if (value > 255) value = 255;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value, 8);
}

// ---- functions whose arguments come in registers

x32::Rep rows[] = {
    {EXE_ROW(fn::airBase::handleMessage), "auto_network", "AirOps_HandleSessionMessage", GAME_MEMBER(AirOps_HandleSessionMessage)},
    {EXE_ROW(fn::network::BSP_SessionScalar98_Read), "auto_network", "SessionScalar98_Read", GAME_MEMBER(SessionScalar98_Read)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_SET_RUNWAYFAILURE_Constru), "auto_network", "SessionMessage_AIRBASE_SET_RUNWAYFAILURE_ConstructForRead", GAME_MEMBER(SessionMessage_AIRBASE_SET_RUNWAYFAILURE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_SET_RUNWAYFAILURE_IsType), "auto_network", "SessionMessage_AIRBASE_SET_RUNWAYFAILURE_IsType", GAME_STDCALL(SessionMessage_AIRBASE_SET_RUNWAYFAILURE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_CLEAR_RUNWAYFAILURE_Const), "auto_network", "SessionMessage_AIRBASE_CLEAR_RUNWAYFAILURE_ConstructForRead", GAME_MEMBER(SessionMessage_AIRBASE_CLEAR_RUNWAYFAILURE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_CLEAR_RUNWAYFAILURE_IsTyp), "auto_network", "SessionMessage_AIRBASE_CLEAR_RUNWAYFAILURE_IsType", GAME_STDCALL(SessionMessage_AIRBASE_CLEAR_RUNWAYFAILURE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_SET_HANGARFAILURE_Constru), "auto_network", "SessionMessage_AIRBASE_SET_HANGARFAILURE_ConstructForRead", GAME_MEMBER(SessionMessage_AIRBASE_SET_HANGARFAILURE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_SET_HANGARFAILURE_IsType), "auto_network", "SessionMessage_AIRBASE_SET_HANGARFAILURE_IsType", GAME_STDCALL(SessionMessage_AIRBASE_SET_HANGARFAILURE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_CLEAR_HANGARFAILURE_Const), "auto_network", "SessionMessage_AIRBASE_CLEAR_HANGARFAILURE_ConstructForRead", GAME_MEMBER(SessionMessage_AIRBASE_CLEAR_HANGARFAILURE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_CLEAR_HANGARFAILURE_IsTyp), "auto_network", "SessionMessage_AIRBASE_CLEAR_HANGARFAILURE_IsType", GAME_STDCALL(SessionMessage_AIRBASE_CLEAR_HANGARFAILURE_IsType)},
    {EXE_ROW(fn::network::BSP_SessionScalar98_Write), "auto_network", "SessionScalar98_Write", GAME_MEMBER(SessionScalar98_Write)},
};
extern "C" const x32::Fn k3a_006D1550 = GAME_MEMBER(SessionScalar98_Read); extern "C" void k3_006D1550(x32::Cpu& c) { k3a_006D1550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006D2F20 = GAME_MEMBER(SessionScalar98_Write); extern "C" void k3_006D2F20(x32::Cpu& c) { k3a_006D2F20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
