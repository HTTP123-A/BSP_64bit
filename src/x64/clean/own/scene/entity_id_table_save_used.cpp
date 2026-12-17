// by hand: fix_rest, 15.12.2026; the judge: proven
#include "entity_id_table_save_used_calls.h"

namespace game::scene_entity_id_table_save_used {
namespace {
// 951940
constexpr s32 kSlotBegin = 1, kSlotEnd = 2, kSlotNumber = 3;

// the records with rising numbers at the start of the list are free ones: the first that is in use
IdRecord* firstUsed(IdRecord* record) {
    IdRecord* next = record->next.get();
    if (!next || !next->next || next->id != record->id + 1) return record;
    s32 previous = record->id;
    do {
        record = next;
        next = record->next.get();
        if (!next || record->id != previous + 1) break;
        previous = record->id;
    } while (true);
    return record;
}

// 951940
void EntityIdTable_SaveUsed(EntityIdTable* self, Writer* writer) {
    IdRecord* record = firstUsed(self->bank1Records.get());
    callVirtual(writer, kSlotBegin, {0, game::exe::var::text::used});
    s32 count = 0;
    for (; record->next; record = record->next.get()) callVirtual(writer, kSlotNumber, {1, count++, 1, record->id});
    for (Entity* entity = g_E188A8->entityRegistry->first->get(); entity; entity = entity->next.get()) {
        if (entity->field_5E == 0 || !callVirtual<bool>(entity, 23, {1})) continue;
        const s32 id = entity->id;
        if (id >= self->bank0Base && id < self->bank0Records + self->bank0Base) callVirtual(writer, kSlotNumber, {1, count++, 1, id});
    }
    callVirtual(writer, kSlotEnd);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::EntityIdTable_SaveUsed), "scene_entity_id_table_save_used", "EntityIdTable_SaveUsed", GAME_MEMBER(EntityIdTable_SaveUsed)},
};
const bool installed = install(rows);
}  // namespace
}
