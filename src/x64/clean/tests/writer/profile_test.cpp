// profile_test.cpp - own/mission/profile*.cpp against the game.
#include "score_world.h"
#include "script_world.h"
#include "../../own/mission/profile.h"

namespace test {
namespace {
constexpr u32 kAppendToFile = 0xBD49B0;                                 // (storage, text) end of the file that is being written
const char* sentence(Random& random) {
    static const char* const kTexts[] = {"", "Captain", "captain", "A name that is longer than the thirty-one letters", "USN03", "IJN07"};
    return kTexts[random.below(6)];
}
void clearProfile(Profile& p) { std::memset(static_cast<void*>(&p), 0, sizeof p); }
// made by our own construct, which is compared with the game's in the first test
Profile* newProfile(Random& r) {
    Profile& p = profile();
    clearProfile(p);
    p.construct();
    for (String* text : {&p.saveName, &p.name, &p.displayName, &p.selectedMission}) text->assign(sentence(r));
    for (Names* names : {&p.unlocks, &p.newUnlocks, &p.seenUnlocks}) for (int i = r.below(4); i-- > 0;) names->insert(*newText(someName(r)), NameOrder());
    for (int i = r.below(4); i-- > 0;) { Checkpoint& c = p.checkpointOf(*newText(someName(r))); c.difficulty = r.below(9); c.unlockFrom = r.below(9); c.unlockTo = r.below(9); c.unlockName.assign(sentence(r)); }
    if (r.chance(30)) p.achievements.clear();
    for (int i = r.below(4); i-- > 0;) valueOf(p.achievements, awardName(r)) = r.below(9);
    for (int i = r.below(4); i-- > 0;) p.bonusNames.append(*newText(someName(r)));
    for (int i = r.below(3); i-- > 0;) p.newBonuses.append({*newText(someName(r)), *newText("text"), *newText("picture"), 5});
    for (int i = r.below(4); i-- > 0;) p.seenHints.append(*newText(someName(r)));
    for (int i = r.below(3); i-- > 0;) p.unknownCC.append(*newText(someName(r)));
    if (r.chance(50)) { p.lobbyFilters.clear(); p.filterCount = r.below(5); for (int i = 0; i < p.filterCount; ++i) p.lobbyFilters.append(static_cast<u8>(r.below(2))); }
    p.filterPlayers = r.below(9); p.filterFreeSlots = r.below(9); p.filterLatency = r.below(9);
    p.hasVoice = static_cast<u8>(r.below(2));
    p.difficulty = r.below(3); p.selectedDifficulty = r.below(3); p.japaneseNoseArt = r.below(9); p.alliedNoseArt = r.below(9); p.version = r.below(4); p.dropRateTC = r.below(9); p.dropRateDC = r.below(9);
    p.unknownD8 = 3; p.unknownDC = 4;
    p.progress->missionOf(*newText(someName(r))).count = 3;
    fill(r, p.progress->bestAlone);
    fill(r, p.progress->sumOnline);
    for (PlayedMission& m : p.progress->missions) m.sum.isMultiplayer = 0;
    notes().clear();
    return &p;
}
std::string show(const String& s) { return describe(s); }
std::string show(u8 b) { return say("%u", b); }
std::string show(const NamedCheckpoint& c) { return describe(c.mission) + say("%d/%d/%d", c.checkpoint.difficulty, c.checkpoint.unlockFrom, c.checkpoint.unlockTo) + describe(c.checkpoint.unlockName); }
template <class T> std::string showList(const List<T>& list) {
    if (!list.head) return "gone ";
    std::string s = say("%d[", list.count);
    for (const T& item : list) s += show(item) + " ";
    return s + "] ";
}
std::string names(const Names& tree) { if (!tree.head) return "gone "; std::string s = "{"; for (const String& n : tree) s += describe(n); return s + say("}%d ", tree.count); }
std::string show(Profile& p, bool withTexts = true) {
    std::string s = say("%X ", p.table) + showList(p.seenHints) + showList(p.lobbyFilters) + say("%d %d %d %d score %d ", p.filterPlayers, p.filterFreeSlots, p.filterLatency, p.filterCount, p.onlineScore);
    if (withTexts) s += describe(p.saveName) + describe(p.name) + describe(p.displayName) + describe(p.selectedMission);
    s += names(p.unlocks) + names(p.newUnlocks) + names(p.seenUnlocks);
    if (p.checkpoints.head) for (const NamedCheckpoint& c : p.checkpoints) s += show(c);
    if (p.achievements.head) s += show(p.achievements);
    s += say("bonus %d:", p.bonusNames.size());
    for (const String& b : p.bonusNames) s += describe(b);
    for (const Bonus& b : p.newBonuses) s += describe(b.title) + describe(b.text) + describe(b.picture) + say("%d", b.unknown18);
    s += showList(p.unknownCC) + say("%u %d %d %d %d %d %d %d %d %d ", p.hasVoice, p.difficulty, p.selectedDifficulty, p.unknownD8, p.unknownDC, p.japaneseNoseArt, p.alliedNoseArt, p.version, p.dropRateTC, p.dropRateDC);
    s += say("shown %.32s game %X back %u ", theGame().onlineName, game::global<u32>(::game::exe::var::mission::whenDone), game::global<u8>(::game::exe::var::mission::rewritesCheckpoint)) + notes();
    notes().clear();
    if (p.progress) { for (PlayedMission& m : p.progress->missions) m.sum.isMultiplayer = 0; s += show(*p.progress.get()); }
    return s;
}

// the names of the exe: a real file uses them as keys, with made-up ones its counts would not be found
void makeRealNames() {
    static const char* const kParties[] = {"OWN", "ENEMY", "NEUTRAL", "UNKNOWN"};
    static const char* const kCategories[] = {"mothership", "destroyer", "torpedoboat", "battleship", "cruiser", "cargo", "landingship", "levelbomber", "divebomber", "torpedobomber", "fighter", "reconplane", "kamikaze", "submarine", "landvehicle", "landfort", "airfield", "shipyard", "path"};
    for (int i = 0; i < 4; ++i) setRef((&game::global<Ref<char>>(::game::exe::var::mission::partyNames))[i], newText(kParties[i])->characters.get());
    for (int i = 0; i < 19; ++i) setRef((&game::global<Ref<char>>(::game::exe::var::ship::categoryNamed))[i], newText(kCategories[i])->characters.get());
}

// ---- stand-ins
List<String>* hintsOfMission;
void seenHints(Cpu& c) { leave(c, 0, addressOf(hintsOfMission)); }
void manager(Cpu& c) { leave(c, 0, 0x2000); }
template <int NAME> void told(Cpu& c) { notes() += say("%c%c ", NAME >> 8, NAME & 255); leave(c, 0); }
void afterStorage(Cpu& c) { notes() += say("then %X; ", c.ecx); leave(c, 0); }
template <int ARGUMENTS> void request(Cpu& c) { notes() += say("storage %d ", ARGUMENTS) + describe(textArgument(c, 0)) + "; "; leave(c, ARGUMENTS); }
void writeSettings(Cpu& c) { notes() += say("settings %X %X; ", x32::m32(argument(c, 0)), x32::m32(argument(c, 0) + 4)); leave(c, 1); }
void hasFile(Cpu& c) { notes() += "file? "; leave(c, 2, x32::gp<u8>(c.ecx)[0x30]); }
void done(Cpu& c) { notes() += "done; "; leave(c, 0); }

template <class Make> void onProfile(const char* name, u32 function, Make make) {
    compare(name, function, 60, [=](Run& run, Random& r) {
        World world(r);
        newStore();
        makeNames();
        world.game->saveVersion = 8;
        hintsOfMission = fresh<List<String>>();
        hintsOfMission->construct();
        if (r.chance(60)) hintsOfMission->append(*newText("seen now"));
        u8* storage = fresh<u8>(0x40);
        u32* table = fresh<u32>(8);
        table[7] = hostFunction(hasFile);
        *reinterpret_cast<u32*>(storage) = addressOf(table);
        storage[8] = static_cast<u8>(r.below(3)); storage[0x21] = static_cast<u8>(r.below(2)); storage[0x30] = static_cast<u8>(r.below(2));
        game::global<u32>(::game::exe::var::mission::storage) = addressOf(storage);
        game::global<u32>(::game::exe::var::mission::whenDone) = r.chance(50) ? hostFunction(done) : 0;
        game::global<u8>(::game::exe::var::mission::rewritesCheckpoint) = 0;
        return make(run, r, *newProfile(r));
    });
}
template <class... A> void simple(const char* name, u32 function, bool hasResult = false) {
    onProfile(name, function, [=](Run& run, Random&, Profile& p) { run(function, &p); return (hasResult ? say("= %d ", run.result & 0xFF) : "") + show(p); });
}
void profiles() {
    standIn(::game::exe::fn::mission::hintsOwner, seenHints); standIn(::game::exe::fn::mission::checkpoints, manager);
    standIn(::game::exe::fn::mission::refreshCheckpoint, told<'r' * 256 + 'c'>); standIn(::game::exe::fn::mission::clearCheckpoint, told<'c' * 256 + 'c'>);
    standIn(::game::exe::fn::mission::resetControls, told<'c' * 256 + 'o'>); standIn(::game::exe::fn::mission::resetGameSettings, told<'g' * 256 + 'a'>);
    standIn(::game::exe::fn::mission::afterStorage, afterStorage); standIn(::game::exe::fn::mission::writeSettings, writeSettings);
    standIn(::game::exe::fn::mission::storageWriteTwo, request<1>); standIn(::game::exe::fn::mission::storageWriteOne, request<2>); standIn(::game::exe::fn::mission::storageRead, request<2>);

    onProfile("Profile::construct", 0x7FEE20, [](Run& run, Random&, Profile& p) { clearProfile(p); run(0x7FEE20, &p); return show(p); });
    onProfile("Profile::destruct", 0x7FD8A0, [](Run& run, Random&, Profile& p) { run(0x7FD8A0, &p); return show(p, false); });
    onProfile("Profile::destructAndDelete", 0x7FEFC0, [](Run& run, Random&, Profile& p) { run(0x7FEFC0, &p, {0}); return show(p, false); });
    simple("Profile::reset", 0x7FDB20);
    onProfile("Profile::setName", 0x7F9290, [](Run& run, Random& r, Profile& p) { run(0x7F9290, &p, {newText(sentence(r))}); return show(p); });
    onProfile("Profile::setDisplayName", 0x7F9340, [](Run& run, Random& r, Profile& p) { run(0x7F9340, &p, {newText(sentence(r))}); return show(p); });
    simple("Profile::hasSaveName", 0x7F8CA0, true);
    simple("Profile::clearSaveName", 0x7F8F00);
    simple("Profile::hasNewUnlock", 0x7F93F0, true);
    onProfile("Profile::addBonus", 0x7FCBC0, [](Run& run, Random& r, Profile& p) { run(0x7FCBC0, &p, {newText(someName(r)), newText("one"), newText("two"), newText("three")}); return show(p); });
    onProfile("checkpointIn", 0x7FBED0, [](Run& run, Random& r, Profile& p) { run(0x7FBED0, &p.checkpoints, {newText(someName(r))}); return say("%d ", *x32::gp<s32>(run.result)) + show(p); });
    onProfile("setCheckpoint", 0x7FC2C0, [](Run& run, Random& r, Profile& p) { const String* name = newText(sentence(r)); run(0x7FC2C0, &p, {newText(someName(r)), r.below(9), r.below(9), r.below(9), name->length, name->characters.address}); return show(p); });
    onProfile("eraseCheckpoint", 0x7FBE10, [](Run& run, Random& r, Profile& p) { run(0x7FBE10, &p, {newText(someName(r))}); return show(p); });
    onProfile("copyCheckpoint", 0x7FC490, [](Run& run, Random& r, Profile& p) { Checkpoint* to = fresh<Checkpoint>(); run(0x7FC490, &p, {to, newText(someName(r))}); return say("%d %d %d %d ", run.result == addressOf(to), to->difficulty, to->unlockFrom, to->unlockTo) + describe(to->unlockName) + show(p); });
    onProfile("Profile::write", 0x7F9540, [](Run& run, Random&, Profile& p) { run(0x7F9540, &p, {newArchive(true)}); return show(p); });
    onProfile("Profile::read", 0x7FDF00, [](Run& run, Random& r, Profile& p) {
        p.write(*newArchive(true));
        auto& parts = open.back()->parts.back()->parts;
        for (const char* optional : {"DropRateTC", "Bonus", "SavedLobbyFilters", "Achievements", "JapanNoseArt", "Version"})
            if (r.chance(20)) std::erase_if(parts, [=](const Part* part) { return part->name == optional; });
        notes().clear();
        run(0x7FDF00, newProfile(r), {newArchive(false)});
        return show(p);
    });
    onProfile("onFirstFileOpen", 0x7FA670, [](Run& run, Random&, Profile& p) { run(0x7FA670, 0); return show(p); });
    onProfile("onProfileOpen", 0x7FA120, [](Run& run, Random&, Profile& p) { 
        x32::m32(game::global<u32>(::game::exe::var::mission::storage) + 8) = 1;             // the other way needs the real file writer: see Profile::write
        run(0x7FA120, 0); return show(p); });
    onProfile("Profile::requestRead", 0x7FF100, [](Run& run, Random& r, Profile& p) { run(0x7FF100, &p, {newText(sentence(r)), r.chance(50) ? hostFunction(done) : 0}); return show(p); });
    onProfile("Profile::requestWrite", 0x7FA710, [](Run& run, Random& r, Profile& p) { run(0x7FA710, &p, {newText(sentence(r)), 0x1234, r.below(2)}); return show(p); });
    onProfile("Profile::requestWriteAgain", 0x7FA1B0, [](Run& run, Random& r, Profile& p) { run(0x7FA1B0, &p, {r.below(2), r.chance(50) ? hostFunction(done) : 0}); return show(p); });

    resetGlobals = true;
    standIn(kAppendToFile, appendToFile);
    // a made-up profile through the game's writer of text, and back through its reader
    const auto writer = [] { fileWritten().clear(); auto* w = fresh<FileWriter>(); w->table = ::game::exe::vtable::FileWriter; return w; };
    onProfile("a file, written", 0x7F9540, [=](Run& run, Random&, Profile& p) { run(0x7F9540, &p, {writer()}); notes().clear(); return fileWritten(); });
    onProfile("a file, written, read and written again", 0x7F9540, [=](Run& run, Random&, Profile& p) {
        p.progress->missions.clear();                                     // names of categories are made up here, so maps in maps have no text of their own
        run(0x7F9540, &p, {writer()});
        const std::string first = fileWritten();
        newState(*World::current);
        test::run(first);
        clearProfile(p);
        p.construct();
        run(0x7FDF00, &p, {newReader(*World::current)});
        run(0x7F9540, &p, {writer()});
        notes().clear();
        return first == fileWritten() ? "the same " + first : "CHANGED " + first + fileWritten();
    });
    // copies of real files
    const auto names = realSaves("player", ".lua");
    if (names.empty()) std::printf("no copies of real saves\n");
    for (const std::string& name : names) {
        const std::string file = realSave(name.c_str());
        std::printf("%s, %zu bytes of text\n", name.c_str(), file.size());
        const auto withFile = [&file](Run& run, Random& r, u32 function, bool writes) {
            World world(r);
            newState(world);
            makeRealNames();
            hintsOfMission = fresh<List<String>>();
            hintsOfMission->construct();
            test::run(file);
            Profile& p = profile();
            clearProfile(p);
            p.construct();
            if (!writes) run(function, &p, {newReader(world)});
            else {
                p.read(*static_cast<const Archive*>(newReader(world)));
                fileWritten().clear();
                auto* writer = fresh<FileWriter>();
                writer->table = ::game::exe::vtable::FileWriter;
                run(function, &p, {writer});
            }
            notes().clear();
            return &p;
        };
        compare("a real profile, read", 0x7FDF00, 2, [=](Run& run, Random& r) { return show(*withFile(run, r, 0x7FDF00, false)); });
        compare("a real profile, read and written", 0x7F9540, 2, [=](Run& run, Random& r) { withFile(run, r, 0x7F9540, true); return fileWritten(); });
        compare("the written file is the one that was read", 0, 2, [=](Run& run, Random& r) { withFile(run, r, 0x7F9540, true); if (run.own) return fileWritten();
            const size_t name = file.find("[\"Name\"] = \"") + 12;          // the game does not read it: it knows the name from elsewhere, a new profile has this one
            return std::string(file).replace(name, file.find('"', name) - name, "globals.newplayer"); });
    }
    resetGlobals = false;
}
Group group("profiles", profiles);
}  // namespace
}  // namespace test
