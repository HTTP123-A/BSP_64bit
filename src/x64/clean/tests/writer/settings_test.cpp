// settings_test.cpp - own/mission/settings.cpp against the game.
#include "score_world.h"
#include "script_world.h"
#include "../../own/mission/profile.h"
#include "../../own/mission/settings.h"
#include "../../own/mission/storage.h"

namespace test {
namespace {
void told(Cpu& c, const char* what, int arguments, u32 result = 0) { notes() += say("%s ", what); leave(c, arguments, result); }
void writeText(Cpu& c) { told(c, "options.txt", 0); }
void inputSettings(Cpu& c) { leave(c, 0, 0x3000); }
void writeKeys(Cpu& c) { notes() += say("%X ", c.ecx); told(c, "keys out", 1); }
void readKeys(Cpu& c) { notes() += say("%X ", c.ecx); told(c, "keys in", 1); }
void setCompatible(Cpu& c) { notes() += say("%u ", argument(c, 0) & 0xFF); told(c, "compatible", 1); }
void checkAgain(Cpu& c) { told(c, "check", 0); }
void settingsFile(Cpu& c) { notes() += describe(textArgument(c, 0)) + say("%u ", argument(c, 1)); told(c, "file?", 2, x32::gp<u8>(c.ecx)[0x30]); }
void readFile(Cpu& c) { notes() += describe(textArgument(c, 0)) + say("%u ", argument(c, 1)); told(c, "read", 2); }
void thenCall(Cpu& c) { notes() += say("then %X ", c.ecx); leave(c, 0); }
void whenDone(Cpu& c) { told(c, "done", 0); }
u32* card;
void cardOf(Cpu& c) { leave(c, 0, addressOf(card)); }

Settings* newSettings(Random& r) {
    auto* s = fresh<Settings>();
    const auto yes = [&r] { return static_cast<u8>(r.below(2)); };
    for (u8* b : {&s->hasImperialUnits, &s->hasSubtitles, &s->shakesCamera, &s->hasNoRumble, &s->swapsSticks, &s->invertsCamera, &s->invertsPlane, &s->swapsMapSticks, &s->showsTargetIndicator, &s->hasWaterDrops, &s->hasShadows,
                  &s->hasUnitShadows, &s->hasMotionBlur, &s->hasReportedHardware, &s->isXboxCompatible, &s->showsSafeArea, &s->hasCockpit}) *b = yes();
    s->hints = r.below(4); s->oldFilmEffect = r.below(3);
    for (float* f : {&s->masterVolume, &s->musicVolume, &s->effectsVolume, &s->speechVolume, &s->gamma, &s->markerAlpha}) *f = r.number(0, 1);
    s->clanText.assign(r.chance(30) ? "" : "clan");
    for (int i = r.below(4); i-- > 0;) s->downloadedContent.append(*newText(someName(r)));
    return s;
}
std::string show(const Settings& s) {
    std::string text;
    for (u32 i = 0; i < 0x98; i += 4) text += say("%X ", reinterpret_cast<const u32*>(&s)[i / 4]);
    text += say("%u %u %u | ", s.isXboxCompatible, s.showsSafeArea, s.hasCockpit) + describe(s.clanText);
    for (const String& name : s.downloadedContent) text += describe(name);
    text += notes();
    notes().clear();
    return text;
}
std::string keysText;                                                     // the keys belong to another part of the game: their text goes through as it is
void writeKeysText(Cpu& c) { fileWritten() += keysText; leave(c, 1); }
void realSettings() {
    constexpr u32 kAppendToFile = 0xBD49B0;
    resetGlobals = true;
    standIn(kAppendToFile, appendToFile); standIn(::game::exe::fn::mission::writeKeyboard, writeKeysText);
    for (const std::string& name : realSaves("quick", ".lua")) {
        const std::string file = realSave(name.c_str());
        std::printf("%s, %zu bytes of text\n", name.c_str(), file.size());
        const std::string_view start = "\t[\"keyboardSetup\"] = {\n";
        const size_t from = file.find(start) + start.size();
        keysText = file.substr(from, file.find("\n\t},\n", from) + 1 - from);
        const auto withFile = [&file](Run& run, Random& r, u32 function) -> Settings& {
            World world(r);
            newState(world);
            card = fresh<u32>(16);
            card[10] = 0x300;
            u32* table = fresh<u32>(0x42);
            table[0x41] = hostFunction(cardOf);
            u32* renderer = fresh<u32>(1);
            renderer[0] = addressOf(table);
            game::global<u32>(::game::exe::var::mission::renderer) = addressOf(renderer);
            test::run(file);
            auto* s = fresh<Settings>();
            run(0x8D6DC0, s, {newReader(world)});
            if (function == 0x8D6DC0) return *s;
            fileWritten().clear();
            auto* writer = fresh<FileWriter>();
            writer->table = ::game::exe::vtable::FileWriter;
            run(function, s, {writer});
            return *s;
        };
        compare("real settings, read", 0x8D6DC0, 2, [=](Run& run, Random& r) { return show(withFile(run, r, 0x8D6DC0)); });
        compare("real settings, read and written", 0x8D64A0, 2, [=](Run& run, Random& r) { withFile(run, r, 0x8D64A0); notes().clear(); return fileWritten(); });
        compare("the written settings are those that were read", 0, 2, [=](Run& run, Random& r) { withFile(run, r, 0x8D64A0); notes().clear(); return run.own ? fileWritten() : file; });
    }
    resetGlobals = false;
}
template <class Make> void onSettings(const char* name, u32 function, Make make) {
    compare(name, function, 80, [=](Run& run, Random& r) {
        World world(r);
        newStore();
        card = fresh<u32>(16);
        card[10] = r.chance(50) ? 0x300 : 0x1FF;
        u32* table = fresh<u32>(0x42);
        table[0x41] = hostFunction(cardOf);
        u32* renderer = fresh<u32>(1);
        renderer[0] = addressOf(table);
        game::global<u32>(::game::exe::var::mission::renderer) = addressOf(renderer);
        return make(run, r, *newSettings(r));
    });
}
void settings() {
    standIn(::game::exe::fn::mission::writeOptionsText, writeText); standIn(::game::exe::fn::mission::inputSettings, inputSettings); standIn(::game::exe::fn::mission::writeKeyboard, writeKeys); standIn(::game::exe::fn::mission::readKeyboard, readKeys);
    standIn(::game::exe::fn::mission::setXboxCompatible, setCompatible); standIn(::game::exe::fn::mission::storageCheckAgain, checkAgain); standIn(::game::exe::fn::mission::storageRead, readFile); standIn(::game::exe::fn::mission::afterStorage, thenCall);
    onSettings("Settings::write", 0x8D64A0, [](Run& run, Random&, Settings& s) { run(0x8D64A0, &s, {newArchive(true)}); return show(s); });
    onSettings("Settings::read", 0x8D6DC0, [](Run& run, Random& r, Settings& s) {
        s.write(*newArchive(true));
        auto& parts = open.back()->parts.back()->parts;
        std::erase_if(parts, [&r](const Part*) { return r.chance(15); });
        Settings& to = *newSettings(r);
        notes().clear();
        run(0x8D6DC0, &to, {newArchive(false)});
        return show(to);
    });
    onSettings("Settings::readForProfile", 0x8D7A50, [](Run& run, Random& r, Settings& s) {
        u8* files = fresh<u8>(0x40);
        u32* table = fresh<u32>(8);
        table[7] = hostFunction(settingsFile);
        *reinterpret_cast<u32*>(files) = addressOf(table);
        files[0x21] = r.chance(80); files[0x30] = r.chance(70);
        game::global<u32>(::game::exe::var::mission::storage) = addressOf(files);
        profile().saveName.construct(r.chance(20) ? "" : "player");
        run(0x8D7A50, &s, {r.chance(70) ? hostFunction(whenDone) : 0});
        return say("%X ", game::global<u32>(::game::exe::var::mission::whenSettingsRead)) + show(s);
    });
    realSettings();
}
Group group("settings", settings);
}  // namespace
}  // namespace test
