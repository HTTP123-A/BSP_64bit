// by hand: fix_rest, 15.12.2026; the judge: proven
#include "hb66de0_calls.h"

namespace game::hb66de0 {
namespace {
// B66DE0
// 122F4A0: the table of 50 places in the object itself, or the larger one of the patched exe
PlaceTable placesOf(LuaStateOwner* self) {
    if (self->magic == 0x51A7B10C) return {pointer<Place>(self->field_14 + 16), 340};
    return {as<Place>(&self->field_14), 50};
}
void LuaStateOwner_ReleaseTrackedObject(LuaStateOwner* self, TrackedObject* object, s32 stackIndex, bool popStack) {
    if (!object->isTracked) return;
    const u32 index = self->placeShift + stackIndex;
    const PlaceTable table = placesOf(self);
    if (index >= table.size) return;
    Place* place = &table.places[index];
    for (s32 i = 0; i < place->count; ++i) {
        if (place->objects[i].get() != object) continue;
        const s32 rest = place->count - 1;
        place->objects[i] = place->objects[rest];
        place->count = rest;
        break;
    }
    if (place->count != 0) return;
    if (popStack) {
        if (stackIndex == exe::function_A673D0(self->state)) exe::function_A673E0(self->state, -2);
        else exe::function_A67430(self->state, stackIndex);
    }
    const u32 used = self->placesUsed;
    if (index == used - 1 || index >= used) return;
    Place* last = &table.places[used - 1];
    for (; place < last; ++place) place[0] = place[1];
    last->count = 0;
    for (place = &table.places[index]; place < last + 1; ++place)
        for (s32 i = 0; i < place->count; ++i) --place->objects[i]->place;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaStateOwner_ReleaseTrackedObject), "auto_script", "LuaStateOwner_ReleaseTrackedObject", GAME_MEMBER(LuaStateOwner_ReleaseTrackedObject)},
};
const bool installed = install(rows);
}  // namespace
}
