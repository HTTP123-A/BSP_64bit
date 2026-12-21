// xnetwork80f710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/lever_rates.h"
#include "xnetwork80f710e_calls.h"
#include "../auto/plain_support.h"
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
    self->field_40 = ::ships::controlsOf(submarineUnit).throttle;
    self->field_44 = ::ships::controlsOf(submarineUnit).rudder;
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_816C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    esp -= 0x3Cu;
    push(c, esi);
    esi = memory<u32>(esp + 0x44);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, edi);
    edi = ecx;
    push(c, 0x8Du);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::network::UnitInstance_ApplyShipSyncMessage + 0x19);
    if (u8(eax) == 0) goto at816CAD;
    push(c, esi);
    ecx = edi;
    enter(c, esp, game::exe::fn::weapons::BSP_UnitInstance_ApplyGunSyncMessage, game::exe::fn::network::UnitInstance_ApplyShipSyncMessage + 0x25);  // UnitInstance_ApplyGunSyncMessage
    edi = pop(c);
    esi = pop(c);
    esp += 0x3Cu;
    c.esp = esp + 8; return;
at816CAD:
    eax = memory<u8>(esi + 0x49);
    ecx = memory<u32>(edi + 0x1018);
    push(c, ebx);
    ebx = memory<u32>(esi + 0xC);
    ebx -= memory<u32>(game::exe::var::stepNumber);
    if (u8(eax) == memory<u8>(ecx + 0x64)) goto at816CCC;
    push(c, eax);
    enter(c, esp, game::exe::fn::unitController::setCollisionGroup, game::exe::fn::network::UnitInstance_ApplyShipSyncMessage + 0x4C);  // UnitController_SetCollisionGroup
at816CCC:
    { const u32 bits = memory<u32>(edi + 0xBCC); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A24C)) goto at816E1D;
    x0 = {};
    { const u32 bits = memory<u32>(esi + 0x3C); x1 = {}; x1.u[0] = bits; }
    ebx = 0 - ebx;
    memory<u32>(esp + 0x4C) = ebx;
    fpu.push(memory<s32>(esp + 0x4C));
    memory<u32>(esp + 0x40) = x0.u[0];
    memory<u32>(esp + 0x3C) = x0.u[0];
    memory<u32>(esp + 0x38) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(game::exe::var::rdata::rdata_D0DE84));
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC) = x0.u[0];
    memory<float>(esp + 0x4C) = float(fpu[0]);
    memory<u32>(esp + 0x10) = x1.u[0];
    fpu.push(memory<float>(esp + 0xC));
    memory<u32>(esp + 0x24) = x0.u[0];
    fpu.push(memory<float>(esp + 0x4C));
    { const u32 bits = memory<u32>(esi + 0x28); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(esp + 0x1C) = x0.u[0];
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const u32 bits = memory<u32>(esi + 0x30); x0 = {}; x0.u[0] = bits; }
    std::swap(fpu[0], fpu[1]);
    memory<u32>(esp + 0x20) = x0.u[0];
    esp -= 8;
    memory<float>(esp + 0x1C) = float(fpu.pop());
    memory<u8>(esp + 0x4C) = u8(0);
    memory<u32>(esp + 0x30) = x1.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x24));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::network::UnitInstance_ApplyShipSyncMessage + 0x11C);  // Math_AddWrappedAngle
    { const u32 bits = memory<u32>(esi + 0x24); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x34) = float(fpu.pop());
    ecx = memory<u32>(edi + 0x1018);
    eax = esp + 0x24;
    push(c, eax);
    memory<u32>(esp + 0x3C) = x0.u[0];
    memory<u8>(esp + 0x48) = u8(1);
    enter(c, esp, game::exe::fn::network::BSP_UnitController_ApplyNetworkState, game::exe::fn::network::UnitInstance_ApplyShipSyncMessage + 0x140);  // UnitController_ApplyNetworkState
    push(c, 1);
    ecx = edi;
    enter(c, esp, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::network::UnitInstance_ApplyShipSyncMessage + 0x149);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) != 0) goto at816DEE;
    ecx = memory<u8>(esi + 0x4A);
    fpu.push(memory<float>(esi + 0x44));
    push(c, ebx);
    push(c, ecx);
    esp -= 8;
    ecx = edi + 0x838;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x40));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::helm::fillInOrder, game::exe::fn::network::UnitInstance_ApplyShipSyncMessage + 0x16E);  // UnitOrderRing_BackfillOrder
at816DEE:
    if (memory<u8>(esi + 0x48) == 0) goto at816DFF;
    x0 = {};
    memory<u32>(edi + 0x10D0) = x0.u[0];
at816DFF:
    edx = memory<u32>(edi + 0x170);
    eax = memory<u32>(edx);
    ecx = edi + 0x170;
    enter(c, esp, eax, game::exe::fn::network::UnitInstance_ApplyShipSyncMessage + 0x18F);
    if (eax != 2) goto at816E1D;
    setLow(ecx, memory<u8>(esi + 0x4A));
    memory<u8>(edi + 0x118C) = u8(u8(ecx));
at816E1D:
    ebx = pop(c);
    edi = pop(c);
    esi = pop(c);
    esp += 0x3Cu;
    c.esp = esp + 8; return;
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
    {EXE_ROW(fn::network::UnitInstance_ApplyShipSyncMessage), "auto_network", "UnitInstance_ApplyShipSyncMessage", enter_816C80},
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
