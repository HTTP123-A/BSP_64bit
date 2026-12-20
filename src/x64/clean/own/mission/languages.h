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
    // the copy constructor of the game (8D5890), text by text: the new text is emptied first, then filled unless it is the old one itself
    // (one place: nothing is read), with the old length read again after the new block (8D58C9) and the new length copied
    static void copyText(String& to, const String& from) {
        to.construct();
        if (&to == &from) return;
        to.resize(from.length, true);
        if (from.length != 0) std::memcpy(to.characters.get(), from.characters.get(), static_cast<u32>(to.length));
    }
    static void copy(mission::Language& to, const mission::Language& from) {
        copyText(to.textFile, from.textFile);
        copyText(to.id, from.id);
        copyText(to.voiceFolder, from.voiceFolder);
        copyText(to.fontFolder, from.fontFolder);
    }
    static void end(mission::Language& item) {
        for (String* text : {&item.fontFolder, &item.voiceFolder, &item.id, &item.textFile}) text->destroy();
    }
};
}  // namespace game
