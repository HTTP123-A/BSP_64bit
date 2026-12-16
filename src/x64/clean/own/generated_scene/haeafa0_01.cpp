// by hand: fix_scene, 15.12.2026; the judge: proven
#include "haeafa0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::haeafa0 {
namespace {
// AEAFA0
// the height between two places: 0 = at the first, 1 = at the second
float function_AEAFA0(Object_1* self, const Object_2* first, const Object_2* second, float part) {
    float height1{};
    callVirtual(exe::function_ADEA70(self->field_0), 2, {&height1, first->field_0, first->field_4});
    height1 += self->field_4;
    float height2{};
    callVirtual(exe::function_ADEA70(self->field_0), 2, {&height2, second->field_0, second->field_4});
    height2 += self->field_4;
    return height2 * part + (1.0f - part) * height1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_AEAFA0), "auto_scene", "function_AEAFA0", GAME_MEMBER(function_AEAFA0)},
};
extern "C" const x32::Fn k3a_00AEAFA0 = GAME_MEMBER(function_AEAFA0); extern "C" void k3_00AEAFA0(x32::Cpu& c) { k3a_00AEAFA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
