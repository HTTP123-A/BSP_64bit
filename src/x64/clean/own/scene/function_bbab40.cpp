// by hand: fix_scene, 15.12.2026; the judge: proven
#include "function_bbab40_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_function_bbab40 {
namespace {
// BBAB40
// std::fill: every record from first to last gets the value
void function_BBAB40(NamedRecord* first, NamedRecord* last, const NamedRecord* value) {
    for (; first != last; ++first) {
        first->name.assign(value->name);
        first->field_8 = value->field_8;
        first->field_C = value->field_C;
        first->field_10 = value->field_10;
        first->field_14 = value->field_14;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_BBAB40), "scene_function_bbab40", "function_BBAB40", GAME_CDECL(function_BBAB40)},
};
extern "C" const x32::Fn k3a_00BBAB40 = GAME_CDECL(function_BBAB40); extern "C" void k3_00BBAB40(x32::Cpu& c) { k3a_00BBAB40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
