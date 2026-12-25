// counter_messages.cpp - the server tells one player to show or remove a counter panel (script functions HideUnitHP, DisplayScores, HideScoreDisplay).
// The message with the hit points of units and what the player does with all of them: src/game/ui/gui/pick_counters/hud_counters.h.
#include "counters.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu::counters {
namespace {
constexpr char kModule[] = "menu_hud_counter_messages";

class Message : public CounterMessage {
public:
    Message(CounterKind what, s32 toPlayer, bool removes) {
        call(exe::fn::message::construct, static_cast<CounterMessage*>(this), {kCounterMessage});
        unknown04 = 1;
        table = exe::var::rdata::hudCountersSendDisplayUnitHPVtable;
        textA.construct();
        textB.construct();
        units = {};
        label.construct();
        valueA = valueB = 0;                                              // the game sends what lay on its stack; nobody reads them without hasValues
        gap26[0] = gap26[1] = 0;
        hasValues = 0;
        isRemoved = removes;
        kind = what;
        score = 0;
        player = toPlayer;
    }
    ~Message() { call(exe::fn::network::BSP_SessionMessage35_Destroy, static_cast<CounterMessage*>(this)); }
    Message(const Message&) = delete;
    Message& operator=(const Message&) = delete;
    void send() { call(exe::fn::network::BSP_Session_SendToPlayerSlot, &ofGame<u8>(kSession), {static_cast<CounterMessage*>(this)}); }
private:
    static constexpr u32 kSession = 7920;                                 // the session inside the game object
};

void sendHideUnits(s32 player) { Message(kUnitCounter, player, true).send(); }
void sendHideScore(s32 score, s32 player) {
    Message message(kScoreCounter, player, true);
    message.score = score;
    message.send();
}
void sendScoreTexts(Message& message, s32 score, const String& textA, const String& textB) {
    message.score = score;
    message.textA.assign(textA);
    message.textB.assign(textB);
    message.send();
}
void sendScore(s32 score, s32 player, String textA, String textB) {
    {
        Message message(kScoreCounter, player, false);
        sendScoreTexts(message, score, textA, textB);
    }
    textA.destroy();
    textB.destroy();
}
void sendScoreWithValues(s32 score, s32 player, String textA, String textB, s32 valueA, s32 valueB) {
    {
        Message message(kScoreCounter, player, false);
        message.hasValues = 1;
        message.valueA = valueA;
        message.valueB = valueB;
        sendScoreTexts(message, score, textA, textB);
    }
    textA.destroy();
    textB.destroy();
}

x32::Rep rows[] = {
    MENU_STDCALL(exe::fn::hudCounters::sendHideUnitHP, sendHideUnits),
    MENU_STDCALL(exe::fn::hudCounters::sendHideScore, sendHideScore),
    MENU_STDCALL(exe::fn::hudCounters::sendDisplayScore, sendScore),
    MENU_STDCALL(exe::fn::hudCounters::sendDisplayScorePair, sendScoreWithValues),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu::counters
