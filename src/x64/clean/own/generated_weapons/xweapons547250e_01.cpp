// xweapons547250e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xweapons547250e_calls.h"

namespace game::xweapons547250e {
namespace {
// 547250
bool function_547250(Object_1* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    const s32 value_5B4 = self->field_5B4;
    void* p = &self->field_5B0;
    u32 local[2]{};
    auto* n14 = exe::STL_IntSet_Find_N14(p, local, &local2);
    checked::checkIteratorOwner(at<u32>(n14, 0), addressOf(p));
    return n14->field_4 != value_5B4;
}

// 5472D0
s32 TMPL_RefPtrArray_AtGrow(RefCountedPointerArray* self, s32 index) {
    if (index >= self->field_4) exe::RefCountedPointerArray_Resize(self, index + 1);
    return self->field_0 + index * 4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::fn_547250), "auto_weapons", "function_547250", GAME_MEMBER(function_547250)},
    {EXE_ROW(fn::other::TMPL_RefPtrArray_AtGrow_005472d0), "auto_weapons", "TMPL_RefPtrArray_AtGrow", GAME_MEMBER(TMPL_RefPtrArray_AtGrow)},
};
const bool installed = install(rows);
}  // namespace
}
