// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h70bc50_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::other::BSP_FlagParams_Assign), "auto_scene", "FlagParams_Assign", GAME_MEMBER(FlagParams_Assign)},
};
extern "C" const x32::Fn k3a_0070BC50 = GAME_MEMBER(FlagParams_Assign); extern "C" void k3_0070BC50(x32::Cpu& c) { k3a_0070BC50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
