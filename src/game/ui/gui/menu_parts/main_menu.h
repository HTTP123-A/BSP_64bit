// main_menu.h - main menu
#pragma once
#include "../gui_common.h"
#include "credits.h"

namespace gui::menu_parts {

// ---------------------------------------------------------------- main menu

struct MissionTreeScreen {
    uint8_t unknown00[0x10];
    int32_t kind;                    // +10: which tree is shown
};
inline MissionTreeScreen* missionTree() { return static_cast<MissionTreeScreen*>(static_cast<void*>(frontEnd()->missionTree)); }
inline void* selectedMission(void* menu) { return game::mainMenuGetSelectedMission<void*>(menu); }
inline bool ofSecondSide(const void* mission) { return game::missionRecordSideIndex(mission) != 0; }

// remembers the mission and the menu page to come back to
// Groups 0 (Challenges) and 5 (Training, B20.9 trainrow 22/12, CHUA THU trong game) both come back to page 8; the Single Player row key kept in
// rowOfPage1 says which of the two page 8 lists (4 Challenges, 6 Training, 7 Post-War group 6 (B20.10 pwrow): hints_loading_menu.h kSinglePlayerKeys, last3_list.h SelectCampaign).
// The exe knew group 0 only; a group 5 mission went on to the campaign pages 4 / 5 below.
inline void __fastcall publishMissionSelection(void* self) {
    constexpr int32_t kGroupChallenges = 0, kGroupTraining = 5, kGroupPostWar = 6, kKeyChallenges = 4, kKeyTraining = 6, kKeyPostWar = 7;
    if (theGame()->session.role != 0) return;
    global<int32_t>(game::kSelectedCampaign) = missionTree()->kind;
    void* const selected = game::missionTreeScreenGetSelectedMission(missionTree());
    global<int32_t>(game::kSelectedMission) = game::missionTreeScreenMissionIndexOf(missionTree(), selected);
    global<int32_t>(game::kShownSession) = -1;
    if (missionTree()->kind == kGroupChallenges || missionTree()->kind == kGroupTraining || missionTree()->kind == kGroupPostWar) {
        global<int32_t>(game::kRowOfPage1) = missionTree()->kind == kGroupTraining ? kKeyTraining : missionTree()->kind == kGroupPostWar ? kKeyPostWar : kKeyChallenges;
        menuState() = 8;
        return;
    }
    void* const mission = selectedMission(self);
    if (game::missionTreeScreenIsGroupCompleted(missionTree(), mission)) {
        menuState() = 2;
        return;
    }
    const int32_t kind = missionTree()->kind;
    if (kind == 3 || kind == 4) menuState() = ofSecondSide(selectedMission(self)) ? 6 : 7;
    else menuState() = ofSecondSide(selectedMission(self)) ? 4 : 5;
}

// the red the debug frame is drawn with: a static local the game sets at its first use
inline const Colour* debugRed() {
    uint32_t& made = global<uint32_t>(game::kRedMade);
    Colour& red = global<Colour>(game::kRed);
    if ((made & 1) == 0) {
        made |= 1;
        red = {1.0f, 0.0f, 0.0f, 1.0f};
    }
    return &red;
}
inline void drawDebugLine(const Vec2& from, const Vec2& to) { game::guiRectDrawOutline(&from, &to, debugRed()); }

// draws a red frame around a widget (the table's name is wrong)
inline void __stdcall drawWidgetFrame(const GuiWidget* widget) {
    const GuiWidget* const parent = widget->parent;
    const float pivotX = widget->size[0] * widget->pivot[0], pivotY = widget->size[1] * widget->pivot[1];
    const Vec3* const local = localPosition(widget);
    Vec3 scratch;
    const Vec3* const origin = resolvedPosition(parent, &scratch);
    const float x = origin->x + local->x, y = local->y + origin->y;
    float left = x - pivotX, top = y - pivotY;
    const float startLeft = left, startTop = top;
    float right = widgetSize(widget)->x + startLeft;
    float bottom = widgetSize(widget)->y + startTop;
    vcall<void, 0x64>(widget, &left, &top, &right, &bottom);             // the widget may change its rectangle
    drawDebugLine({left, top}, {right, top});
    drawDebugLine({left, top}, {left, bottom});
    drawDebugLine({left, bottom}, {right, bottom});
    drawDebugLine({right, top}, {right, bottom});
}

}  // namespace gui::menu_parts
