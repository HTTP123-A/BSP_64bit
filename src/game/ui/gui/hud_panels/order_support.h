// order_support.h - line of sight, the order screen and the support screen
#pragma once
#include "../gui_common.h"
#include "edge_counter.h"

namespace gui::hud_panels {

// ================================================================ can the unit be seen?
struct HitRecord {
    Ptr32<const void> unit;
    uint32_t unknown04;
    Vec3 point;                      // +08
    uint8_t unknown14[0x40];
    HitRecord() { game::hitRecordReset(this); }
    ~HitRecord() { game::hitRecordDestroy(this); }
};
static_assert(sizeof(HitRecord) == 0x54);

// something else than the unit stands between the camera and `to`, more than 8 m in front of it
inline bool isHidden(const Unit* unit, const Vec3& to, HitRecord* hit) {
    const Vec3* const from = &worldPosition(theGame()->viewer);
    void* const own = game::gameGetControlledVehicle<void*>();
    if (!game::spatialIndexQuerySegmentExcluding(from, &to, hit, own, 0x44) || hit->unit == unit) return false;
    const Vec3 gap = {hit->point.x - to.x, hit->point.y - to.y, hit->point.z - to.z};
    return !(64.0f > gap.y * gap.y + gap.x * gap.x + gap.z * gap.z);
}

// its middle, points up to 16 m above it, for ships half the height too
inline bool __stdcall unitInLineOfSight(const Unit* unit) {
    if (theGame()->viewer == nullptr) return false;
    HitRecord hit;
    const Vec3 middle = worldPosition(unit);
    if (!isHidden(unit, middle, &hit)) return true;
    bool seen = false;
    for (float height = 4.0f; 20.0f > height; height = static_cast<float>(height + 4.0)) {
        const Vec3& position = worldPosition(unit);
        const Vec3 to = {position.x + 0.0f, position.y + height, 0.0f + position.z};
        seen = !isHidden(unit, to, &hit);                                                  // only the last height counts
    }
    if (seen) return true;
    if (!isKind(unit, kShip)) return false;
    const float half = unit->vehicleClass->width * 0.5f;
    const Vec3& position = worldPosition(unit);
    const Vec3 to = {position.x + 0.0f, position.y + half, 0.0f + position.z};
    return !isHidden(unit, to, &hit);
}

// ================================================================ order and support screens
struct HudOrderScreen {
    uint8_t unknown00[0xC];
    Ptr32<GuiWidget> widgetC, widget10, widget14, widget18, widget1C;
    uint8_t unknown20[8];
    Ptr32<GuiWidget> widget28, widget2C, widget30, widget34;
    uint8_t unknown38[0xC];
    Ptr32<GuiWidget> pages[5];       // +44: the last one is shown first
    uint8_t unknown58[0x1C];
    float clock74;
    uint8_t flag78;
    uint8_t unknown79[3];
    float clock7C;
    uint8_t flag80;
    uint8_t unknown81[2];
    uint8_t permanent;               // +83: the order in force is the permanent one (guess)
    int32_t state;                   // +84
};
static_assert(offsetof(HudOrderScreen, widget34) == 0x34 && offsetof(HudOrderScreen, pages) == 0x44);
static_assert(offsetof(HudOrderScreen, clock74) == 0x74 && offsetof(HudOrderScreen, state) == 0x84);

inline void __fastcall enterOrderScreen(HudOrderScreen* self) {
    for (int32_t i = 0; i < 4; ++i) setVisible(self->pages[i], 0);
    setVisible(self->pages[4], 1);
    if (self->state != 0xEC) return;
    self->clock74 = 0.0f;
    self->flag78 = 1;
    self->clock7C = 0.0f;
    self->flag80 = 1;
    bool hintIsDue;
    {
        const CalledString name("ORDPERMANENT");
        CalledString active;
        hintIsDue = game::nativeStringNotEqualCaseInsensitive(game::awardTrackerCopyActiveHintName<const NativeString*>(awardTracker(),
            static_cast<NativeString*>(&active)), static_cast<const NativeString*>(&name));
        if (!hintIsDue) {
            CalledString again;
            hintIsDue = game::awardTrackerCopyActiveHintName<const NativeString*>(awardTracker(), static_cast<NativeString*>(&again))->length == 0;
        }
    }
    if (hintIsDue) {
        const CalledString name("ORDPERMANENT");
        triggerHint(awardTracker(), &name, 0);
    }
    const auto showPermanent = [self](const void* orders) {
        self->permanent = vcall<int32_t, 0x50>(orders) == 1;
        setVisible(self->widget10, self->permanent == 0);
        setVisible(self->widgetC, self->permanent);
    };
    if (isKind(controlledUnit(), kShip)) {
        const Unit* const ship = controlledUnit();
        showPermanent(ship->shipOrders);
        setVisible(self->widget18, 1);
        setVisible(self->widget14, 0);
        setVisible(groupOf(ship) != nullptr ? self->widget2C : self->widget28, 1);
        setVisible(self->widget1C, 1);
    } else if (isKind(controlledUnit(), kSquadron)) {
        showPermanent(controlledUnit()->squadronOrders);
        setVisible(self->widget18, 0);
        setVisible(self->widget14, 1);
        setVisible(self->widget1C, 1);
        setVisible(self->widget34, 1);
        setVisible(self->widget30, 0);
    }
}

struct SupportInfoScreen {           // part of HudSupportManagerScreen
    uint8_t unknown000[4];
    uint8_t active, visible;
    uint8_t unknown006[2];
    uint8_t flag8, flag9;
    uint8_t unknown00A[0x5C];
    uint8_t flag66;
    uint8_t unknown067[0x105];
    Ptr32<GuiWidget> panel;          // +16C
    uint8_t unknown170[0x10];
    Ptr32<GuiWidget> shadow, widget184, frame;      // +180
    uint8_t unknown18C[0x1C];
    Ptr32<GuiWidget> text;           // +1A8
    float fullWidth;                 // +1AC
};
static_assert(offsetof(SupportInfoScreen, flag66) == 0x66 && offsetof(SupportInfoScreen, panel) == 0x16C);
static_assert(offsetof(SupportInfoScreen, frame) == 0x188 && offsetof(SupportInfoScreen, text) == 0x1A8);

inline bool isPointsMode() { return gameMode() == 0 || gameMode() == 1 || gameMode() == 2 || gameMode() == 3; }      // command points are counted (guess)

// the bar with the support points
inline void __fastcall updateSupportInfo(SupportInfoScreen* self) {
    const auto hide = [self] {
        setVisible(self->panel, 0);
        setVisible(self->shadow, 0);
        setVisible(self->widget184, 0);
        setVisible(self->frame, 0);
    };
    if (self->flag9 != 0 || self->flag8 != 0 || !game::hudSupportManagerScreenHasAvailableEntries(self) || inGame()->managerPanel->active != 0) return hide();
    if (!isVisible(self->panel)) {
        if (isPointsMode() || gameMode() == 8 || self->flag66 != 0) {
            setVisible(self->panel, 1);
            setVisible(self->shadow, 0);
            setVisible(self->widget184, 0);
            setVisible(self->frame, 1);
        }
    } else {
        if (self->active != 0) return;
        if (!isPointsMode() && gameMode() != 8 && isVisible(self->panel) && self->flag66 == 0) return hide();
    }
    if (self->active != 0) return;
    float width;
    if (isPointsMode()) {
        {
            CalledString number;
            const float points = game::playerSupportPoints(ptr<void>(static_cast<uint32_t>(theGame()->localPlayer)));
            const NativeString* const pointsText = game::nativeStringFromInt<const NativeString*>(static_cast<NativeString*>(&number), static_cast<int32_t>(points));
            const CalledString label("ingame.sm_cp|.: ");
            CalledString whole;
            setText(self->text, game::nativeStringConcat<const NativeString*>(static_cast<const NativeString*>(&label), static_cast<NativeString*>(&whole), pointsText));
        }
        const float height = widgetSize(self->frame)->y;
        const void* const player = ptr<void>(static_cast<uint32_t>(theGame()->localPlayer));   // the number in the place of an object
        const float filled = game::playerSupportPoints(player) * self->fullWidth;
        width = filled / game::teamSupportPointsCap(player);
        const Vec2 size = {width, height};
        setSize(self->frame, &size);
    } else {
        {
            const CalledString label("ingame.sm_support");
            setText(self->text, static_cast<const NativeString*>(&label));
        }
        const Vec2 size = {self->fullWidth, widgetSize(self->frame)->y};
        setSize(self->frame, &size);
    }
    setVisible(self->frame, 1);
    const Vec2 nothing = {0.0f, widgetSize(self->frame)->y};
    setSize(self->shadow, &nothing);
}

}  // namespace gui::hud_panels
