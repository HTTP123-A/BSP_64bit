// xscript972a20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript972a20e_calls.h"

namespace game::xscript972a20e {
namespace {
// 972A20
void ZoneSubscription_Load(ZoneSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->count});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->zoneName, 0, kText_zoneName);
    exe::ArchiveReader_LoadBoolSet(archiveReader, &self->enter, 0, kText_enter);
}

// 972C60
void StockSubscription_Load(StockSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->vehicleClass, 0, kText_vehicleClass);
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->stock, 0, kText_stock);
}

// 972D70
void GenerateSubscription_Load(GenerateSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->entityName, 0, kText_entityName);
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->entityType, 0, kText_entityType);
}

// 972DF0
void PlayerSubscription_Load(PlayerSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->playerIndex, 0, kText_playerIndex);
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->event, 0, kText_event);
}

// 972E70
void ChatSubscription_Load(ChatSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->playerIndex, 0, kText_playerIndex);
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->message, 0, kText_message);
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->messageType, 0, kText_messageType);
}

// 9790D0
Object_8* function_9790D0(Object_7* self, Object_8* outIter, u16* keyU16Ptr) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_F == 0) {
        const u32 keyU16Ptr2 = *keyU16Ptr;
        do {
            if (child_42->field_C >= u16(keyU16Ptr2)) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_F == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_9 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_9 local2{};
    Object_9* object{};
    if (child_4 != child_43 && *keyU16Ptr >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    outIter->field_0.address = object->field_0.address;
    outIter->field_4.address = addressOf(child_44);
    return outIter;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::ZoneSubscription_Load), "auto_script", "ZoneSubscription_Load", GAME_MEMBER(ZoneSubscription_Load)},
    {EXE_ROW(fn::script::StockSubscription_Load), "auto_script", "StockSubscription_Load", GAME_MEMBER(StockSubscription_Load)},
    {EXE_ROW(fn::script::GenerateSubscription_Load), "auto_script", "GenerateSubscription_Load", GAME_MEMBER(GenerateSubscription_Load)},
    {EXE_ROW(fn::script::PlayerSubscription_Load), "auto_script", "PlayerSubscription_Load", GAME_MEMBER(PlayerSubscription_Load)},
    {EXE_ROW(fn::script::ChatSubscription_Load), "auto_script", "ChatSubscription_Load", GAME_MEMBER(ChatSubscription_Load)},
    {EXE_ROW(fn::script::function_9790D0), "auto_script", "function_9790D0", GAME_MEMBER(function_9790D0)},
};
const bool installed = install(rows);
}  // namespace
}
