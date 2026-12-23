// by hand: fix_menu, 15.12.2026; the judge: weak
// 23/12 (loc, B20.8 boot crash): written again in plain words, same steps as the game (AA06D0), plus two guards.
// The game's steps: lockit/<language>.lan is read with the flag 0 (Localization_ParseTableFile AA0020 then ALSO opens the companion
// lockit/<language>.lanx: the game ships an empty englishauthentic.lanx and future/japanese.lanx), then <language>.lan0 .. .lan98 with the
// flag 1 (no companion) while they exist. The game's file open (BDF310) treats a missing file as fatal: it logs "ERROR: Failed to open"
// and calls the file system's error hook, which is empty in the port: a jump to address 0 (B20.8: a profile saved in bsp_ja / bsp_vi
// crashed at 2.6 s, lockit/bsp_ja.lanx did not exist).
// Guards: (1) a language whose lockit/<name>.lan does not exist (an unknown name in options.txt, a removed language) is replaced by
// englishauthentic, with one log line; (2) the companion is only asked for when lockit/<name>.lanx exists (else flag 1 for the main file too).
#include "haa06d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <string>

namespace ultra { void Log(const char*, ...); }

namespace game::haa06d0 {
namespace {
constexpr const char* kEnglish = "englishauthentic";

String& languageOf(Localization* self) { return *reinterpret_cast<String*>(&self->field_4018); }   // 4018 length, 401C characters

bool fileExists(const std::string& path) {
    OwnedString probe(path);                                              // the resolver lowers the case of the text it gets
    return exe::VFS_ResolveExistingName(g_109CEEC, &probe);
}

// one table file: the parser takes the text by value and frees it (String + two words: force, numbered)
void parse(Localization* self, const std::string& path, s32 force, s32 numbered) {
    struct { String part; s32 rest[2]; } file{};
    file.part.construct(path);
    exe::Localization_ParseTableFile(self, 0, file.part.length, file.part.characters.address, force, numbered);
}

// the language of the table (4018) must have its lockit/<name>.lan; else English (one log line). The same guard: Localization_SetLanguage.
bool keepKnownLanguage(String& language) {
    const std::string name(language.view());
    if (!name.empty() && fileExists("lockit/" + name + ".lan")) return true;
    ultra::Log("loc: language '%s' has no lockit/%s.lan: %s instead", name.c_str(), name.c_str(), kEnglish);
    OwnedString english(kEnglish);
    language.assign(english);
    return false;
}

// 0 when lockit/<name>.lanx exists (the parser reads it after the main file, as the game's own languages), else 1 (no companion)
s32 companionFlag(std::string_view name) {
    const std::string path = "lockit/" + std::string(name) + ".lanx";
    if (fileExists(path)) return 0;
    ultra::Log("loc: no %s, %.*s read without it", path.c_str(), static_cast<int>(name.size()), name.data());
    return 1;
}

// AA06D0
void Localization_ReloadTables(Localization* self, s32 force) {
    if (self->field_4014 != 0 && u8(force) == 0) return;
    String& language = languageOf(self);
    keepKnownLanguage(language);
    const std::string name(language.view());
    const std::string base = "lockit/" + name + ".lan";
    parse(self, base, force, companionFlag(name));
    for (int number = 0; number < 99; ++number) {                        // <name>.lan0 .. .lan98; the first missing number ends it
        const std::string path = base + std::to_string(number);
        if (!fileExists(path)) break;
        parse(self, path, force, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::localization::reloadTables), "auto_menu", "Localization_ReloadTables", GAME_MEMBER(Localization_ReloadTables)},
};
extern "C" const x32::Fn k3a_00AA06D0 = GAME_MEMBER(Localization_ReloadTables); extern "C" void k3_00AA06D0(x32::Cpu& c) { k3a_00AA06D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
