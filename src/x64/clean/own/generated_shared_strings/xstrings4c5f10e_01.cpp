// xstrings4c5f10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xstrings4c5f10e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4c5f10e {
namespace {
// 4CC390
LocalisedEntry* LocalisedEntry_CopyConstruct(LocalisedEntry* self, Object_15* object) {
    self->flag00 = object->field_0;
    self->field_4 = object->field_4;
    exe::WideString_CopyConstruct(&self->length, &object->field_8);
    self->values = object->field_10;
    self->field_14 = object->field_14;
    std::memcpy(&self->field_18, &object->field_18, 32u);
    std::memcpy(&self->field_38, &object->field_38, 32u);
    self->field_58 = object->field_58;
    self->field_5C = object->field_5C;
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LocalisedEntry_CopyConstruct), "auto_shared_strings", "LocalisedEntry_CopyConstruct", GAME_MEMBER(LocalisedEntry_CopyConstruct)},
};
extern "C" const x32::Fn k3a_004CC390 = GAME_MEMBER(LocalisedEntry_CopyConstruct); extern "C" void k3_004CC390(x32::Cpu& c) { k3a_004CC390(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
