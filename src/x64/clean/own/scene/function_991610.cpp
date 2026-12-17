// by hand: fix_scene, 15.12.2026; the judge: proven
#include "function_991610_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_function_991610 {
namespace {
// 991610
// std::basic_ios<char>::widen
char function_991610(s32 ios, s32 letter) {
    Locale locale{};
    Facet* letters = exe::std_use_facet(exe::function_98DD80(ios, &locale));
    if (Facet* all = locale.all.get()) {                                  // the locale lets go of its facets
        Lock lock{};
        exe::function_BF5993(&lock, 0);
        if (all->users != 0 && all->users < 0xFFFFFFFFu) --all->users;
        const bool unused = all->users == 0;
        exe::function_BF59B4(&lock);
        if (unused) callVirtual(all, 0, {1});
    }
    return callVirtual<char>(letters, 6, {letter});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_991610), "scene_function_991610", "function_991610", GAME_MEMBER(function_991610)},
};
extern "C" const x32::Fn k3a_00991610 = GAME_MEMBER(function_991610); extern "C" void k3_00991610(x32::Cpu& c) { k3a_00991610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
