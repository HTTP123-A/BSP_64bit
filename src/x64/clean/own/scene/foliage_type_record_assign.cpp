// foliage_type_record_assign.cpp - a foliage type record copied from another: flags, two words, three names, three sizes.
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/x87_copy.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_foliage_type_record_assign {
namespace {
using namespace ::game;

struct FoliageTypeRecord { u8 flag; u8 unknown1[3]; u32 word4, word8; String names[3]; float sizes[3]; };
static_assert(offsetof(FoliageTypeRecord, word4) == 0x4 && offsetof(FoliageTypeRecord, names) == 0xC && offsetof(FoliageTypeRecord, sizes) == 0x24);

// a string assigned as the game does it: new length (text kept), then the letters
void assignText(String& to, const String& from) {
    if (&to == &from) return;
    call(::game::exe::fn::other::BSP_NativeString_Resize, &to, {from.length, 1});
    if (from.length != 0) call(::game::exe::fn::other::memcpy, 0, {to.characters, from.characters, to.length});
}

// AE6840
FoliageTypeRecord* assign(FoliageTypeRecord* self, const FoliageTypeRecord* from) {
    self->flag = from->flag;
    self->word4 = from->word4;
    self->word8 = from->word8;
    for (int i = 0; i < 3; ++i) assignText(self->names[i], from->names[i]);
    for (int i = 0; i < 3; ++i) self->sizes[i] = x87Copy(from->sizes[i]);
    return self;
}

x32::Rep rows[] = {
    {0xAE6840, "scene_foliage_type_record_assign", "assign", GAME_MEMBER(assign)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00AE6840 = GAME_MEMBER(assign); extern "C" void k3_00AE6840(x32::Cpu& c) { k3a_00AE6840(c); }   // K3 direct target
}  // namespace
}  // namespace scene_foliage_type_record_assign
