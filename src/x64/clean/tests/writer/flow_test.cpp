// flow_test.cpp - own/mission/game_flow.cpp against the game. The fields are named by their place: the test must not trust the struct that it checks.
#include "mission_world.h"

namespace test {
namespace {
template <int N> void note(Cpu& c);                                       // a game function that only says what it got
struct Known { u32 function; const char* name; int arguments; bool isFloat; };
const Known kKnown[] = {
    {::game::exe::fn::mission::pauseSoundClass, "pause class", 2, false}, {::game::exe::fn::mission::setLoudness, "loudness", 1, true}, {::game::exe::fn::mission::pauseDialogs, "dialogs", 1, false}, {::game::exe::fn::mission::openPauseMenu, "open", 0, false},
    {::game::exe::fn::mission::closePauseMenu, "close", 0, false}, {::game::exe::fn::mission::nextTutorialStep, "tutorial", 0, false}, {::game::exe::fn::input::update, "input", 1, true}, {::game::exe::fn::mission::refreshInput, "refresh", 0, false},
    {::game::exe::fn::mission::showMissionHud, "hud", 1, false}, {::game::exe::fn::mission::releaseDynamics, "dynamics", 0, false}, {::game::exe::fn::mission::applyActivations, "activations", 0, false}, {::game::exe::fn::mission::listLocalUnits, "list", 0, false},
    {::game::exe::fn::mission::whenFilmEnds, "when", 1, false}, {::game::exe::fn::mission::changeSounds, "sounds", 1, false}, {::game::exe::fn::mission::releaseResult, "result", 0, false}, {::game::exe::fn::mission::reloadMission, "reload", 0, false},
    {::game::exe::fn::mission::closeMenus, "menus", 0, false}, {::game::exe::fn::mission::leaveSession, "leave", 0, false}, {::game::exe::fn::mission::showTitle, "title", 0, false}, {::game::exe::fn::mission::clearUnitLinks, "links", 0, false},
    {::game::exe::fn::mission::setListener, "listener", 1, false}, {::game::exe::fn::mission::shareUnits, "share", 1, false}, {::game::exe::fn::camera::setValue1C4, "camera", 1, true},
};
u8* base;                                                                 // the game object
std::string where(u32 address) {                                          // an address in the game object as a distance
    const u32 at = address - addressOf(base);
    return at < 0x8000 ? say("+%X", at) : say("%X", address);
}
template <int N> void note(Cpu& c) {
    const Known& known = kKnown[N];
    notes() += std::string(known.name) + " " + where(c.ecx);
    for (int i = 0; i < known.arguments; ++i) {
        const u32 word = argument(c, i);
        notes() += known.isFloat ? " " + about(std::bit_cast<float>(word)) : N == 0 && i == 1 ? say(" %u", word & 0xFF) : N == 2 ? say(" %u", word & 0xFF) : " " + where(word);
    }
    notes() += "; ";
    leave(c, known.arguments);
}
template <int... N> void standInAll(std::integer_sequence<int, N...>) { (standIn(kKnown[N].function, note<N>), ...); }
void findClass(Cpu& c) { const std::string name = describe(*x32::gp<String>(argument(c, 0))); notes() += "find " + name + "; "; leave(c, 1, static_cast<u32>(name.size())); }
void vibration(Cpu& c) { notes() += say("vibration %u; ", c.ecx & 0xFF); leave(c, 0); }
void hidePanels(Cpu& c) {
    notes() += say("panels %u:", argument(c, 1) & 0xFF);
    for (s32 panel : *x32::gp<Vector<s32>>(argument(c, 0))) notes() += say(" %d", panel);
    notes() += "; ";
    leave(c, 2);
}
void checkPlayers(Cpu& c) { notes() += "players; "; if (x32::m32(c.ecx + 0x600) == 1) x32::m32(c.ecx + 0x5D4) = 2; leave(c, 0); }
void playFilm(Cpu& c) { notes() += "film " + describe(*x32::gp<String>(argument(c, 0))) + say(" %u ", argument(c, 1)) + about(std::bit_cast<float>(argument(c, 2))) + say(" %u; ", argument(c, 3)); leave(c, 4); }
void createUnit(Cpu& c) { notes() += say("create %X %u %u %u ", c.ecx, argument(c, 0), argument(c, 1), argument(c, 2)) + about(std::bit_cast<float>(argument(c, 3))) + "; "; leave(c, 4, 777); }
u32 promptAddress, inputAddress, configAddress;
void prompt(Cpu& c) { leave(c, 0, promptAddress); }
void input(Cpu& c) { leave(c, 0, inputAddress); }
void config(Cpu& c) { leave(c, 0, configAddress); }
void step(Cpu& c) { notes() += "step " + about(std::bit_cast<float>(argument(c, 0))) + "; "; leave(c, 1); }
void letsLook(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 4)); }
void isA(Cpu& c) { leave(c, 1, x32::m32(c.ecx + 8) >> argument(c, 0) & 1); }
void ear(Cpu& c) { leave(c, 0, c.ecx == 0 ? 0 : x32::m32(c.ecx + 12)); }

