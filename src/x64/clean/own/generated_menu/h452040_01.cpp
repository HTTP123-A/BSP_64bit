// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h452040_calls.h"

namespace game::h452040 {
namespace {
// 452040
void PanelOwner_Destroy(PanelOwner* self) {
    self->field_0 = kText_E;
    self->current.destroy();
    auto* head = self->sequences.head.get();
    auto* panelSequenceMap = &self->sequences;
    u32 local[2]{};
    exe::PanelSequenceMap_EraseRange(panelSequenceMap, local, panelSequenceMap, *head, panelSequenceMap, head);
    exe::free(panelSequenceMap->head);
    panelSequenceMap->head.address = 0;
    panelSequenceMap->size = 0;
    auto* node = self->field_10.node.get();
    auto* panelPalette = &self->field_10;
    exe::PanelPalette_EraseRange(panelPalette, local, panelPalette, *node, panelPalette, node);
    exe::free(panelPalette->node);
    panelPalette->node.address = 0;
    panelPalette->field_8 = 0;
    auto* child_4 = self->field_4.field_4.get();
    auto* panelCharacterMap = &self->field_4;
    exe::PanelCharacterMap_EraseRange(panelCharacterMap, local, panelCharacterMap, *child_4, panelCharacterMap, child_4);
    exe::free(panelCharacterMap->field_4);
    panelCharacterMap->field_4.address = 0;
    panelCharacterMap->field_8 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::PanelOwner_Destroy), "auto_menu", "PanelOwner_Destroy", GAME_MEMBER(PanelOwner_Destroy)},
};
const bool installed = install(rows);
}  // namespace
}
