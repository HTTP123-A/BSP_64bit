// xscript9725b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript9725b0e_calls.h"

namespace game::xscript9725b0e {
namespace {
// 9725B0
void HitSubscription_Load(HitSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->target, 0, kText_target);
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->targetDevice, 0, kText_targetDevice);
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->attacker, 0, kText_attacker);
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->attackType, 0, kText_attackType);
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->attackerPlayerIndex, 0, kText_attackerPlayerIndex);
    exe::Subscription_LoadMinMax(archiveReader, &self->damageCaused, 0, kText_damageCaused);
    exe::Subscription_LoadMinMax(archiveReader, &self->fireCaused, 0, kText_fireCaused);
    exe::Subscription_LoadMinMax(archiveReader, &self->leakCaused, 0, kText_leakCaused);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::HitSubscription_Load), "auto_script", "HitSubscription_Load", GAME_MEMBER(HitSubscription_Load)},
};
const bool installed = install(rows);
}  // namespace
}
