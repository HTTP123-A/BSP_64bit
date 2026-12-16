// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h45d230_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h45d230 {
namespace {
// 45D230
// to polish: 13 places without a name
MovieRecord* MovieRecord_Assign(MovieRecord* self, String* string) {
    as<String>(self)->assign(*string);
    auto* string2 = advance(string, 8);
    auto* string3 = &self->field_8;
    string3->assign(*string2);
    auto* string4 = advance(string, 20);
    auto* string5 = &self->field_14;
    self->field_10 = at<u8>(string, 16);
    string5->assign(*string4);
    auto* string6 = advance(string, 32);
    auto* string7 = &self->field_20;
    self->field_1C = at<u8>(string, 28);
    string7->assign(*string6);
    auto* string8 = advance(string, 44);
    auto* string9 = &self->field_2C;
    self->field_28 = at<u8>(string, 40);
    string9->assign(*string8);
    auto* string10 = advance(string, 56);
    auto* string11 = &self->field_38;
    self->field_34 = at<u8>(string, 52);
    string11->assign(*string10);
    auto* string12 = advance(string, 64);
    auto* string13 = &self->field_40;
    string13->assign(*string12);
    auto* string14 = advance(string, 76);
    auto* string15 = &self->field_4C;
    self->field_48 = at<u8>(string, 72);
    string15->assign(*string14);
    self->field_54 = at<u8>(string, 84);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovieRecord_Assign), "auto_menu", "MovieRecord_Assign", GAME_MEMBER(MovieRecord_Assign)},
};
extern "C" const x32::Fn k3a_0045D230 = GAME_MEMBER(MovieRecord_Assign); extern "C" void k3_0045D230(x32::Cpu& c) { k3a_0045D230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
