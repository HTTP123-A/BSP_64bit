// xscript9726d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript9726d0e_calls.h"

namespace game::xscript9726d0e {
namespace {
// 9726D0
void ExitZoneSubscription_Load(ExitZoneSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
    exe::ArchiveReader_LoadBoolSet(archiveReader, &self->exited, 0, kText_exited);
}

// 972810
void FailureSubscription_Load(FailureSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->failureType, 0, kText_failureType);
    exe::Subscription_LoadMinMax(archiveReader, &self->duration, 0, kText_duration);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::ExitZoneSubscription_Load), "auto_script", "ExitZoneSubscription_Load", GAME_MEMBER(ExitZoneSubscription_Load)},
    {EXE_ROW(fn::script::FailureSubscription_Load), "auto_script", "FailureSubscription_Load", GAME_MEMBER(FailureSubscription_Load)},
};
const bool installed = install(rows);
}  // namespace
}