struct Scene {
    World world;
    u8 *lobby, *tutorial, *map;
    template <class T = u32> T& at(u32 place) const { return *reinterpret_cast<T*>(base + place); }
    static u32 block(u32 size) { return addressOf(fresh<u8>(static_cast<s32>(size))); }
    explicit Scene(Random& r) : world(r) {
        base = reinterpret_cast<u8*>(std::memset(allocate(0x7200), 0, 0x7200));                       // World makes a smaller one
        std::memcpy(base, world.game, 0x2400);
        world.game = reinterpret_cast<Game*>(base);
        world.game->localPlayer = r.below(3);
        game::global<u32>(::game::exe::var::theGame) = addressOf(base);
        at<s32>(0x5D4) = r.chance(60) ? 13 : r.chance(50) ? 16 : r.below(17);
        const u32 blocks = 1 << r.below(3);
        at(0x5DC) = block(4 * blocks); at(0x5E0) = blocks; at(0x5E4) = r.below(static_cast<int>(4 * blocks)); at(0x5E8) = r.chance(50) ? 0 : 1 + r.below(static_cast<int>(4 * blocks) - 1);
        for (u32 i = 0; i < blocks; ++i) {
            u32* states = fresh<u32>(4);
            x32::m32(at(0x5DC) + 4 * i) = addressOf(states);
            for (int n = 0; n < 4; ++n) states[n] = r.chance(40) ? 16 : r.below(17);
        }
        lobby = fresh<u8>(0xA00);
        *reinterpret_cast<u32*>(lobby + 0x98C) = r.below(2);
        static const char* const kFiles[] = {"", "universe/Scenes/missions/IJN/ijn_01.scn", "x/usn/a.scn", "x/Multi/b", "x/TrainingGrounds/c", "/traininggrounds/", "/ijn/multi/", "/Usn/", "/USN/IJN/", "/multi/"};
        reinterpret_cast<String*>(lobby + 0x90C)->assign(kFiles[r.below(10)]);
        if (r.chance(90)) at(0x5FC) = addressOf(lobby);
        at(0x600) = r.below(2);
        at<u8>(0x608) = r.below(2); at(0x614) = r.below(10); at<u8>(0x61C) = r.chance(20); at<u8>(0x61F) = r.below(2); at<u8>(0x620) = r.below(2);
        at<u8>(0x634) = r.below(2); at<u8>(0x635) = r.below(2); at<u8>(0x218C) = r.chance(30); at<u8>(0x2180) = 1; at<float>(0x21F0) = 7; at<u8>(0x5EC) = 0;
        for (u32 place = 0x1EE1; place < 0x1EE6; ++place) at<u8>(place) = 5;
        at(0x30) = 0x3030;
        at(0x19FC) = r.chance(85) ? 0x1234 : 0;
        u32* worldTable = fresh<u32>(4); worldTable[3] = hostFunction(step);
        u32* scene = fresh<u32>(1); scene[0] = addressOf(worldTable); at(0x19CC) = addressOf(scene);
        if (r.chance(80)) {
            auto* result = fresh<u8>(0x40);
            *reinterpret_cast<float*>(result + 8) = r.number(0, 1);
            reinterpret_cast<String*>(result + 0x14)->assign(someName(r));
            result[0x21] = r.below(2);
            at(0x7188) = addressOf(result);
        }
        u8* hud = fresh<u8>(0x100);
        auto part = [&](u32 place) -> u32& { return *reinterpret_cast<u32*>(hud + place); };
        tutorial = fresh<u8>(0x30);
        u32* lookTable = fresh<u32>(15); lookTable[14] = hostFunction(letsLook);
        u32* look = fresh<u32>(2); look[0] = addressOf(lookTable); look[1] = r.below(2);
        *reinterpret_cast<u32*>(tutorial + 0x20) = addressOf(look);
        map = fresh<u8>(8); map[4] = r.below(2);
        part(0xA8) = addressOf(tutorial); part(0xD8) = 0xD8; part(0xE8) = r.chance(80) ? addressOf(map) : 0;
        game::global<u32>(::game::exe::var::view) = r.chance(85) ? addressOf(hud) : 0;
        promptAddress = block(0x300); x32::gp<u8>(promptAddress)[0x25C] = r.chance(15);
        inputAddress = block(0x40); configAddress = block(0x200);
        for (int i = 0; i < 4; ++i) x32::gp<float>(configAddress + 0xF4)[i] = r.number(0.3f, 2);
        game::global<u32>(::game::exe::var::mission::sounds) = 0x50; game::global<u32>(::game::exe::var::mission::dialogs) = 0x51; game::global<u32>(::game::exe::var::moviePlayer) = 0x52; game::global<u32>(::game::exe::var::ship::updateSubmarine) = 0x53; game::global<u32>(::game::exe::var::mission::unitStock) = 0x54;
        game::global<u8>(::game::exe::var::settings::padShaking) = r.below(2); game::global<float>(::game::exe::var::mission::loudness) = r.number(0, 1); game::global<float>(::game::exe::var::settings::debugCameraValue) = r.number(0.5f, 2);
        game::global<u8>(::game::exe::var::mission::pausedForWindow) = r.below(2); game::global<u8>(::game::exe::var::mission::windowIsAway) = 7;
        u32* table = fresh<u32>(90); table[23] = hostFunction(isA); table[6] = hostFunction(ear);
        for (int i = 0; i < 6; ++i) {
            Unit* unit = world.units[i].get();
            auto* big = static_cast<u8*>(std::memset(allocate(0x400), 0, 0x400));
            std::memcpy(big, unit, std::min<size_t>(sizeof(Unit), 0x400));
            setRef(world.units[i], reinterpret_cast<Unit*>(big));
            auto* words = reinterpret_cast<u32*>(big);
            words[0] = addressOf(table); words[2] = (r.below(2) << 5) | (r.below(2) << 15) | (r.below(2) << 24); words[3] = 0x900 + i;
        }
        for (int i = 0; i < 6; ++i) x32::m32(world.units[i].address + 0x3D0) = r.chance(80) ? addressOf(world.unit(r)) : 0;
        notes().clear();
    }
    std::string show() const {                                            // every byte of the game object, the queue and the globals
        std::string s;
        static std::vector<u8> before;
        u32 hash = 2166136261u;
        for (u32 i = 0; i < 0x7200; ++i) hash = (hash ^ base[i]) * 16777619u;
        for (u32 i = 0; i < 0x900; ++i) hash = (hash ^ lobby[i]) * 16777619u;
        s = say("%08X state %d queue %u %u mode %d paused %u %u menu %u ", hash, at<s32>(0x5D4), at(0x5E4), at(0x5E8), at<s32>(0x614), at<u8>(0x634), at<u8>(0x635), at<u8>(0x61F));
        for (int i = 0; i < 8; ++i) s += say("%d", world.game->players[i]->side);
        s += say(" %u prompt %u input %u window %u %u listen %X ", x32::m32(world.game->players[world.game->localPlayer].address + 0x10), x32::gp<u8>(promptAddress)[0x261], x32::m32(inputAddress + 0x20), game::global<u8>(::game::exe::var::mission::pausedForWindow), game::global<u8>(::game::exe::var::mission::windowIsAway), game::global<u32>(::game::exe::var::shipUnit::controlledUnit));
        s += say("%d ", world.numberOf(x32::gp<Unit>(game::global<u32>(::game::exe::var::playerObject))));
        for (u32 i = 0; i < at(0x5E0); ++i) for (u32 n = 0; n < 4; ++n) if (x32::m32(at(0x5DC) + 4 * i)) s += say("%d,", x32::m32(x32::m32(at(0x5DC) + 4 * i) + 4 * n));
        return s + " " + notes();
    }
};
template <class Make> void onFlow(const char* name, u32 function, Make make) { compare(name, function, 300, [=](Run& run, Random& r) { Scene s(r); make(run, r, s); return s.show(); }); }
void flowTests() {
    resetGlobals = true;
    standInAll(std::make_integer_sequence<int, sizeof(kKnown) / sizeof(kKnown[0])>());
    standIn(::game::exe::fn::mission::findSoundClass, findClass); standIn(::game::exe::fn::input::setPadShaking, vibration); standIn(::game::exe::fn::mission::hidePanels, hidePanels); standIn(::game::exe::fn::mission::checkPlayers, checkPlayers); standIn(::game::exe::fn::mission::playFilm, playFilm);
    standIn(::game::exe::fn::mission::createUnit, createUnit); standIn(::game::exe::fn::mission::promptScreen, prompt); standIn(::game::exe::fn::input::get, input); standIn(::game::exe::fn::score::settings, config);
    onFlow("setPaused", 0x4CD0F0, [](Run& run, Random& r, Scene&) { run(0x4CD0F0, base, {r.below(2), r.below(2), r.below(2)}); });
    onFlow("pauseForWindow", 0x4CEB40, [](Run& run, Random& r, Scene& s) { if (!game::global<u32>(::game::exe::var::view)) s.at<s32>(0x5D4) = 1; run(0x4CEB40, static_cast<u32>(r.below(2))); });
    onFlow("Flow::setMenuOpen", 0x4D95F0, [](Run& run, Random& r, Scene& s) { if (!game::global<u32>(::game::exe::var::view)) s.at<u8>(0x620) = 0; run(0x4D95F0, base, {r.below(2)}); });
    onFlow("setMode", 0x4BC890, [](Run& run, Random& r, Scene&) { run(0x4BC890, base, {r.chance(40) ? 7 : r.below(10), r.below(2)}); });
    onFlow("Flow::enterMission", 0x4DA6C0, [](Run& run, Random&, Scene&) { run(0x4DA6C0, base); });
    onFlow("Flow::endMission", 0x4D7EA0, [](Run& run, Random&, Scene&) { run(0x4D7EA0, base); });
    onFlow("Flow::campaign", 0x4BFFA0, [](Run& run, Random&, Scene&) { run(0x4BFFA0, base); notes() += say("campaign %d", run.result); });
    onFlow("requestState", 0x4D7920, [](Run& run, Random& r, Scene&) { run(0x4D7920, base, {r.below(17)}); });
    onFlow("restart", 0x4D7940, [](Run& run, Random&, Scene&) { run(0x4D7940, base); });
    onFlow("backToTitle", 0x4DB220, [](Run& run, Random&, Scene&) { run(0x4DB220, base); });
    onFlow("forgetStates", 0x4C88A0, [](Run& run, Random&, Scene&) { run(0x4C88A0, base); });
    onFlow("setMission", 0x4C89A0, [](Run& run, Random& r, Scene& s) { run(0x4C89A0, base, {newText(someName(r))}); notes() += describe(s.world.game->mission); });
    onFlow("forgetLocalUnits", 0x4BFDF0, [](Run& run, Random&, Scene&) { run(0x4BFDF0, base); });
    onFlow("controlUnit", 0x4C0890, [](Run& run, Random& r, Scene& s) { run(0x4C0890, r.chance(10) ? nullptr : s.world.unit(r)); });
    onFlow("createUnit", 0x4C6BE0, [](Run& run, Random& r, Scene&) { run(0x4C6BE0, base, {r.below(9), r.below(9), r.below(9), r.number(0, 6)}); notes() += say("%u", run.result); });
    onFlow("Flow::setView", 0x4DC940, [](Run& run, Random& r, Scene&) { run(0x4DC940, base, {r.number(0.1f, 1), r.below(4)}); });
    resetGlobals = false;
}
Group group("flow", flowTests);
}  // namespace
}  // namespace test
