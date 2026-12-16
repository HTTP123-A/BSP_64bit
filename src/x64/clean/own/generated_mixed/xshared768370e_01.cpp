// xshared768370e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared768370e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared768370e {
namespace {
// 768370
void read_paratrooper_create(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_BOMB_CREATE_Read(self, arg1);
    exe::BitCursor_ReadNumericFloatArray(arg1 + 4, &self->field_120, 3, 0, 1, 0x7f7fffff, 32);
}

// 76A9F0
void function_76A9F0(Object_2* self, s32 arg1, s32 arg2) {
    exe::SessionTransport_BroadcastExcept(self->sessionTransport_188, arg1, arg2);
}

// 76B200
void OptionalBuffer_Destruct(OptionalBuffer* self) {
    self->field_0 = kTable_Session;
    if (self->field_14 != 0) exe::free(self->field_4);
}

// 77B030
void FreeVectorC(FreeVectorC_2* self) {
    const s32 value_C = self->field_C;
    if (value_C != 0) {
        exe::free(value_C);
        self->field_C = 0;
    }
}

// 77D500
void broadcast_activate_if_clear(SpawnPoint* self, s32 arg1) {
    if (u8(arg1) != 0) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 82);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage82;
    sessionMessage.entries = 1;
    exe::SessionOwner_BroadcastMessage(self, &sessionMessage, 0);
}

// 77E4A0
s32 function_77E4A0(UnitOwnerEntity* self, s32 arg1) {
    return exe::UnitOwnerEntity_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 77E4B0
s32 function_77E4B0(UnitOwnerEntity* self, s32 arg1) {
    return exe::UnitOwnerEntity_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 7810D0
UnitOwnerEntity* function_7810D0(MultiScore* self, u32 arg1) {
    auto* unitOwnerEntity = as<UnitOwnerEntity>(advance(self, -36));
    Ref<UnitOwnerEntity> local{};
    local.address = addressOf(unitOwnerEntity);
    unitOwnerEntity->field_0 = kTable_MultiScore;
    unitOwnerEntity->field_10 = kTable_MultiScore_;
    unitOwnerEntity->field_24 = kTable_MultiScore__;
    unitOwnerEntity->field_170 = kTable_MultiScore___;
    unitOwnerEntity->field_1E4 = kTable_MultiScore____;
    local.address = addressOf(unitOwnerEntity);
    exe::function_781260(game::exe::var::entityRegistry::object, &local);
    exe::UnitOwnerEntity_Destruct(unitOwnerEntity);
    if (arg1 & 1) exe::free_BF6989(unitOwnerEntity);
    return unitOwnerEntity;
}

// 7810E0
UnitOwnerEntity* function_7810E0(MultiScore* self, u32 arg1) {
    auto* unitOwnerEntity = as<UnitOwnerEntity>(advance(self, -16));
    Ref<UnitOwnerEntity> local{};
    local.address = addressOf(unitOwnerEntity);
    unitOwnerEntity->field_0 = kTable_MultiScore;
    unitOwnerEntity->field_10 = kTable_MultiScore_;
    unitOwnerEntity->field_24 = kTable_MultiScore__;
    unitOwnerEntity->field_170 = kTable_MultiScore___;
    unitOwnerEntity->field_1E4 = kTable_MultiScore____;
    local.address = addressOf(unitOwnerEntity);
    exe::function_781260(game::exe::var::entityRegistry::object, &local);
    exe::UnitOwnerEntity_Destruct(unitOwnerEntity);
    if (arg1 & 1) exe::free_BF6989(unitOwnerEntity);
    return unitOwnerEntity;
}

// 781350
// to polish: 4 places without a name
MultiScore* function_781350(MultiScore* self, u32 arg1) {
    at<s32>(self, 0) = kTable_MultiScore;
    at<s32>(self, 16) = kTable_MultiScore_;
    at<s32>(self, 36) = kTable_MultiScore__;
    at<s32>(self, 368) = kTable_MultiScore___;
    self->field_1E4 = kTable_MultiScore____;
    Ref<UnitOwnerEntity> local{};
    local.address = addressOf(self);
    exe::function_781260(game::exe::var::entityRegistry::object, &local);
    exe::UnitOwnerEntity_Destruct(self);
    if (arg1 & 1) exe::free_BF6989(self);
    return self;
}

// 78CFB0
BSP* copy_ref_holder_from_owner(BSP* self, Object_9* object) {
    if (!object) {
        self->model.address = 0;
        return self;
    }
    auto* child_C = object->field_C.get();
    self->model.address = addressOf(child_C);
    hold(child_C);
    return self;
}

// 78FBF0
OrbitInputModifier* function_78FBF0(OrbitInputModifier* self, u32 arg1) {
    self->owner4 = kTable_CameraModifier;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::read_paratrooper_create), "auto_mixed", "read_paratrooper_create", GAME_MEMBER(read_paratrooper_create)},
    {EXE_ROW(fn::mission::sendToAll), "auto_mixed", "function_76A9F0", GAME_MEMBER(function_76A9F0)},
    {EXE_ROW(fn::mixed::OptionalBuffer_Destruct), "auto_mixed", "OptionalBuffer_Destruct", GAME_MEMBER(OptionalBuffer_Destruct)},
    {EXE_ROW(fn::mixed::FreeVectorC), "auto_mixed", "FreeVectorC", GAME_MEMBER(FreeVectorC)},
    {EXE_ROW(fn::mixed::broadcast_activate_if_clear), "auto_mixed", "broadcast_activate_if_clear", GAME_MEMBER(broadcast_activate_if_clear)},
    {EXE_ROW(fn::mixed::function_77E4A0), "auto_mixed", "function_77E4A0", GAME_MEMBER(function_77E4A0)},
    {EXE_ROW(fn::mixed::function_77E4B0), "auto_mixed", "function_77E4B0", GAME_MEMBER(function_77E4B0)},
    {EXE_ROW(fn::mixed::function_7810D0), "auto_mixed", "function_7810D0", GAME_MEMBER(function_7810D0)},
    {EXE_ROW(fn::mixed::function_7810E0), "auto_mixed", "function_7810E0", GAME_MEMBER(function_7810E0)},
    {EXE_ROW(fn::mixed::function_781350), "auto_mixed", "function_781350", GAME_MEMBER(function_781350)},
    {EXE_ROW(fn::mixed::copy_ref_holder_from_owner), "auto_mixed", "copy_ref_holder_from_owner", GAME_MEMBER(copy_ref_holder_from_owner)},
    {EXE_ROW(fn::mixed::function_78FBF0), "auto_mixed", "function_78FBF0", GAME_MEMBER(function_78FBF0)},
};
extern "C" const x32::Fn k3a_0076A9F0 = GAME_MEMBER(function_76A9F0); extern "C" void k3_0076A9F0(x32::Cpu& c) { k3a_0076A9F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
