// loading_screens.cpp - the loading screen with its hints, and the screen "please wait". Begin and end of the loading screen: src/game/ui/gui/hints_loading_menu.h. The rest of "please wait": hud_screens.cpp.
#include "screen_parts.h"
#include "loading_texts.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_loading_screens";

struct ClockTime { std::int64_t ticks, perSecond; float seconds() const { return static_cast<float>(static_cast<double>(ticks) / static_cast<double>(perSecond)); } };
const ClockTime* readClock(ClockTime* room) { return callVirtual<const ClockTime*>(owners::timer<hot::Ref<void>>().get(), 8, {room}); }

// ---- the loading screen
struct LoadingScreen : Screen {
    u32 lifetime;                                                         // second base class: the table for the manager that ends the single objects
    Ref<Widget> page, radarGroup, wave, hint, flag, logo, title, logoFrame;
    s32 drawnProgress;                                                    // in steps of 1/128
    float progress;                                                       // 0 to 1
    GAP(34, 38);
    u32 hintSince[4];                                                     // a ClockTime
    float hintSeconds;                                                    // how long the hint stays at least
    float hintProgress, hintAt;                                           // the next hint comes when the progress has grown by hintProgress since hintAt
};
AT_OFFSET(LoadingScreen, hint, 0x18); AT_OFFSET(LoadingScreen, progress, 0x30); AT_OFFSET(LoadingScreen, hintSince, 0x38); static_assert(sizeof(LoadingScreen) == 0x54);
struct LoadingGame { GAP(0000, 719E); u8 unknown719E; };                  // ? set when the loading screen has gone
AT_OFFSET(LoadingGame, unknown719E, 0x719E);

LoadingScreen* construct(LoadingScreen* s) {
    constructScreen(s, ::game::exe::vtable::LoadingScreen);
    call(exe::fn::app::BSP_LoadingScreen_RegisterSingleton, &s->lifetime);
    s->lifetime = ::game::exe::vtable::LoadingScreenLifetime;
    const ClockTime start{0, 1};
    std::memcpy(s->hintSince, &start, sizeof start);
    return s;
}
void destruct(LoadingScreen* s) {
    s->table = ::game::exe::vtable::LoadingScreen;
    s->lifetime = ::game::exe::vtable::LoadingScreenLifetime;
    removePage(s->page.get());
    owners::game<hot::Ref<LoadingGame>>()->unknown719E = 1;
    call(exe::fn::app::BSP_SingletonCEF260_Destruct, &s->lifetime);
    destroyScreen(s);
}
void reportProgress(float progress) {                                     // it never goes back
    LoadingScreen* s = global<hot::Ref<LoadingScreen>>(::game::exe::var::data::loadingScreen).get();
    if (!s) return;
    s->progress = s->progress > progress ? s->progress : progress;
    s->drawnProgress = std::max(s->drawnProgress, static_cast<s32>(progress * 128.0f));
}
void showNextHint(LoadingScreen* s) {                                     // the last one stays
    constexpr float kSecondsForLetter = 0.0625f;
    const Vector<String>& hints = loadingTexts().hints;
    if (loadingHint() >= hints.size() - 1) return;
    const String& hint = hints[++loadingHint()];
    ClockTime room;
    std::memcpy(s->hintSince, readClock(&room), sizeof room);
    struct { s32 length; Ref<u16> characters; } wide{};
    call(exe::fn::mission::translate, owners::translator<hot::Ref<void>>().get(), {&wide, &hint});
    s->hintSeconds = static_cast<float>(wide.length) * kSecondsForLetter;
    setTextFrom(s->hint.get(), &hint);
    if (wide.characters) ::game::poolRelease(wide.characters.get(), static_cast<u32>(wide.length) * 2 + 2);
}
void updateHint(LoadingScreen* s) {
    const WorkingPrecision kept;
    if (!(kept(static_cast<double>(s->progress) - s->hintAt) > s->hintProgress)) return;
    ClockTime room, passed;
    const auto* since = call<const ClockTime*>(exe::fn::other::BSP_Timestamp_Subtract, readClock(&room), {&passed, s->hintSince});
    if (!(since->seconds() > s->hintSeconds)) return;
    showNextHint(s);
    s->hintAt = s->progress;
}
void startHints(LoadingScreen* s) {                                       // each hint has the same share of the progress
    constexpr float kNever = 200.0f;
    s->progress = s->hintAt = 0;
    s->drawnProgress = -1;
    const s32 hints = loadingTexts().hints.size();
    s->hintProgress = hints ? 1.0f / static_cast<float>(hints) : kNever;
    loadingHint() = -1;
    showNextHint(s);
    updateHint(s);
}
void setNextTexts(const LoadingTexts* texts) {                            // for the mission that is loaded next
    LoadingTexts& next = nextLoadingTexts();
    call(exe::fn::other::BSP_StringVector_Assign, &next.hints, {&texts->hints});
    next.title.assign(texts->title);
    next.hasSecondFlag = texts->hasSecondFlag;
    call(exe::fn::loadingScreen::publishConfig, &next);
}
LoadingTexts* constructMenuTexts(LoadingTexts* texts) {                   // while the main menu loads: three hints, no title
    texts->hints.construct();
    texts->title.construct();
    for (const char* key : {"mp.loading_24", "mp.loading_05", "mp.loading_12"}) texts->hints.append(OwnedString(key));
    texts->hasSecondFlag = loadingTexts().hasSecondFlag;
    return texts;
}

