// xships965790e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships965790e_calls.h"

namespace game::xships965790e {
namespace {
// 965790
EventParam* function_965790(EventParam* self, u32 arg1) {
    self->word04 = kTable_EventParam;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 968060
HitChannelShipKey* HitChannelShipKey_Construct(HitChannelShipKey* self, Object_3* entity) {
    self->field_0 = kTable_WarningManager;
    if (!entity) {
        self->field_4 = 0;
        return self;
    }
    self->field_4 = entity->field_174;
    return self;
}

// 96E790
void ReconSubscription_Save(ReconSubscription* self, ArchiveWriter* archiveWriter) {
    Object_6 local{};
    local.field_0 = 0;
    s32 value_8 = self->field_8;
    if (value_8 == 0) value_8 = game::exe::var::data::data_F8A0C8;
    local.field_4 = value_8;
    callVirtual(archiveWriter, 3, {0, kText_callback, local.field_0, local.field_4});
    exe::ArchiveWriter_SaveEntitySet(archiveWriter, &self->entity, 0, kText_entity);
    exe::ArchiveWriter_SaveIntSet(archiveWriter, &self->oldLevel, 0, kText_oldLevel);
    exe::ArchiveWriter_SaveIntSet(archiveWriter, &self->newLevel, 0, kText_newLevel);
    exe::ArchiveWriter_SaveIntSet(archiveWriter, &self->party, 0, kText_party);
}

// 972450
void ReconSubscription_Load(ReconSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->oldLevel, 0, kText_oldLevel);
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->newLevel, 0, kText_newLevel);
    if (callVirtual<bool>(archiveReader, 5, {0, kText_party})) {
        exe::ArchiveReader_LoadIntSet(archiveReader, &self->party, 0, kText_party);
    }
}

// 9729A0
void RepairSubscription_Load(RepairSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->repairSetting, 0, kText_repairSetting);
}

// 972F80
void ShipLandedSubscription_Load(ShipLandedSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_965790), "auto_ships", "function_965790", GAME_MEMBER(function_965790)},
    {EXE_ROW(fn::ships::HitChannelShipKey_Construct), "auto_ships", "HitChannelShipKey_Construct", GAME_MEMBER(HitChannelShipKey_Construct)},
    {EXE_ROW(fn::ships::ReconSubscription_Save), "auto_ships", "ReconSubscription_Save", GAME_MEMBER(ReconSubscription_Save)},
    {EXE_ROW(fn::ships::ReconSubscription_Load), "auto_ships", "ReconSubscription_Load", GAME_MEMBER(ReconSubscription_Load)},
    {EXE_ROW(fn::ships::RepairSubscription_Load), "auto_ships", "RepairSubscription_Load", GAME_MEMBER(RepairSubscription_Load)},
    {EXE_ROW(fn::ships::ShipLandedSubscription_Load), "auto_ships", "ShipLandedSubscription_Load", GAME_MEMBER(ShipLandedSubscription_Load)},
};
const bool installed = install(rows);
}  // namespace
}
