// xships8485f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships8485f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships8485f0e {
namespace {
// 8485F0
// to polish: 3 places without a name
ShipyardStockRecord* ShipyardStockRecord_Construct(ShipyardStockRecord* self, s32 arg1, s32 arg2, s32 arg3) {
    auto* string = &self->field_C;
    self->classId = kTable_ShipyardStockRecord;
    self->count = arg1;
    self->field_8 = arg2;
    string->characters.address = 0;
    at<s32>(string, 8) = 0;
    at<s32>(string, 12) = 0;
    CharacterString characterString{};
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, arg3, s32(std::strlen(as<char>(pointer<void>(arg3)))));
    exe::String_SplitQuoted(string, &characterString, s32(game::exe::var::rdata::rdata_CE4BFC));
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    self->field_1C = 0;
    return self;
}

// 848D00
void ShipyardStockRecord_ConstructAt(ShipyardStockRecord* self, Object_4* object) {
    if (!self) return;
    self->classId = kTable_ShipyardStockRecord;
    self->count = object->field_4;
    self->field_8 = object->field_8;
    exe::function_8484A0(&self->field_C, &object->field_C);
    self->field_1C = object->field_1C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipyardStockRecord_Construct), "auto_ships", "ShipyardStockRecord_Construct", GAME_MEMBER(ShipyardStockRecord_Construct)},
    {EXE_ROW(fn::ships::ShipyardStockRecord_ConstructAt), "auto_ships", "ShipyardStockRecord_ConstructAt", GAME_REGISTERS(ShipyardStockRecord_ConstructAt)},
};
extern "C" const x32::Fn k3a_008485F0 = GAME_MEMBER(ShipyardStockRecord_Construct); extern "C" void k3_008485F0(x32::Cpu& c) { k3a_008485F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
