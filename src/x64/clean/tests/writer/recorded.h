// recorded.h - the short way to test a function that mostly calls others: each call is written down instead of done, and every byte that changed in the made-up objects is listed.
//
//   stubs({{0x927E50, "reassign", "v:xxx"}, ...});        once per group: these functions of the game are only noted
//   slot(23, "is", "b:x");                                the same for function 23 of every object's table
//   Object* o = block<Object>(0);                         in a case: made-up object 0 with zeros (or noise(o)); its first word is the table
//   begin(r.next());                                      all objects are ready
//   go(0x..., o, {1, 2}); return report();                calls in their order + changed fields
//
// The text behind the name says what comes back and what the arguments are:
//   back  v nothing  b yes/no  i 0..3  x any number  f float  0..9 object of this number  A..J the same or null  C the object itself (ecx)  O an effect (object 9) put into the place ecx points at
//   flags c the caller takes the arguments off   n ecx has no meaning   d edx counts too   ? a question: not noted (order and number of questions are free)
//   args  x word  b byte  f float  s text  S String*  T String by value (is freed)  h Counted by value (is let go)  v Vec3*  u two floats  m Matrix*  F a float is written there  W a word is written there  . no matter
#pragma once
#include "notes.h"
#include <array>
#include <cctype>

namespace test {
struct NoteRow { u32 address; const char* name; const char* form; };
namespace notebook {
inline std::vector<NoteRow> noteRows;
struct Block { u32 at, bytes; std::vector<u8> before; };
inline std::array<Block, 40> blocks;
inline std::vector<std::pair<u32, u32>> watched;
inline std::array<std::vector<u8>, 40> watchedBefore;
inline u32 slotAddresses[256];
inline std::string nameIn(u32 value) {
    for (size_t i = 0; i < blocks.size(); ++i)
        if (blocks[i].bytes && value >= blocks[i].at && value < blocks[i].at + blocks[i].bytes) return value == blocks[i].at ? say("#%d", static_cast<int>(i)) : say("#%d+%X", static_cast<int>(i), value - blocks[i].at);
    return value < 0x400000 || value >= 0xF0000000 ? say("%X", value) : value < 0x1100000 ? say("exe:%X", value) : "elsewhere";
}
inline std::string floats(u32 at, int count) {
    std::string t = "(";
    for (int i = 0; i < count; ++i) t += about(global<float>(at + 4 * static_cast<u32>(i)));
    return t + ")";
}
inline void letGo(u32 object) { if (object) --x32::m32(object + 4); }
inline void take(Cpu& c, const NoteRow& row) {
    const char* p = row.form;
    const char back = *p++;
    bool isCdecl = false, hasSelf = true, hasEdx = false, isQuestion = false;
    for (; *p != ':'; ++p) { isCdecl |= *p == 'c'; hasSelf &= *p != 'n'; hasEdx |= *p == 'd'; isQuestion |= *p == '?'; }
    std::string t = row.name;
    t += "(";
    if (hasSelf && back != 'O') t += nameIn(c.ecx);
    if (hasEdx) t += " edx " + nameIn(c.edx);
    int words = 0;
    std::vector<std::pair<char, u32>> outputs;
    for (++p; *p; ++p) {
        const u32 value = argument(c, ++words);
        t += " ";
        switch (*p) {
            case 'x': t += nameIn(value); break;
            case 'b': t += say("%X", value & 0xFF); break;
            case 'f': t += about(std::bit_cast<float>(value)); break;
            case 's': t += value ? reinterpret_cast<const char*>(static_cast<uintptr_t>(value)) : "null"; break;
            case 'S': t += value ? std::string(x32::gp<String>(value)->view()) : "null"; break;
            case 'T': { String text; text.length = static_cast<s32>(value); text.characters.address = argument(c, ++words); t += std::string(text.view()); text.destroy(); break; }
            case 'h': t += nameIn(value); outputs.emplace_back('h', value); break;
            case 'v': t += value ? floats(value, 3) : "null"; break;
            case 'u': t += value ? floats(value, 2) : "null"; break;
            case 'm': t += value ? floats(value, 16) : "null"; break;
            case 'F': case 'W': outputs.emplace_back(*p, value); break;
            default: break;
        }
    }
    const std::string before = notes;
    const u32 hash = answer(t + ")");
    if (isQuestion) { notes = before; lastNote.clear(); }
    for (const auto& [kind, at] : outputs) {
        if (kind == 'h') letGo(at);
        else if (at) x32::m32(at) = kind == 'F' ? std::bit_cast<u32>(static_cast<float>(hash >> 4 & 0xFFF) * 0.25f) : hash >> 4 & 0xFF;
    }
    const int popped = isCdecl ? 0 : words;
    const u32 self = c.ecx;
    if (back == 'f') return leaveStubFloat(c, popped, static_cast<float>(hash % 4000) * 0.25f);
    u32 eax = hash;
    if (back == 'b') eax = (hash & 0xFFFFFF00) | (hash >> 8 & 1);
    else if (back == 'i') eax = hash & 3;
    else if (back == 'C') eax = self;
    else if (back >= '0' && back <= '9') eax = blocks[static_cast<size_t>(back - '0')].at;
    else if (back >= 'A' && back <= 'J') eax = hash & 0x300 ? blocks[static_cast<size_t>(back - 'A')].at : 0;
    if (back == 'O') {
        x32::m32(self) = blocks[9].at;
        ++x32::m32(blocks[9].at + 4);
        eax = self;
    }
    leaveStub(c, popped, eax);
}
template <int I> void noteNumber(Cpu& c) { take(c, noteRows[I]); }
template <size_t... I> constexpr std::array<x32::Fn, sizeof...(I)> noteFunctions(std::index_sequence<I...>) { return {&noteNumber<static_cast<int>(I)>...}; }
inline constexpr auto kNoteFunctions = noteFunctions(std::make_index_sequence<500>());
inline x32::Fn newNote(const NoteRow& row) { noteRows.push_back(row); return kNoteFunctions[noteRows.size() - 1]; }
}  // namespace notebook

inline void stubs(std::initializer_list<NoteRow> rows) { for (const NoteRow& row : rows) x32::set_fn(row.address, notebook::newNote(row), row.name); }
inline void slot(int number, const char* name, const char* form) { notebook::slotAddresses[number] = addressFor(notebook::newNote({0, name, form})); }
inline u32 table() {                                                      // of functions; a function without slot() stops the case
    auto* words = fresh<u32>(256);
    std::memcpy(words, notebook::slotAddresses, sizeof notebook::slotAddresses);
    return addressOf(words);
}
inline void noise(void* at, u32 bytes, Random& r, u32 from = 4) {         // zeros, small numbers and floats
    auto* words = static_cast<u32*>(at);
    for (u32 i = from / 4; i < bytes / 4; ++i) words[i] = r.chance(40) ? 0 : r.chance(50) ? static_cast<u32>(r.below(4)) : word(r.number(-50.0f, 50.0f));
}
template <class T> T* block(int number, u32 bytes = sizeof(T)) {
    if (number == 0) { for (auto& b : notebook::blocks) b.bytes = 0; notebook::watched.clear(); }                                                                        // number 0 comes first
    auto* object = reinterpret_cast<T*>(fresh<u8>(static_cast<s32>(bytes)));
    notebook::blocks[static_cast<size_t>(number)] = {addressOf(object), bytes, {}};
    return object;
}
inline void watch(u32 at, u32 bytes) { notebook::watched.emplace_back(at, bytes); }                                                                                      // a global of the game that may change
inline void begin(u32 newSeed) {
    startNotes(newSeed);
    for (auto& b : notebook::blocks) if (b.bytes) b.before.assign(x32::gp<u8>(b.at), x32::gp<u8>(b.at) + b.bytes);
    for (size_t i = 0; i < notebook::watched.size(); ++i) notebook::watchedBefore[i].assign(x32::gp<u8>(notebook::watched[i].first), x32::gp<u8>(notebook::watched[i].first) + notebook::watched[i].second);
}
inline std::string changesOf(const std::string& name, u32 at, const std::vector<u8>& before) {
    std::string t;
    for (u32 i = 0; i + 4 <= before.size(); i += 4) {
        u32 old;
        std::memcpy(&old, &before[i], 4);
        const u32 now = x32::m32(at + i);
        if (now == old) continue;
        const float number = std::bit_cast<float>(now), size = std::fabs(number);
        const std::string place = notebook::nameIn(now);
        const bool isPointer = place[0] == '#' || place[0] == 'e', isNumber = size > 1e-9f && size < 1e12f && place[0] != '#' && place.compare(0, 4, "exe:") != 0;
        t += say("\n %s+%X = ", name.c_str(), i) + (isNumber ? about(number) : isPointer ? place : say("%X", now));
    }
    return t;
}
inline std::string changes() {
    std::string t;
    for (size_t i = 0; i < notebook::blocks.size(); ++i) if (notebook::blocks[i].bytes) t += changesOf(say("#%d", static_cast<int>(i)), notebook::blocks[i].at, notebook::blocks[i].before);
    for (size_t i = 0; i < notebook::watched.size(); ++i) t += changesOf(say("exe:%X", notebook::watched[i].first), notebook::watched[i].first, notebook::watchedBefore[i]);
    return t;
}
inline std::string report() { return notes + changes(); }
inline std::string report(u32 result) { return say("%X ", result) + report(); }
}  // namespace test
