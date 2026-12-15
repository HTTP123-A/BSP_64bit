// xscript96e850e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript96e850e_calls.h"

namespace game::xscript96e850e {
namespace {
// 96E850
void KillSubscription_Save(KillSubscription* self, ArchiveWriter* archiveWriter) {
    Object_3 local{};
    local.field_0 = 0;
    s32 value_8 = self->field_8;
    if (value_8 == 0) value_8 = 0xf8a0c8;
    local.field_4 = value_8;
    callVirtual(archiveWriter, 3, {0, kText_callback, local.field_0, local.field_4});
    exe::ArchiveWriter_SaveEntitySet(archiveWriter, &self->conditions, 0, kText_entity);
    exe::ArchiveWriter_SaveEntitySet(archiveWriter, &self->lastAttacker, 0, kText_lastAttacker);
    exe::ArchiveWriter_SaveIntSet(archiveWriter, &self->lastAttackerPlayerIndex, 0, kText_lastAttackerPlayerIndex);
}

// 96E9F0
void ExitZoneSubscription_Save(ExitZoneSubscription* self, ArchiveWriter* archiveWriter) {
    Object_5 local{};
    local.field_0 = 0;
    s32 value_8 = self->field_8;
    if (value_8 == 0) value_8 = 0xf8a0c8;
    local.field_4 = value_8;
    callVirtual(archiveWriter, 3, {0, kText_callback, local.field_0, local.field_4});
    exe::ArchiveWriter_SaveEntitySet(archiveWriter, &self->entity, 0, kText_entity);
    exe::ArchiveWriter_SaveBoolSet(archiveWriter, &self->exited, 0, kText_exited);
}

// 972520
void KillSubscription_Load(KillSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->conditions, 0, kText_entity);
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->lastAttacker, 0, kText_lastAttacker);
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->lastAttackerPlayerIndex, 0, kText_lastAttackerPlayerIndex);
}

x32::Rep rows[] = {
    {0x96E850, "auto_script", "KillSubscription_Save", GAME_MEMBER(KillSubscription_Save)},
    {0x96E9F0, "auto_script", "ExitZoneSubscription_Save", GAME_MEMBER(ExitZoneSubscription_Save)},
    {0x972520, "auto_script", "KillSubscription_Load", GAME_MEMBER(KillSubscription_Load)},
};
const bool installed = install(rows);
}  // namespace
}
