// menu.h - what all menu and HUD files share: widgets, screens, the few functions and variables of the game everybody needs.
// Field names of Widget are those of modules/gui/gui_types.h (gui_cpp); "?" = a guess from the use.
#pragma once
#include "../shared/owners.h"
#include "../shared/containers.h"
#include "addresses.h"

// unused or unknown bytes between two offsets of a struct: GAP(08, 14)
#define GAP(FROM, TO) u8 gap##FROM[0x##TO - 0x##FROM]
#define AT_OFFSET(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)
// one row of the table of replaced functions: MENU_ROW(address, function). kModule = name of the switch
#define MENU_ROW(ADDRESS, ...) {ADDRESS, kModule, #__VA_ARGS__, game::entryOf<x32::CC_THISCALL, &__VA_ARGS__>()}
#define MENU_ROW2(ADDRESS, ...) {ADDRESS, kModule, #__VA_ARGS__, game::entryOf<x32::CC_FASTCALL, &__VA_ARGS__>()}                   // second argument in edx
#define MENU_CDECL(ADDRESS, ...) {ADDRESS, kModule, #__VA_ARGS__, game::entryOf<x32::CC_CDECL, &__VA_ARGS__>()}
#define MENU_STDCALL(ADDRESS, ...) {ADDRESS, kModule, #__VA_ARGS__, game::entryOf<x32::CC_STDCALL, &__VA_ARGS__>()}

