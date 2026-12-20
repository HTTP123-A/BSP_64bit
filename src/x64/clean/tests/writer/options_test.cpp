// options_test.cpp - own/mission/settings_load.cpp and languages.cpp against the game: options.txt, language files, units of measure.
#include "mission_world.h"
#include "../../own/mission/languages.h"
#include "../../own/mission/settings.h"
#include <map>

namespace test {
namespace {
std::string optionsText;
bool isThere;
size_t placeInFile;
void openFile(Cpu& c) { notes() += say("open %s %s; ", x32::gp<char>(argument(c, 0)), x32::gp<char>(argument(c, 1))); placeInFile = 0; leave(c, 0, isThere ? 0x77 : 0); }
void seekFile(Cpu& c) { placeInFile = argument(c, 2) == 2 ? optionsText.size() : 0; leave(c, 0, 0); }
void tellFile(Cpu& c) { leave(c, 0, static_cast<u32>(placeInFile)); }
void readFile(Cpu& c) {
    const size_t size = std::min<size_t>(argument(c, 1) * argument(c, 2), optionsText.size() - placeInFile);
    std::memcpy(x32::gp(argument(c, 0)), optionsText.data() + placeInFile, size);
    leave(c, 0, static_cast<u32>(size));
}
void closeFile(Cpu& c) { notes() += "close; "; leave(c, 0, 0); }
void optionsPath(Cpu& c) { x32::gp<String>(argument(c, 0))->construct("C:\\options.txt"); leave(c, 1, argument(c, 0)); }
void writeText(Cpu& c) { notes() += "write; "; leave(c, 0); }
void listAntialias(Cpu& c) { notes() += say("format %u; ", argument(c, 0)); leave(c, 1); }
u32* card;
void cardOf(Cpu& c) { leave(c, 0, addressOf(card)); }
// the registry and the desktop
u32 languageNumber, languageType;
void openKey(Cpu& c) { notes() += say("key %X %s; ", argument(c, 0), x32::gp<char>(argument(c, 1))); x32::m32(argument(c, 4)) = 0x55; leave(c, 5, languageNumber == 0 ? 2 : 0); }
void queryValue(Cpu& c) { x32::m32(argument(c, 3)) = languageType; x32::m32(argument(c, 4)) = languageNumber; leave(c, 6, languageNumber == 1 ? 2 : 0); }
void closeKey(Cpu& c) { notes() += "key closed; "; leave(c, 1, 0); }
void desktop(Cpu& c) { leave(c, 0, 0x99); }
void rectangle(Cpu& c) { s32* r = x32::gp<s32>(argument(c, 1)); r[0] = 0; r[1] = 0; r[2] = 1920; r[3] = 1080; leave(c, 2, 1); }
// language files
std::map<std::string, std::vector<std::string>> languageFiles;
struct Scanner { u8 isQuoted; char text[0x800]; u8 unknown801[5], isAtEnd, unknown807; u32 place; u8 unknown80C[0x10]; String name; };
static_assert(offsetof(Scanner, isAtEnd) == 0x806 && offsetof(Scanner, name) == 0x81C);
void listFiles(Cpu& c) {
    notes() += "list " + describe(*x32::gp<String>(argument(c, 1))) + describe(*x32::gp<String>(argument(c, 2))) + say(" %u; ", argument(c, 3));
    auto* list = x32::gp<List<String>>(argument(c, 0));
    list->construct();
    for (const auto& [name, words] : languageFiles) list->append(*newText(name.c_str()));
    leave(c, 4, addressOf(list));
}
void openScanner(Cpu& c) {
    auto* s = x32::gp<Scanner>(c.ecx);
    std::memset(static_cast<void*>(s), 0, sizeof *s);
    String name;
    name.length = argument(c, 0);
    name.characters.address = argument(c, 1);
    s->name.construct(name.view());
    notes() += "scan " + describe(name) + say(" %u; ", argument(c, 2));
    name.destroy();
    leave(c, 3, addressOf(s));
}
void endScanner(Cpu& c) { notes() += "scanned; "; x32::gp<Scanner>(c.ecx)->name.destroy(); leave(c, 0); }
void showWord(Scanner* s) {
    const auto& words = languageFiles[std::string(s->name.view())];
    s->isAtEnd = s->place >= words.size();
    const std::string word = s->isAtEnd ? "" : words[s->place];
    s->isQuoted = word.starts_with('"');
    std::strcpy(s->text, word.c_str() + s->isQuoted);
}
void peekWord(Cpu& c) { auto* s = x32::gp<Scanner>(c.ecx); showWord(s); leave(c, 0, addressOf(s->text)); }
void takeWord(Cpu& c) { ++x32::gp<Scanner>(c.ecx)->place; leave(c, 0); }
void scanText(Cpu& c) { auto* s = x32::gp<Scanner>(c.ecx); showWord(s); ++s->place; *x32::gp<u8>(argument(c, 0)) = 1; leave(c, 1, addressOf(newText(s->text)->characters.get())); }
u32 hints;
void hintsOwner(Cpu& c) { leave(c, 0, hints); }

std::string showLanguages() {
    std::string s;
    for (const Language& language : languages()) s += "[" + describe(language.textFile) + describe(language.id) + describe(language.voiceFolder) + describe(language.fontFolder) + "]";
    return s;
}
Language someLanguage(Random& r) {
    static const char* const kNames[] = {"english", "french", "EnglishAuthentic", "german", "spanish"};
    Language language{};
    language.textFile.assign(kNames[r.below(5)]); language.id.assign(someName(r)); language.voiceFolder.assign(someName(r)); language.fontFolder.assign("fonts");
    return language;
}
std::string someOptions(Random& r) {
    std::string s;
    static const char* const kYesNo[] = {"Vsync", "Clouds", "Foliage", "Shadow", "Reflection", "Firewall"};
    static const char* const kNumbers[] = {"Fullscreen", "HiResShadow", "NoLOD", "ShaderModel", "Antialias", "TextureDetail", "ObjectDetail", "SoundEnabled", "HardwareReported", "fullscreen"};
    static const char* const kSizes[] = {"640 480", "1920 1080", "800 600", "1234 5"};
    static const char* const kLanguageNames[] = {"english", "FRENCH", "\"german\"", "klingon"};
    for (int i = r.below(25); i-- > 0;) switch (r.below(8)) {
        case 0: case 1: s += std::string(kYesNo[r.below(6)]) + (r.chance(90) ? say(" %d\n", r.below(2)) : say(" %d ", r.below(5))); break;
        case 2: case 3: s += std::string(kNumbers[r.below(10)]) + say(r.chance(80) ? " %d\n" : "\t%d\r\n", r.below(20) - 1); break;
        case 4: s += std::string("Resolution ") + kSizes[r.below(4)] + "\n"; break;
        case 5: s += std::string("Language ") + kLanguageNames[r.below(4)] + "\n"; break;
        case 6: s += r.below(2) ? "// a comment Clouds 1\n" : "/* Shadow 1\n */ "; break;
        default: s += r.chance(70) ? "Unknown " : "Clouds Foliage 1\n";
    }
    return s + "Clouds 1\n";
}
struct Scene {
    World world;
    Settings* settings;
    u8* renderer;
    explicit Scene(Random& r) : world(r) {
        renderer = fresh<u8>(0x1C00);
        u32* table = fresh<u32>(0x42);
        table[0x41] = hostFunction(cardOf);
        *reinterpret_cast<u32*>(renderer) = addressOf(table);
        *reinterpret_cast<s32*>(renderer + 0x1B48) = 1 + r.below(3);
        auto* sizes = new (renderer + 0x1C) game::Array<ScreenSize>();
        for (ScreenSize size : {ScreenSize{640, 480}, {800, 600}, {1920, 1080}}) if (r.chance(80)) sizes->append(size);
        auto* samples = new (renderer + 0x28) game::Array<s32>();
        for (s32 count : {0, 2, 4, 8}) if (count == 0 || r.chance(60)) samples->append(count);
        card = fresh<u32>(16);
        card[10] = r.chance(70) ? 0x300 : 0x1FF;
        game::global<u32>(::game::exe::var::mission::renderer) = addressOf(renderer);
        settings = fresh<Settings>();
        settings->hasFloatColors = static_cast<u8>(r.below(2)); settings->oldFilmEffect = 1;
        for (int i = r.below(4) + 1; i-- > 0;) languages().append(someLanguage(r));
        const u32 imports[][2] = {{0xCE2010, hostFunction(openKey)}, {0xCE200C, hostFunction(queryValue)}, {0xCE2008, hostFunction(closeKey)}, {0xCE2360, hostFunction(desktop)}, {0xCE235C, hostFunction(rectangle)}};
        for (const auto& [place, function] : imports) game::global<u32>(place) = function;
        static constexpr u32 kNumbers[] = {0, 1, 0x407, 0x409, 0x40A, 0x40C, 0x410, 0x411, 0x406, 0x40B};
        languageNumber = kNumbers[r.below(10)];
        languageType = r.chance(90) ? 4 : 1;
        notes().clear();
    }
    std::string show() const {
        std::string s;
        for (u32 i = 0; i < sizeof(Settings) / 4; ++i) s += say("%X ", reinterpret_cast<const u32*>(settings)[i]);
        for (ScreenSize size : game::global<game::Array<ScreenSize>>(::game::exe::var::mission::screenSizes)) s += say("%dx%d ", size.width, size.height);
        for (s32 count : game::global<game::Array<s32>>(::game::exe::var::mission::antialiasList)) s += say("a%d ", count);
        return s + showLanguages() + notes();
    }
};
void options() {
    openImports();
    resetGlobals = true;
    standIn(::game::exe::fn::mission::openFile, openFile); standIn(::game::exe::fn::mission::seekFile, seekFile); standIn(::game::exe::fn::mission::placeInFile, tellFile); standIn(::game::exe::fn::mission::readFromFile, readFile); standIn(::game::exe::fn::mission::closeFile, closeFile);
    standIn(::game::exe::fn::mission::optionsPath, optionsPath); standIn(::game::exe::fn::mission::writeOptionsText, writeText); standIn(::game::exe::fn::mission::listAntialias, listAntialias);
    compare("Settings::load", 0x8D8190, 400, [](Run& run, Random& r) {
        Scene s(r);
        optionsText = someOptions(r);
        isThere = r.chance(80);
        run(0x8D8190, s.settings);
        return s.show() + (std::getenv("NOTES") ? "\n" + optionsText : "");
    });
    compare("copySizes", 0x8D4EA0, 60, [](Run& run, Random& r) {
        World world(r);
        auto *to = fresh<game::Array<ScreenSize>>(), *from = fresh<game::Array<ScreenSize>>();
        for (auto* sizes : {to, from}) for (int i = r.below(9); i-- > 0;) sizes->append({r.below(9), r.below(9)});
        run(0x8D4EA0, to, {from});
        std::string s = say("%d %d ", to->count, run.result == addressOf(to));
        for (ScreenSize size : *to) s += say("%dx%d ", size.width, size.height);
        return s;
    });
    // a count below 0 in the target (fault-sim 008D4EA0): the exe only sets it to 0 and writes no place below it (Array::resize(0) zeroes them)
    compare("copySizes below 0", 0x8D4EA0, 20, [](Run& run, Random& r) {
        World world(r);
        auto *to = fresh<game::Array<ScreenSize>>(), *from = fresh<game::Array<ScreenSize>>();
        auto* block = fresh<ScreenSize>(4);
        for (int i = 0; i < 4; ++i) block[i] = {7, 7};
        to->items.address = addressOf(block + 2); to->count = -1 - r.below(2); to->capacity = 2;
        for (int i = r.below(3); i-- > 0;) from->append({r.below(9), r.below(9)});   // 2 at most: the room of the target is enough, its items (inside block) are never freed
        run(0x8D4EA0, to, {from});
        std::string s = say("%d %d ", to->count, to->capacity);
        for (int i = 0; i < 2; ++i) s += say("%dx%d ", block[i].width, block[i].height);   // below the target's items
        for (ScreenSize size : *to) s += say("%dx%d ", size.width, size.height);
        return s;
    });
    compare("findSize", 0x8D46C0, 100, [](Run& run, Random& r) {
        World world(r);
        auto* sizes = fresh<game::Array<ScreenSize>>();
        for (int i = r.below(9); i-- > 0;) sizes->append({r.below(3), r.below(3)});
        auto* size = fresh<ScreenSize>();
        *size = {r.below(3), r.below(3)};
        run(0x8D46C0, sizes, {size});
        return say("%d", run.result);
    });
    compare("listUnits", 0x8D9150, 2, [](Run& run, Random& r) {
        World world(r);
        run(0x8D9150, 0);
        std::string s = say("%d\n", game::global<s32>(::game::exe::var::mission::unitTableCount));
        for (u32 i = 0; i < 23; ++i) { const u32 at = ::game::exe::var::mission::unitPairs + 16 * i; s += say("%s %s %.9g\n", x32::m32(at) ? x32::gp<char>(x32::m32(at)) : "", x32::m32(at + 4) ? x32::gp<char>(x32::m32(at + 4)) : "", game::global<float>(at + 8)); }
        return s;
    });
    compare("constructLanguage", 0x8D5890, 40, [](Run& run, Random& r) { World world(r); auto *to = fresh<Language>(), *from = fresh<Language>(); *from = someLanguage(r); run(0x8D5890, to, {from}); languages().append(*to); return showLanguages(); });
    compare("reserveLanguages", 0x8D59C0, 40, [](Run& run, Random& r) { World world(r); for (int i = r.below(4); i-- > 0;) languages().append(someLanguage(r)); run(0x8D59C0, &languages(), {r.below(9)}); return showLanguages() + say("%d %d", languages().count, languages().capacity); });
    compare("appendLanguage", 0x8D6AF0, 40, [](Run& run, Random& r) { World world(r); for (int i = r.below(4); i-- > 0;) languages().append(someLanguage(r)); auto* one = fresh<Language>(); *one = someLanguage(r); run(0x8D6AF0, &languages(), {one}); return showLanguages() + say("%d", languages().count); });
    standIn(::game::exe::fn::mission::listFiles, listFiles); standIn(::game::exe::fn::mission::openScanner, openScanner); standIn(::game::exe::fn::mission::endScanner, endScanner); standIn(::game::exe::fn::mission::peekWord, peekWord); standIn(::game::exe::fn::mission::takeWord, takeWord); standIn(::game::exe::fn::mission::scanText, scanText); standIn(::game::exe::fn::mission::hintsOwner, hintsOwner);
    compare("findLanguages", 0x8D7BC0, 200, [](Run& run, Random& r) {
        World world(r);
        if (r.chance(10)) languages().append(someLanguage(r));
        languageFiles.clear();
        for (const char* name : {"english.lng", "english2.lng", "french.lng", "frenchish.lng", "italian.lng", "german.lng.old", "spanish.lng", "englishauthentic.lng", "polish.lng"}) if (r.chance(60)) {
            auto& words = languageFiles[std::string("lockit/") + name];
            for (const char* word : {"lanfile", "LOCKIT_ID", "voice_dir", "FontPath", "lanfile"}) if (r.chance(75)) { words.push_back(word); words.push_back(r.chance(15) ? "\"" : r.chance(50) ? name : "\"two words"); }
        }
        u32* owner = fresh<u32>(4);
        owner[2] = r.chance(20);
        hints = addressOf(owner);
        notes().clear();
        run(0x8D7BC0, 0);
        return showLanguages() + notes();
    });
    resetGlobals = false;
}
Group group("options", options);
}  // namespace
}  // namespace test
