// scene_tokenizer.cpp - the scanner of scene files, tables and other texts that are read into memory as a whole.
#include "own/text/word_scanner.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
struct SceneTokenizer {
    u32 table;
    WordScanner words;
    String name;                                                          // of the file
    Counted<CountedObject> file;
    Ref<char> content;
    s32 size, position;
};
static_assert(offsetof(SceneTokenizer, name) == 0x820 && offsetof(SceneTokenizer, content) == 0x82C && sizeof(SceneTokenizer) == 0x838);
struct UnitPair { Ref<char> from, to; float factor; u8 isInverse, gap[3]; };                                             // to = from * factor, or factor / from

namespace {
constexpr char kModule[] = "text_scene_tokenizer";
constexpr u32 kFileRead = 9, kFileSize = 12, kOpenFile = 1;               // places in the tables of a file and of the file system

struct Memory {
    static bool read(SceneTokenizer& t, char& to) {
        if (t.position >= t.size) return false;
        to = t.content.get()[t.position++];
        return true;
    }
    static const char* blanks() { return global<Ref<char>>(exe::var::text::blanksOfFiles).get(); }
};
Scanning<Memory, SceneTokenizer> scan(SceneTokenizer* t) { return {*t}; }

// a look at one character, the next one, a look at the next word and its end (8D8900 8D8A50 8D8A70 8D8960) have their owner in own/scene/scene_tokenizer.cpp (guestrep2)
char* peekWord(SceneTokenizer* t) { return scan(t).peekWord(); }
void takeWord(SceneTokenizer* t) { scan(t).takeWord(); }
void skipBlanks(SceneTokenizer* t) { scan(t).skipBlanks(); }

// ---- what is the word ahead?
bool isInteger(SceneTokenizer* t) { s32 value; return parse(peekWord(t), exe::var::text::formatOfInteger, value); }
bool isFloat(SceneTokenizer* t) { float value; return parse(peekWord(t), exe::var::text::formatOfFloat, value); }
bool peekBool(SceneTokenizer* t, u8* ok) {
    s32 value;
    if (!parse(peekWord(t), exe::var::text::formatOfInteger, value)) value = -1;
    *ok = value == 0 || value == 1;
    return value == 1;
}

// ---- take it when it is of this kind; else ok is 0 and only blanks are skipped
bool acceptWord(SceneTokenizer* t, const char* keyword) { return scan(t).accept(keyword); }
bool expectWord(SceneTokenizer* t, const char* keyword) {
    if (acceptWord(t, keyword)) return true;
    skipBlanks(t);
    return false;
}
char* readWord(SceneTokenizer* t) {
    char* word = peekWord(t);
    if (scan(t).isMissing()) {
        skipBlanks(t);
        return peekWord(t);
    }
    takeWord(t);
    return word;
}
char* readText(SceneTokenizer* t, u8* ok) { return scan(t).readText(ok); }
bool readBool(SceneTokenizer* t, u8* ok) {
    const bool value = peekBool(t, ok);
    if (*ok) takeWord(t);
    else skipBlanks(t);
    return value;
}
template <class T> T readNumber(SceneTokenizer* t, u8* ok, u32 format) {
    T value;
    *ok = parse(peekWord(t), format, value);
    if (!*ok) {
        skipBlanks(t);
        return 0;
    }
    takeWord(t);
    return value;
}
s32 readInteger(SceneTokenizer* t, u8* ok) { return readNumber<s32>(t, ok, exe::var::text::formatOfInteger); }
float readFloat(SceneTokenizer* t, u8* ok) { return readNumber<float>(t, ok, exe::var::text::formatOfFloat); }

// a number may be followed by its unit ("30 knots"): the value in the unit that is asked for. An unknown unit stays where it is
float inUnit(SceneTokenizer* t, float value, const char* wanted) {
    const char* const unit = peekWord(t);
    if (scan(t).isMissing() || acceptWord(t, wanted)) return value;
    const WorkingPrecision kept;
    const auto* pairs = &global<UnitPair>(exe::var::mission::unitPairs);
    for (s32 i = 0; i < global<s32>(exe::var::mission::unitTableCount); ++i) {
        const UnitPair& pair = pairs[i];
        if (sameWord(unit, pair.from.get()) && sameWord(wanted, pair.to.get())) {
            takeWord(t);
            return pair.isInverse ? pair.factor / value : pair.factor * value;
        }
        if (sameWord(unit, pair.to.get()) && sameWord(wanted, pair.from.get())) {
            takeWord(t);
            return pair.isInverse ? static_cast<float>(kept(kept(1.0 / value) / pair.factor)) : value / pair.factor;
        }
    }
    return value;
}

// \n = new line, \q = ", \\ = \; any other pair is left out. The text stands in one buffer of the game, good until the next call
char* decodeEscapes(const char* from) {
    char* const text = &global<char>(exe::var::text::decodedText);
    char* to = text;
    for (; from && *from; ++from) {
        if (*from != '\\') {
            *to++ = *from;
            continue;
        }
        if (!*++from) break;                                              // the game read on behind the end
        if (*from == '\\') *to++ = '\\';
        else if (*from == 'n') *to++ = '\n';
        else if (*from == 'q') *to++ = '"';
    }
    *to = 0;
    return text;
}

SceneTokenizer* construct(SceneTokenizer* t, s32 length, Ref<char> characters, const char* delimiters) {                 // the name comes by value: it ends here
    String name{length, characters};
    t->table = exe::var::text::sceneTokenizerTable;
    std::memset(static_cast<void*>(&t->words.word), 0, sizeof t->words.word + sizeof t->words.token);
    t->words.hasWord = t->words.hasNext = t->words.atEnd = t->words.wasAtEnd = 0;
    t->words.current = t->words.next = 0;
    std::memset(t->words.unknown808, 0, sizeof t->words.unknown808);
    t->words.delimiters.address = 0;
    t->words.line = 0;
    t->name.construct(name);
    t->file.address = addressOf(callVirtual<void*>(owners::fileSystem<Ref<void>>().get(), kOpenFile, {&t->name, 50}));
    t->size = t->position = 0;
    t->content.address = 0;
    if (t->file) {
        t->size = callVirtual<s32>(t->file.get(), kFileSize);
        setRef(t->content, static_cast<char*>(allocate(t->size)));
        callVirtual(t->file.get(), kFileRead, {t->content.get(), t->size, 0});
    } else {                                                              // memreview: the exe read on in what the memory held before, without delimiters; now it is an empty text
        x32::glog("text: the file \"%.200s\" is missing or cannot be read", name.characters ? name.characters.get() : "");
    }
    const Ref<char> usual = global<Ref<char>>(exe::var::text::usualDelimiters);
    t->words.delimiters = usual;
    if (delimiters) {
        setRef(t->words.delimiters, static_cast<char*>(allocate(static_cast<u32>(std::strlen(usual.get()) + std::strlen(delimiters)) + 2)));
        std::strcat(std::strcpy(t->words.delimiters.get(), usual.get()), delimiters);
    }
    name.destroy();
    return t;
}
void destroy(SceneTokenizer* t) {
    t->table = exe::var::text::sceneTokenizerTable;
    if (t->words.delimiters.address != global<u32>(exe::var::text::usualDelimiters)) release(t->words.delimiters.get());
    t->file.set(nullptr);
    release(t->content.get());
    t->name.destroy();
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::text::skipBlanks, skipBlanks),
    MENU_ROW(exe::fn::text::isInteger, isInteger),
    MENU_ROW(exe::fn::text::isFloat, isFloat),
    MENU_ROW(exe::fn::text::peekBool, peekBool),
    MENU_ROW(exe::fn::text::acceptWord, acceptWord),
    MENU_ROW(exe::fn::text::expectWord, expectWord),
    MENU_ROW(exe::fn::text::readWord, readWord),
    MENU_ROW(exe::fn::text::readText, readText),
    MENU_ROW(exe::fn::text::readBool, readBool),
    MENU_ROW(exe::fn::text::readInteger, readInteger),
    MENU_ROW(exe::fn::text::readFloat, readFloat),
    MENU_ROW(exe::fn::text::inUnit, inUnit),
    MENU_ROW(exe::fn::text::decodeEscapes, decodeEscapes),
    MENU_ROW(exe::fn::text::constructTokenizer, construct),
    MENU_ROW(exe::fn::text::destroyTokenizer, destroy),
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_008D8E50 = game::entryOf<x32::CC_THISCALL, &::text::peekBool>(); extern "C" void k3_008D8E50(x32::Cpu& c) { k3a_008D8E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00467CC0 = game::entryOf<x32::CC_THISCALL, &::text::acceptWord>(); extern "C" void k3_00467CC0(x32::Cpu& c) { k3a_00467CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D9930 = game::entryOf<x32::CC_THISCALL, &::text::expectWord>(); extern "C" void k3_008D9930(x32::Cpu& c) { k3a_008D9930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D9980 = game::entryOf<x32::CC_THISCALL, &::text::readWord>(); extern "C" void k3_008D9980(x32::Cpu& c) { k3a_008D9980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D99F0 = game::entryOf<x32::CC_THISCALL, &::text::readText>(); extern "C" void k3_008D99F0(x32::Cpu& c) { k3a_008D99F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D9A80 = game::entryOf<x32::CC_THISCALL, &::text::readBool>(); extern "C" void k3_008D9A80(x32::Cpu& c) { k3a_008D9A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D9AD0 = game::entryOf<x32::CC_THISCALL, &::text::readInteger>(); extern "C" void k3_008D9AD0(x32::Cpu& c) { k3a_008D9AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D9B40 = game::entryOf<x32::CC_THISCALL, &::text::readFloat>(); extern "C" void k3_008D9B40(x32::Cpu& c) { k3a_008D9B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D9CF0 = game::entryOf<x32::CC_THISCALL, &::text::construct>(); extern "C" void k3_008D9CF0(x32::Cpu& c) { k3a_008D9CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D9C30 = game::entryOf<x32::CC_THISCALL, &::text::destroy>(); extern "C" void k3_008D9C30(x32::Cpu& c) { k3a_008D9C30(c); }   // K3 direct target
