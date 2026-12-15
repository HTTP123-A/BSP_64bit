// common.h - strings, widget classes, pools and delayed textures
#pragma once
#include "../gui_common.h"

namespace gui::widget_icon_text {

// ---- strings

// the game's empty wide text, used for strings without memory
inline const uint16_t* wideTextOf(const WideString& s) {
    const uint16_t* const text = s.text;
    return text != nullptr ? text : ptr<const uint16_t>(game::kEmptyWideText);
}
// gives a block back to the string pool; the arguments are taken before the pool is asked for, as the game does
inline void returnBlock(void* block, uint32_t bytes) {
    void* const pool = stringPool();
    game::sizedStoragePoolReturnBlock(pool, block, bytes, 1);
}
inline void freeString(const NativeString& s) {
    if (char* const text = s.text) returnBlock(text, s.length + 1);
}
inline void freeString(const WideString& s) {
    if (uint16_t* const text = s.text) returnBlock(text, s.length * 2 + 2);
}
// inlined copy constructor
inline void copyConstruct(NativeString* to, const NativeString* from) {
    to->length = 0;
    to->text = nullptr;
    if (to == from) return;
    resizeString(to, from->length, true);
    if (from->length != 0) std::memcpy(to->text, from->text, to->length);
}
inline void resizeString(WideString* s, uint32_t length) { game::wideStringResize(s, length, 1); }
// constructor from a text that lies in the game's own data (the address is an argument)
inline void constructFromGameText(NativeString* s, const char* from) { game::nativeStringAssign<void>(s, from); }

// ---- objects with a reference count
inline void releaseReference(Counted* object) {
    if (callImport<int32_t>(game::kImportInterlockedDecrement, &object->references) == 0) vcall<void, 0>(object);
}

// ---- a critical section with the depth counter the game keeps behind it

// ---- widgets
struct WidgetWithClip : GuiWidget {
    uint32_t unknownE4;
    float clipEnabled;               // +E8: shader parameter cClip, 1 = some parent clips this widget
};
static_assert(offsetof(WidgetWithClip, clipEnabled) == 0xE8 && sizeof(WidgetWithClip) == 0xEC);

struct ClippingWidget : WidgetWithClip {                                                                                // type 10h
    float clipCenter[2];             // +EC
    float clipBorder[4];             // +F4
};
static_assert(offsetof(ClippingWidget, clipBorder) == 0xF4);
inline constexpr int32_t CLIPPING_WIDGET_TYPE = 0x10;

struct UvRect { float u0, v0, u1, v1; };

struct GuiIconState {
    Ptr32<void> texture;
    NativeString textureName;        // +04
    UvRect resolvedUv;               // +0C: inside the atlas texture
    UvRect uv;                       // +1C: as asked for
    Vec2 pivot;                      // +2C
    Vec2 size;                       // +34
    uint8_t loading;                 // +3C (guess)
    uint8_t flag3D;
    uint8_t unknown3E[2];
};
static_assert(sizeof(GuiIconState) == 0x40 && offsetof(GuiIconState, uv) == 0x1C && offsetof(GuiIconState, pivot) == 0x2C && offsetof(GuiIconState, size) == 0x34);

struct GuiIcon : WidgetWithClip {
    uint16_t currentState;           // +EC: FFFF = none
    uint8_t unknownEE[2];
    Vector<GuiIconState> states;     // +F0
    uint8_t filterAllowed;           // +100 (name guessed)
    uint8_t loadsDelayed;            // +101: textures are requested and arrive later
    uint8_t unknown102[2];
    NativeString name104;            // +104: with a name here the filter is never changed (a shader or texture name; not proven)
    uint8_t flag10C;
    uint8_t unknown10D[3];
    uint32_t blendState;             // +110: second state (name guessed)
    float blendAmount;               // +114: 0 .. 1
    uint32_t value118[4];
    float nextStateDelay;            // +128: seconds until nextState is selected, 0 = nothing planned
    uint16_t nextState;              // +12C
    uint8_t unknown12E[2];
    float rotationSpeed;             // +130: per second
    uint8_t bilinearFilter;          // +134: filter in use
    uint8_t unknown135[3];
    uint32_t poolBlock;              // +138
};
static_assert(offsetof(GuiIcon, currentState) == 0xEC && offsetof(GuiIcon, states) == 0xF0 && offsetof(GuiIcon, filterAllowed) == 0x100 && offsetof(GuiIcon, name104) == 0x104);
static_assert(offsetof(GuiIcon, blendState) == 0x110 && offsetof(GuiIcon, nextStateDelay) == 0x128);
static_assert(offsetof(GuiIcon, rotationSpeed) == 0x130 && offsetof(GuiIcon, poolBlock) == 0x138);
static_assert(sizeof(GuiIcon) == 0x13C);

struct GuiButton : GuiWidget {
    uint8_t unknownE4[0x18];
    uint32_t poolBlock;              // +FC
};
static_assert(sizeof(GuiButton) == 0x100);

inline const Glyph* selectGlyph(const Font* font, uint32_t character) { return game::fontSelectGlyph<const Glyph*>(font, character); }

struct Subtitle {
    NativeString text;               // the name of a localised text
    float start, end;                // +08: seconds
    uint8_t always;                  // +10: shown even when subtitles are switched off
    uint8_t notInEnglish;            // +11: left out when the game runs in English
    uint8_t unknown12[2];
};
static_assert(sizeof(Subtitle) == 0x14 && offsetof(Subtitle, always) == 0x10);

struct MovieOverlay {                                                                                                   // a widget shown for a part of the movie
    NativeString name;
    float start, end;                // +08: seconds
    uint8_t unknown10[8];
    Ptr32<GuiWidget> widget;         // +18
    uint8_t unknown1C[8];
};
static_assert(sizeof(MovieOverlay) == 0x24 && offsetof(MovieOverlay, widget) == 0x18);

struct MovieSource {
    uint32_t vtable;
    uint32_t bink;                   // +04: handle of the Bink library
};

struct GuiMovie : WidgetWithClip {
    uint32_t valueEC;
    Ptr32<MovieSource> source;       // +F0
    uint32_t unknownF4;
    uint32_t valueF8;
    NativeString fileName;           // +FC (guess)
    uint8_t subtitlesRunning;        // +104
    uint8_t unknown105[3];
    Ptr32<GuiText> subtitleText;     // +108
    Vector<Subtitle> subtitles;      // +10C
    uint32_t nextSubtitle;           // +11C
    Vector<MovieOverlay> overlays;   // +120
};
static_assert(offsetof(GuiMovie, source) == 0xF0 && offsetof(GuiMovie, fileName) == 0xFC);
static_assert(offsetof(GuiMovie, subtitlesRunning) == 0x104 && offsetof(GuiMovie, subtitleText) == 0x108);
static_assert(offsetof(GuiMovie, subtitles) == 0x10C && offsetof(GuiMovie, nextSubtitle) == 0x11C && offsetof(GuiMovie, overlays) == 0x120);

// ---- pools: blocks of 64 widgets with the numbers of the free places behind them
template <class T> struct PoolBlock {
    uint8_t places[64 * sizeof(T)];
    uint16_t freePlaces[64];
    uint16_t freeCount;
    uint16_t unknownLast;
    T* widgetAt(uint32_t place) { return reinterpret_cast<T*>(places) + place; }
};
static_assert(sizeof(PoolBlock<GuiButton>) == 0x4084 && offsetof(PoolBlock<GuiButton>, freeCount) == 0x4080);
static_assert(offsetof(PoolBlock<GuiIcon>, freeCount) == 0x4F80 && offsetof(PoolBlock<GuiText>, freeCount) == 0x7E80);

struct PoolListElement {                                                                                                // all pools of the game are chained
    uint32_t vtable;
    Ptr32<PoolListElement> previous, next;
};
inline constexpr uint32_t NO_BLOCK = 0xFFFFFFFF;
template <class T> struct Pool : PoolListElement {
    CountedLock lock;                       // +0C
    Ptr32<Ptr32<PoolBlock<T>>> blocks;   // +28
    uint32_t blockCount, blockCapacity;
    uint32_t firstWithRoom;          // +34: NO_BLOCK = all are full

    void findRoom(uint32_t from) {
        firstWithRoom = NO_BLOCK;
        for (uint32_t i = from; i < blockCount; ++i) {
            if (blocks[i]->freeCount != 0) {
                firstWithRoom = i;
                return;
            }
        }
    }
};
static_assert(sizeof(Pool<GuiButton>) == 0x38 && offsetof(Pool<GuiButton>, blocks) == 0x28 && offsetof(Pool<GuiButton>, firstWithRoom) == 0x34);

// ---- textures of icons that are still being loaded
struct DelayedLoad {
    NativeString textureName;
    uint32_t owner;                  // +08: the waiting icon
};
static_assert(sizeof(DelayedLoad) == 12);
struct DelayedLoadArray {
    Ptr32<DelayedLoad> data;
    int32_t size, capacity;
};
struct DelayedLoads {
    uint32_t vtable;
    DelayedLoadArray entries;        // +04
};
static_assert(sizeof(DelayedLoads) == 0x10);
inline Ptr32<DelayedLoads>& delayedLoadsInstance() { return global<Ptr32<DelayedLoads>>(game::kDelayedLoadsInstance); }
inline void resizeDelayedLoads(DelayedLoadArray* entries, int32_t size) { game::guiNamedValueArrayResize(entries, size); }
inline DelayedLoads* getDelayedLoads() { return game::guiIconDelayedLoadsGetSingleton(); }

inline void destroyBase(GuiWidget* widget) { game::guiWidgetDestroyBase(widget); }
inline void copyConstructBase(GuiWidget* widget, const GuiWidget* from) { game::guiWidgetCopyConstruct(widget, from); }
inline void selectState(GuiIcon* icon, uint32_t state) { vcall<void, 0x80>(icon, state); }                              // rebuilds the drawing for a state
inline void applyFilter(GuiIcon* icon) { vcall<void, 0x8C>(icon); }
inline uint8_t prefersBilinear(const GuiIcon* icon) { return game::guiIconPrefersBilinearFilter(icon); }

}  // namespace gui::widget_icon_text
