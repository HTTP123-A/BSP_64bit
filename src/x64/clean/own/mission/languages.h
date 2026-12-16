// languages.h - the languages of the game: one for each file lockit\*.lng.
#pragma once
#include "mission_game.h"

namespace mission { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace mission {
struct Language { String textFile, id, voiceFolder, fontFolder; };
inline game::Array<Language>& languages() { return game::global<game::Array<Language>>(exe::var::mission::languages); }
void findLanguages();
}  // namespace mission

namespace game {
template <> struct Element<mission::Language> {
    static void begin(mission::Language& item) { std::memset(static_cast<void*>(&item), 0, sizeof item); }
    static void copy(mission::Language& to, const mission::Language& from) {
        to.textFile.construct(from.textFile.view());
        to.id.construct(from.id.view());
        to.voiceFolder.construct(from.voiceFolder.view());
        to.fontFolder.construct(from.fontFolder.view());
    }
    static void end(mission::Language& item) {
        for (String* text : {&item.fontFolder, &item.voiceFolder, &item.id, &item.textFile}) text->destroy();
    }
};
}  // namespace game
