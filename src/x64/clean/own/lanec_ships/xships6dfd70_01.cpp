// xships6dfd70_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6dfd70_calls.h"

namespace game::xships6dfd70 {
namespace {
// 6DFD70
bool function_6DFD70() {
    return true;
}

// 6DFDA0
bool function_6DFDA0() {
    return false;
}

// 6DFDB0
bool function_6DFDB0() {
    return false;
}

// 6DFDC0
s32 BattleshipClass_ReconCategory3() {
    return 3;
}

// 6DFE20
void function_6DFE20() {

}

// 6DFE30
bool function_6DFE30() {
    return true;
}

// 6E0060
Object_4* Battleship_DetachFromWorldLists(Battleship* self) {
    exe::UnitInstance_DetachFromMidWorldLists(self);
    auto* child_30 = self->field_30.get();
    auto* child_B8 = child_30->field_B8.get();
    auto* unitList = &child_30->field_B4;
    while (child_B8) {
        if (child_B8->battleship_8.get() == self) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList, child_B8);
            return eraseNode;
        }
        child_B8 = child_B8->field_4.get();
    }
    return child_B8;
}

// 6E0650
s32 function_6E0650() {
    return 0;
}

// 6E0750
void BombCreateMessage_VSlot20_Noop(u32) {

}

// 6E0F40
void BombProjectile_WriteState(MParatrooper* self, Object_7* object) {
    exe::NetEntity_WriteReplicationState(self, object);
    callVirtual(object, 3, {0, kText_bulletclass, 1, self->field_314->field_C});
    callVirtual(object, 1, {0, kText_bomb});
    callVirtual(object, 1, {0, kText_bulletBase});
    exe::BulletBase_WriteState(&self->field_310, object);
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_flying, 3, self->field_458});
    callVirtual(object, 2);
}

// 6E1640
void BombProjectile_SendCreateMessage(BombProjectile* self, s32 arg1) {
    struct { SessionMessage part; u8 rest[284]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::Entity_SendMessageToPeer(self, arg1, exe::SessionMessage_BOMB_CREATE_Construct(&sessionMessage, 182, self->field_314->field_C, self));
    sessionMessage.vtable = kTable_SessionMessage;
    exe::NetEntityCreateMessage_Destruct(&sessionMessage);
}

// 6E17D0
void ObserverMember938C_OnNotify(WarningManager* self, Object_13* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 6E1820
ObserverMember* ObserverMember_SetTarget(ObserverMember* self, Observer* observer) {
    auto* observer_14 = self->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, self);
    }
    return self;
}

// 6E2590
void function_6E2590(u32, u32) {

}

// 6E27C0
BulletBase* BombProjectile_BulletBlock(MParatrooper* self) {
    if (!self) return nullptr;
    return &self->field_310;
}

// 6E27E0
void function_6E27E0(u32) {

}

// 6E27F0
void function_6E27F0(u32) {

}

// 6E2920
bool function_6E2920() {
    return true;
}

// 6E2930
void function_6E2930(u32) {

}

// 6E2940
void BombProjectile_VSlot18C_Noop(u32) {

}

// 6E2C00
Object_20* BombClass_CreateProjectile(BombClass* self, s32 arg1, s32 arg2, Vec3* to, Vec3* to2, u32, u32, u32) {
    auto* new_ = exe::operator_new(1128);
    std::memset(new_, 0, 1128u);
    Object_18* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::BombProjectile_Construct(new_, arg1);
    }
    construct->field_54 = arg2;
    construct->field_310.bombClass_4.address = addressOf(self);
    Object_17 local{};
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    callVirtual(construct, 38, {0, g_E188A8->field_19CC, &local});
    auto* matrix = &construct->field_74;
    const float x_50 = construct->field_310.bombClass_4->field_50;
    const float x = to2->y * x_50;
    const float x2 = x_50 * to2->z;
    construct->field_310.field_8 = to2->x * x_50;
    construct->field_310.field_C = x;
    construct->field_310.field_10 = x2;
    matrix->forward = to2->x;
    matrix->field_24 = to2->y;
    matrix->field_28 = to2->z;
    exe::Matrix_OrthonormalizeBasisRows(matrix);
    auto* object = &construct->field_310;
    construct->field_A4 = to->x;
    construct->field_A8 = to->y;
    construct->field_AC = to->z;
    object->field_60 = to->x;
    object->field_64 = to->y;
    object->field_68 = to->z;
    object->field_6C = to->x;
    object->field_70 = to->y;
    object->field_74 = to->z;
    construct->field_C8 = 0;
    construct->field_10C = 0;
    auto* sceneNode_48 = construct->sceneNode_48.get();
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
    return object;
}

// 6E35B0
float function_6E35B0() {
    return 0.0f;
}

