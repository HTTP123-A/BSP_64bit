// xscript97cc40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript97cc40e_calls.h"

namespace game::xscript97cc40e {
namespace {
// 97CC40
GenerateSubscription* GenerateSubscription_Construct(GenerateSubscription* self) {
    self->values = 0;
    self->field_8 = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_GenerateSubscription;
    self->entityName = kTable_HitSubscription;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    object->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_20;
    self->entityType = kTable_KillSubscription;
    auto* result = exe::function_96BA50();
    object2->field_4.address = addressOf(result);
    result->field_11 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    return self;
}

// 97CDB0
PlayerSubscription* PlayerSubscription_Construct(PlayerSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_PlayerSubscription;
    self->playerIndex = kTable_KillSubscription;
    auto* result = as<Object_10>(exe::function_96BA50());
    object->field_4.address = addressOf(result);
    result->field_11 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* rawStringTree = &self->field_20;
    self->event = kTable_HitSubscription;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    rawStringTree->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_44 = rawStringTree->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = rawStringTree->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = rawStringTree->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    rawStringTree->field_8 = 0;
    return self;
}

// 97CE60
void PlayerSubscription_Destruct(PlayerSubscription* self) {
    auto* child_4 = self->field_20.field_4.get();
    auto* rawStringTree = &self->field_20;
    u32 local[2]{};
    exe::RawStringTree_EraseRange(rawStringTree, local, rawStringTree, child_4->field_0, rawStringTree, child_4);
    exe::free(rawStringTree->field_4);
    rawStringTree->field_4.address = 0;
    rawStringTree->field_8 = 0;
    auto* child_42 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    exe::function_971910(object, local, object, child_42->field_0, object, child_42);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->vtable = kTable_KillSubscription_;
    self->values.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::GenerateSubscription_Construct), "auto_script", "GenerateSubscription_Construct", GAME_MEMBER(GenerateSubscription_Construct)},
    {EXE_ROW(fn::script::PlayerSubscription_Construct), "auto_script", "PlayerSubscription_Construct", GAME_MEMBER(PlayerSubscription_Construct)},
    {EXE_ROW(fn::script::PlayerSubscription_Destruct), "auto_script", "PlayerSubscription_Destruct", GAME_MEMBER(PlayerSubscription_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
