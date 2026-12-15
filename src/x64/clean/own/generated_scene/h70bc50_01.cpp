// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h70bc50_calls.h"

namespace game::h70bc50 {
namespace {
// 70BC50
FlagParams* FlagParams_Assign(FlagParams* self, Object_3* src) {
    self->field_0 = src->field_0;
    auto* string = &src->field_8;
    auto* string2 = &self->field_8;
    self->field_4 = src->field_4;
    string2->assign(*string);
    self->field_10 = src->field_10;
    return self;
}

x32::Rep rows[] = {
    {0x70BC50, "auto_scene", "FlagParams_Assign", GAME_MEMBER(FlagParams_Assign)},
};
const bool installed = install(rows);
}  // namespace
}
