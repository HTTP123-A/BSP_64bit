// xnetwork80f710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork80f710e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork80f710e {
namespace {
// 80F710
s32 SessionMessage_SenderControlSlot(SessionMessage* self) {
    auto* sender = self->sender.get();
    if (sender) return sender->field_20;
    return 8;
}

// 80FCF0
// to polish: 2 places without a name
SessionMessage* SessionMessage_SHIP_GUNS_SYNC_Construct(SessionMessage* self, SubmarineUnit* submarineUnit, s32 arg2, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 141);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 0;
    self->direction.address = addressOf(submarineUnit);
    self->vtable = kText_v;
    self->entries.field_0 = arg2 > 1;
    const bool yes = arg2 > 0 || u8(arg3) != 0;
    at<u8>(&self->entries, 2) = 0;
    at<u8>(&self->entries, 1) = yes;
    exe::function_BF7CD1(&self->entries.field_4, 68, 100, kFunction_SessionMessage_T_GUN_TURN_SYNC_Construct, kFunction_SessionMessageRoot_StoreVtable);
    return self;
}

// 813950
// to polish: 2 places without a name
void UnitInstance_ApplyGunSyncMessage(UnitInstance* self, Object_9* object) {
    if (object->field_22 != 0) {
        auto* child_48 = self->field_48.get();
        auto* object2 = &object->field_41;
        s32 value = 0;
        while (child_48) {
            if (callVirtual<bool>(child_48, 23, {34})) {
                at<u8>(object2, -1) = object->field_20;
                object2->field_0 = object->field_21;
                object2->field_23.address = addressOf(&child_48->field_4BC);
                void* p = as<void>(advance(object2, -29));
                exe::function_782790(p, object->field_C);
                callVirtual(child_48, 99, {p});
                ++value;
                object2 = advance(object2, 68);
                if (value >= object->field_22) break;
            }
            child_48 = child_48->field_44.get();
        }
    }
}

// 8139E0
SessionMessage* function_8139E0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage;
    exe::free(self->controllerSnapshot_110);
    part<s32>(self->items_114, 0) = kTable_SessionMessage_;
    exe::NetEntityCreateMessage_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 813A20
SessionMessage* SessionMessage_SHIP_CREATE_Construct(SessionMessage* self, s32 arg1, Object_12* object, s32 arg3) {
    exe::NetEntityCreateMessage_Construct(self, arg3, arg1, object, 1);
    self->vtable = kTable_SessionMessage;
    auto* allocate2 = as<WeaponDirectorStateMessage>(allocate(80u));
    ControllerSnapshot* buildEnables{};
    if (!allocate2) {
        buildEnables = nullptr;
    }
    else {
        buildEnables = exe::WeaponDirectorStateMessage_BuildEnables(allocate2, object->field_738);
    }
    auto* bsp = as<BSP>(self->items_114);
    self->controllerSnapshot_110.address = addressOf(buildEnables);
    bsp->model = kTable_SessionMessage_;
    self->items_114[8] = object->field_1130 != 0;
    part<s32>(self->items_114, 12) = object->field_6B8;
    part<s32>(self->items_114, 16) = callVirtual<s32>(object, 129);
    part<s32>(self->items_114, 20) = object->field_115C;
    exe::CreateMessageStoreCarrierType(bsp, &object->field_72C);
    return self;
}

// 813B10
void SessionMessage_SHIP_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    exe::ControllerSnapshot_Write(self->controllerSnapshot_110, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->items_114[4]);
    if (s32(self->items_114[4]) != 0) exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->items_114, 6), 13);
    exe::BitCursor_WriteBoolean(bitCursor, self->items_114[8]);
    s32 value = part<s32>(self->items_114, 16);
    if (value <= 0) value = -value;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value, 2);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, part<s32>(self->items_114, 20), 4);
    if (part<s32>(self->items_114, 12) < 0) {
        exe::BitCursor_WriteBoolean(bitCursor, 0);
        return;
    }
    exe::BitCursor_WriteBoolean(bitCursor, 1);
    s32 value2 = part<s32>(self->items_114, 12);
    if (value2 <= 0) value2 = -value2;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value2, 8);
}

