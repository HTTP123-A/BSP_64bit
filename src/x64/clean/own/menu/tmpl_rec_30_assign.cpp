// by hand: fix_menu, 15.12.2026; the judge: proven
#include "tmpl_rec_30_assign_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_tmpl_rec_30_assign {
namespace {
// 53E460
// to polish: 7 places without a name
Object_1* TMPL_Rec30_Assign(Object_1* self, Object_3* object) {
    auto* string = as<String>(advance(object, 28));
    self->field_0 = object->field_0;
    auto* string2 = &self->field_1C;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    string2->assign(*string);
    auto* new24 = object->field_24.get();
    auto* old24 = self->field_24.get();
    if (old24 != new24) {
        self->field_24.address = addressOf(new24);
        hold(new24);
        letGo(old24);
    }
    auto* new28 = object->field_28.get();
    auto* old28 = self->field_28.get();
    if (old28 != new28) {
        self->field_28.address = addressOf(new28);
        hold(new28);
        letGo(old28);
    }
    auto* new2C = object->field_2C.get();
    auto* old2C = self->field_2C.get();
    if (old2C != new2C) {
        self->field_2C.address = addressOf(new2C);
        hold(new2C);
        letGo(old2C);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::TMPL_Rec30_Assign_0053e460), "menu_tmpl_rec_30_assign", "TMPL_Rec30_Assign", GAME_MEMBER(TMPL_Rec30_Assign)},
};
extern "C" const x32::Fn k3a_0053E460 = GAME_MEMBER(TMPL_Rec30_Assign); extern "C" void k3_0053E460(x32::Cpu& c) { k3a_0053E460(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