// ---- please wait
struct PleaseWaitScreen : Screen {
    Ref<Widget> page, background;
    float shownSince;                                                     // seconds of the clock, -1: not shown yet
};
static_assert(sizeof(PleaseWaitScreen) == 0x14);
void waitRegister(PleaseWaitScreen* s) {
    registerScreen(s);
    setRef(s->page, PageFile("_PleaseWait").widget);
    setRef(s->background, Child(s->page, "Background_Icon").widget);
    s->shownSince = -1;
}
void waitDraw(Widget* page) {                                             // one picture of the second thread, while the first one is busy
    constexpr float kFrameSeconds = 0.1f;
    Ref<Widget> only;
    setRef(only, page);
    WidgetList pages{}, given;
    addPage(&pages, &only);
    call(exe::fn::menu::copyPageList, &given, {&pages});                  // the manager frees the list it is given
    call(exe::fn::hud::BSP_GuiManager_UpdatePageList, guiManager(), {given.allocator, given.first, given.last, given.limit, kFrameSeconds});
    if (pages.first) ::game::release(pages.first.get());
}

x32::Rep rows[] = {
    MENU_ROW(::game::exe::fn::menu::LoadingScreen_Construct, construct),
    MENU_ROW(::game::exe::fn::other::BSP_LoadingScreen_Destruct, destruct),
    MENU_STDCALL(::game::exe::fn::other::BSP_LoadingScreen_ReportProgress, reportProgress),
    MENU_ROW(::game::exe::fn::other::BSP_LoadingScreen_AdvanceHint, showNextHint),
    MENU_ROW(::game::exe::fn::other::BSP_LoadingScreen_TickHint, updateHint),
    MENU_ROW(::game::exe::fn::menu::LoadingScreen_ResetHints, startHints),
    MENU_ROW(::game::exe::fn::script::BSP_LoadingScreen_SetMissionText, setNextTexts),
    MENU_ROW(::game::exe::fn::other::BSP_LoadingScreen_BuildDefaultConfig, constructMenuTexts),
    MENU_ROW(::game::exe::fn::shared::LoadingScreen_CollectChildren, collectPage<LoadingScreen>),
    MENU_ROW(::game::exe::fn::other::BSP_PleaseWaitScreen_Register, waitRegister),
    MENU_ROW(::game::exe::fn::hud::waitWorker, waitDraw),
    MENU_ROW(::game::exe::fn::network::PleaseWaitScreen_IsSelfManaged, opensItself),
    MENU_ROW(::game::exe::fn::network::PleaseWaitScreen_CollectChildren, collectPage<PleaseWaitScreen>),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_0057BEC0 = game::entryOf<x32::CC_STDCALL, &::menu::reportProgress>(); extern "C" void k3_0057BEC0(x32::Cpu& c) { k3a_0057BEC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057C360 = game::entryOf<x32::CC_THISCALL, &::menu::showNextHint>(); extern "C" void k3_0057C360(x32::Cpu& c) { k3a_0057C360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057C4C0 = game::entryOf<x32::CC_THISCALL, &::menu::updateHint>(); extern "C" void k3_0057C4C0(x32::Cpu& c) { k3a_0057C4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057D060 = game::entryOf<x32::CC_THISCALL, &::menu::setNextTexts>(); extern "C" void k3_0057D060(x32::Cpu& c) { k3a_0057D060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057D0D0 = game::entryOf<x32::CC_THISCALL, &::menu::constructMenuTexts>(); extern "C" void k3_0057D0D0(x32::Cpu& c) { k3a_0057D0D0(c); }   // K3 direct target
