// support_manager.h - sites of the support manager, small screens
#pragma once
#include "../gui_common.h"
#include "markers.h"

namespace gui::markers_support {

// ---------------------------------------------------------------- support manager
// std::list of the library: node = next, previous, value
struct SiteUnitNode {
    Ptr32<SiteUnitNode> next, previous;
    Ptr32<Entity> unit;
};
struct SiteNode {
    Ptr32<SiteNode> next, previous;
    uint32_t unknown08, unknown0C;
    Ptr32<SiteUnitNode> units;   // +10: head of the list of this site's units
    uint32_t unitCount;
    Ptr32<GuiWidget> icon;       // +18
};
static_assert(offsetof(SiteNode, units) == 0x10 && offsetof(SiteNode, icon) == 0x18);
struct SiteList {
    uint32_t unknown00;
    Ptr32<SiteNode> head;
    uint32_t size;
};
struct SiteCursor {              // an iterator of the library
    Ptr32<SiteList> list;
    Ptr32<SiteNode> node;
};
struct HudSupportManagerScreen {
    uint8_t unknown000[0x1EC];
    SiteList entries;            // +1EC (another element type; only next is used here)
    uint8_t unknown1F8[0xD8];
    float cursorDepth;           // +2D0: z of the selected icon; SupportSites_RebuildAndFilter gets its address
    uint8_t unknown2D4[0x2C];
    SiteCursor entryCursor;      // +300
    uint32_t cursorIndex;        // +308: the same index in both lists
    uint8_t unknown30C[0x2C];
    uint8_t allSites[0xC];       // +338
    SiteList sites;              // +344
    SiteCursor siteCursor;       // +350
    uint8_t unknown358[0x121];
    uint8_t hasEntries;          // +479
    uint8_t unknown47A[2];
    int32_t siteRevision;        // +47C
};
static_assert(offsetof(HudSupportManagerScreen, entries) == 0x1EC && offsetof(HudSupportManagerScreen, cursorDepth) == 0x2D0);
static_assert(offsetof(HudSupportManagerScreen, entryCursor) == 0x300);
static_assert(offsetof(HudSupportManagerScreen, cursorIndex) == 0x308 && offsetof(HudSupportManagerScreen, allSites) == 0x338 && offsetof(HudSupportManagerScreen, sites) == 0x344);
static_assert(offsetof(HudSupportManagerScreen, siteCursor) == 0x350 && offsetof(HudSupportManagerScreen, hasEntries) == 0x479);
static_assert(offsetof(HudSupportManagerScreen, siteRevision) == 0x47C);

inline void cursorToFirst(SiteCursor& cursor, SiteList& list) {
    Ptr32<SiteNode> const firstNode = list.head->next;
    cursor.list = &list;
    cursor.node = firstNode;
}
inline void advanceCursor(const HudSupportManagerScreen* self, SiteCursor& cursor) {
    for (int32_t i = 0; i < static_cast<int32_t>(self->cursorIndex); ++i) cursor.node = cursor.node->next;
}

// wraps the index, moves both iterators to it, shows all site icons and lifts the selected one
inline void __fastcall syncCursorIterators(HudSupportManagerScreen* self) {
    if (self->entries.size != 0) {
        self->cursorIndex = self->cursorIndex % self->entries.size;
        cursorToFirst(self->entryCursor, self->entries);
        advanceCursor(self, self->entryCursor);
    } else self->entryCursor = {&self->entries, self->entries.head};         // memreview: no longer on a freed node
    if (self->sites.size == 0) { self->siteCursor = {&self->sites, self->sites.head}; return; }
    self->cursorIndex = self->cursorIndex % self->sites.size;
    cursorToFirst(self->siteCursor, self->sites);
    for (const SiteNode* site = self->sites.head->next; site != self->sites.head; site = site->next) setVisible(site->icon, 1);
    advanceCursor(self, self->siteCursor);

    const auto selectedIcon = [self]() -> const GuiWidget* { return self->siteCursor.node->icon; };
    vcall<void, 0x88>(selectedIcon(), 0, 0, 1.0f);
    Vec3 resolved;
    resolvedPosition(selectedIcon(), &resolved);
    const Vec3 lifted = {resolved.x, resolved.y, self->cursorDepth};
    game::guiWidgetSetResolvedPosition(selectedIcon(), &lifted);
}

// the list of sites again, every icon at the map position of the site's first unit
inline void __fastcall refreshSiteIcons(HudSupportManagerScreen* self) {
    const auto side = ptr<void>(static_cast<uint32_t>(localSide()));
    game::supportSitesRebuildAndFilter(side, self->allSites, &self->sites, theGame()->localPlayer, &self->cursorDepth);
    for (const SiteNode* site = self->sites.head->next; site != self->sites.head; site = site->next) {
        Entity* const unit = site->units->next->unit;
        if (unit->poseIsFresh == 0) {
            if (unit->parent != nullptr) game::entityPoseRefreshWorld(unit->parent);
            const Matrix4* world = &unit->localPose;
            Matrix4 product;
            if (unit->parent != nullptr) world = game::matrixMultiply4x4<const Matrix4*>(world, &product, &unit->parent->worldAxes[0]);
            game::matrixCopy4x4X87(&unit->worldAxes[0], world);
            unit->poseIsFresh = 1;
            unit->flag10C = 0;
        }
        Vec2 onMap;
        game::hudSupportManagerScreenWorldToMap(self, &onMap, unit->worldPosition);
        setLocalXY(site->icon, onMap.x, onMap.y);
    }
}

// in game mode 8 only with sites or entries; looked at again when the game's revision changes
inline bool __fastcall hasAvailableEntries(HudSupportManagerScreen* self) {
    if (game::gameGetEffectiveGameMode<int32_t>(theGame()) != 8) return true;
    if (self->siteRevision != theGame()->siteRevision) {
        self->siteRevision = theGame()->siteRevision;
        game::hudSupportManagerScreenRefreshSiteIcons(self);
        if (self->sites.size == 0) game::hudSupportManagerScreenRebuildUnitMarkers(self);
        game::hudSupportManagerSyncCursorIterators(self);
        self->hasEntries = self->sites.size != 0 || self->entries.size != 0;
    }
    return self->hasEntries;
}

// ---------------------------------------------------------------- small screens
struct HudSpectatorScreen : Screen {
    Ptr32<GuiWidget> root;       // +08
    Ptr32<GuiWidget> scoreText, spectatorText;
};
static_assert(offsetof(HudSpectatorScreen, root) == 8 && offsetof(HudSpectatorScreen, spectatorText) == 0x10);

// finds its two texts and hides the second one
inline void __fastcall enterSpectatorScreen(HudSpectatorScreen* self) {
    {
        const TempString name("Score_Text");
        self->scoreText = findChild(self->root, &name);
    }
    {
        const TempString name("Spectator_Text");
        self->spectatorText = findChild(self->root, &name);
    }
    setVisible(self->spectatorText, 0);
}

inline void __fastcall closeTacticalSheet(Screen* self) {
    self->active = 0;
    if (theGame()->session.role != 0) {
        game::multiMenuPopRequestInterface(ptr<void>(global<uint32_t>(game::kOnlineMenu)));
    } else {
        Screen* const next = inGame()->screenD8;
        next->active = 1;
        next->shown = 1;
        game::frontEndScreenCommitVisibility(next);
        vcall<void, 0x18>(next);
    }
    game::inputManagerUpdate(inputManager(), 0.0f);
}

struct HudCaptainPage : Screen {
    uint8_t unknown08[0x14];
    uint8_t listener[0x14];      // +1C
    Ptr32<Unit> unit;            // +30: the unit the page watches
};
static_assert(offsetof(HudCaptainPage, listener) == 0x1C && offsetof(HudCaptainPage, unit) == 0x30);

// the player holds role 0 of the controlled unit as long as the page is active
inline void __fastcall updateCaptainRole(HudCaptainPage* self, int /*edx*/, float /*dt*/) {
    Unit* const controlled = controlledUnit();
    const bool active = self->active != 0;
    if (controlled == nullptr || !isKind(controlled, 2)) {
        if (self->unit == nullptr) return;
        sendRoleTransfer(self->unit, 1, 0);
        if (self->unit == nullptr) return;
        unregisterObserver(self->unit, self->listener);
        self->unit = nullptr;
        return;
    }
    if (self->unit != controlled && self->unit != nullptr && isLocalRole(self->unit, 0)) sendRoleTransfer(self->unit, 1, 0);
    if (self->unit != controlled) {
        if (self->unit != nullptr) unregisterObserver(self->unit, self->listener);
        self->unit = controlled;
        registerObserver(controlled, self->listener);
    }
    const int32_t slot = theGame()->localPlayer;
    if (slot < 0 || slot > 7) return;
    const bool isCaptain = isLocalRole(self->unit, 0);
    if (active && !isCaptain) {
        const Unit* const unit = self->unit;
        if (game::unitIsRoleOpenToSlot(unit, 0, theGame()->localPlayer)) sendRoleTransfer(unit, 1, 1);
    } else if (!active && isCaptain) {
        sendRoleTransfer(self->unit, 1, 0);
    }
}

struct HudCursorScreen : Screen {
    uint32_t page;               // +08
};

// loads the page "CursorGui"
inline void __fastcall registerCursorScreen(HudCursorScreen* self) {
    game::frontEndScreenRegister(self);
    const TempString name("CursorGui");
    self->page = game::guiManagerLoadPage<uint32_t>(game::guiManagerGetOrCreate<void*>(), &name, 1, 0);
}

struct HudFollowScreen : Screen {
    Ptr32<Unit> unit;            // +08: the unit to follow
};

// the unit to follow = the one under the pointer, else the target of the controlled unit
inline void __fastcall updateFollowScreen(HudFollowScreen* self, int /*edx*/, float /*dt*/) {
    self->unit = nullptr;
    if (inGame()->unitPick->shown == 0) return;
    Unit* target = nullptr;
    if (controlledUnit() != nullptr) {
        target = game::controlledTarget<Unit*>(controlledUnit());
        if (target != nullptr && !isKind(target, 2)) target = nullptr;
    }
    Unit* const picked = inGame()->unitPick->pickedUnit;
    const bool takePicked = picked != nullptr && isActive(picked) && picked != controlledUnit();
    self->unit = takePicked ? picked : target;
    if (controlledUnit() == self->unit) self->unit = nullptr;
    if (self->unit == nullptr) return;
    if (!isActive(self->unit)) {
        self->unit = nullptr;
    } else if (isKind(self->unit, 0x18)) {
        const Unit* const leader = static_cast<const Unit*>(static_cast<const Entity*>(self->unit))->leader();
        if (leader == nullptr || !game::unitInstanceIsAliveAndVisible(leader)) self->unit = nullptr;
    }
}

}  // namespace gui::markers_support
