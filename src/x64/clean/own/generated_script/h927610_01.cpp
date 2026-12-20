// by hand: fix_network, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h927610_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h927610 {
namespace {
// 927610
// to polish: block left with break
void SentityInitNow(BSP* self, s32 extra) {
    const s32 value = u8(extra);
    Ref<BSP> local{};
    local.address = addressOf(self);
    Object_2 local2{};
    local2.field_4.address = addressOf(exe::STL_list_BuySentinelNode());
    local2.field_8 = 0;
    auto* object_4 = g_F899D0.get();
    Object_4* child_4{};
    while (g_F899D4 != 0) {
        auto* child_42 = object_4->field_4.get();
        if (child_42 == object_4) {
            checked::checkIterator(false);
            checked::checkIterator(child_42 != g_F899D0.get());
        }
        if (child_42->field_8.get() != self) {
            auto* child_43 = object_4->field_4.get();
            if (child_43 == object_4) {
                checked::checkIterator(false);
                checked::checkIterator(child_43 != g_F899D0.get());
            }
            auto* child_44 = local2.field_4.get();
            auto* buyNodeEntityPtr = exe::STL_list_BuyNodeEntityPtr(child_44, child_44->field_4, &child_43->field_8);
            exe::STL_xlen_throw(&local2, 1);
            child_44->field_4.address = addressOf(buyNodeEntityPtr);
            (*buyNodeEntityPtr->field_4.get()).address = addressOf(buyNodeEntityPtr);
            object_4 = g_F899D0.get();
        }
        do {
            child_4 = object_4->field_4.get();
            if (child_4 == object_4) {
                checked::checkIterator(false);
                checked::checkIterator(child_4 != g_F899D0.get());
            }
            child_4->field_4->field_0.address = child_4->field_0.address;
            child_4->field_0->field_4.address = child_4->field_4.address;
            exe::free(child_4);
            object_4 = g_F899D0.get();
            --g_F899D4;
        } while (false);
    }
    auto* buyNodeEntityPtr2 = as<Object_4>(exe::STL_list_BuyNodeEntityPtr(object_4, object_4->field_4, &local));
    exe::STL_xlen_throw(game::exe::var::entityRegistry::object, 1);
    object_4->field_4.address = addressOf(buyNodeEntityPtr2);
    buyNodeEntityPtr2->field_4->field_0.address = addressOf(buyNodeEntityPtr2);
    exe::SEntity_InitAll(u8(value), value);
    auto* child_45 = local2.field_4.get();
    exe::StlListAssignRange(game::exe::var::entityRegistry::object, &local2, child_45->field_0, &local2, child_45, local);
    exe::STL_PodList_Destruct(&local2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::initNowCall), "auto_script", "SentityInitNow", GAME_REGISTERS(SentityInitNow)},
};
extern "C" const x32::Fn k3a_00927610 = GAME_REGISTERS(SentityInitNow); extern "C" void k3_00927610(x32::Cpu& c) { k3a_00927610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
