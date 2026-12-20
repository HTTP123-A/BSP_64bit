// by hand: fix_rest, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h66dd00_calls.h"

namespace game::h66dd00 {
namespace {
// 66DD00
void SupportSites_Build(SupportSites* self) {
    exe::STL_List_ClearNested(self);
    auto* child_16C = g_E188A8->field_19CC->field_16C.get();
    Ref<Object_4> local{};
    while (child_16C) {
        auto* child_8 = child_16C->field_8.get();
        const s32 value_78C = child_8->field_78C;
        local.address = addressOf(child_8);
        if (value_78C != 0) {
            SiteEntry local3{};
            local3.units.head.address = addressOf(exe::function_59FD60());
            auto* child_4 = self->field_4.get();
            auto* buyNode = exe::STL_List_BuyNode(self, child_4, child_4->field_4, &local3);
            exe::function_663CC0(self, 1);
            child_4->field_4.address = addressOf(buyNode);
            (*buyNode->field_4.get()).address = addressOf(buyNode);
            exe::function_5A0B80(&local3.units);
            auto* child_42 = self->field_4.get();
            auto* child_43 = child_42->field_4.get();
            checked::checkIterator(addressOf(child_43) != addressOf(child_42));
            checked::checkIterator(addressOf(child_43) != at<u32>(self, 4));
            auto* local4 = local.get();
            child_43->field_8.address = addressOf(local4);
            auto* length_error_std = &local4->field_784;
            auto* length_error_std2 = &child_43->field_C;
            if (length_error_std2 != length_error_std) {
                auto* child_44 = length_error_std->field_4.get();
                exe::function_665D20(length_error_std2, length_error_std, child_44->field_0, length_error_std, child_44, local);
            }
        }
        child_16C = child_16C->field_4.get();
    }
    auto* child_3B8 = g_E188A8->field_19CC->field_3B8.get();
    Object_9* child_02{};
    while (child_3B8) {
        auto* child_83 = child_3B8->field_8.get();
        const s32 value_344 = child_83->field_344;
        local.address = addressOf(child_83);
        if (value_344 == 0) {
            SiteEntry local2{};
            local2.units.head.address = addressOf(exe::function_59FD60());
            auto* child_45 = self->field_4.get();
            auto* buyNode2 = exe::STL_List_BuyNode(self, child_45, child_45->field_4, &local2);
            exe::function_663CC0(self, 1);
            child_45->field_4.address = addressOf(buyNode2);
            (*buyNode2->field_4.get()).address = addressOf(buyNode2);
            auto* child_82 = local2.units.head.get();
            auto* child_0 = child_82->field_0.get();
            child_82->field_0.address = addressOf(child_82);
            auto* child_84 = local2.units.head.get();
            child_84->field_4.address = addressOf(child_84);
            auto* child_85 = local2.units.head.get();
            if (child_0 != child_85) {
                for (;;) {
                    child_02 = child_0->field_0.get();
                    exe::free(child_0);
                    child_85 = local2.units.head.get();
                    if (child_02 == child_85) break;
                    child_0 = child_02;
                }
            }
            exe::free(child_85);
            auto* child_46 = self->field_4.get();
            auto* child_47 = child_46->field_4.get();
            local2.units.head.address = 0;
            checked::checkIterator(addressOf(child_47) != addressOf(child_46));
            checked::checkIterator(addressOf(child_47) != at<u32>(self, 4));
            child_47->field_8.address = 0;
            auto* child_48 = child_47->field_C.field_4.get();
            auto* result = exe::function_5A0650(child_48, child_48->field_4, &local);
            exe::function_5A5880(&child_47->field_C, 1);
            child_48->field_4.address = addressOf(result);
            (*result->field_4.get()).address = addressOf(result);
        }
        child_3B8 = child_3B8->field_4.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::SupportSites_Build), "auto_mission", "SupportSites_Build", GAME_MEMBER(SupportSites_Build)},
};
const bool installed = install(rows);
}  // namespace
}
