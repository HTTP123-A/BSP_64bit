// languages.cpp - finds the language files. A modder who wants another language adds its file to kShipped.
// 22/12 (loc): the languages of the mod's loc layer (lockit/bsp_*.lng: Japanese, Traditional Chinese, Thai, Vietnamese) are shipped too, and the list
// has a fixed order on every system: English first, then by file name (the profile keeps the index of the language, and a folder listing on Linux
// is not sorted). bsp_ultra.ini [loc] language=<lanfile> (e.g. bsp_ja) puts that language first instead: the default of a new profile and of every
// profile left on the first language (a test run in another language without the menu).
#include "../shared/owners.h"
#include "languages.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <algorithm>
#include <cctype>
#include <string>

namespace ultra { void IniString(const char*, const char*, const char*, char*, unsigned); void Log(const char*, ...); }

namespace mission { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace mission {
namespace {
// the game's reader of words in a text file
class Scanner {
public:
    explicit Scanner(const String& file) {
        const String copy = [&file] { String text; text.construct(file.view()); return text; }();
        call(exe::fn::mission::openScanner, data_, {copy.length, copy.characters.address, 0});                                            // the game ends the copy
    }
    ~Scanner() { call(exe::fn::mission::endScanner, data_); }
    Scanner(const Scanner&) = delete;
    Scanner& operator=(const Scanner&) = delete;
    const String& name() const { return field<String>(0x81C); }
    bool isAtEnd() const { return field<u8>(0x806) || (field<u8>(1) == 0 && field<u8>(0) == 0); }                              // no word, and no empty text in quotes
    const char* peek() { return call<const char*>(exe::fn::mission::peekWord, data_); }
    void take() { call(exe::fn::mission::takeWord, data_); }
    const char* text() {
        u8 isFine = 0;
        const char* text = call<const char*>(exe::fn::mission::scanText, data_, {&isFine});
        return text ? text : "";
    }
private:
    template <class T> const T& field(u32 at) const { return *reinterpret_cast<const T*>(data_ + at); }
    alignas(8) u8 data_[0x828];
};
bool isShipped(std::string_view file) {
    static constexpr std::string_view kShipped[] = {"lockit/french.lng", "lockit/italian.lng", "lockit/german.lng", "lockit/spanish.lng", "lockit/englishauthentic.lng"};
    if (file == "lockit/english.lng" || file.starts_with("lockit/bsp_")) return true;
    for (std::string_view name : kShipped) if (file.starts_with(name)) return true;
    return false;
}
void readLanguage(Scanner& file, Language& language) {
    struct Entry { const char* word; String Language::* text; };
    static constexpr Entry kEntries[] = {{"lanfile", &Language::textFile}, {"lockit_id", &Language::id}, {"voice_dir", &Language::voiceFolder}, {"fontpath", &Language::fontFolder}};
    for (file.peek(); !file.isAtEnd(); file.peek()) {
        const std::string word = file.peek();
        file.take();                                                      // the game waits for ever at a word that it does not know
        for (const Entry& entry : kEntries) if (game::compareNames(word.c_str(), entry.word) == 0) {
            (language.*entry.text).assign(file.text());
            break;
        }
    }
}

// the place of a language in the list: the one of [loc] language, then English, then the others by file name (no case)
std::string orderKey(const Language& language, const std::string& first) {
    std::string name(language.textFile.view());
    for (char& c : name) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (!first.empty() && name == first) return std::string("0") + name;
    return (name == "englishauthentic" || name == "english" ? "1" : "2") + name;
}
}  // namespace

void findLanguages() {
    if (languages().count != 0) return;
    List<String> files;
    const OwnedString folder("lockit"), end(".lng");
    call(exe::fn::mission::listFiles, owners::fileSystem<Ref<void>>().get(), {&files, &folder, &end, 0});
    constexpr int kMost = 32;
    Language found[kMost];
    int count = 0;
    for (const String& name : files) {
        Scanner file(name);
        struct HintsOwner { u32 unknown00[2]; u32 allowsAll; };           // ?
        if (call<HintsOwner*>(exe::fn::mission::hintsOwner, 0)->allowsAll == 0 && !isShipped(file.name().view())) continue;
        if (count == kMost) break;
        Language& language = found[count++];
        std::memset(static_cast<void*>(&language), 0, sizeof language);
        readLanguage(file, language);
    }
    files.destroy();
    char wanted[64] = {};
    ultra::IniString("loc", "language", "", wanted, sizeof wanted);
    std::string first(wanted);
    for (char& c : first) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    int order[kMost];
    std::string keys[kMost];
    for (int i = 0; i < count; ++i) { order[i] = i; keys[i] = orderKey(found[i], first); }
    std::stable_sort(order, order + count, [&keys](int a, int b) { return keys[a] < keys[b]; });
    for (int i = 0; i < count; ++i) {
        languages().append(found[order[i]]);
        ultra::Log("loc: language %d = %s%s", i, std::string(found[order[i]].textFile.view()).c_str(), keys[order[i]][0] == '0' ? " (first: [loc] language)" : "");
    }
    for (int i = 0; i < count; ++i) game::Element<Language>::end(found[i]);
}

namespace {
using Languages = game::Array<Language>;
Language* constructLanguage(Language* to, const Language* from) { game::Element<Language>::copy(*to, *from); return to; }
void reserveLanguages(Languages* list, s32 count) { list->reserve(count); }
// 8D6AF0: a full list grows to twice its room (8D59C0), then the new place (a 32-bit address; null is skipped) is made from language, which is
// read where it was given even when it lay in the old block (no test for an element of the list itself)
void appendLanguage(Languages* list, const Language* language) {
    if (list->count == list->capacity) list->reserve(static_cast<s32>(2u * static_cast<u32>(list->capacity)));
    if (Language* const to = list->place(list->count)) game::Element<Language>::copy(*to, *language);
    ++list->count;
}

x32::Rep rows[] = {
    {0x8D7BC0, "mission_languages", "findLanguages", GAME_CDECL(findLanguages)},
    {0x8D5890, "mission_languages", "constructLanguage", GAME_MEMBER(constructLanguage)},
    {0x8D59C0, "mission_languages", "reserveLanguages", GAME_MEMBER(reserveLanguages)},
    {0x8D6AF0, "mission_languages", "appendLanguage", GAME_MEMBER(appendLanguage)},
};
extern "C" const x32::Fn k3a_008D7BC0 = GAME_CDECL(findLanguages); extern "C" void k3_008D7BC0(x32::Cpu& c) { k3a_008D7BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D59C0 = GAME_MEMBER(reserveLanguages); extern "C" void k3_008D59C0(x32::Cpu& c) { k3a_008D59C0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
