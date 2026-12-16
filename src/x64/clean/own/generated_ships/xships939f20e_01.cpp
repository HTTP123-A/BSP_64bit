// xships939f20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships939f20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships939f20e {
namespace {
// 939F20
UnitController* UnitController_ConstructVariantC(UnitController* self, s32 arg1) {
    exe::UnitController_Construct(self, arg1);
    self->velocity = kTable_UnitController;
    return self;
}

// 939F40
UnitController* UnitController_ConstructVariantD(UnitController* self, s32 arg1) {
    exe::UnitController_Construct(self, arg1);
    self->velocity = kTable_UnitController_;
    return self;
}

// 93A8B0
Object_2* named_row_find(Object_2* self, Object_2* last, Object_3* name) {
    for (; self != last; self = advance(self, 16)) {
        const s32 value_4 = self->field_4;
        const s32 value_0 = name->field_0;
        if (value_4 == value_0) {
            s32 stricmp{};
            if (value_4 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(self->field_8, name->field_4);
            }
            if (stricmp == 0) break;
        }
    }
    return self;
}

// 93A9E0
Object_4* named_row_find_iterator(Object_4* self, Object_3* name, s32 firstContainer, Object_2* first, u32, Object_2* last) {
    self->field_4.address = addressOf(exe::named_row_find(first, last, name));
    self->field_0 = firstContainer;
    return self;
}

// 93AD30
// to polish: 2 places without a name
Object_5* named_row_copy_construct(Object_5* self, Object_6* object) {
    auto* string = as<String>(advance(self, 4));
    auto* string2 = as<String>(advance(object, 4));
    self->field_0 = object->field_0;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_C = object->field_C;
    return self;
}

// 93AD90
// to polish: 3 places without a name
void named_row_fill(Object_8* object, Object_8* object2, Object_9* object3) {
    auto* string = as<String>(advance(object3, 4));
    auto* string2 = as<String>(advance(object, 4));
    while (object != object2) {
        object->field_0 = object3->field_0;
        string2->assign(*string);
        object = advance(object, 16);
        at<float>(string2, 8) = object3->field_C;
        string2 += 2;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unitLife::submarineBody), "auto_ships", "UnitController_ConstructVariantC", GAME_MEMBER(UnitController_ConstructVariantC)},
    {EXE_ROW(fn::unitLife::landingShipBody), "auto_ships", "UnitController_ConstructVariantD", GAME_MEMBER(UnitController_ConstructVariantD)},
    {EXE_ROW(fn::other::named_row_find_0093a8b0), "auto_ships", "named_row_find", GAME_REGISTERS(named_row_find)},
    {EXE_ROW(fn::other::named_row_find_iterator_0093a9e0), "auto_ships", "named_row_find_iterator", GAME_REGISTERS(named_row_find_iterator)},
    {EXE_ROW(fn::other::named_row_copy_construct_0093ad30), "auto_ships", "named_row_copy_construct", GAME_MEMBER(named_row_copy_construct)},
    {EXE_ROW(fn::other::named_row_fill_0093ad90), "auto_ships", "named_row_fill", GAME_CDECL(named_row_fill)},
};
extern "C" const x32::Fn k3a_0093A8B0 = GAME_REGISTERS(named_row_find); extern "C" void k3_0093A8B0(x32::Cpu& c) { k3a_0093A8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093A9E0 = GAME_REGISTERS(named_row_find_iterator); extern "C" void k3_0093A9E0(x32::Cpu& c) { k3a_0093A9E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093AD30 = GAME_MEMBER(named_row_copy_construct); extern "C" void k3_0093AD30(x32::Cpu& c) { k3a_0093AD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093AD90 = GAME_CDECL(named_row_fill); extern "C" void k3_0093AD90(x32::Cpu& c) { k3a_0093AD90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
