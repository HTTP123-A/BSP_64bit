// mission_texts.cpp - the texts that a mission tells the player, one after another, each with a function of the mission script that is called when its text has gone.
// The tick that takes the next one: own/generated_menu (MissionNarrative_Update). The screen that draws them: HudNarrativeScreen.
#include "own/shared/containers.h"
#include "own/shared/strings.h"
#include "own/shared/working_precision.h"
#include "../menu.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
struct ScriptArguments { Ref<void> values; };                             // ? more behind it. For the function of the script
inline void deleteArguments(ScriptArguments* arguments) {
    if (!arguments) return;
    call(exe::fn::script::BSP_LuaVariantVector_Resize, arguments, {0});
    ::game::release(arguments->values.get());
    ::game::release(arguments);
}
struct MissionText {
    u32 table;
    String text, function;
    Ref<ScriptArguments> arguments;
};
static_assert(sizeof(MissionText) == 0x18);
}  // namespace menu
template <> struct game::Element<menu::MissionText> {
    static void copy(menu::MissionText& to, const menu::MissionText& from) {
        to.table = from.table;
        to.text.construct(from.text);
        to.function.construct(from.function);
        to.arguments = from.arguments;
    }
    static void end(menu::MissionText& item) {
        item.table = ::game::exe::vtable::MissionText;
        menu::deleteArguments(item.arguments.get());
        item.arguments.address = 0;
        item.function.destroy();
        item.text.destroy();
    }
};