// 6E3870
Object_24* MultipleBombPlatformObserver_ClearRound_B(MMultipleBombPlatform* self, s32 arg1) {
    auto* object = &self->field_504;
    s32 value = 40;
    for (;;) {
        if (object->field_0 == arg1) {
            object->field_0 = 0;
            --self->field_66C;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return object;
        value = value2;
    }
}

// 6E3980
s32 SessionMessage_GUN_FIRE_IsType(s32 arg1) {
    if (arg1 != 173 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6E39B0
void gun_fire_message_write(GunFireMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_20, 12);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_6DFD70), "lanec_ships", "function_6DFD70", GAME_STDCALL(function_6DFD70)},
    {EXE_ROW(fn::ships::function_6DFDA0), "lanec_ships", "function_6DFDA0", GAME_STDCALL(function_6DFDA0)},
    {EXE_ROW(fn::ships::function_6DFDB0), "lanec_ships", "function_6DFDB0", GAME_STDCALL(function_6DFDB0)},
    {EXE_ROW(fn::ships::BattleshipClass_ReconCategory3), "lanec_ships", "BattleshipClass_ReconCategory3", GAME_STDCALL(BattleshipClass_ReconCategory3)},
    {EXE_ROW(fn::ships::function_6DFE20), "lanec_ships", "function_6DFE20", GAME_STDCALL(function_6DFE20)},
    {EXE_ROW(fn::ships::function_6DFE30), "lanec_ships", "function_6DFE30", GAME_STDCALL(function_6DFE30)},
    {EXE_ROW(fn::ships::Battleship_DetachFromWorldLists), "lanec_ships", "Battleship_DetachFromWorldLists", GAME_MEMBER(Battleship_DetachFromWorldLists)},
    {EXE_ROW(fn::ships::function_6E0650), "lanec_ships", "function_6E0650", GAME_STDCALL(function_6E0650)},
    {EXE_ROW(fn::ships::BombCreateMessage_VSlot20_Noop), "lanec_ships", "BombCreateMessage_VSlot20_Noop", GAME_STDCALL(BombCreateMessage_VSlot20_Noop)},
    {EXE_ROW(fn::saved::writeBomb), "lanec_ships", "BombProjectile_WriteState", GAME_MEMBER(BombProjectile_WriteState)},
    {EXE_ROW(fn::ships::BombProjectile_SendCreateMessage), "lanec_ships", "BombProjectile_SendCreateMessage", GAME_MEMBER(BombProjectile_SendCreateMessage)},
    {EXE_ROW(fn::ships::ObserverMember938C_OnNotify), "lanec_ships", "ObserverMember938C_OnNotify", GAME_MEMBER(ObserverMember938C_OnNotify)},
    {EXE_ROW(fn::ships::ObserverMember_SetTarget), "lanec_ships", "ObserverMember_SetTarget", GAME_MEMBER(ObserverMember_SetTarget)},
    {EXE_ROW(fn::ships::function_6E2590), "lanec_ships", "function_6E2590", GAME_STDCALL(function_6E2590)},
    {EXE_ROW(fn::ships::BombProjectile_BulletBlock), "lanec_ships", "BombProjectile_BulletBlock", GAME_MEMBER(BombProjectile_BulletBlock)},
    {EXE_ROW(fn::ships::function_6E27E0), "lanec_ships", "function_6E27E0", GAME_STDCALL(function_6E27E0)},
    {EXE_ROW(fn::ships::function_6E27F0), "lanec_ships", "function_6E27F0", GAME_STDCALL(function_6E27F0)},
    {EXE_ROW(fn::ships::function_6E2920), "lanec_ships", "function_6E2920", GAME_STDCALL(function_6E2920)},
    {EXE_ROW(fn::ships::function_6E2930), "lanec_ships", "function_6E2930", GAME_STDCALL(function_6E2930)},
    {EXE_ROW(fn::ships::BombProjectile_VSlot18C_Noop), "lanec_ships", "BombProjectile_VSlot18C_Noop", GAME_STDCALL(BombProjectile_VSlot18C_Noop)},
    {EXE_ROW(fn::ships::BombClass_CreateProjectile), "lanec_ships", "BombClass_CreateProjectile", GAME_MEMBER(BombClass_CreateProjectile)},
    {EXE_ROW(fn::ships::function_6E35B0), "lanec_ships", "function_6E35B0", GAME_STDCALL(function_6E35B0)},
    {EXE_ROW(fn::ships::MultipleBombPlatformObserver_ClearRound_B), "lanec_ships", "MultipleBombPlatformObserver_ClearRound_B", GAME_MEMBER(MultipleBombPlatformObserver_ClearRound_B)},
    {EXE_ROW(fn::ships::SessionMessage_GUN_FIRE_IsType), "lanec_ships", "SessionMessage_GUN_FIRE_IsType", GAME_STDCALL(SessionMessage_GUN_FIRE_IsType)},
    {EXE_ROW(fn::ships::gun_fire_message_write), "lanec_ships", "gun_fire_message_write", GAME_MEMBER(gun_fire_message_write)},
};
const bool installed = install(rows);
}  // namespace
}
