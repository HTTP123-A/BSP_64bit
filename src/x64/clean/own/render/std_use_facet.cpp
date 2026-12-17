// by hand: fix_scene, 15.12.2026; the judge: proven
#include "std_use_facet_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_std_use_facet {
namespace {
// 9911F0
// std::use_facet<ctype<char>>: asks the locale, then the global one; otherwise the facet is made once for all
Facet* std_use_facet(const Locale* locale) {
    Lock lock{};
    exe::function_BF5993(&lock, 0);
    Ref<Facet> saved = g_F8A2EC;
    if (g_109DCBC == 0u) {                                                 // the number of this kind of facet
        Lock lock2{};
        exe::function_BF5993(&lock2, 0);
        if (g_109DCBC == 0u) g_109DCBC = ++g_109DCB8;
        exe::function_BF59B4(&lock2);
    }
    const u32 number = g_109DCBC;
    const FacetTable* table = locale->table.get();
    Facet* facet = number < table->count ? table->facets.get()[number].get() : nullptr;
    if (!facet && table->alsoGlobal) {
        table = exe::function_BF5ACC();
        if (number < table->count) facet = table->facets.get()[number].get();
    }
    if (!facet) facet = saved.get();
    if (!facet) {
        if (exe::std_ctype_char_Getcat(&saved) == -1) {
            Bad_cast_std error{};
            exe::function_BF6477(&error, game::exe::var::text::bad_cast);
            exe::throwException(&error, s32(game::exe::var::rdata::rdata_DE182C));
        }
        facet = saved.get();
        g_F8A2EC = saved;
        exe::function_98D9C0(facet);
        exe::function_BF5BC4(facet);                                      // lets it die with the program
    }
    exe::function_BF59B4(&lock);
    return facet;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::std_use_facet_009911f0), "render_std_use_facet", "std_use_facet", GAME_CDECL(std_use_facet)},
};
extern "C" const x32::Fn k3a_009911F0 = GAME_CDECL(std_use_facet); extern "C" void k3_009911F0(x32::Cpu& c) { k3a_009911F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