namespace menu { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace menu {
using namespace game;
struct Vec2 { float x, y; };
struct Colour { float r, g, b, a; };

// text for a function of the game: literals of the 64-bit program may lie above 4 GB, the stack does not
struct Text {
    char characters[120];
    Text(const char* from) { std::strncpy(characters, from, sizeof characters - 1); characters[sizeof characters - 1] = 0; }
    operator Word() const { return characters; }
};
template <class T> T* object(u32 address) { return global<Ref<T>>(address).get(); }                // what a pointer of the game points to
template <class T> T& field(void* of, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(of) + offset); }                 // only where a struct is not worth it
template <class T> const T& field(const void* of, u32 offset) { return *reinterpret_cast<const T*>(static_cast<const u8*>(of) + offset); }

// ---- widgets: every visible part of a menu
struct SceneNode;
struct Widget {
    u32 table, users;
    float layoutX;                                                        // x before the wide-screen shift
    Vec3 position;                                                        // to the corner of the parent; z = depth
    Vec2 pivot, size, scale, hitOffset;
    float hitClip[4];                                                     // limits of the pointer test, 0 = none
    float rotation;
    Ref<SceneNode> node;
    Colour colour;
    s32 kind;                                                             // WidgetKind
    List<Ref<Widget>> children;
    Ref<Widget> parent;
    u8 flag74, visible75, isToBeDeleted, isDisabled;
    u8 takesInput, doubleClickMode, gap7A[2];
    float pressTime, clock;
    u8 unknown84, isActive, gap86[2];
    Array<Ref<void>> timedEntries;                                        // fades and moves that run on the widget
    float unknown94;                                                      // ?
    GAP(98, A4);
    Vec3 unknownA4;                                                       // ?
    float unknownB0[5], unknownC4;                                        // ? 1 and 0 in a new widget
    GAP(C8, D4);
    u8 hovered, gapD5[3];
    u32 userData;                                                         // rows of a list: what the row stands for
    Ref<void> listener;
    s32 wideScreenAnchor;
    u32 unknownE4, unknownE8;
};
AT_OFFSET(Widget, position, 0xC); AT_OFFSET(Widget, rotation, 0x48); AT_OFFSET(Widget, node, 0x4C); AT_OFFSET(Widget, kind, 0x60); AT_OFFSET(Widget, parent, 0x70);
AT_OFFSET(Widget, isDisabled, 0x77); AT_OFFSET(Widget, isActive, 0x85); AT_OFFSET(Widget, timedEntries, 0x88); AT_OFFSET(Widget, unknownA4, 0xA4); AT_OFFSET(Widget, hovered, 0xD4); AT_OFFSET(Widget, listener, 0xDC); static_assert(sizeof(Widget) == 0xEC);
enum WidgetKind : s32 { kPlain, kLayer, kGroup, kText, kLine, kProgressBar, kIcon, kScrollbar, kGrid, kModel, kFilm, kList, kAnimatedIcon, kCurve, kSound, kButton, kClipBox, kSection, kFrame };

// functions of a widget's table
inline void deleteWidget(Widget* w) { callVirtual(w, 1, {1}); }
template <class T> void deleteWidget(Ref<T>& w) { if (w) { deleteWidget(w.get()); w.address = 0; } }
inline void show(Widget* w, bool on) { callVirtual(w, 13, {on}); }
template <class T> void show(const Ref<T>& w, bool on) { show(w.get(), on); }
inline bool isVisible(const Widget* w) { return callVirtual<bool>(w, 14); }
inline void setScale(Widget* w, Vec2 scale) { callVirtual(w, 18, {&scale}); }
inline void setAlpha(Widget* w, float alpha) { callVirtual(w, 19, {alpha}); }
inline void setColour(Widget* w, const Colour& colour) { Colour copy = colour; callVirtual(w, 20, {&copy}); }
inline s32 kindOf(const Widget* w) { return callVirtual<s32>(w, 23); }
inline void setActive(Widget* w, bool on) { callVirtual(w, 24, {on}); }
inline void setFrame(Widget* icon, s32 frame, s32 next = 0, float share = 1.0f) { callVirtual(icon, 34, {frame, next, share}); }       // picture of an icon
inline void setText(Widget* text, const char* key) { call(exe::fn::widget::setText, text, {Text(key), 1}); }
inline void setTextAt(Widget* text, const char* inGameMemory) { call(exe::fn::widget::setText, text, {inGameMemory, 1}); }
inline Vec3 placeOf(const Widget* w) { alignas(16) Vec3 room; return *call<const Vec3*>(exe::fn::widget::place, w, {&room}); }
inline s32 selectedRow(const Widget* list) { return call<s32>(exe::fn::listbox::selectedRow, list); }
inline void selectRow(Widget* list, s32 row) { call(exe::fn::listbox::selectRow, list, {row}); }

// ---- an observer is told when the object it looks at goes away
struct Observer {
    u32 table;
    u32 links[2];
    Ref<void> target;
    u8 unknown10, gap11[3];
    void construct(u32 ownTable) { *this = {}; table = ownTable; }
};
static_assert(sizeof(Observer) == 0x14);
inline void observe(Observer* observer, void* target) { callRegisters(exe::fn::entity::watch, target, observer); }
inline void stopObserving(Observer* observer, void* target) { callRegisters(exe::fn::entity::watchEnds, target, observer); }
inline void observeOnce(Observer* observer, void* target) { if (!callRegisters<bool>(exe::fn::entity::isWatching, target, observer)) observe(observer, target); }

// ---- screens
struct Screen { u32 table; u8 isWanted, isShown, gap06[2]; };
static_assert(sizeof(Screen) == 8);
struct WatchingScreen : Screen { Observer observer; };                    // looks at a unit
static_assert(sizeof(WatchingScreen) == 0x1C);
using WidgetList = Vector<Ref<Widget>>;                                   // the pages a screen shows and hides
inline void commitVisibility(Screen* s) { call(exe::fn::screen::commitVisibility, s); }
inline void addPage(WidgetList* pages, const Ref<Widget>* page) { call(exe::fn::gui::addPage, pages, {page}); }
inline void bindLayout(Screen* s) { callVirtual(s, 5); }
inline void enter(Screen* s) { callVirtual(s, 6); }
inline void exit(Screen* s) { callVirtual(s, 7); }
inline void updateScreen(Screen* s, float seconds) { callVirtual(s, 8, {seconds}); }
inline void showNow(Screen* s) { s->isWanted = s->isShown = 1; commitVisibility(s); enter(s); }
inline void openScreen(void* manager, s32 screen, Word argument = 0) { call(exe::fn::screen::open, manager, {screen, argument}); }
inline void* guiManager() { return call<void*>(exe::fn::gui::managerOf, 0); }
inline void removePage(Widget* page) { call(exe::fn::gui::removePage, guiManager(), {page}); }
void registerScreen(Screen* s);
void constructScreen(Screen* s, u32 table);
void destroyScreen(Screen* s);

// ---- the one-of-a-kind objects
struct Game;

template <class T> T& ofGame(u32 offset) { return field<T>(owners::game<hot::Ref<void>>().get(), offset); }
inline s32 missionState() { return ofGame<s32>(0x5D4); }
inline bool isNetworkGame() { return ofGame<s32>(0x1FE4) != 0; }
inline bool actionPressed(s32 action) { return call<bool>(exe::fn::input::actionPressed, owners::game<hot::Ref<void>>().get(), {action}); }                                // once per press
inline bool actionRepeats(s32 action) { return call<bool>(exe::fn::input::actionRepeats, owners::game<hot::Ref<void>>().get(), {action}); }                                // once, then again while held
inline void* input() { return call<void*>(exe::fn::input::get, 0); }
inline void setInputContext(s32 context, s32 level) { call(exe::fn::input::setContext, input(), {context, level}); }



template <class T = Screen> T* hudScreen(u32 offset) { return field<Ref<T>>(owners::view<hot::Ref<void>>().get(), offset).get(); }
template <class T = Screen> T* menuScreen(u32 offset) { return field<Ref<T>>(owners::mainMenu<hot::Ref<void>>().get(), offset).get(); }
inline u8* soundRequests() { return call<u8*>(exe::fn::sound::requests, 0); }
inline void setCinematic(bool on, bool a, bool b) { call(exe::fn::session::setCinematic, owners::game<hot::Ref<void>>().get(), {on, a, b}); }
}  // namespace menu
