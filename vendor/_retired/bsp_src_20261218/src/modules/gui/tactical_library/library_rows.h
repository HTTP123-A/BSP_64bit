// library_rows.h - rows of the list on the left
#pragma once
#include "../gui_common.h"
#include "screens.h"
#include "library_screen.h"

namespace gui::tactical_library {

// ---- rows of the list on the left
inline void finishRow(const TacticalLibraryScreen* self, GuiWidget* row, GuiWidget* text) {
    showWidget(text, 1);
    game::guiListboxInsertRow(self->listbox, row, 0, 0);
}
inline GuiWidget* cloneRow(const TacticalLibraryScreen* self) { return game::guiWidgetCloneSubtree(self->rowTemplate, 0); }
inline GuiWidget* rowText(const GuiWidget* row) {
    const TempString name("MenuItem_Text");
    return findChild(row, &name);
}
inline void setRowText(GuiWidget* text, const NativeString* label) { game::guiTextSetEllipsizedSource(text, label, -1.0f, 1); }
struct NumberText : NativeString {
    explicit NumberText(int32_t number) { game::nativeStringFromInt<void*>(this, number); }
    ~NumberText() { releaseString(*this); }
    NumberText(const NumberText&) = delete;
    NumberText& operator=(const NumberText&) = delete;
};

// a row with this title, named after its number
inline void addTitleRow(const TacticalLibraryScreen* self, const char* title, int32_t number) {
    char buffer[200];
    game::copyTextChecked(&buffer[0], 200, title);                              // strcpy_s
    GuiWidget* const row = cloneRow(self);
    GuiWidget* const text = rowText(row);
    const NumberText name(number);
    renameWidget(row, &name);
    row->flag77 = 0;
    {
        const TempString label(buffer);
        setRowText(text, &label);
    }
    finishRow(self, row, text);
}

// one row, the vehicle class that can be unlocked or "FE.unitlib_nounlock"
inline void __fastcall buildUnlocksList(TacticalLibraryScreen* self, int /*edx*/) {
    showWidget(self->listbox, 1);
    TempString label;
    const Vector<int32_t>& classes = self->unlockGroups.first[0].classes;
    if (self->unlockIndex < classes.size() && classes.first[self->unlockIndex] == self->unlockClass) {
        self->orderState[0] = static_cast<int32_t>(self->unlockIndex);
        const uint32_t index = self->unlockIndex;
        game::vehicleClassLuaGetNameOrNoUnlock(self, groupAt(&self->unlockGroups, 0)->classes.first[index], &label);
    } else {
        self->orderState[0] = 0;
        self->unlockClass = -1;
        self->unlockIndex = 0;
        resizeString(&label, 0x13, false);
        if (label.text != nullptr) std::memcpy(label.text, "FE.unitlib_nounlock", label.length);
    }
    GuiWidget* const row = cloneRow(self);
    GuiWidget* const text = rowText(row);
    const NumberText name(0);
    renameWidget(row, &name);
    row->flag77 = 0;
    setRowText(text, &label);
    finishRow(self, row, text);
    resetHighlight(self->listbox);
}

// one row, "FE.main_movies"
inline void __fastcall buildMovieList(TacticalLibraryScreen* self, int /*edx*/) {
    showWidget(self->listbox, 1);
    addTitleRow(self, global<Ptr32<const char>>(game::kFirstTitleRow), 0);
    resetHighlight(self->listbox);
}

inline void __fastcall buildPowerUpList(TacticalLibraryScreen* self, int /*edx*/) {
    showWidget(self->listbox, 1);
    for (int32_t i = 0; i < 3; ++i) addTitleRow(self, self->powerUpTitles[i].text, i);
    resetHighlight(self->listbox);
}

// the subjects the list does not leave out
inline void __fastcall buildAcademyList(TacticalLibraryScreen* self, int /*edx*/) {
    showWidget(self->listbox, 1);
    for (int32_t i = 0; i < 13; ++i)
        if (!game::tacticalLibraryScreenCountAcademyEntries(self, i)) addTitleRow(self, self->academyTitles[i].text, i);
    resetHighlight(self->listbox);
}

// ---- Lua objects
inline bool isTable(const LuaObject* object) { return game::luaObjectIsTable(object); }
inline const LuaObject* member(const LuaObject* table, LuaObject* out, const char* name) { return game::luaObjectGetByName<const LuaObject*>(table, out, name); }

// the Lua table NoseArt (entries 0 .. 999: Texture, IsJapan) becomes library entries
inline void __fastcall loadNoseArt(TacticalLibraryScreen* self, int /*edx*/) {
    LuaObject globals, noseArt, item, value;
    const LuaObject* const root = game::luaStateOwnerGetGlobals<const LuaObject*>(&theGame()->lua, &globals);
    member(root, &noseArt, "NoseArt");
    destructLua(&globals);
    game::luaObjectConstruct(&item);

    LibraryEntry entry;                                                             // the bytes +45 and +46 are never set, as in the game
    const NativeString nothing = {0, nullptr};
    entry.picture = nullptr;
    entry.secondPicture = nullptr;
    for (int i = 0; i < 4; ++i) entry.pictureArea[i] = entry.secondArea[i] = i < 2 ? 0.0f : 1.0f;
    entry.name = entry.text30 = entry.text38 = entry.text4C = entry.text54 = entry.text5C = entry.text64 = nothing;

    if (isTable(&noseArt)) {
        for (int32_t i = 0; i < 1000; ++i) {
            const LuaObject* const found = game::luaObjectGetByIndex<const LuaObject*>(&noseArt, &value, i);
            game::luaObjectAssign<void*>(&item, found);
            destructLua(&value);
            if (game::luaObjectIsNil(&item) || !isTable(&item)) continue;
            CalledString path("models/Textures/noseart/");
            {
                const CalledString file(game::luaObjectGetString(member(&item, &value, "Texture")));
                appendText(&path, file);
            }
            destructLua(&value);
            {
                const CalledString texture(textOf(&path));
                Vec2 size;
                void* const gui = game::guiManagerGetOrCreate<void*>();
                Counted* const picture = game::guiResolveTextureAndAtlasUV<Counted*>(gui, &texture, &entry.pictureArea[0], &size, 1.0f);
                dropReference(entry.picture);
                entry.picture = picture;
            }
            entry.side = game::luaObjectGetInteger(member(&item, &value, "IsJapan"));
            destructLua(&value);
            resizeString(&entry.text5C, 0, false);
            if (entry.text5C.text != nullptr) std::memcpy(entry.text5C.text, "", entry.text5C.length);
            entry.number = i;
            entry.flag44 = 1;
            game::noseArtPushBack(&self->noseArt, &entry);
        }
    }
    game::tacticalLibraryEntryDestruct(&entry);
    destructLua(&item);
    destructLua(&noseArt);
}

inline void __fastcall openOrderOfBattleView(TacticalLibraryScreen* self, int /*edx*/) {
    showWidget(self->widget4FC, 1);
    showWidget(self->widgetA8, 1);
    showWidget(self->widgetC4, 0);
    self->widgetC4->flag77 = 1;
    self->listbox->flag77 = 0;
    showWidget(self->listbox, 1);
    game::tacticalLibraryScreenRefreshEntryDetail(self);
    self->page = 5;
    self->value98 = 99;
    if (self->viewMode == 1) game::tacticalLibraryScreenToggleView(self);
    game::tacticalLibraryScreenShowOrderOfBattlePage(self);
    game::tacticalLibraryScreenBuildOrderOfBattleList(self);
    game::tacticalLibraryScreenResetVehicleClassOrder(self);
    game::loadingQueueStopAndWait(game::loadingQueueGetInstance());    // the loading queue stops
}

// from the flat picture back to the 3D model, else out of the screen
inline void __fastcall back(TacticalLibraryScreen* self, int /*edx*/) {
    if (theGame()->session.role != 0 && global<uint32_t>(game::kFrontEndManagers) != 0) {
        void* const menus = global<Ptr32<void>>(game::kOnlineMenu);
        if (menus != nullptr && !game::menuManagerHasScreen(menus, 0xB, 0)) return;
    }
    if (self->viewMode != 1) {
        game::tacticalLibraryScreenLeave(self);
        return;
    }
    game::tacticalLibraryScreenToggleView(self);
    if (self->page == 5) game::tacticalLibraryScreenShowOrderOfBattlePage(self);
    if (self->page == 6) game::tacticalLibraryScreenShowUnlocksPage(self);
    if (self->page != 2) return;
    const CalledString leave("globals.back"), scroll("globals.scroll_menu"), navigate("globals.navigate"), switchView("globals.3dview"), none("");
    rebuildCommandBar(KeyNone, &none, KeySwitchView, &switchView, KeyNavigate, &navigate, KeyScrollMenu, &scroll, KeyBack, &leave);
}

}  // namespace gui::tactical_library
