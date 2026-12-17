// movie_record_assign.cpp - a record of the movie list copied from another: eight texts and five flags, in the exe's order.
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu_movie_record_assign {
namespace {
using namespace ::game;

struct MovieRecord {
    String text00, text08;
    u8 flag10, unknown11[3];
    String text14;
    u8 flag1C, unknown1D[3];
    String text20;
    u8 flag28, unknown29[3];
    String text2C;
    u8 flag34, unknown35[3];
    String text38, text40;
    u8 flag48, unknown49[3];
    String text4C;
    u8 flag54;
};
static_assert(offsetof(MovieRecord, flag10) == 0x10 && offsetof(MovieRecord, text14) == 0x14 && offsetof(MovieRecord, flag1C) == 0x1C);
static_assert(offsetof(MovieRecord, text20) == 0x20 && offsetof(MovieRecord, flag28) == 0x28 && offsetof(MovieRecord, text2C) == 0x2C);
static_assert(offsetof(MovieRecord, flag34) == 0x34 && offsetof(MovieRecord, text38) == 0x38 && offsetof(MovieRecord, text40) == 0x40);
static_assert(offsetof(MovieRecord, flag48) == 0x48 && offsetof(MovieRecord, text4C) == 0x4C && offsetof(MovieRecord, flag54) == 0x54);

// a string assigned as the game does it: new length (text kept), then the letters
void assignText(String& to, const String& from) {
    if (&to == &from) return;
    call(::game::exe::fn::other::BSP_NativeString_Resize, &to, {from.length, 1});
    if (from.length != 0) call(::game::exe::fn::other::memcpy, 0, {to.characters, from.characters, to.length});
}

// 45D230
MovieRecord* assign(MovieRecord* self, const MovieRecord* from) {
    assignText(self->text00, from->text00);
    assignText(self->text08, from->text08);
    self->flag10 = from->flag10;
    assignText(self->text14, from->text14);
    self->flag1C = from->flag1C;
    assignText(self->text20, from->text20);
    self->flag28 = from->flag28;
    assignText(self->text2C, from->text2C);
    self->flag34 = from->flag34;
    assignText(self->text38, from->text38);
    assignText(self->text40, from->text40);
    self->flag48 = from->flag48;
    assignText(self->text4C, from->text4C);
    self->flag54 = from->flag54;
    return self;
}

x32::Rep rows[] = {
    {0x45D230, "menu_movie_record_assign", "assign", GAME_MEMBER(assign)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_0045D230 = GAME_MEMBER(assign); extern "C" void k3_0045D230(x32::Cpu& c) { k3a_0045D230(c); }   // K3 direct target
}  // namespace
}  // namespace menu_movie_record_assign
