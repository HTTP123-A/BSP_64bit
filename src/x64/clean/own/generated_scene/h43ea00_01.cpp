// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h43ea00_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::other::BSP_NativeStringVector_EraseUnordered), "auto_scene", "NativeStringVector_EraseUnordered", GAME_MEMBER(NativeStringVector_EraseUnordered)},
};
extern "C" const x32::Fn k3a_0043EA00 = GAME_MEMBER(NativeStringVector_EraseUnordered); extern "C" void k3_0043EA00(x32::Cpu& c) { k3a_0043EA00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
