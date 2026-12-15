// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h43ea00_calls.h"

namespace game::h43ea00 {
namespace {
// 43EA00
// the last string takes the place of the erased one
void NativeStringVector_EraseUnordered(StringVector* self, const Ref<String>* place) {
    String* last = self->items.get() + self->count - 1;
    if (place->get() != last) place->get()->assign(*last);
    last->destroy();
    --self->count;
}

x32::Rep rows[] = {
    {0x43EA00, "auto_scene", "NativeStringVector_EraseUnordered", GAME_MEMBER(NativeStringVector_EraseUnordered)},
};
const bool installed = install(rows);
}  // namespace
}
