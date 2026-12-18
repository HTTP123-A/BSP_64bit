// turning.h - the turning of the rings
#pragma once
#include "../gui_common.h"
#include "rings.h"

namespace gui::support_rings {

// ---------------------------------------------------------------- the rings: turning
// time goes from 1 to 0 in a quarter of a second
inline void runTurn(float* turn, float seconds) {
    *turn = *turn - static_cast<float>(seconds * 4.0);
    if (0.0f > *turn) *turn = 0.0f;
}

// the new group at the end stays half clear when it stands for something that is only ordered
inline void dimOrderedSlot(const HudSupportManagerScreen* self, const GuiWidget* group) {
    const ListNode<SlotEntry>* node = self->slots.head->next;
    for (int32_t i = 0; i < self->firstSlot; ++i) node = node->next;
    if (node->value.underWay != 0 || !(1.0f - self->slotTurn > 0.6f)) return;
    const TempString name("icon_L_Icon");
    setAlpha(findChild(group, &name), 0.6f);
}

// one frame of the turning squadron ring
inline void __fastcall stepSlotRing(HudSupportManagerScreen* self, int /*edx*/, float seconds) {
    if (self->slotTurn == 0.0f) return;
    runTurn(&self->slotTurn, seconds);
    float offset;                                                        // of the first place
    if (self->turnsBack != 0) {
        setAngle(self->leavingSlotGroup, self->slotTurn * self->step + self->angle);
        setAngle(self->leavingSlotIcon, -self->angle - self->slotTurn * self->step);
        setGroupAlpha(self, self->leavingSlotGroup, self->slotTurn);
        offset = static_cast<float>(self->slotTurn + 1.0) * self->step;
    } else {
        setAngle(self->leavingSlotGroup, static_cast<float>(5.0 - self->slotTurn) * self->step + self->angle);
        setAngle(self->leavingSlotIcon, -self->angle - static_cast<float>(5.0 - self->slotTurn) * self->step);
        setGroupAlpha(self, self->leavingSlotGroup, self->slotTurn);
        offset = (1.0f - self->slotTurn) * self->step;
    }
    for (int32_t i = 0; i < 4; ++i) {
        setAngle(self->slotGroups[i], self->angle + offset);
        setAngle(self->slotIcons[i], -self->angle - offset);             // the pictures stay upright
        offset = offset + self->step;
    }
    const int32_t joining = self->turnsBack != 0 ? 3 : 0;
    setGroupAlpha(self, self->slotGroups[joining], 1.0f - self->slotTurn);
    dimOrderedSlot(self, self->slotGroups[joining]);
    if (self->slotTurn != 0.0f) return;
    deleteWidget(self->leavingSlotGroup);
    self->slotTurns = 0;
    setVisible(self->slotArrows[0], 1);
    setVisible(self->slotArrows[1], 1);
}

// one frame of the turning catalogue ring; at the end the ring of the loadouts is made anew
inline void __fastcall stepCatalogRing(HudSupportManagerScreen* self, int /*edx*/, float seconds) {
    if (self->catalogTurn == 0.0f) return;
    runTurn(&self->catalogTurn, seconds);
    const bool back = self->turnsBack != 0;
    float offset;
    if (!back) {
        setAngle(self->leavingGroup, self->angle - self->catalogTurn * self->step);
        setAngle(self->leavingIcon, self->catalogTurn * self->step - self->angle);
        setGroupAlpha(self, self->leavingGroup, self->catalogTurn);
        offset = static_cast<float>(self->catalogTurn + 1.0) * self->step;
    } else {
        setAngle(self->leavingGroup, self->angle - (static_cast<float>(self->step * 4.0) + (1.0f - self->catalogTurn) * self->step));
        setAngle(self->leavingIcon, static_cast<float>(self->step * 4.0) + (1.0f - self->catalogTurn) * self->step - self->angle);
        setGroupAlpha(self, self->leavingGroup, self->catalogTurn);
        offset = (1.0f - self->catalogTurn) * self->step;
    }
    for (int32_t i = 0; i < 4; ++i) {
        setAngle(self->catalogGroups[i], self->angle - offset);
        setAngle(self->smallCircles1[i], offset - self->angle);
        setAngle(self->smallCircles2[i], offset - self->angle);
        setAngle(self->catalogIcons[i], offset - self->angle);
        offset = offset + self->step;
    }
    setGroupAlpha(self, self->catalogGroups[back ? 0 : 3], 1.0f - self->catalogTurn);
    if (self->catalogTurn != 0.0f) return;
    deleteWidget(self->leavingGroup);
    self->catalogTurns = 0;
    setVisible(self->catalogArrows[0], 1);
    setVisible(self->catalogArrows[1], 1);
    if (self->mode != 2) return;
    if (self->entries.size != 0 && (isKind(self->entryCursor.node->value, 9) || isKind(self->entryCursor.node->value, 0x45))) game::hudSupportManagerBuildHangarLoadoutRing(self);
    else game::hudSupportManagerBuildLoadoutRing(self);
}

}  // namespace gui::support_rings
