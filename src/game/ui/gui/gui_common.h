// gui_common.h - what the screens share: calls on widgets, strings made for one call, counted objects, small mathematics
#pragma once
#include "gui_screens.h"

namespace gui {

// ---------------------------------------------------------------- widgets
inline void* guiManager() { return game::guiManagerGetOrCreate<void*>(); }
inline void setVisible(const void* widget, int32_t visible) { vcall<void, 0x34>(widget, visible); }
inline bool isVisible(const void* widget) { return vcall<bool, 0x38>(widget); }
inline const NativeString* widgetName(const GuiWidget* widget) { return vcall<const NativeString*, 0x28>(widget); }
inline void updateWidget(const void* widget, float seconds) { vcall<void, 0x40>(widget, seconds); }
inline void setAngle(const GuiWidget* widget, float angle) { vcall<void, 0x44>(widget, angle); }
inline void setScale(const void* widget, const Vec2* scale) { vcall<void, 0x48>(widget, scale); }
inline void setAlpha(const void* widget, float alpha) { vcall<void, 0x4C>(widget, alpha); }
inline void setColour(const void* widget, const Colour* colour) { vcall<void, 0x50>(widget, colour); }
inline const Colour* currentColour(const void* widget, Colour* out) { return vcall<const Colour*, 0x54>(widget, out); }
inline void setSize(const void* widget, const Vec2* size) { vcall<void, 0x58>(widget, size); }
enum WidgetKind : int32_t { kKindSliderButton = 2, kKindText = 3, kKindButton = 6, kKindSwitch = 0x12 };
inline int32_t widgetKind(const GuiWidget* widget) { return vcall<int32_t, 0x5C>(widget); }
inline void setEnabled(const void* widget, int32_t enabled) { vcall<void, 0x60>(widget, enabled); }
inline void setState(const GuiWidget* widget, int32_t state) { vcall<void, 0x88>(widget, state, 0, 1.0f); }           // picture number `state`
// the two other kinds of widget have a switch of their own for the pointer on them
inline void dimOtherKinds(const GuiWidget* widget, const uint8_t& dimmed) {
    if (widgetKind(widget) == kKindButton) {
        vcall<void, 0x88>(widget, static_cast<int32_t>(dimmed != 0), 0, 1.0f);
        return;
    }
    if (widgetKind(widget) == kKindSwitch) vcall<void, 0x84>(widget, static_cast<int32_t>(dimmed != 0));
}
inline void deleteWidget(const GuiWidget* widget) { if (widget != nullptr) vcall<void, 4>(widget, 1); }
inline void setText(const void* text, const NativeString* source, int32_t flag = 1) { game::guiTextSetLocalisedSource(text, source, flag); }
inline void setText(const void* text, const char* source) { game::guiTextSetLocalisedCString(text, source, 1); }
inline const Vec2* widgetSize(const void* widget) { return game::guiWidgetGetSize<const Vec2*>(widget); }
inline const Vec3* localPosition(const void* widget) { return game::guiWidgetGetLocalPosition(widget); }
inline void setResolvedPosition(const void* widget, const Vec3* position) { game::guiWidgetSetResolvedPosition(widget, position); }
inline void setLocalPosition(const void* widget, const Vec3* position) { game::guiWidgetSetLocalPositionAndBounds(widget, position); }
inline void setLocalXY(const GuiWidget* widget, float x, float y) { game::guiWidgetSetLocalXYAndBounds(widget, x, y); }
inline GuiWidget* cloneWidget(const void* widget) { return game::guiWidgetCloneSubtree(widget, 0); }
inline float textHeight(const void* text) { return game::textContextGetNormalizedTextHeight(text); }

// a page on the screen: a widget with more behind it
struct PageWidget : GuiWidget {
    uint8_t unknownE4[0x121 - 0xE4];
    uint8_t parked;                  // +121: moved 1000 units to the left, out of sight
};
static_assert(sizeof(GuiWidget) == 0xE4 && sizeof(PageWidget) == 0x124);

using WidgetVector = Vector<Ptr32<GuiWidget>>;
struct LeadMarker {                  // the sign where to aim
    uint32_t unknown00;
    Ptr32<GuiWidget> widget;
};
struct UserId { uint32_t low, high; };   // number of a player at Live
constexpr int32_t kScreenCount = 95;
inline void commitVisibility(Screen* screen) { game::frontEndScreenCommitVisibility(screen); }
inline bool isLocalRole(const Unit* unit, int32_t role) { return game::unitInstanceIsLocalPlayerRole(unit, role); }
inline Counted* renderer() { return global<Ptr32<Counted>>(game::kRenderDevice); }

// ---------------------------------------------------------------- memory and counted objects
inline void* allocate(uint32_t bytes) { return game::allocate<void*>(bytes); }
inline void freeMemory(void* memory) { game::freeObject(memory); }
inline void freeArray(void* memory) { game::freeArray(memory); }

// a function of Windows or of the film player, reached through the import table of the game
template <class R = int32_t, class... A> inline R callImport(uint32_t importSlot, A... a) {
    const uint32_t target = global<uint32_t>(importSlot);
#if defined(BSP_X86)
    return x32::fn_cast<x32::GuestFn<x32::CC_STDCALL, R(A...)>>(target)(a...);
#else
    return detail::call<R>(target, 0, 0, a...);
#endif
}
inline int32_t atomicIncrement(void* number) { return callImport(game::kImportInterlockedIncrement, number); }
inline int32_t atomicDecrement(void* number) { return callImport(game::kImportInterlockedDecrement, number); }

inline void addReference(Counted* object) {
    if (object != nullptr) atomicIncrement(&object->references);
}
inline void dropReference(Counted* object) {
    if (object != nullptr && atomicDecrement(&object->references) == 0) vcall<void, 0>(object);
}
inline void assignCounted(Ptr32<Counted>* to, Counted* now) {
    Counted* const before = *to;
    if (before == now) return;
    *to = now;
    addReference(now);
    dropReference(before);
}
// the same text but for capitals
inline bool sameText(uint32_t length, const char* characters, const NativeString* other) {
    if (length != other->length) return false;
    if (length == 0) return true;
    return game::stricmp(characters, static_cast<char*>(other->text)) == 0;
}
template <class T> inline void clearVector(Vector<T>& v) {
    v.first = nullptr;
    v.last = nullptr;
    v.capacityEnd = nullptr;
}
template <class T> inline void freeVector(Vector<T>& v) {
    if (v.first != nullptr) freeMemory(v.first);
    clearVector(v);
}
using AnyVector = Vector<uint8_t>;       // what it holds does not matter

// ---------------------------------------------------------------- strings
inline NativeString* makeString(NativeString* s, const char* text) { return game::nativeStringAssign<NativeString*>(s, text); }
inline void assignString(NativeString* to, const char* from) { game::nativeStringAssignCString(to, from); }
inline void assignString(NativeString* to, const NativeString* from) {
    if (to == from) return;
    resizeString(to, from->length, true);
    if (from->length != 0 && to->text != nullptr) std::memcpy(to->text, from->text, to->length);
}
inline void copyConstructString(NativeString* to, const NativeString* from) {
    to->length = 0;
    to->text = nullptr;
    assignString(to, from);
}
// a string for one block, made by the game's constructor or filled by the next call
struct CalledString : NativeString {
    CalledString() { length = 0; text = nullptr; }
    explicit CalledString(const char* from) { makeString(this, from); }
    ~CalledString() { releaseString(*this); }
    CalledString(const CalledString&) = delete;
    CalledString& operator=(const CalledString&) = delete;
    void assign(const char* from) { assignString(this, from); }
    bool sameAs(const char* other) const { return game::nativeStringEqualsCStringInsensitive<bool>(this, other); }
};
// a string the caller gave by value (length and text in its stack arguments): it belongs to the function now
struct GivenText : NativeString {
    GivenText(uint32_t givenLength, char* givenText) { length = givenLength; text = givenText; }
    ~GivenText() { releaseString(*this); }
    GivenText(const GivenText&) = delete;
    GivenText& operator=(const GivenText&) = delete;
};
inline const NativeString* joined(const void* left, NativeString* to, const void* right) { return game::nativeStringConcat<const NativeString*>(left, to, right); }
inline const NativeString* numberText(NativeString* to, int32_t number) { return game::nativeStringFromInt<const NativeString*>(to, number); }
inline int32_t compareIgnoringCase(const char* a, const char* b) { return game::stricmp(a, b); }
// where the game passes a truth value in a whole word only the lowest byte counts
inline bool isSet(uint32_t value) { return static_cast<uint8_t>(value) != 0; }

inline void findChild(Ptr32<GuiWidget>* to, const void* widget, const char* name) {   // stored before the name is given back, as in the game
    const TempString text(name);
    *to = game::guiWidgetFindChildByName(widget, static_cast<const NativeString*>(&text), 1);
}
inline GuiWidget* loadPage(const NativeString* name) { return game::guiManagerLoadPage<GuiWidget*>(guiManager(), name, 1, 0); }
inline void loadPage(Ptr32<GuiWidget>* to, const char* name) {
    const TempString text(name);
    *to = loadPage(static_cast<const NativeString*>(&text));
}

// ---------------------------------------------------------------- the rest of the game
inline uint8_t* commandBar() { return global<Ptr32<uint8_t>>(game::kCommandBar); }
inline Screen* promptScreen() { return game::menuPromptScreenGetSingleton<Screen*>(); }
inline bool promptIsOpen() { return reinterpret_cast<const uint8_t*>(promptScreen())[0x25C] != 0; }
inline void* awardTracker() { return game::awardTrackerGetSingleton<void*>(); }
inline void* inputManager() { return game::inputManagerGetSingleton<void*>(); }
inline const uint8_t* actionTable() { return static_cast<const Ptr32<const uint8_t>*>(inputManager())[1]; }      // state of every action and of the pointer
inline void triggerHint(const void* tracker, const NativeString* name, int32_t fromQueue) { game::awardTrackerTriggerHint(tracker, name, fromQueue); }
struct GlobalConfig {
    uint32_t unknown00;
    float lookSensitivity;           // +4
    uint8_t unknown08[0xA0];
    NativeString limboTexts[7];      // +A8
};
static_assert(offsetof(GlobalConfig, limboTexts) == 0xA8);
// the sounds of the menus: one byte each, played with the next frame
inline void requestSound(uint32_t number) { static_cast<uint8_t*>(static_cast<void*>(game::soundRequestQueueGetSingleton()))[number] = 1; }
inline int32_t& menuState() { return global<int32_t>(game::kMenuState); }
inline void registerScreen(const void* screen) { game::frontEndScreenRegister(screen); }
inline void runScript(const char* file) {
    const TempString name(file);
    game::luaStateOwnerRunScriptWithOverrides(&theGame()->lua, static_cast<const NativeString*>(&name), 0);
}
struct LuaObject { uint32_t words[5]; };
inline void destructLua(LuaObject* object) { game::luaObjectDestruct<void>(object); }

// the bar at the bottom of the menus: five times key, text, place (0 left, 1 middle, 2 right: a guess)
struct Command { int32_t key; const NativeString* text; int32_t place; };
inline void showCommands(const Command& a, const Command& b, const Command& c, const Command& d, const Command& e) {
    game::mainMenuCommandBarRebuild(commandBar(), a.key, a.text, a.place, b.key, b.text, b.place, c.key, c.text, c.place, d.key, d.text, d.place, e.key, e.text, e.place);
}
enum Key : int32_t { kNoKey = 0, kKeyAccept = -0x5E, kKeyBack = -0x5D, kKeyX = -0x5B, kKeyY = -0x59, kKeyScroll = -0x4E, kKeyNavigate = -0x4D };   // pictures of the button font

// prompt window; the last string is passed by value, the prompt gives it back
inline void raisePrompt(void* prompt, int32_t style, const NativeString* message, int32_t buttons, uint32_t onAnswer, const NativeString* title, NativeString lastText) {
    game::menuPromptScreenRaise(prompt, style, message, buttons, onAnswer, 0, title, 0.0f, 0, lastText, 1);
}

inline uint8_t* inputBackend() { return global<Ptr32<uint8_t>>(game::kInputManager); }
inline uint8_t* sceneRenderer() { return global<Ptr32<uint8_t>>(game::kDevice); }
inline bool actionPressed(int32_t action) { return game::inputActionWasPressedThisFrame<bool>(theGame(), action); }

// ---------------------------------------------------------------- the light of a room with one model in it
struct SunLight {
    uint8_t unknown000[0x1C4];
    Colour baseSpecular;             // +1C4 (guess)
    uint8_t unknown1D4[0xC];
    Vec3 direction;                  // +1E0
};
static_assert(offsetof(SunLight, direction) == 0x1E0);
struct LightNode { Ptr32<LightNode> next, prev; Ptr32<SunLight> light; };
struct SceneLights {
    uint8_t unknown00[0x10];
    Ptr32<void> ambient;             // +10
    uint8_t unknown14[8];
    Ptr32<LightNode> suns;           // +1C: head of a ring
};
static_assert(offsetof(SceneLights, ambient) == 0x10 && offsetof(SceneLights, suns) == 0x1C);
inline SceneLights* lightsOf(const void* scene) { return static_cast<SceneLights*>(game::sceneGetLightingOwner(scene)); }
inline SunLight* firstLight(const SceneLights* lights) { return lights->suns->next->light; }
struct HdrParameters {
    float values[9];
    uint8_t flag24;
    uint8_t unknown25[3];
    float value28;
};
static_assert(sizeof(HdrParameters) == 0x2C);

// the lock of the one place that ends the single objects of the game
struct CountedLock {
    uint8_t criticalSection[0x18];   // of Windows
    int32_t held;
    void enter() { callImport<void>(game::kImportEnterCriticalSection, this); ++held; }
    void leave() { --held; callImport<void>(game::kImportLeaveCriticalSection, this); }
};
struct SingletonManager {
    uint8_t unknown00[0x10];
    Ptr32<CountedLock> lock;         // nullptr before the game has threads
};
static_assert(offsetof(SingletonManager, lock) == 0x10);
inline SingletonManager* singletonManager() { return game::singletonLifetimeGetManager<SingletonManager*>(); }
struct SingletonGuard {
    CountedLock* const lock = singletonManager()->lock;
    SingletonGuard() { if (lock != nullptr) lock->enter(); }
    ~SingletonGuard() { if (lock != nullptr) lock->leave(); }
    SingletonGuard(const SingletonGuard&) = delete;
    SingletonGuard& operator=(const SingletonGuard&) = delete;
};
// the one object of a class, made by `make` at the first call
template <class T, class Make> inline T* singleton(Ptr32<T>& instance, Make make) {
    if (instance == nullptr) {
        const SingletonGuard guard;
        if (instance == nullptr) make();
    }
    return instance;
}

// ---------------------------------------------------------------- mathematics
inline float larger(float a, float b) { return a > b ? a : b; }
inline float absolute(float v) { return v < 0.0f ? -v : v; }
inline float floorOf(float v) {
    if (!(v > -8388608.0f && v < 8388608.0f)) return v;                  // no fraction (or not a number)
    const float whole = static_cast<float>(static_cast<int32_t>(v));
    return whole > v ? whole - 1.0f : whole;
}
// seconds of a (counter, frequency) pair
inline float secondsOf(const int64_t* ticks) { return static_cast<float>(static_cast<double>(ticks[0]) / static_cast<double>(ticks[1])); }
// a series with about one unit in the last place of a double; for angles of some turns at most
inline float sineOfQuarter(double angle, int32_t quarter) {
    const double turns = angle * 0.63661977236758134308;
    const int32_t nearest = static_cast<int32_t>(turns < 0.0 ? turns - 0.5 : turns + 0.5);
    const double r = (angle - nearest * 1.57079632673412561417) - nearest * 6.07710050650619224932e-11;
    const double z = r * r;
    const int32_t part = (nearest + quarter) & 3;
    double value;
    if (z == 0.0 && (part & 1) == 0) value = r;                // keeps the sign of a zero
    else if ((part & 1) == 0) {
        value = r + r * z * (-1.66666666666666324348e-01 + z * (8.33333333332248946124e-03 + z * (-1.98412698298579493134e-04
              + z * (2.75573137070700676789e-06 + z * (-2.50507602534068634195e-08 + z * 1.58969099521155010221e-10)))));
    } else {
        value = 1.0 - (0.5 * z - z * z * (4.16666666666666019037e-02 + z * (-1.38888888888741095749e-03 + z * (2.48015872894767294178e-05
              + z * (-2.75573143513906633035e-07 + z * (2.08757232129817482790e-09 + z * -1.13596475577881948265e-11))))));
    }
    return static_cast<float>((part & 2) != 0 ? -value : value);
}
inline float sine(float angle) { return sineOfQuarter(angle, 0); }
inline float cosine(float angle) { return sineOfQuarter(angle, 1); }

}  // namespace gui
