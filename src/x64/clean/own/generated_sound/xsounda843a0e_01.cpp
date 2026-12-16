// xsounda843a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda843a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda843a0e {
namespace {
// A843A0
// to polish: 7 places without a name
SoundResourceCacheRecord* SoundResourceCacheRecord_CopyConstruct(SoundResourceCacheRecord* self, String* source) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*source);
    exe::PooledStringList_CopyConstruct(&self->field_8, advance(source, 8));
    self->field_14 = at<s32>(source, 20);
    self->field_18 = at<s32>(source, 24);
    self->field_1C = at<s32>(source, 28);
    self->field_20 = at<s32>(source, 32);
    self->field_24 = at<s32>(source, 36);
    self->field_28 = at<s32>(source, 40);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundResourceCacheRecord_CopyConstruct), "auto_sound", "SoundResourceCacheRecord_CopyConstruct", GAME_MEMBER(SoundResourceCacheRecord_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00A843A0 = GAME_MEMBER(SoundResourceCacheRecord_CopyConstruct); extern "C" void k3_00A843A0(x32::Cpu& c) { k3a_00A843A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
