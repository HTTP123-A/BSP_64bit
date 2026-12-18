// hud_pause_multi_screen_on_confirm.cpp - the player picks a row of the multiplayer pause menu (5D43C0). The row is known by the
// name of its text: resume, points, options, tips, players, surrender / do not surrender, quit to the menu, exit the program.
// Surrender, quit and exit first ask "are you sure?" with the game's prompt screen; the answer comes back to a callback.
#include "own/shared/game.h"
#include "own/shared/strings.h"

namespace menu_hud_pause_multi_screen_on_confirm {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace var = ::game::exe::var;

struct Panel;                                                             // a panel of the screen; virtual slot 13 shows or hides it
struct PauseScreen { u8 unknown00[0xC]; Ref<Panel> first; Ref<Panel> second; };   // C, 10
static_assert(offsetof(PauseScreen, first) == 0xC && offsetof(PauseScreen, second) == 0x10);
struct Row { u8 unknown00[0xF4]; String name; };                          // F4 the text name of the row
static_assert(offsetof(Row, name) == 0xF4);
struct SinglePauseScreen { u8 unknown00[0x10]; u8 showTips; };            // 10
static_assert(offsetof(SinglePauseScreen, showTips) == 0x10);
struct View { u8 unknown00[0xD8]; Ref<SinglePauseScreen> pause; };        // D8
static_assert(offsetof(View, pause) == 0xD8);
struct Game {
    u8 unknown00[0x18C8]; u32 localPlayer;                                // 18C8
    u8 unknown18CC[0x624]; u8 session[4];                                 // 1EF0 the network session
    u8 unknown1EF4[0x298]; u8 sessionOver;                                // 218C
};
static_assert(offsetof(Game, localPlayer) == 0x18C8 && offsetof(Game, session) == 0x1EF0 && offsetof(Game, sessionOver) == 0x218C);

// the exe's frame, from its aligned base down: ebp is pushed, esp is aligned to 8, then the exception record, 44 bytes of locals
// and two saved registers. The prompt's text argument (a String by value) and its last argument lie just below.
struct ExceptionRecord { u32 next; u32 handler; union { s32 state; u8 stateLow; }; };
struct Frame {
    String promptArgument;                                                // the String the prompt gets by value
    u32 promptLastArgument;
    u32 savedEsi, savedEbx;
    u32 unknown08;
    u32 promptArgumentAt;                                                 // the address of promptArgument, kept by the exe
    String text;                                                          // the prompt's text (surrender, quit)
    String exitText;                                                      // the prompt's text (exit)
    String piece;                                                         // a piece appended, or the prompt's title
    String exitTitle;                                                     // the prompt's title (exit)
    u32 unknown30;
    ExceptionRecord record;
};
static_assert(offsetof(Frame, savedEsi) == 12 && offsetof(Frame, promptArgumentAt) == 24 && offsetof(Frame, text) == 28);
static_assert(offsetof(Frame, exitTitle) == 52 && offsetof(Frame, record) == 64 && sizeof(Frame) == 76);
constexpr u32 kBaseBelowAligned = 64;                                     // the exe's esp between its calls, below the aligned base
constexpr s32 kSavedEbp = -4;
constexpr u32 kPromptArgumentsBytes = 12;                                 // promptArgument and promptLastArgument
constexpr s32 kNoState = -1;

constexpr int kShowSlot = 13, kOpenSlot = 2;
constexpr s32 kPointsScreen = 31, kPlayersScreen = 22;
constexpr s32 kBuildRowsMode = 5;
constexpr s32 kPromptYesNo = 4, kPromptExit = 6;

// the exe's frame for the whole call: written as the exe writes it, the exception record linked while it runs
class PauseFrame {
public:
    explicit PauseFrame(u32 entry) : entry(entry), base(((entry + kSavedEbp) & ~u32{7}) - kBaseBelowAligned),
                                     f(*x32::gp<Frame>(base - kPromptArgumentsBytes)) {
        Cpu& c = cpu();
        frameWord(kSavedEbp) = c.ebp;
        f.record.state = kNoState;
        f.record.handler = fn::eh::HudPauseMultiScreen_OnConfirm;
        f.record.next = x32::m32(x32::g_fs);
        x32::m32(x32::g_fs) = addressOf(&f.record);
        f.savedEbx = c.ebx;
        f.savedEsi = c.esi;
        c.esp = base;
    }
    ~PauseFrame() {
        x32::m32(x32::g_fs) = f.record.next;
        cpu().esp = entry;
    }
    PauseFrame(const PauseFrame&) = delete;
    PauseFrame& operator=(const PauseFrame&) = delete;
    u32& frameWord(s32 offset) { return *x32::gp<u32>(entry + static_cast<u32>(offset)); }

