// xscene8f4f00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f4f00e_calls.h"

namespace game::xscene8f4f00e {
namespace {
// 8F4F00
void EnumRegistry_DestroyOrdinary(EnumRegistry* self) {
    self->field_0 = kText_M;
    auto* enumTable = &self->field_4;
    exe::EnumTable_ClearCEnums(enumTable);
    enumTable->field_0 = kTable_CG;
    exe::EnumTable_ClearCEnums(enumTable);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::EnumRegistry_DestroyOrdinary), "auto_scene", "EnumRegistry_DestroyOrdinary", GAME_MEMBER(EnumRegistry_DestroyOrdinary)},
};
const bool installed = install(rows);
}  // namespace
}
