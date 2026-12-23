// localization_set_language.cpp - by hand (loc, 22/12): Localization_SetLanguage (AA09D0), moved from generated_menu/xmenuaa0020e_01.cpp.
// The game's own steps: a new language file name empties the table of texts, then reads lockit/<name>.lan and its numbered files
// (the numbered files are <name>.lan0 .. <name>.lan98; the first missing number ends it; a later record overwrites a key) and refreshes every text on screen.
// Added: English is the fallback of every other language. Before the files of the language, the English ones are read
// (lockit/englishauthentic.lan + its numbered files), so a key the language does not have shows the English text and not the key itself.
// Each change is logged with the size of the table after English and after the language (keys the language added beyond English).
// 23/12 (B20.8 boot crash): the flags of the game. The main file is read with flag 0, which makes the parser (AA0020) also open the companion
// <name>.lanx; the numbered files with flag 1 (no companion). Before, every file had 0: <name>.lan0x does not exist, and a missing file is fatal
// in the game's open (the port's empty error hook: a jump to address 0), so a change to any language with numbered files crashed.
// Now: flag 0 only when <name>.lanx exists, and a language without lockit/<name>.lan (unknown name) becomes englishauthentic, one log line.
#include "own/generated_menu/xmenuaa0020e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <string>

namespace ultra { void Log(const char*, ...); }

namespace game::xmenuaa0020e {
namespace {
constexpr const char* kEnglish = "englishauthentic";

// the number of keys in the table: the count of the game's hash map (4096 buckets at 0x14, count at 0x4014, scene/string_map_clear_types.h)
u32 keysOf(Localization* self) { return static_cast<u32>(self->field_4014); }

bool fileExists(const std::string& path) {
    OwnedString probe(path);                                              // the resolver lowers the case of the text it gets
    return exe::VFS_ResolveExistingName(g_109CEEC, &probe);
}

// lockit/<name>.lan (flag 0 = with its companion <name>.lanx, when that exists), then <name>.lan0, <name>.lan1, ... (flag 1) while they exist;
// returns the files read
int readTables(Localization* self, std::string_view name) {
    std::string base = "lockit/";
    base += name;
    base += ".lan";                                                       // the game's names: <name>.lan, <name>.lan0, <name>.lan1, ...
    if (!fileExists(base)) return 0;
    const bool companion = fileExists(base + "x");
    if (!companion) ultra::Log("loc: no %sx, %.*s read without it", base.c_str(), static_cast<int>(name.size()), name.data());
    int files = 0;
    for (int number = -1; number < 99; ++number) {
        std::string path = base;
        if (number >= 0) path += std::to_string(number);
        if (number >= 0 && !fileExists(path)) break;                      // the first missing number ends it
        struct { String part; u32 rest[2]; } file{};                     // by value: the parser takes and frees the text
        file.part.construct(path);
        exe::Localization_ParseTableFile(self, file.part.length, file.part.characters.address, 0, number >= 0 || !companion ? 1 : 0);
        ++files;
    }
    return files;
}

void Localization_SetLanguage(Localization* self, String* lanfile) {
    String& current = self->field_4018;
    OwnedString english(kEnglish);
    if (lanfile->length == 0 || !fileExists("lockit/" + std::string(lanfile->view()) + ".lan")) {   // unknown language: English, never a crash
        ultra::Log("loc: language '%s' has no lockit file: %s instead", std::string(lanfile->view()).c_str(), kEnglish);
        lanfile = &english;
    }
    if (exe::NativeString_EqualsInsensitive(lanfile, &current)) return;
    current.assign(*lanfile);
    exe::StringMap_Clear(&self->field_14);
    if (self->field_8 == 0 || ((self->field_C - self->field_8) >> 3) == 0) return;            // no table names yet: nothing is read (as the game)
    if (self->field_4014 == 0) {                                           // the count of keys: always 0 after the clear (the game's test)
        const std::string name(current.view());
        const bool isEnglish = sameName(current, kEnglish) || sameName(current, "english");
        int englishFiles = 0;
        u32 englishKeys = 0;
        if (!isEnglish) {
            englishFiles = readTables(self, kEnglish);
            englishKeys = keysOf(self);
        }
        const int files = readTables(self, name);
        const u32 keys = keysOf(self);
        if (isEnglish) ultra::Log("loc: language %s: %d file(s), %u keys", name.c_str(), files, keys);
        else ultra::Log("loc: language %s: %d file(s) over English (%d file(s), %u keys); %u keys in all, %u only in %s", name.c_str(), files, englishFiles,
                        englishKeys, keys, keys - englishKeys, name.c_str());
    }
    exe::GuiManager_RefreshLocale(exe::GuiManager_GetOrCreate(0));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Localization_SetLanguage), "menu_localization_set_language", "Localization_SetLanguage", GAME_MEMBER(Localization_SetLanguage)},
};
const bool installed = install(rows);
}  // namespace
extern "C" const x32::Fn k3a_00AA09D0 = GAME_MEMBER(Localization_SetLanguage); extern "C" void k3_00AA09D0(x32::Cpu& c) { k3a_00AA09D0(c); }   // K3 direct target
}  // namespace game::xmenuaa0020e