    const u32 entry, base;                                                // base = the exe's esp between its calls
    Frame& f;
};

u32 assign(String& text, u32 letters) { return call(fn::other::BSP_NativeString_Assign, &text, {letters}); }
u32 append(String& text, String& more) { return call(fn::other::BSP_NativeString_Append, &text, {&more}); }
u32 destroy(String& text) { return call(fn::other::BSP_NativeString_DestroyStorage, &text); }
u32 promptScreen() { return call(fn::mission::promptScreen, 0); }

// the row is "resume": the name is compared with the game's text as the exe inlines it (an empty or missing text counts as empty)
bool isResume(Row* row) {
    const u32 resume = global<u32>(var::data::entryTexts);
    if (row->name.characters) {
        if (resume == 0) return row->name.length == 0;
        return call<s32>(fn::other::stricmp, 0, {row->name.characters.address, resume}) == 0;
    }
    return resume == 0 || *x32::gp<char>(resume) == 0;
}

// "are you sure?": the prompt screen is raised with the text, the title (empty), a yes/no callback and an empty String by value.
// stateTitle / stateArgument are the exception states the exe sets around it
u32 raisePrompt(PauseFrame& pf, s32 kind, String& text, u32 callback, String& title, u8 stateTitle, u8 stateArgument) {
    Frame& f = pf.f;
    Cpu& c = cpu();
    f.promptLastArgument = 1;
    c.esp = pf.base - kPromptArgumentsBytes;
    f.promptArgumentAt = c.esp;
    f.record.stateLow = stateTitle;
    assign(f.promptArgument, var::strings::empty);
    f.record.stateLow = stateArgument;
    const u32 screen = promptScreen();
    f.record.stateLow = stateTitle;
    const u32 answer = call(fn::menuPromptScreen::raise, screen, {kind, &text, 1, callback, 0, &title, 0.0f, 0});
    c.esp = pf.base;                                                      // the prompt took its arguments
    return answer;
}

u32 focusPrompt() { return call(fn::frontEndPrompt::focusLastNavigation, promptScreen()); }

// surrender? yes/no
u32 askSurrender(PauseFrame& pf) {
    Frame& f = pf.f;
    assign(f.piece, var::strings::empty);
    f.record.state = 0;
    assign(f.text, var::text::ingame_pause_surrender_yesno);
    raisePrompt(pf, kPromptYesNo, f.text, fn::render::BSP_PromptResult_Surrender, f.piece, 1, 2);
    f.record.stateLow = 0;
    destroy(f.text);
    f.record.state = kNoState;
    destroy(f.piece);
    return focusPrompt();
}

// the session check: this side of the session is local and the session is not over yet
bool sessionGoesOn() {
    if (!(call(fn::network::BSP_Game_SessionLocalSideCheck, global<u32>(var::theGame)) & 255)) return false;
    return global<Ref<Game>>(var::theGame)->sessionOver == 0;
}

// a piece of text appended to the prompt's text, with the exception states the exe sets while the piece lives
void appendPiece(Frame& f, String& to, u32 letters, u8 stateLiving, u8 stateBack) {
    assign(f.piece, letters);
    f.record.stateLow = stateLiving;
    append(to, f.piece);
    f.record.stateLow = stateBack;
    destroy(f.piece);
}

// quit to the menu? "globals.quit", "will end the session" while it goes on, "are you sure?"
u32 askQuit(PauseFrame& pf) {
    Frame& f = pf.f;
    constexpr u8 kTextLives = 3;
    assign(f.text, var::rdata::rdata_CF1E58);                            // "globals.quit|.\n|"
    f.record.state = kTextLives;
    if (sessionGoesOn()) appendPiece(f, f.text, var::rdata::rdata_CE7B80, 4, kTextLives);   // "globals.willendsession|.\n|"
    appendPiece(f, f.text, var::text::globals_areyousurequit, 5, kTextLives);
    assign(f.piece, var::strings::empty);
    raisePrompt(pf, kPromptYesNo, f.text, fn::hud::BSP_PromptResult_LeaveMultiMenu, f.piece, 6, 7);
    f.record.stateLow = kTextLives;
    destroy(f.piece);
    focusPrompt();
    f.record.state = kNoState;
    return destroy(f.text);
}

// exit the program? "globals.exitprogram", "will end the session" while it goes on, "are you sure to exit?"
u32 askExit(PauseFrame& pf) {
    Frame& f = pf.f;
    constexpr u8 kTextLives = 8;
    assign(f.exitText, var::rdata::rdata_CF1E28);                        // "globals.exitprogram|.\n|"
    f.record.state = kTextLives;
    if (sessionGoesOn()) appendPiece(f, f.exitText, var::text::globals_willendsession, 9, kTextLives);
    appendPiece(f, f.exitText, var::rdata::rdata_CF1DF4, 10, kTextLives);   // "|.\n|globals.areyousureexit"
    assign(f.exitTitle, var::strings::empty);
    raisePrompt(pf, kPromptExit, f.exitText, fn::other::BSP_PromptResult_SetQuitFlag, f.exitTitle, 11, 12);
    f.record.stateLow = kTextLives;
    destroy(f.exitTitle);
    focusPrompt();
    f.record.state = kNoState;
    return destroy(f.exitText);
}

// the tips page of the single-player pause screen is shown, the two panels of this screen hidden
u32 showTips(PauseScreen* self) {
    call(fn::hud::BSP_HudPauseScreen_BuildHintList, global<Ref<View>>(var::view)->pause);
    global<Ref<View>>(var::view)->pause->showTips = 1;
    call(fn::hud::closeScreenD8, global<Ref<View>>(var::view)->pause, {1, 1});
    callVirtual(self->first.get(), kShowSlot, {0});
    return callVirtual(self->second.get(), kShowSlot, {0});
}

// 5D43C0
// the row is confirmed; menu is the menu whose rows are built again after "do not surrender". The answer is the exe's eax at its end.
u32 onConfirm(PauseScreen* self, Row* row, u32 menu) {
    PauseFrame pf(cpu().esp);
    auto is = [row](u32 textPointer) { return call(fn::nativeString::equalsCStringInsensitive, &row->name, {global<u32>(textPointer)}); };

    if (isResume(row)) {
        const u32 answer = call(fn::hud::BSP_Game_TogglePauseMenu, global<u32>(var::theGame));
        global<u32>(var::pause::networkRow) = 0;
        return answer;
    }
    if (is(var::data::data_E088A8) & 255)                                 // "FE.multi_ingame_points"
        return call(fn::menu::pushNetworkScreen, global<u32>(var::menus::network), {kPointsScreen});
    if (is(var::data::data_E088AC) & 255) {                               // "ingame.pause_options"
        global<u32>(var::data::optionsPage) = 0;
        return callVirtual(global<Ref<Panel>>(var::menus::options).get(), kOpenSlot);
    }
    if (is(var::data::data_E088A4) & 255) return showTips(self);         // "ingame.pause_tips"
    if (is(var::data::data_E088A0) & 255)                                 // "FE.multi_ingame_players"
        return call(fn::menu::pushNetworkScreen, global<u32>(var::menus::network), {kPlayersScreen});
    if (is(var::data::data_E088B0) & 255) return askSurrender(pf);       // "ingame.pause_surrender"
    if (is(var::data::data_E088B4) & 255) {                               // "ingame.pause_notsurrender"
        Game* game = global<Ref<Game>>(var::theGame).get();
        call(fn::render::BSP_Session_RequestPlayerSurrender, &game->session, {game->localPlayer, 0});
        global<u8>(var::data::data_E1954A) = 0;
        global<u8>(var::data::data_E19549) = 1;
        return callRegisters(fn::hud::BSP_HudPauseMultiScreen_BuildMenuRows, menu, kBuildRowsMode);
    }
    if (is(var::data::data_E088B8) & 255) return askQuit(pf);            // "FE.multi_ingame_quit"
    const u32 answer = is(var::data::data_E088BC);                        // "FE.multi_ingame_exitprogram"
    if (answer & 255) return askExit(pf);
    return answer;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudPauseMultiScreen_OnConfirm), "menu_hud_pause_multi_screen_on_confirm", "HudPauseMultiScreen_OnConfirm", GAME_MEMBER(onConfirm)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu_hud_pause_multi_screen_on_confirm
