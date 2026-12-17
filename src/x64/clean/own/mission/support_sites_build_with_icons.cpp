// by hand: fix_rest, 15.12.2026; the judge: proven
#include "support_sites_build_with_icons_calls.h"

namespace game::mission_support_sites_build_with_icons {
namespace {
// 66DF30
template <class Node> void link(Node* before, Node* made) {
    before->previous.address = addressOf(made);
    made->previous->next.address = addressOf(made);
}

void destroy(List& list) {
    auto* head = list.head.get();
    auto* node = head->next.get();
    head->next.address = addressOf(head);
    list.head->previous.address = list.head.address;
    list.count = 0;
    while (node != list.head.get()) {
        auto* next = node->next.get();
        exe::free(node);
        node = next;
    }
    exe::free(list.head);
}

// a new place at the end of the list, still without units
Site* append(SupportSites* self) {
    Site empty{};
    empty.units.head.address = addressOf(exe::function_59FD60());
    auto* head = self->head.get();
    auto* made = exe::function_66AFA0(head, head->previous, &empty);
    exe::function_663190(self, 1);
    link(head, made);
    destroy(empty.units);
    return &self->head->previous->site;
}

// every icon lies one step deeper than the one before
void addIcon(Site* site, float* depth) {
    auto* icon = exe::GuiWidget_CloneSubtree(g_E198C4->icons->siteIcon, 0);
    Vec3 place{};
    exe::GuiWidget_GetResolvedPosition(icon, &place);
    const Vec3 moved{place.x, place.y, *depth};
    exe::GuiWidget_SetResolvedPosition(icon, &moved);
    site->icon.address = addressOf(icon);
    *depth -= 1.0f;
}

// 66DF30
void SupportSites_BuildWithIcons(SupportSites* self, float* depth) {
    for (auto* node = self->head->next.get(); node != self->head.get(); node = node->next.get()) {
        auto* icon = node->site.icon.get();
        if (icon) callVirtual(icon, 1 /* dtor */, {1});
    }
    exe::STL_List_ClearNested(self);
    *depth = -12.0f;
    for (auto* entry = g_E188A8->units->field_16C.get(); entry; entry = entry->next.get()) {
        auto* unit = entry->unit.get();
        if (unit->sites.count == 0) continue;
        auto* site = append(self);
        site->unit.address = addressOf(unit);
        auto* from = &unit->sites;
        if (&site->units != from) exe::function_665D20(&site->units, from, from->head->next, from, from->head, unit);
        addIcon(site, depth);
    }
    // the units that belong to nobody get a place of their own
    for (auto* entry = g_E188A8->units->field_3B8.get(); entry; entry = entry->next.get()) {
        auto* unit = entry->unit.get();
        if (unit->field_344 != 0) continue;
        auto* site = append(self);
        site->unit.address = 0;
        auto* head = site->units.head.get();
        auto* made = exe::function_5A0650(head, head->previous, &unit);
        exe::function_5A5880(&site->units, 1);
        link(head, made);
        addIcon(site, depth);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_SupportSites_BuildWithIcons), "mission_support_sites_build_with_icons", "SupportSites_BuildWithIcons", GAME_REGISTERS(SupportSites_BuildWithIcons)},
};
const bool installed = install(rows);
}  // namespace
}
