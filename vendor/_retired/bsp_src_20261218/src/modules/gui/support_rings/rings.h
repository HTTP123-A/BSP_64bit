// rings.h - the two rings of the support manager: data and places that move up
#pragma once
#include "../gui_common.h"

namespace gui::support_rings {

// ---------------------------------------------------------------- the game's objects
struct ClassStock;

using UnitList = List<Ptr32<Unit>>;
using ClassList = List<Ptr32<VehicleClass>>;

// one entry of the catalogue the support sites give together
struct CatalogEntry { int32_t classId; uint32_t unknown04; int32_t value08; };
// a squadron or ship in the second ring
struct SlotEntry {
    Ptr32<VehicleClass> vehicleClass;
    uint32_t equipment;                  // -1 = none
    uint32_t value08;                    // +28C of the unit or +7C of the order
    uint8_t underWay;                    // +0C: 0 = only ordered
    uint8_t unknown0D[3];
    Ptr32<Unit> unit;
};
static_assert(sizeof(SlotEntry) == 0x14);


struct PictureMap {                      // std::map<int class, int picture of the icon>
    uint32_t proxy;
    Ptr32<void> end;
    uint32_t size;
};
struct PictureIterator { Ptr32<PictureMap> map; Ptr32<void> node; };

struct HudSupportManagerScreen {
    uint8_t unknown000[0x5C];
    int32_t mode;                        // +5C: 2 = the catalogue is shown
    uint8_t unknown060[0x11];
    uint8_t keepKnown;                   // +71: classes shown before stay in the ring when nothing is left of them
    uint8_t unknown072[0xA];
    Ptr32<GuiWidget> catalogGroups[4];   // +7C: the ring of the catalogue, four places
    Ptr32<GuiWidget> catalogIcons[4];    // +8C
    Ptr32<GuiWidget> catalogNumbers[4];  // +9C
    Ptr32<GuiWidget> slotGroups[4];      // +AC: the ring of the squadrons
    Ptr32<GuiWidget> slotIcons[4];       // +BC
    Ptr32<GuiWidget> catalogLights[4];   // +CC: highlight circles
    Ptr32<GuiWidget> slotLights[4];      // +DC
    uint8_t unknown0EC[4];
    Ptr32<GuiWidget> unavailableSign;    // +F0 (not proven)
    Ptr32<GuiWidget> equipmentSign;      // +F4 (not proven)
    Ptr32<GuiWidget> slotArrows[2];      // +F8
    Ptr32<GuiWidget> catalogArrows[2];   // +100
    Ptr32<GuiWidget> smallCircles1[4];   // +108
    Ptr32<GuiWidget> smallCircles2[4];   // +118
    uint8_t unknown128[0x10];
    Ptr32<GuiWidget> groupTemplate;      // +138
    Ptr32<GuiWidget> leavingGroup;       // +13C: turns out of the catalogue ring
    Ptr32<GuiWidget> leavingIcon;        // +140
    uint8_t unknown144[4];
    Ptr32<GuiWidget> leavingSlotGroup;   // +148
    Ptr32<GuiWidget> leavingSlotIcon;    // +14C
    uint8_t unknown150[4];
    uint8_t turnsBack;                   // +154
    uint8_t unknown155[3];
    Ptr32<GuiWidget> equipmentIcon;      // +158
    uint8_t unknown15C[0x4C];
    Ptr32<GuiWidget> frame;              // +1A8
    uint8_t unknown1AC[0x20];
    Ptr32<GuiWidget> classIcon;          // +1CC: owns one picture for every class
    uint8_t unknown1D0[0x1C];
    UnitList entries;                    // +1EC: units that offer support
    uint8_t unknown1F8[0xA8];
    Ptr32<VehicleClass> chosenHangarClass;   // +2A0
    float angle;                         // +2A4: of the first place
    float step;                          // +2A8: angle between two places
    uint8_t unknown2AC[4];
    uint8_t flag2B0;
    uint8_t unknown2B1[7];
    float catalogTurn;                   // +2B8: 1 .. 0 while the ring turns
    float slotTurn;                      // +2BC
    uint8_t catalogTurns, slotTurns;     // +2C0
    uint8_t unknown2C2[2];
    int32_t firstSlot;                   // +2C4: list index at the first place of the squadron ring
    int32_t turnsToGo;                   // +2C8
    uint8_t flag2CC;
    uint8_t unknown2CD[7];
    uint8_t slotIsGone;                  // +2D4
    uint8_t unknown2D5[3];
    int32_t gonePlace;                   // +2D8
    uint8_t closesGap;                   // +2DC
    uint8_t flag2DD;
    uint8_t unknown2DE[2];
    float gapTime;                       // +2E0
    ClassList hangarClasses;             // +2E4: classes of the chosen airfield or carrier
    ClassList knownHangarClasses;        // +2F0: those of the last time
    uint8_t unknown2FC[4];
    ListIterator<Ptr32<Unit>> entryCursor;   // +300
    uint8_t unknown308[0x1C];
    int32_t chosenPlace;                 // +324
    uint8_t unknown328[0xC];
    int32_t loadout;                     // +334
    uint8_t unknown338[0x14];
    uint32_t siteCount;                  // +34C
    uint8_t unknown350[0x20];
    List<CatalogEntry> catalog;          // +370
    ClassList catalogClasses;            // +37C
    ClassList knownCatalogClasses;       // +388
    List<int32_t> catalogValues;         // +394: value08 of the entries
    uint8_t unknown3A0[4];
    Ptr32<VehicleClass> chosenClass;     // +3A4
    uint8_t unknown3A8[4];
    UnitList units;                      // +3AC: the local player's ships and squadrons
    UnitList lastUnits;                  // +3B8: the same one call ago
    UnitList lostUnits;                  // +3C4
    uint8_t unknown3D0[5];
    uint8_t flag3D5;
    uint8_t unknown3D6[0xA];
    List<SlotEntry> slots;               // +3E0: what the second ring shows
    List<SlotEntry> lastSlots;           // +3EC
    int32_t orderCount;                  // +3F8
    uint8_t unknown3FC[0x30];
    PictureMap pictures;                 // +42C
    int32_t slotUnits[4];                // +438: ids of the units at the four places, 0 = none
};
static_assert(offsetof(HudSupportManagerScreen, mode) == 0x5C && offsetof(HudSupportManagerScreen, keepKnown) == 0x71 && offsetof(HudSupportManagerScreen, catalogGroups) == 0x7C);
static_assert(offsetof(HudSupportManagerScreen, slotGroups) == 0xAC && offsetof(HudSupportManagerScreen, slotLights) == 0xDC);
static_assert(offsetof(HudSupportManagerScreen, unavailableSign) == 0xF0);
static_assert(offsetof(HudSupportManagerScreen, smallCircles1) == 0x108 && offsetof(HudSupportManagerScreen, groupTemplate) == 0x138);
static_assert(offsetof(HudSupportManagerScreen, leavingSlotGroup) == 0x148);
static_assert(offsetof(HudSupportManagerScreen, turnsBack) == 0x154 && offsetof(HudSupportManagerScreen, equipmentIcon) == 0x158);
static_assert(offsetof(HudSupportManagerScreen, frame) == 0x1A8);
static_assert(offsetof(HudSupportManagerScreen, classIcon) == 0x1CC && offsetof(HudSupportManagerScreen, entries) == 0x1EC);
static_assert(offsetof(HudSupportManagerScreen, chosenHangarClass) == 0x2A0);
static_assert(offsetof(HudSupportManagerScreen, flag2B0) == 0x2B0 && offsetof(HudSupportManagerScreen, catalogTurn) == 0x2B8);
static_assert(offsetof(HudSupportManagerScreen, firstSlot) == 0x2C4);
static_assert(offsetof(HudSupportManagerScreen, flag2CC) == 0x2CC && offsetof(HudSupportManagerScreen, slotIsGone) == 0x2D4 && offsetof(HudSupportManagerScreen, gapTime) == 0x2E0);
static_assert(offsetof(HudSupportManagerScreen, knownHangarClasses) == 0x2F0 && offsetof(HudSupportManagerScreen, entryCursor) == 0x300);
static_assert(offsetof(HudSupportManagerScreen, chosenPlace) == 0x324);
static_assert(offsetof(HudSupportManagerScreen, loadout) == 0x334 && offsetof(HudSupportManagerScreen, siteCount) == 0x34C && offsetof(HudSupportManagerScreen, catalog) == 0x370);
static_assert(offsetof(HudSupportManagerScreen, catalogValues) == 0x394 && offsetof(HudSupportManagerScreen, chosenClass) == 0x3A4);
static_assert(offsetof(HudSupportManagerScreen, units) == 0x3AC);
static_assert(offsetof(HudSupportManagerScreen, flag3D5) == 0x3D5 && offsetof(HudSupportManagerScreen, slots) == 0x3E0 && offsetof(HudSupportManagerScreen, orderCount) == 0x3F8);
static_assert(offsetof(HudSupportManagerScreen, pictures) == 0x42C && offsetof(HudSupportManagerScreen, slotUnits) == 0x438);


// ---------------------------------------------------------------- game functions used more than once
inline void setGroupAlpha(const HudSupportManagerScreen* self, const GuiWidget* group, float alpha) { game::hudRadialIconSetLargeIconAlpha(self, group, alpha); }
inline GuiWidget* childNamed(const GuiWidget* widget, const char* name) { const TempString s(name); return findChild(widget, &s); }
inline void hideChild(const GuiWidget* widget, const char* name) { const TempString s(name); setVisible(findChild(widget, &s), 0); }

// the parts of std::list the game has inlined
template <class T> inline void clearList(List<T>* list) {
    ListNode<T>* node = list->head->next;
    list->head->next = list->head;
    list->head->prev = list->head;
    list->size = 0;
    while (node != list->head) {
        ListNode<T>* const next = node->next;
        freeMemory(node);
        node = next;
    }
}
// NODE makes a node between two others, GROW counts it
template <uint32_t NODE, uint32_t GROW, class T> inline void insertBefore(List<T>* list, ListNode<T>* next, const T* value) {
    ListNode<T>* const added = thiscall<ListNode<T>*, NODE>(list, next, next->prev, value);
    thiscall<void, GROW>(list, 1);
    next->prev = added;
    added->prev->next = added;
}
template <uint32_t NODE, uint32_t GROW, class T> inline void pushBack(List<T>* list, const T* value) { insertBefore<NODE,
    GROW>(list, static_cast<ListNode<T>*>(list->head), value); }
inline void addCatalogClass(ClassList* list, const Ptr32<VehicleClass>* c) { pushBack<game::kMakeClassNode, game::kClassListGrow>(list, c); }
inline void addUnit(UnitList* list, const Ptr32<Unit>* unit) { pushBack<game::kMakeUnitNode, game::kUnitListGrow>(list, unit); }
// list = from, through the library's assign(first, last); the fifth argument is an empty tag
template <uint32_t ASSIGN, class T> inline void assignList(List<T>* list, List<T>* from) { thiscall<void, ASSIGN>(list, from, from->head->next, from, from->head, 0); }
template <class T, class Found> inline bool anyInList(const List<T>* list, Found found) {
    for (const ListNode<T>* node = list->head->next; node != list->head; node = node->next)
        if (found(node->value)) return true;
    return false;
}

// ---------------------------------------------------------------- the rings: places that move up
// a place that has become free is filled with a new group of widgets
inline GuiWidget* newGroup(const HudSupportManagerScreen* self, Ptr32<GuiWidget>* place) {
    *place = game::guiWidgetCloneSubtree(self->groupTemplate, 0);
    setVisible(*place, 1);
    return *place;
}
inline float angleLess(const HudSupportManagerScreen* self, double steps) { return static_cast<float>(self->step * steps) - self->angle; }
inline float anglePlus(const HudSupportManagerScreen* self, double steps) { return static_cast<float>(self->step * steps) + self->angle; }

// the unit at a place of the second ring has gone: its group is deleted, the others move up, an empty group joins at the end
inline void removeSlot(HudSupportManagerScreen* self, int32_t place) {
    self->gonePlace = place;
    deleteWidget(self->slotGroups[place]);
    self->closesGap = 1;
    self->flag2DD = 1;
    self->gapTime = 1.0f;
    for (int32_t i = place; i < 3; ++i) {
        self->slotGroups[i] = self->slotGroups[i + 1];
        self->slotLights[i] = self->slotLights[i + 1];
        self->slotIcons[i] = self->slotIcons[i + 1];
    }
    if (self->mode == 0) {
        const int32_t count = static_cast<int32_t>(self->slots.size);
        if (count == 0) {
            self->mode = 1;
            self->firstSlot = 0;
            self->chosenPlace = 0;
        } else if (self->gonePlace == self->chosenPlace) {
            if (self->chosenPlace != 0) {
                --self->chosenPlace;
                self->firstSlot = self->firstSlot != 0 ? self->firstSlot - 1 : count - 1;
            } else {
                self->firstSlot = self->firstSlot != count - 1 ? self->firstSlot + 1 : 0;
            }
            setVisible(self->slotLights[self->chosenPlace], 1);
            setAlpha(self->slotLights[self->chosenPlace], 0.0f);
        } else {
            if (self->gonePlace < self->chosenPlace) --self->chosenPlace;
            self->firstSlot = self->firstSlot != 0 ? self->firstSlot - 1 : count - 1;
        }
    }
    newGroup(self, &self->slotGroups[3]);
    {
        const TempString name("icon_L_Icon");
        self->slotIcons[3] = findChild(self->slotGroups[3], &name);
    }
    setState(self->slotIcons[3], 3);
    hideChild(self->slotGroups[3], "circle_small_01_Group");
    hideChild(self->slotGroups[3], "circle_small_02_Group");
    {
        const TempString name("circle_HL_Icon");
        self->slotLights[3] = findChild(self->slotGroups[3], &name);
    }
    setVisible(self->slotLights[3], 0);
    setAngle(self->slotIcons[3], angleLess(self, 5.0));
    setAngle(self->slotGroups[3], anglePlus(self, 5.0));
    setGroupAlpha(self, self->slotGroups[3], 0.0f);
    setVisible(self->slotArrows[1], 0);
}

// looks for a place whose unit is no longer in the list of units and closes the gap; one in each call
inline void __fastcall pruneSlots(HudSupportManagerScreen* self, int /*edx*/) {
    if (self->siteCount == 0) return;
    int32_t kept[4] = {0, 0, 0, 0};
    int32_t keptCount = 0;
    bool removed = false;
    for (int32_t place = 0; place < 4; ++place) {
        if (!removed) {
            const int32_t unitId = self->slotUnits[place];
            self->slotIsGone = 0;
            if (unitId > 0) {
                self->slotIsGone = 1;
                if (anyInList(&self->units, [unitId](const Unit* unit) { return unit->id == unitId; })) self->slotIsGone = 0;
            }
            if (self->slotIsGone != 0) {
                if (self->closesGap != 0) continue;      // still closing the last one (the id is dropped all the same)
                removeSlot(self, place);
                removed = true;
                continue;
            }
        }
        kept[keptCount++] = self->slotUnits[place];
    }
    for (int32_t i = 0; i < 4; ++i) self->slotUnits[i] = kept[i];
}

// the widgets of a new group of the catalogue ring at its last (3) or first (0) place
inline void setUpCatalogGroup(HudSupportManagerScreen* self, int32_t place) {
    newGroup(self, &self->catalogGroups[place]);
    {
        const TempString name("icon_L_Icon");
        self->catalogIcons[place] = findChild(self->catalogGroups[place], &name);
    }
    setState(self->catalogIcons[place], 3);
    {
        const TempString name("circle_HL_Icon");
        self->catalogLights[place] = findChild(self->catalogGroups[place], &name);
    }
    setVisible(self->catalogLights[place], 0);
    setAngle(self->catalogIcons[place], place == 3 ? angleLess(self, 5.0) : -self->angle);
    {
        const TempString name("number_Text");
        self->catalogNumbers[place] = findChild(self->catalogIcons[place], &name);
    }
    setAngle(self->catalogGroups[place], place == 3 ? anglePlus(self, 5.0) : self->angle);
    {
        const TempString name("circle_small_01_Group");
        self->smallCircles1[place] = findChild(self->catalogGroups[place], &name);
    }
    {
        const TempString name("circle_small_02_Group");
        self->smallCircles2[place] = findChild(self->catalogGroups[place], &name);
    }
    setVisible(self->smallCircles1[place], 0);
    setVisible(self->smallCircles2[place], 0);
    setGroupAlpha(self, self->catalogGroups[place], 0.0f);
}

inline void moveCatalogPlace(HudSupportManagerScreen* self, int32_t to, int32_t from) {
    self->catalogGroups[to] = self->catalogGroups[from];
    self->catalogLights[to] = self->catalogLights[from];
    self->catalogIcons[to] = self->catalogIcons[from];
    self->smallCircles1[to] = self->smallCircles1[from];
    self->smallCircles2[to] = self->smallCircles2[from];
    self->catalogNumbers[to] = self->catalogNumbers[from];
}

// the catalogue ring starts to turn by one place, in the direction turnsBack says
inline void __fastcall beginCatalogTurn(HudSupportManagerScreen* self, int /*edx*/) {
    self->catalogTurns = 1;
    setVisible(self->catalogArrows[0], 1);
    setVisible(self->catalogArrows[1], 1);
    const int32_t leaving = self->turnsBack == 0 ? 0 : 3;
    self->leavingGroup = self->catalogGroups[leaving];
    self->leavingIcon = self->catalogIcons[leaving];
    if (leaving == 0) for (int32_t i = 0; i < 3; ++i) moveCatalogPlace(self, i, i + 1);
    else for (int32_t i = 3; i > 0; --i) moveCatalogPlace(self, i, i - 1);
    setUpCatalogGroup(self, 3 - leaving);
    self->catalogTurn = 1.0f;
}

}  // namespace gui::support_rings
