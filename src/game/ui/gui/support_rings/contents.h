// contents.h - what the rings hold
#pragma once
#include "../gui_common.h"
#include "rings.h"
#include "own/ships/unit_state.h"
#include "own/ships/role_state.h"   // the spawn request of a unit lives in the owner of the role owner layer

namespace gui::support_rings {

// ---------------------------------------------------------------- what the rings hold
// every class shown for the first time gives the class icon one more picture; id() = the map's key, looked up anew after the picture is made
template <class Id> inline void addPicture(HudSupportManagerScreen* self, const VehicleClass* c, Id id) {
    const Colour whole = {0.0f, 0.0f, 1.0f, 1.0f};                       // texture rectangle
    const uint32_t state = game::guiIconAddState<uint32_t>(self->classIcon, c->picture, &whole);
    const int32_t* const key = id();
    *game::mapSubscript(&self->pictures, key) = state;                                                         // map[key]
}
inline bool hasPicture(HudSupportManagerScreen* self, const int32_t* id) {
    const void* const end = self->pictures.end;
    PictureIterator found;
    return game::intMapFind(&self->pictures, &found, id)->node != end;
}

// the classes all sites offer together
inline void listSiteClasses(HudSupportManagerScreen* self) {
    game::hudSupportManagerCollectCatalog(self);
    for (const ListNode<CatalogEntry>* node = self->catalog.head->next; node != self->catalog.head; node = node->next) {
        Ptr32<VehicleClass> c = game::vehicleClassGetOrCreate<VehicleClass*>(ptr<void>(static_cast<uint32_t>(node->value.classId)), 1);
        addCatalogClass(&self->catalogClasses, &c);
        const int32_t value = node->value.value08;
        pushBack<game::kMakeValueNode, game::kValueListGrow>(&self->catalogValues, &value);
        int32_t id = node->value.classId;
        if (hasPicture(self, &id)) continue;
        addPicture(self, c, [&id, node]() { id = node->value.classId; return &id; });
    }
}

inline Unit* unitAt(const ListIterator<Ptr32<Unit>>* cursor) { return *game::unitAtCursor<const Ptr32<Unit>*>(cursor); }   // the library's operator*

// a class is listed when some of it are left, or when it was listed the last time and the option keeps it
inline bool isListed(const HudSupportManagerScreen* self, const ClassList* known, const VehicleClass* c, uint32_t count) {
    const bool wasKnown = anyInList(known, [c](const VehicleClass* k) { return k == c; });
    return (self->keepKnown != 0 && wasKnown) || count != 0;
}

// kind 46h: ships in a vector
inline void listShipClasses(HudSupportManagerScreen* self) {
    StockVector* const stock = &unitAt(&self->entryCursor)->stock;
    if (game::stockRowCount(stock) == 0) return;
    const auto row = [stock](uint32_t i) { return game::stockRowAt(stock, i); };                             // operator[]
    row(0);
    for (uint32_t i = 0; i < stock->size(); ++i) {
        const StockRow* const r = row(i);
        if (!isListed(self, &self->knownCatalogClasses, r->vehicleClass, r->count)) continue;
        addCatalogClass(&self->catalogClasses, &r->vehicleClass);
        if (!hasPicture(self, &r->vehicleClass->id)) addPicture(self, r->vehicleClass, [r]() { return &r->vehicleClass->id; });
    }
    game::listAssign(&self->knownCatalogClasses, &self->catalogClasses);
}

// kinds 45h (airfield) and 9 (carrier): planes in a list
inline void listHangarClasses(HudSupportManagerScreen* self) {
    Unit* const base = unitAt(&self->entryCursor);
    if (base == nullptr) return;
    const Hangar* const hangar = hangarOf(base);
    for (const ListNode<HangarRow>* node = hangar->rows.head->next; node != hangar->rows.head; node = node->next) {
        if (!isListed(self, &self->knownHangarClasses, node->value.vehicleClass, node->value.count)) continue;
        const Ptr32<VehicleClass> c = node->value.vehicleClass;
        pushBack<game::kMakeHangarNode, game::kHangarListGrow>(&self->hangarClasses, &c);
        if (!hasPicture(self, &node->value.vehicleClass->id)) addPicture(self, node->value.vehicleClass, [node]() { return &node->value.vehicleClass->id; });
    }
    assignList<game::kAssignClassList>(&self->knownHangarClasses, &self->hangarClasses);
}

// fills the catalogue from all sites or from the chosen unit; 1 = there is something to choose
inline int32_t __fastcall buildEntries(HudSupportManagerScreen* self, int /*edx*/) {
    clearList(&self->hangarClasses);
    clearList(&self->catalogClasses);
    clearList(&self->catalogValues);
    if (self->siteCount != 0) {
        listSiteClasses(self);
    } else if (self->entries.size != 0) {
        const ListIterator<Ptr32<Unit>>* const cursor = &self->entryCursor;
        if (isKind(cursor->node->value, 0x45) || isKind(cursor->node->value, 9)) listHangarClasses(self);
        else if (isKind(unitAt(cursor), 0x46)) listShipClasses(self);
    }
    return self->catalogClasses.size != 0 || self->hangarClasses.size != 0 ? 1 : 0;
}

// a list on the stack: only its head is made by a call
struct LocalUnitList : UnitList {
    LocalUnitList() {
        head = game::makeUnitListHead<ListNode<Ptr32<Unit>>*>(this);
        size = 0;
    }
    ~LocalUnitList() {
        clearList(static_cast<UnitList*>(this));
        freeMemory(head);
    }
};

// an order for units that have not started yet
struct OrderedClass { Ptr32<VehicleClass> vehicleClass; NativeString name; Ptr32<void> properties; };
static_assert(sizeof(OrderedClass) == 0x10);
struct SupportOrder {
    uint32_t unknown00;
    Ptr32<OrderedClass> classes, classesEnd;   // +04: a vector
    uint8_t unknown0C[0x70];
    uint32_t value7C;
    int32_t slot;                        // +80
};
static_assert(offsetof(SupportOrder, value7C) == 0x7C && offsetof(SupportOrder, slot) == 0x80);
using OrderList = List<Ptr32<SupportOrder>>;
inline OrderList* orderList() { return global<Ptr32<OrderList>>(game::kOrderList); }
struct Property { uint8_t unknown00[0xC]; uint32_t value; };

inline void addSlotInFront(List<SlotEntry>* slots, const SlotEntry* entry) {
    insertBefore<game::kMakeSlotNode, game::kSlotListGrow>(slots, static_cast<ListNode<SlotEntry>*>(slots->head->next), entry);
}

// ships and squadrons of the local player
inline void listOwnUnits(HudSupportManagerScreen* self, UnitList* found) {
    uint16_t lastSquadron = 0;                                           // the planes of a squadron follow each other
    for (const EntityNode* node = theGame()->world->commandUnits; node != nullptr; node = node->next) {
        Ptr32<Unit> unit = node->unit;
        Unit* const u = unit;
        const int32_t localSlot = theGame()->localPlayer;
        if (game::unitLossCountingSlot(u) != localSlot || isKind(u, 9)) continue;
        if (isKind(u, 6) && u->gone == 0) {
            addUnit(found, &unit);
            SlotEntry entry;
            entry.vehicleClass = u->vehicleClass;
            entry.equipment = 0xFFFFFFFF;
            entry.value08 = static_cast<uint32_t>(::units::roleOf(u).spawnRequest);
            entry.underWay = 1;
            entry.unit = u;
            addSlotInFront(&self->slots, &entry);
        }
        if (isKind(u, 0xF) && u->gone == 0) {
            Unit* const squadron = u->squadron;
            const uint16_t id = squadron->id;
            if (id == lastSquadron) continue;
            unit = squadron;
            addUnit(found, &unit);
            SlotEntry entry;
            entry.vehicleClass = u->vehicleClass;
            entry.equipment = u->equipment;
            entry.value08 = static_cast<uint32_t>(::units::roleOf(squadron).spawnRequest);
            entry.underWay = 1;
            entry.unit = squadron;
            game::listPushFront(&self->slots, &entry);
            lastSquadron = id;
        }
    }
    for (ListNode<Ptr32<Unit>>* node = found->head; node != found->head->next;) {
        node = node->prev;
        addUnit(&self->units, &node->value);
    }
}

// orders of the local player that are still waiting; returns their number
inline int32_t listOrders(HudSupportManagerScreen* self) {
    int32_t count = 0;
    if (orderList()->size == 0) return 0;
    for (const ListNode<Ptr32<SupportOrder>>* node = orderList()->head->next; node != orderList()->head; node = node->next) {
        if (node->value->slot != theGame()->localPlayer) continue;
        const OrderedClass* const ordered = node->value->classes;
        if (ordered == nullptr || ordered == node->value->classesEnd) continue;                                    // memreview: SpawnNew{player = ..., groupMembers = {}}
        VehicleClass* const c = ordered->vehicleClass;
        TempString name;                                                 // the game copies the whole entry, also the name it does not need
        resizeString(&name, ordered->name.length, true);
        if (ordered->name.length != 0) std::memcpy(name.text, ordered->name.text, name.length);
        const void* const properties = ordered->properties;
        SlotEntry entry;
        entry.vehicleClass = c;
        const auto* const equipment = isClassKind(c, 0xF) ? game::scenePropertyBagFind(properties, "Equipment") : nullptr;
        entry.equipment = equipment != nullptr ? equipment->value : isClassKind(c, 0xF) ? 0 : 0xFFFFFFFF;   // memreview: a script's member may leave it out
        entry.value08 = node->value->value7C;
        entry.underWay = 0;
        entry.unit = nullptr;
        addSlotInFront(&self->slots, &entry);
        ++count;
    }
    return count;
}

// something new: the squadron ring turns back to the first entry
inline void turnToNewest(HudSupportManagerScreen* self) {
    self->flag3D5 = 1;
    self->turnsBack = 0;
    self->turnsToGo = self->chosenPlace > self->firstSlot ? static_cast<int32_t>(self->slots.size) - self->chosenPlace + self->firstSlot : self->firstSlot - self->chosenPlace + 1;
    const int32_t gameMode = game::gameGetEffectiveGameMode<int32_t>(theGame());
    if (self->turnsToGo != 0 && gameMode >= 4 && gameMode <= 7) self->turnsToGo = 0;
    self->chosenPlace = 0;
    self->firstSlot = 0;
}

inline void noteLosses(HudSupportManagerScreen* self) {
    if (self->lastUnits.size == 0 || self->units.size == 0 || self->lastUnits.size <= self->units.size) return;
    clearList(&self->lostUnits);
    for (const ListNode<Ptr32<Unit>>* node = self->lastUnits.head->next; node != self->lastUnits.head; node = node->next) {
        const Unit* const last = node->value;
        // The previous ring outlives a destroyed ship or disbanded squadron.
        // Only still-owned units (e.g. captured ships) can go into lostUnits.
        if (!::units::alive(last)) continue;
        if (!anyInList(&self->units, [last](const Unit* unit) { return unit->id == last->id; })) addUnit(&self->lostUnits, &node->value);
    }
}

// the squadron ring's entries anew; when some have joined the ring is turned back to them; notes the units that were lost
inline void __fastcall rebuildLists(HudSupportManagerScreen* self, int /*edx*/) {
    clearList(&self->slots);
    clearList(&self->units);
    LocalUnitList found;
    listOwnUnits(self, &found);
    const int32_t orderCount = listOrders(self);
    if ((self->flag2CC == 0 && self->orderCount < orderCount) || self->slots.size > self->lastSlots.size) turnToNewest(self);
    noteLosses(self);
    assignList<game::kAssignUnitList>(&self->lastUnits, &self->units);
    self->orderCount = orderCount;
    assignList<game::kAssignSlotList>(&self->lastSlots, &self->slots);
}

}  // namespace gui::support_rings
