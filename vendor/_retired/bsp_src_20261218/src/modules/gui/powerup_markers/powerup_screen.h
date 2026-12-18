// powerup_screen.h - power-up manager screen
#pragma once
#include "../gui_common.h"
#include "score_rows.h"

namespace gui::powerup_markers {

// ------------------------------------------------------------------------------------------------ power-up manager screen
// std::map of the game's library: head node (left = first element), then the size
struct TreeNode { Ptr32<TreeNode> left, parent, right; };
using AnyTree = Tree<TreeNode>;
struct ListHolder { uint32_t unknown00, head, size; };
static_assert(sizeof(AnyTree) == 12 && sizeof(ListHolder) == 12);

struct SupportEntry { uint32_t unknown00, iconName; };     // iconName = key of the map from name to picture number

struct HudSupportManagerScreen {
    uint8_t unknown00[5];
    uint8_t active;                  // +05
    uint8_t unknown06[0x76];
    Ptr32<GuiWidget> half[4], value8C[4], unknown9C[4], section[4], icon[4], valueCC[4], highlight[4];      // +7C, 10h bytes each
    uint8_t unknownEC[0xC];
    Ptr32<GuiWidget> widgetF8, widgetFC;
};
static_assert(offsetof(HudSupportManagerScreen, half) == 0x7C && offsetof(HudSupportManagerScreen, section) == 0xAC && offsetof(HudSupportManagerScreen, highlight) == 0xDC);
static_assert(offsetof(HudSupportManagerScreen, widgetF8) == 0xF8);
inline HudSupportManagerScreen* supportScreen() { return static_cast<HudSupportManagerScreen*>(static_cast<void*>(inGame()->support)); }

struct HudPowerupManagerScreen {
    uint32_t vtable;
    uint8_t flag04;                  // +04: nonzero = the prompt is left alone
    uint8_t unknown05[3];
    uint32_t vtable08;
    uint8_t unknown0C[0x14];
    int32_t activeRow;               // +20: 1 = the second row has the selection
    Ptr32<GuiWidget> page;           // +24
    Ptr32<GuiWidget> half[4];        // +28: the ring of four, the same widgets as in the support screen
    Ptr32<GuiWidget> ownSection[4];  // +38: "circle_full_<n>_Section" of half n
    Ptr32<GuiWidget> value48[4];     // +48
    Ptr32<GuiWidget> section[4];     // +58
    Ptr32<GuiWidget> icon[4];        // +68
    Ptr32<GuiWidget> value78[4];     // +78
    Ptr32<GuiWidget> highlight[4];   // +88
    uint8_t unknown98[8];
    Ptr32<GuiWidget> widgetA0, widgetA4;
    uint8_t unknownA8[8];
    Ptr32<GuiWidget> prompt;         // +B0: a page: info page / key prompt
    uint32_t unknownB4;
    Ptr32<GuiWidget> widgetB8;
    uint8_t unknownBC[0x18];
    Ptr32<GuiWidget> widgetD4;
    uint8_t unknownD8[0xC];
    Ptr32<GuiWidget> widgetE4, widgetE8, widgetEC;
    uint32_t unknownF0;
    Vec3 promptPosition;             // +F4
    uint32_t value100, value104;
    uint8_t unknown108[8];
    uint32_t value110, unknown114;
    Vector<uint8_t> lists118[2];
    uint32_t value138;
    uint8_t unknown13C, flag13D, flag13E, flag13F;
    float value140;
    Vector<uint8_t> lists144[7];     // [4] = +184: SupportEntry* of the second row, [6] = +1A4: 4-byte numbers
    AnyTree tree1B4, tree1C0;
    AnyTree pictureOfName;              // +1CC
    AnyTree tree1D8;
    uint8_t secondFading;            // +1E4
    uint8_t secondRefreshed;         // +1E5
    uint8_t unknown1E6[2];
    float secondFade;                // +1E8: falls to 0; the pictures are exchanged below one half
    uint32_t secondFirst;            // +1EC
    int32_t secondSelected;          // +1F0
    uint32_t value1F4;
    uint8_t unknown1F8;
    uint8_t secondFilled;            // +1F9
    uint8_t unknown1FA[2];
    float value1FC;
    uint8_t paused200;
    uint8_t unknown201[0x27];
    uint32_t value228;
    uint8_t flag22C, unknown22D[3];
    float value230, shift234, unknown238;
    Vec3 hiddenPosition;             // +23C: widget E4 moved left by shift234
    uint8_t unknown248[0x10];
    ListHolder list258, list264;
};
using PowerupScreen = HudPowerupManagerScreen;
static_assert(offsetof(PowerupScreen, page) == 0x24 && offsetof(PowerupScreen, highlight) == 0x88);
static_assert(offsetof(PowerupScreen, widgetA0) == 0xA0 && offsetof(PowerupScreen, prompt) == 0xB0);
static_assert(offsetof(PowerupScreen, widgetB8) == 0xB8 && offsetof(PowerupScreen, widgetD4) == 0xD4);
static_assert(offsetof(PowerupScreen, widgetE4) == 0xE4 && offsetof(PowerupScreen, promptPosition) == 0xF4);
static_assert(offsetof(PowerupScreen, value110) == 0x110 && offsetof(PowerupScreen, lists118) == 0x118);
static_assert(offsetof(PowerupScreen, value138) == 0x138 && offsetof(PowerupScreen, value140) == 0x140);
static_assert(offsetof(PowerupScreen, lists144) == 0x144 && offsetof(PowerupScreen, tree1B4) == 0x1B4);
static_assert(offsetof(PowerupScreen, secondFading) == 0x1E4 && offsetof(PowerupScreen, secondFade) == 0x1E8);
static_assert(offsetof(PowerupScreen, secondFilled) == 0x1F9 && offsetof(PowerupScreen, paused200) == 0x200);
static_assert(offsetof(PowerupScreen, value228) == 0x228 && offsetof(PowerupScreen, shift234) == 0x234);
static_assert(offsetof(PowerupScreen, hiddenPosition) == 0x23C && offsetof(PowerupScreen, list258) == 0x258 && sizeof(PowerupScreen) == 0x270);

inline void __fastcall hideInfoPage(PowerupScreen* self, int /*edx*/) { setVisible(self->prompt, false); }

// shows the widget when the player has a usable item (wanted = true) or has none. The game reads the widget's vtable before it asks.
inline void showByUsableItem(const Ptr32<GuiWidget>& widget, bool wanted) {
    const uint32_t vtable = widget->vtable;
    const uint8_t usable = game::powerUpManagerLocalPlayerHasUsableItem(global<Ptr32<void>>(game::kPowerUpManager));
    const GuiWidget* const target = widget;
    icall<void>(*ptr<const uint32_t>(vtable + 0x34), target, static_cast<uint32_t>(wanted ? usable : usable == 0));
}

// which of the key prompts are shown, and where
inline void __fastcall refreshPromptWidgets(PowerupScreen* self, int /*edx*/) {
    if (self->flag04 != 0 || static_cast<const PageWidget*>(static_cast<GuiWidget*>(self->prompt))->parked != 0) return;
    if (supportScreen()->active != 0) {
        setVisible(self->prompt, false);
        return;
    }
    showByUsableItem(self->prompt, true);
    showByUsableItem(self->widgetD4, false);
    Vec3 scratch;
    const Vec3* const place = resolvedPosition(self->widgetE8, &scratch);
    setResolvedPosition(self->widgetE4, place);
    showByUsableItem(self->widgetE8, false);
    showByUsableItem(self->widgetEC, false);
    const bool entries = game::hudSupportManagerScreenHasAvailableEntries(supportScreen());
    Vec3 position = self->promptPosition;
    position.x -= entries ? 0.1f : 0.3f;
    setResolvedPosition(self->prompt, &position);
}

// hides the parts not used yet, notes the places, empties the second row
inline void __fastcall registerPowerupScreen(PowerupScreen* self, int /*edx*/) {
    game::frontEndScreenRegister(self);
    vcall<void, 0x14>(self);
    setVisible(self->widgetB8, false);
    {
        const TempString name("map_Group");
        setVisible(findChild(self->page, &name), false);
    }
    Vec3 place;
    resolvedPosition(self->widgetE4, &place);
    self->hiddenPosition = { place.x - self->shift234, place.y, place.z };
    Vec3 scratch;
    self->promptPosition = *resolvedPosition(self->prompt, &scratch);
    self->activeRow = 0;
    self->value228 = 0;
    Vector<uint8_t>* const numbers = &self->lists144[6];
    uint32_t position[2];            // the iterator EraseRange returns, not used
    uint8_t* const last = numbers->last;
    uint8_t* const first = numbers->first;
    game::checkedDwordVectorEraseRange(numbers, position, numbers, first, numbers, last);
    self->secondSelected = 0;
    self->secondFirst = 0;
    self->value1F4 = 0;
    self->secondFilled = 0;
    self->flag22C = 0;
    self->value1FC = 0.0f;
    self->secondFade = 0.0f;
    self->value230 = 0.0f;
}

// "circle_full_" + number + "_Section"
struct SectionName : TempString {
    explicit SectionName(int32_t number) {
        const TempString end("_Section");
        NativeString digits, beginning;
        const NativeString* const numberText = game::nativeStringFromInt<const NativeString*>(&digits, number);
        const NativeString* const left = game::nativeStringConstructPrefixedHeader<const NativeString*>(&beginning, "circle_full_", numberText);
        game::nativeStringConcat<void>(left, static_cast<NativeString*>(this), static_cast<const NativeString*>(&end));
        releaseString(beginning);
        releaseString(digits);
    }
};

// uses the support screen's ring of four; each half keeps its own section, dimmed
inline void __fastcall bindSupportWidgets(PowerupScreen* self, int /*edx*/) {
    for (int32_t i = 0; i < 4; ++i) {
        self->half[i] = supportScreen()->half[i];
        self->section[i] = supportScreen()->section[i];
        self->icon[i] = supportScreen()->icon[i];
        self->value48[i] = supportScreen()->value8C[i];
        self->value78[i] = supportScreen()->valueCC[i];
        self->highlight[i] = supportScreen()->highlight[i];
        for (int32_t k = 0; k < 4; ++k) {
            const SectionName name(k);
            GuiWidget* const part = findChild(self->half[i], &name);
            if (k == i) self->ownSection[i] = part;
            setVisible(part, false);
            if (k == i) setAlpha(self->ownSection[i], 0.5f);
            setVisible(findChild(self->section[i], &name), false);
        }
    }
    self->widgetA0 = supportScreen()->widgetF8;
    self->widgetA4 = supportScreen()->widgetFC;
}

// destructor of a map: erase(begin, end), then the head node; ERASE = erase of that map type
template <uint32_t ERASE> inline void destroyTree(AnyTree* tree) {
    uint32_t position[2];
    TreeNode* const head = tree->head;
    TreeNode* const begin = head->left;
    thiscall<void, ERASE>(tree, position, tree, begin, tree, head);
    libraryFree(tree->head);
    tree->head = nullptr;
    tree->size = 0;
}

inline void __fastcall destroyPowerupScreen(PowerupScreen* self, int /*edx*/) {
    self->vtable = game::kHudPowerupManagerScreenVtableCF4DEC;
    self->vtable08 = game::kHudPowerupManagerScreenVtable;
    removeAndDestroyPage(self->prompt);
    removeAndDestroyPage(self->page);
    game::awardIndexListDestroyActualStorage(&self->list264);
    game::clearMarkerList258(&self->list258);
    destroyTree<game::kFreeSmallTree>(&self->tree1D8);
    destroyTree<game::kFreePictureTree>(&self->pictureOfName);
    destroyTree<game::kFreeSmallTree>(&self->tree1C0);
    destroyTree<game::kFreePictureTree>(&self->tree1B4);
    for (int32_t i = 6; i >= 0; --i) freeVector(self->lists144[i]);
    for (int32_t i = 1; i >= 0; --i) freeVector(self->lists118[i]);
    game::frontEndScreenDestruct(self);
}

// pictures of the second row, from secondFirst on, round and round
inline void __fastcall refreshSecondRows(PowerupScreen* self, int /*edx*/) {
    if (self->secondFilled == 0) game::hudPowerupManagerScreenFillSecondRows(self);
    if (self->secondFading != 0 && self->secondRefreshed == 0) return;
    if (self->secondRefreshed != 0) self->secondRefreshed = 0;
    for (const Ptr32<GuiWidget>& icon : self->icon) setVisible(icon, false);
    const auto& entries = reinterpret_cast<const Vector<Ptr32<SupportEntry>>&>(self->lists144[4]);
    for (uint32_t i = 0; i < 4 && i < entries.size(); ++i) {
        setVisible(self->icon[i], true);
        const uint32_t index = (self->secondFirst + i) % entries.size();
        const uint32_t name = entries.first[index]->iconName;
        const uint32_t vtable = self->icon[i]->vtable;                                                   // read before the picture is looked up
        const uint16_t picture = *game::stringMapCISubscript(&self->pictureOfName, name);
        const GuiWidget* const icon = self->icon[i];
        icall<void>(*ptr<const uint32_t>(vtable + 0x88), icon, static_cast<uint32_t>(picture), 0, 1.0f); // setFrame
        if (self->activeRow == 1) setVisible(self->highlight[i], self->secondSelected == static_cast<int32_t>(i));
    }
}

// constructor of a map: new head node linked to itself; NIL = offset of its "this is the head" mark
template <uint32_t ALLOCATE, uint32_t NIL> inline void constructTree(AnyTree* tree) {
    TreeNode* const head = thiscall<TreeNode*, ALLOCATE>(tree);
    tree->head = head;
    reinterpret_cast<uint8_t*>(head)[NIL] = 1;
    tree->head->parent = tree->head;
    tree->head->left = tree->head;
    tree->head->right = tree->head;
    tree->size = 0;
}
template <uint32_t ALLOCATE> inline void constructListHolder(ListHolder* list) {
    list->head = thiscall<uint32_t, ALLOCATE>(list);
    list->size = 0;
}

inline PowerupScreen* __fastcall constructPowerupScreen(PowerupScreen* self, int /*edx*/) {
    game::frontEndScreenConstruct(self);
    self->vtable = game::kHudPowerupManagerScreenVtableCF4DEC;
    self->vtable08 = game::kHudPowerupManagerScreenVtable;
    for (Vector<uint8_t>& list : self->lists118) clearVector(list);
    self->value100 = 0;
    self->value104 = 0;
    self->value110 = 0;
    self->value138 = 0;
    self->flag13D = 0;
    self->flag13E = 0;
    self->flag13F = 0;
    self->value140 = 0.0f;
    for (Vector<uint8_t>& list : self->lists144) clearVector(list);
    constructTree<game::kMakePictureTreeHead, 0x19>(&self->tree1B4);
    constructTree<game::kMakeSmallTreeHead, 0x15>(&self->tree1C0);
    constructTree<game::kMakePictureTreeHead, 0x19>(&self->pictureOfName);
    constructTree<game::kMakeSmallTreeHead, 0x15>(&self->tree1D8);
    constructListHolder<game::kMakeMarkerListHead>(&self->list258);
    constructListHolder<game::kMakeRowListHead>(&self->list264);
    self->prompt = nullptr;
    self->page = nullptr;
    return self;
}

// the second row fades out, changes its pictures, fades in
inline void __fastcall tickSecondFade(PowerupScreen* self, int /*edx*/, float seconds) {
    if (self->secondFading == 0 || self->paused200 != 0) return;
    self->secondFade = self->secondFade - seconds;
    if (self->secondFade < 0.0f) self->secondFade = 0.0f;
    if (self->secondFade > 0.5f) {
        for (const Ptr32<GuiWidget>& part : self->section) {
            const float alpha = self->secondFade + self->secondFade - 1.0f;
            game::guiWidgetSetAlphaRecursive(part, alpha);
        }
    } else {
        self->secondSelected = 0;
        self->secondFirst = 0;
        self->value1F4 = 0;
        self->secondRefreshed = 1;
        game::hudPowerupManagerScreenRefreshSecondRows(self);
        for (const Ptr32<GuiWidget>& part : self->section) {
            const float alpha = 1.0f - (self->secondFade + self->secondFade);
            game::guiWidgetSetAlphaRecursive(part, alpha);
        }
    }
    if (self->secondFade == 0.0f) self->secondFading = 0;
}

}  // namespace gui::powerup_markers