// 813BD0
// to polish: 6 places without a name
void SessionMessage_SHIP_CREATE_Read(SessionMessage* self, s32 arg1) {
    Math math{};
    at<s32>(&math, 0) = arg1;
    const s32 value = at<s32>(&math, 0);
    exe::NetEntityCreateMessage_Read(self, value);
    exe::ControllerSnapshot_Read(self->controllerSnapshot_110, value);
    auto* math2 = as<Math>(advance(self, 280));
    BitCursor* bitCursor = pointer<BitCursor>(value + 4);
    exe::BitCursor_ReadBoolean(bitCursor, math2);
    if (math2->field_0 != 0) exe::BitCursor_ReadWordBits(bitCursor, advance(self, 282), 13);
    exe::BitCursor_ReadBoolean(bitCursor, advance(self, 284));
    Object_16 local{};
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 2);
    part<s32>(self->items_114, 16) = local.field_0;
    exe::BitCursor_ReadSignedDword(bitCursor, &local.field_4, 4);
    part<s32>(self->items_114, 20) = local.field_4;
    exe::BitCursor_ReadBoolean(bitCursor, &math);
    if (math.field_0 == 0) {
        part<s32>(self->items_114, 12) = -1;
        return;
    }
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    part<s32>(self->items_114, 12) = local.field_0;
}

// 813CA0
UnitStateMessage* UnitStateMessage_Build(UnitStateMessage* self, SubmarineUnit* submarineUnit, u32, u32, u32) {
    exe::SessionMessage_ConstructBase(self, 140);
    self->positionX = 0;
    self->field_1A = 0;
    self->type = 0;
    self->sendTick = kTable_SessionMessage__;
    self->velocityY = submarineUnit->field_6A4;
    self->velocityZ = submarineUnit->field_6A8;
    self->orderedThrottle = submarineUnit->field_6AC;
    self->positionZ = callVirtualFloat(submarineUnit, 20 /* GetHullHeading */);
    u32 local[3]{};
    auto* result = exe::MotionProxyAngularVelocity(submarineUnit->bsp_1018, local);
    self->velocityX = result->field_4;
    auto* result2 = exe::MotionProxyLinearVelocity(submarineUnit->bsp_1018, local);
    self->orderedRudder = result2->x;
    self->flooded = result2->y;
    self->field_3C = result2->z;
    self->field_40 = submarineUnit->field_980;
    self->field_44 = submarineUnit->field_984;
    const bool yes = 0.5f > submarineUnit->field_10D0;
    self->field_48 = yes;
    if (callVirtual<s32>(&submarineUnit->field_170, 0) == 2) {
        self->field_4A = submarineUnit->field_118C;
    }
    else {
        self->field_4A = 0;
    }
    self->field_49 = submarineUnit->bsp_1018->field_64;
    return self;
}

// 8140D0
void SessionMessage_SHIP_GUNS_SYNC_Read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    auto* p = as<u8>(advance(&self->entries, 2));
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, p, 8);
    auto* math = &self->entries;
    exe::BitCursor_ReadBoolean(bitCursor, math);
    auto* math2 = advance(&self->entries, 1);
    exe::BitCursor_ReadBoolean(bitCursor, math2);
    const s32 value = bitCursor->field_C + (bitCursor->field_8 - bitCursor->field_0) * 8;
    if (*p != 0) {
        auto* math3 = as<Math>(&self->entries.field_4);
        s32 value2 = 0;
        do {
            math3->field_1C = math->field_0;
            math3->field_1D = math2->field_0;
            callVirtual(math3, 6, {arg1});
            const s32 value3 = (bitCursor->field_8 - bitCursor->field_0) * 8 - value + bitCursor->field_C;
            if (value3 > 3800) {
                *p = u8(u8(value2) + 1);
                return;
            }
            ++value2;
            math3 = advance(math3, 68);
        } while (value2 < *p);
    }
}

