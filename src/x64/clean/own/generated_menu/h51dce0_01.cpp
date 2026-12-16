// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h51dce0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h51dce0 {
namespace {
// 51DCE0
void BriefingScreen_SetMissionData(BriefingScreen* self, Object_4* object, s32 arg2) {
    auto* string = as<String>(advance(object, 8));
    auto* string2 = &self->mission;
    string2->assign(*string);
    self->word0 = object->field_60;
    self->word1 = object->field_64;
    auto* object2 = &object->items_B8[arg2];
    auto* string3 = &object2->field_4;
    auto* string4 = &self->key;
    self->word2 = object->field_68;
    string4->assign(*string3);
    exe::StringVector_Assign(&self->field_E0, &object2->field_14);
    exe::StringVector_Assign(&self->field_F0, &object2->field_24);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_BriefingScreen_SetMissionData), "auto_menu", "BriefingScreen_SetMissionData", GAME_MEMBER(BriefingScreen_SetMissionData)},
};
extern "C" const x32::Fn k3a_0051DCE0 = GAME_MEMBER(BriefingScreen_SetMissionData); extern "C" void k3_0051DCE0(x32::Cpu& c) { k3a_0051DCE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
