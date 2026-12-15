// real functions of BSP_Source, unchanged: lua_lift (machine lift, fxlift) and app_core (hand-written "ENV" C++)
#include "env64.h"
#include "../src_clone/src/modules/lua_lift/src/ll_lifted_g0.h"
#include "../src_clone/src/modules/lua_lift/src/ll_lifted_g5.h"
#include "../src_clone/src/modules/app_core/src/appc_singleton.h"
#include "host.h"
using EL = Env64<lua_lift::CallRet>; using EA = Env64<appc::CallRet>;
x32::u64 g_repo[4];
template <int K, x32::Fn F> void cnt(x32::Cpu& c) { ++g_repo[K]; F(c); }
static void pool_singleton(x32::Cpu& c) { EA e(c); c.eax = appc::singleton_get(e, appc::kSingletons[0]); c.esp += 4; }
void use_repo_functions() {
    x32::set_fn(0x43C530, cnt<0, lift_entry<lua_lift::CallRet, &lua_lift::l_43c530<0, EL>, &lua_lift::l_43c530<1, EL>>>);
    x32::set_fn(0xB67190, cnt<1, lift_entry<lua_lift::CallRet, &lua_lift::l_b67190<0, EL>, &lua_lift::l_b67190<1, EL>>>);
    x32::set_fn(0x419CC0, cnt<2, pool_singleton>);
}