// 816B00
// to polish: block left with break
u8 UnitInstance_SendShipSyncMessage(SubmarineUnit* self, s32* to, s32 arg2) {
    auto* orCreate = exe::ShipSyncState_GetOrCreate(to);
    ++orCreate->field_14;
    s32 value{};
    if (orCreate->field_14 < arg2 * 3 + 1 && orCreate->field_F == 0) {
        value = 0;
    }
    else {
        orCreate->field_14 = 0;
        value = 1;
    }
    UnitStateMessage unitStateMessage{};
    bool yes{};
    u32 value2{};
    s32 value3{};
    u32 stampSyncTick{};
    bool leave{};
    do {
        auto* build = exe::UnitStateMessage_Build(&unitStateMessage, self, orCreate, arg2, value);
        exe::Entity_SendMessageToPeer(self, *to, build);
        stampSyncTick = exe::NetEntityHolder_StampSyncTick(to);
        leave = false;
        if (arg2 == 0) {
            if (orCreate->field_18 != u8(arg2)) {
                value2 = 0u;
                break;
            }
            auto* unit_48 = self->unit_48.get();
            if (!unit_48) {
                value2 = 0u;
            }
            else {
                bool leave2 = false;
                for (;;) {
                    stampSyncTick = callVirtual<u32>(unit_48, 23, {34});
                    if (u8(stampSyncTick) != 0) {
                        stampSyncTick = exe::Unit_IsDamaged(unit_48);
                        if (u8(stampSyncTick) != 0) break;
                    }
                    unit_48 = unit_48->nextPart.get();
                    if (!unit_48) {
                        leave2 = true;
                        break;
                    }
                }
                if (!leave2) {
                    orCreate->field_19 = 1;
                    value2 = 0x1000000u;
                }
                else {
                    value2 = 0u;
                }
            }
        }
        else {
            if (arg2 >= 5) {
                value2 = 0u;
                yes = arg2 > 0;
                orCreate->field_19 = u8(value2 >> 24);
                orCreate->field_18 = yes;
                return yes;
            }
            if (arg2 > 0) {
                value2 = 0u;
                value3 = stampSyncTick & 0xFFFFFF00u;
                leave = true;
                break;
            }
            value2 = 0u;
        }
        if (orCreate->field_18 == 0 && orCreate->field_19 == 0) {
            yes = arg2 > 0;
            orCreate->field_19 = u8(value2 >> 24);
            orCreate->field_18 = yes;
            return yes;
        }
    } while (false);
    if (!leave) {
        if (arg2 == 0 && orCreate->field_18 != u8(arg2)) {
            value3 = (stampSyncTick & 0xFFFFFF00u) | 1;
        }
        else {
            value3 = stampSyncTick & 0xFFFFFF00u;
        }
    }
    struct { SessionMessage part; u8 rest[6456]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    auto* construct = exe::SessionMessage_SHIP_GUNS_SYNC_Construct(&sessionMessage, self, arg2, value3);
    exe::Entity_SendMessageToPeer(self, *to, construct);
    exe::destroyArray(&sessionMessage.entries.field_4, 68, 100, kFunction_SessionMessageRoot_StoreVtable);
    yes = arg2 > 0;
    orCreate->field_19 = u8(value2 >> 24);
    orCreate->field_18 = yes;
    return yes;
}

// 816C80
s32 UnitInstance_ApplyShipSyncMessage(SubmarineUnit* self, Object_9* object) {
    if (callVirtual<bool>(object, 3, {141})) return exe::UnitInstance_ApplyGunSyncMessage(self, object);
    s32 value_8 = object->field_41.field_8;
    auto* bsp_1018 = self->bsp_1018.get();
    const s32 value = object->field_C - g_F876B0;
    if (u8(value_8) != bsp_1018->field_64) value_8 = exe::UnitController_SetCollisionGroup(bsp_1018, value_8);
    if (self->field_BCC > 1.0f) return value_8;
    const float x_3C = object->field_3C;
    const s32 value2 = -value;
    Object_21 local{};
    local.field_1C = 0.0f;
    local.field_18 = 0.0f;
    local.field_14 = 0.0f;
    const float x = float(value2) * 0.05f;
    local.field_10 = 0.0f;
    const float x_34 = object->field_34;
    local.field_0 = x_34;
    const float x_28 = object->field_28;
    const float x_30 = object->field_30;
    local.field_20 = 0;
    local.field_4 = x_3C;
    local.field_8 = x_34 * x + x_28;
    local.field_C = x * x_3C + x_30;
    const float addWrappedAngle = exe::Math_AddWrappedAngle(at<s32>(object, 32), x * object->field_24);
    const float x_24 = object->field_24;
    local.field_10 = addWrappedAngle;
    auto* bsp_10182 = self->bsp_1018.get();
    local.field_14 = x_24;
    local.field_20 = 1;
    exe::UnitController_ApplyNetworkState(bsp_10182, &local);
    if (!exe::UnitInstance_IsLocalPlayerRole(self, 1)) {
        exe::UnitOrderRing_BackfillOrder(&self->field_838, at<s32>(object, 64), object->field_41.field_3, object->field_41.field_9, value2);
    }
    if (object->field_41.field_7 != 0) self->field_10D0 = 0.0f;
    const s32 result = call<s32>(u32(at<s32>(pointer<u8>(self->field_170.table), 0)), &self->field_170);
    if (result == 2) self->field_118C = object->field_41.field_9;
    return result;
}

// 859410
// to polish: 6 places without a name
SessionMessage* SessionMessage_T_GUN_TURN_SYNC_ConstructFromGun(SessionMessage* self, s32 arg1, s32 arg2, float x3, float x4, float x5, float x6, s32 arg7) {
    exe::SessionMessage_ConstructBase(self, 174);
    auto* math = &self->entries;
    at<float>(math, 0) = x5;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 0;
    const s32 value = u8(arg2);
    auto* math2 = as<Math>(&self->entries.field_4);
    at<float>(math2, 0) = x6;
    part<u8>(self->direction, 0) = u8(value);
    part<u8>(self->direction, 1) = u8(value);
    auto* math3 = as<Math>(&self->entries.field_8);
    at<float>(math3, 0) = x3;
    auto* math4 = as<Math>(&self->entries.field_C);
    self->vtable = kTable_SessionMessage___;
    at<float>(math4, 0) = x4;
    at<s32>(&self->entries, 16) = arg7;
    at<s32>(&self->entries, 32) = arg1;
    exe::Math_WrapAngleInPlace_Provisional(math);
    exe::Math_WrapAngleInPlace_Provisional(math2);
    exe::Math_WrapAngleInPlace_Provisional(math3);
    exe::Math_WrapAngleInPlace_Provisional(math4);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_SenderControlSlot), "auto_network", "SessionMessage_SenderControlSlot", GAME_MEMBER(SessionMessage_SenderControlSlot)},
    {EXE_ROW(fn::weapons::BSP_SessionMessage_SHIP_GUNS_SYNC_Construct), "auto_network", "SessionMessage_SHIP_GUNS_SYNC_Construct", GAME_MEMBER(SessionMessage_SHIP_GUNS_SYNC_Construct)},
    {EXE_ROW(fn::weapons::BSP_UnitInstance_ApplyGunSyncMessage), "auto_network", "UnitInstance_ApplyGunSyncMessage", GAME_MEMBER(UnitInstance_ApplyGunSyncMessage)},
    {EXE_ROW(fn::network::function_8139E0), "auto_network", "function_8139E0", GAME_MEMBER(function_8139E0)},
    {EXE_ROW(fn::ships::BSP_SessionMessage_SHIP_CREATE_Construct), "auto_network", "SessionMessage_SHIP_CREATE_Construct", GAME_MEMBER(SessionMessage_SHIP_CREATE_Construct)},
    {EXE_ROW(fn::ships::BSP_SessionMessage_SHIP_CREATE_Write), "auto_network", "SessionMessage_SHIP_CREATE_Write", GAME_MEMBER(SessionMessage_SHIP_CREATE_Write)},
    {EXE_ROW(fn::ships::BSP_SessionMessage_SHIP_CREATE_Read), "auto_network", "SessionMessage_SHIP_CREATE_Read", GAME_MEMBER(SessionMessage_SHIP_CREATE_Read)},
    {EXE_ROW(fn::other::BSP_UnitStateMessage_Build), "auto_network", "UnitStateMessage_Build", GAME_MEMBER(UnitStateMessage_Build)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_GUNS_SYNC_Read), "auto_network", "SessionMessage_SHIP_GUNS_SYNC_Read", GAME_MEMBER(SessionMessage_SHIP_GUNS_SYNC_Read)},
    {EXE_ROW(fn::network::UnitInstance_SendShipSyncMessage), "auto_network", "UnitInstance_SendShipSyncMessage", GAME_MEMBER(UnitInstance_SendShipSyncMessage)},
    {EXE_ROW(fn::network::UnitInstance_ApplyShipSyncMessage), "auto_network", "UnitInstance_ApplyShipSyncMessage", GAME_MEMBER(UnitInstance_ApplyShipSyncMessage)},
    {EXE_ROW(fn::weapons::BSP_SessionMessage_T_GUN_TURN_SYNC_ConstructFrom), "auto_network", "SessionMessage_T_GUN_TURN_SYNC_ConstructFromGun", GAME_MEMBER(SessionMessage_T_GUN_TURN_SYNC_ConstructFromGun)},
};
extern "C" const x32::Fn k3a_0080FCF0 = GAME_MEMBER(SessionMessage_SHIP_GUNS_SYNC_Construct); extern "C" void k3_0080FCF0(x32::Cpu& c) { k3a_0080FCF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00813950 = GAME_MEMBER(UnitInstance_ApplyGunSyncMessage); extern "C" void k3_00813950(x32::Cpu& c) { k3a_00813950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00813A20 = GAME_MEMBER(SessionMessage_SHIP_CREATE_Construct); extern "C" void k3_00813A20(x32::Cpu& c) { k3a_00813A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00813B10 = GAME_MEMBER(SessionMessage_SHIP_CREATE_Write); extern "C" void k3_00813B10(x32::Cpu& c) { k3a_00813B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00813BD0 = GAME_MEMBER(SessionMessage_SHIP_CREATE_Read); extern "C" void k3_00813BD0(x32::Cpu& c) { k3a_00813BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00813CA0 = GAME_MEMBER(UnitStateMessage_Build); extern "C" void k3_00813CA0(x32::Cpu& c) { k3a_00813CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00859410 = GAME_MEMBER(SessionMessage_T_GUN_TURN_SYNC_ConstructFromGun); extern "C" void k3_00859410(x32::Cpu& c) { k3a_00859410(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
