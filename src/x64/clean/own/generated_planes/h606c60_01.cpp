// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h606c60_calls.h"

namespace game::h606c60 {
namespace {
GuiWidget* loadPage(u32 text) {
    String name{};
    name.construct(pointer<char>(text));
    auto* page = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(), &name, 1, 0);
    name.destroy();
    return page;
}

GuiWidget* findChild(const GuiWidget* widget, u32 text) {
    String name{};
    name.construct(pointer<char>(text));
    auto* child = exe::GuiWidget_FindChildByName(widget, &name, 1);
    name.destroy();
    return child;
}
GuiWidget* findChild(const Ref<GuiWidget>& widget, u32 text) { return findChild(widget.get(), text); }

void setText(String& name, u32 text, s32 length) {
    exe::NativeString_Resize(&name, length, 0);
    if (name.characters.get()) std::memcpy(name.characters.get(), pointer<char>(text), name.length);
}

enum Weapon { Guns, Rocket, Bomb, Torpedo, Paratroops, DepthCharge };
enum Cross { Normal, F, H, HF, L };

// a cross exists only for the weapons it was drawn for
bool nameCross(String& name, s32 weapon, s32 cross) {
    switch (cross) {
    case Normal:
        setText(name, kText_cross__Icon, 11);
        return true;
    case F:
        if (weapon == Bomb || weapon == Paratroops) return false;
        exe::NativeString_AssignCString(&name, kText_cross_F_Icon);
        return true;
    case H:
        if (weapon == Paratroops) return false;
        setText(name, kText_cross_H_Icon, 12);
        return true;
    case HF:
        if (weapon == Torpedo || weapon == DepthCharge || weapon == Paratroops) return false;
        exe::NativeString_AssignCString(&name, kText_cross_HF_Icon);
        return true;
    case L:
        if (weapon == Bomb || weapon == DepthCharge || weapon == Paratroops) return false;
        exe::NativeString_AssignCString(&name, kText_cross_L_Icon);
        return true;
    }
    return false;
}

void loadCrosses(HudPlaneScreen* self) {
    constexpr u32 groups[] = {kText_plane_AA_Group, kText_plane_rocket_Group, kText_plane_bomb_Group, kText_plane_torpedo_Group, kText_plane_parat_Group, kText_plane_DC_Group};
    for (s32 weapon = 0; weapon < 6; ++weapon) {
        String groupName{};
        exe::NativeString_AssignCString(&groupName, groups[weapon]);
        auto* group = exe::GuiWidget_FindChildByName(self->crossPage, &groupName, 1);
        auto& crosses = self->crosses[weapon];
        for (s32 cross = 0; cross < 5; ++cross) {
            crosses[cross].address = 0;
            String name{};
            if (!nameCross(name, weapon, cross)) continue;
            crosses[cross].address = addressOf(exe::GuiWidget_FindChildByName(group, &name, 1));
            name.destroy();
        }
        if (crosses[F].get()) {                                            // the second one sits in the middle of the first
            auto* inner = findChild(crosses[F], kText_cross_F2_Icon);
            const float* size = exe::GuiWidget_GetSize(crosses[F]);
            const Vec3 middle{float(size[0] * 0.5), float(size[1] * 0.5), 0.0f};
            exe::GuiWidget_SetLocalPositionAndBounds(inner, &middle);
        }
        groupName.destroy();
    }
}

// 606C60
void HudPlaneScreen_LoadLayout(HudPlaneScreen* self) {
    self->crossPage.address = addressOf(loadPage(kText_GUI_cross_all));
    if (self->crossPage.get()) {
        String name{};
        exe::NativeString_Assign(&name, kText_cross_tilt_Icon);
        self->crossTilt.address = addressOf(exe::GuiWidget_FindChildByName(self->crossPage, &name, 1));
        name.destroy();
        loadCrosses(self);
        self->payloadTemplate.address = addressOf(findChild(self->crossPage, kText_payload_template_Icon));
        callVirtual(self->payloadTemplate.get(), 13 /* SetVisible */, {0});
        self->payloadSection.address = addressOf(findChild(self->crossPage, kText_payload_template_Section));
        callVirtual(self->payloadSection.get(), 13 /* SetVisible */, {0});
    }

    self->effectsPage.address = addressOf(loadPage(kText_GUI_plane_effects));
    self->attackRunText.address = addressOf(findChild(self->effectsPage, kText_AttackRun_Text));
    self->repairZoneText.address = addressOf(findChild(self->effectsPage, kText_RepairZone_Text));
    if (auto* top = findChild(self->effectsPage, kText_VillanasFelso_Icon)) {          // the flash at the edges of the screen
        auto* bottom = findChild(self->effectsPage, kText_VillanasAlso_Icon);
        auto* left = findChild(self->effectsPage, kText_VillanasBal_Icon);
        auto* right = findChild(self->effectsPage, kText_VillanasJobb_Icon);
        exe::HudWidgetQuadFade_Bind(&self->flash, top, bottom, left, right);
    }

    self->planePage.address = addressOf(loadPage(kText_GUI_plane));
    self->stickIcon.address = addressOf(findChild(self->planePage, kText_plane_stick_Icon));
    self->turbo.address = addressOf(findChild(self->planePage, kText_turbo_Group));
    self->turboArrow.address = addressOf(findChild(self->turbo, kText_plane_turbo_arrow_Icon));
    self->turboWarning.address = addressOf(findChild(self->turbo, kText_plane_turbo_warning_Icon));
    self->arrowBlue.address = addressOf(findChild(self->planePage, kText_plane_arrow_blue_Icon));
    self->arrowRed.address = addressOf(findChild(self->planePage, kText_plane_arrow_red_Icon));
    self->warningIcon.address = addressOf(findChild(self->planePage, kText_plane_warning_Icon));
    self->speedDigit1.address = addressOf(findChild(self->planePage, kText_ship_speed_num1_Icon));
    self->speedDigit2.address = addressOf(findChild(self->planePage, kText_ship_speed_num2_Icon));
    self->speedDigit3.address = addressOf(findChild(self->planePage, kText_ship_speed_num3_Icon));
    self->horizon.address = addressOf(findChild(self->planePage, kText_muhorizont_Model));
    self->payload.address = addressOf(findChild(self->planePage, kText_plane_payload_Group));
    self->payloadIcon1.address = addressOf(findChild(self->payload, kText_ship_payload_1_Icon));
    self->payloadIcon2.address = addressOf(findChild(self->payload, kText_ship_payload_2_Icon));
    self->payloadTypeIcon.address = addressOf(findChild(self->payload, kText_payload_type_Icon));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::HudPlaneScreen_LoadLayout), "auto_planes", "HudPlaneScreen_LoadLayout", GAME_MEMBER(HudPlaneScreen_LoadLayout)},
};
const bool installed = install(rows);
}  // namespace
}