namespace menu {
namespace {
constexpr char kModule[] = "menu_mission_texts";
using Waiting = List<MissionText>;
struct MissionTexts {
    u32 table;
    Waiting waiting;
    u32 lengthsTable;                                                     // of a part object with the fields up to seconds
    u8 isShown, gap15[3];
    s32 unknown18;                                                        // ?
    float appears, stays, goes, seconds;                                  // how long the shown text needs for each step; how long it has been there
    String function;                                                      // of the shown text
    Ref<ScriptArguments> arguments;
    u32 unknown38Table;                                                   // ? a second part object: another text with its function
    u8 unknown3C, gap3D[15];
    String unknown4C;
    u32 unknown54;
};
AT_OFFSET(MissionTexts, waiting, 0x4); AT_OFFSET(MissionTexts, isShown, 0x14); AT_OFFSET(MissionTexts, appears, 0x1C); AT_OFFSET(MissionTexts, function, 0x2C); AT_OFFSET(MissionTexts, unknown38Table, 0x38); AT_OFFSET(MissionTexts, unknown4C, 0x4C);
static_assert(sizeof(MissionTexts) == 0x58);
constexpr u32 kNarrativeScreen = 164;                                     // by its place in InGameInterface

// ---- the list
MissionTexts* construct(MissionTexts* m) {
    m->table = ::game::exe::vtable::MissionTexts;
    m->waiting.construct();
    m->lengthsTable = ::game::exe::vtable::MissionTextLengths;
    m->function.construct();
    m->arguments.address = 0;
    m->unknown38Table = ::game::exe::vtable::MissionTextsPart38;
    m->unknown4C.construct();
    m->unknown54 = 0;
    return m;
}
void clear(Waiting* waiting) { waiting->clear(); }
void destruct(MissionTexts* m) {
    m->table = ::game::exe::vtable::MissionTexts;
    call(exe::fn::other::BSP_NarrativeCallbackHolder_Destruct, &m->unknown38Table);
    call(exe::fn::other::BSP_CountdownCallbackHolder_Destruct, &m->lengthsTable);
    m->waiting.destroy();
}
void reset(MissionTexts* m) { m->unknown3C = m->isShown = 0; }
s32 count(const MissionTexts* m) { return m->isShown ? m->waiting.count + 1 : m->waiting.count; }                          // with the one on the screen
Waiting::Node* makeNode(Waiting::Node* next, Waiting::Node* previous, const MissionText* text) {
    auto* node = static_cast<Waiting::Node*>(::game::allocate(sizeof(Waiting::Node)));
    setRef(node->next, next);
    setRef(node->previous, previous);
    call(exe::fn::other::BSP_NarrativeEntry_CopyConstruct, &node->value, {text});
    return node;
}
void insert(MissionTexts* m, Waiting::Node* before, const String* text, const String* function, ScriptArguments* arguments) {                 // the arguments belong to the list from now on
    MissionText& added = m->waiting.insert(before, MissionText{::game::exe::vtable::MissionText, {}, {}, {}});
    added.text.assign(*text);
    added.function.assign(*function);
    setRef(added.arguments, arguments);
}
void add(MissionTexts* m, const String* text, const String* function, ScriptArguments* arguments) { insert(m, m->waiting.head.get(), text, function, arguments); }
void addAsNext(MissionTexts* m, const String* text, const String* function, ScriptArguments* arguments) {                 // unless it is the next one already
    const auto* first = m->waiting.head->next.get();
    if (!m->waiting.isEmpty() && ::game::sameName(first->value.text, *text) && ::game::sameName(first->value.function, *function)) return;
    insert(m, m->waiting.head->next.get(), text, function, arguments);
}
void replaceAll(MissionTexts* m, const String* text, const String* function, ScriptArguments* arguments) {
    m->waiting.clear();
    add(m, text, function, arguments);
}

// ---- on the screen. The answer: how many seconds the text needs
float start(MissionTexts* m, const String* text, const String* function, ScriptArguments* arguments) {
    m->isShown = 1;
    call(exe::fn::hud::BSP_HudNarrativeScreen_ShowText, hudScreen(kNarrativeScreen), {text, &m->appears, &m->stays, &m->goes});
    m->unknown18 = 0;
    m->seconds = 0;
    m->function.assign(*function);
    setRef(m->arguments, arguments);
    const WorkingPrecision kept;
    return static_cast<float>(kept(static_cast<double>(m->appears) + m->stays) + m->goes);
}
void end(MissionTexts* m) {
    call(exe::fn::hud::BSP_HudNarrativeScreen_HideText, hudScreen(kNarrativeScreen));
    if (!m->function.isEmpty()) {
        ScriptArguments* arguments = m->arguments.get();
        m->arguments.address = 0;
        call(exe::fn::menu::callLua, ofGame<Ref<void>>(0x1A08).get(), {0, &m->function, arguments, 0, -1});
        deleteArguments(arguments);
    }
    m->isShown = 0;
}

// ---- in a network game the host tells the text to the player it is for
struct Player { GAP(00, 09); u8 isComputer; GAP(0A, 50); Ref<void> peer; };                                                // ? isComputer
AT_OFFSET(Player, isComputer, 0x9); AT_OFFSET(Player, peer, 0x50);
struct MissionInfoMessage { u32 unknown00[6]; String text; };
static_assert(sizeof(MissionInfoMessage) == 0x20);
struct GameFields { GAP(00, 18CC); Ref<Player> players[8]; s32 localPlayer; };
AT_OFFSET(GameFields, players, 0x18CC); AT_OFFSET(GameFields, localPlayer, 0x18EC);
void tellPlayer(MissionTexts* m, s32 player, const String* text) {
    const Player* to = ofGame<Ref<Player>>(offsetof(GameFields, players) + sizeof(Ref<Player>) * player).get();
    if (!to->isComputer && to->peer) {
        MissionInfoMessage message{};
        call(exe::fn::script::BSP_SessionMessage_MISSIONINFO_Construct, &message, {text});
        call(exe::fn::mission::sendToPeer, &ofGame<u32>(0x1EF0), {to->peer, &message});
        call(exe::fn::network::BSP_SessionMessage53_Destroy, &message);
    }
    if (ofGame<s32>(offsetof(GameFields, localPlayer)) != player) return;
    const OwnedString noFunction;
    add(m, text, &noFunction, nullptr);
}
void receive(const MissionInfoMessage* message) {
    auto* texts = ofGame<Ref<MissionTexts>>(0x21E8).get();
    if (!texts) return;
    const OwnedString noFunction;
    add(texts, &message->text, &noFunction, nullptr);
}

x32::Rep rows[] = {
    MENU_ROW(::game::exe::fn::menu::MissionNarrative_Construct, construct),
    MENU_ROW(::game::exe::fn::menu::MissionNarrative_Destruct, destruct),
    MENU_ROW(::game::exe::fn::menu::MissionNarrative_Reset, reset),
    MENU_ROW(::game::exe::fn::missionNarrative::size, count),
    MENU_ROW(::game::exe::fn::other::BSP_NarrativeList_Clear, clear),
    MENU_STDCALL(::game::exe::fn::other::BSP_NarrativeList_BuyNode, makeNode),
    MENU_ROW(::game::exe::fn::mission::appendNarrative, add),
    MENU_ROW(::game::exe::fn::narrativeList::pushFrontUnlessSame, addAsNext),
    MENU_ROW(::game::exe::fn::narrativeList::replaceAll, replaceAll),
    MENU_ROW(::game::exe::fn::menu::startText, start),
    MENU_ROW(::game::exe::fn::menu::endText, end),
    MENU_ROW(::game::exe::fn::missionNarrative::sendToPlayer, tellPlayer),
    MENU_ROW(::game::exe::fn::script::BSP_MissionNarrative_ApplyMissionInfoMessage, receive),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00734CE0 = game::entryOf<x32::CC_THISCALL, &::menu::clear>(); extern "C" void k3_00734CE0(x32::Cpu& c) { k3a_00734CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007342B0 = game::entryOf<x32::CC_STDCALL, &::menu::makeNode>(); extern "C" void k3_007342B0(x32::Cpu& c) { k3a_007342B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734870 = game::entryOf<x32::CC_THISCALL, &::menu::add>(); extern "C" void k3_00734870(x32::Cpu& c) { k3a_00734870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007349C0 = game::entryOf<x32::CC_THISCALL, &::menu::addAsNext>(); extern "C" void k3_007349C0(x32::Cpu& c) { k3a_007349C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734E50 = game::entryOf<x32::CC_THISCALL, &::menu::replaceAll>(); extern "C" void k3_00734E50(x32::Cpu& c) { k3a_00734E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00733BB0 = game::entryOf<x32::CC_THISCALL, &::menu::start>(); extern "C" void k3_00733BB0(x32::Cpu& c) { k3a_00733BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734140 = game::entryOf<x32::CC_THISCALL, &::menu::end>(); extern "C" void k3_00734140(x32::Cpu& c) { k3a_00734140(c); }   // K3 direct target
