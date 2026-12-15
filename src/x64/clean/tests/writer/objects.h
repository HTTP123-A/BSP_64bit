// objects.h - tests of small functions: eight made-up objects full of plain numbers, and every function they call is a note taker described by a short text.
//   Scene s(r, {{0x75B4C0, "i"}, ...});  s.slot(23, "i", kYesNo);  s.link(0, 0x3F0, 1);  run(0x..., s.at(0), {...});  return s.say(eax);
#pragma once
#include "notes.h"
#include <utility>

namespace test {
// one letter for each argument: i number or object, b byte, h half word, f float, v Vec3*, w six words*, t text, S String*, o something that is made on the stack. A leading * also shows edx
struct Callee { u32 address; const char* arguments; Result result = kAny; };
constexpr int kObjects = 8, kObjectWords = 0x1400 / 4, kMostCallees = 64;
inline Callee callees[kMostCallees];
inline u32 answers[kMostCallees];                                         // 0: made from the note, else this
inline int calleeCount = 0;
inline char programText[] = "a text of this program";
inline std::string textAt(u32 address) {
    const bool isGame = address >= 0xCE0000 && address < 0xE20000;
    const u32 here = addressOf("x");
    if (!isGame && !(address > here - 0x400000 && address < here + 0x400000)) return nameOf(address);
    return std::string(x32::gp<const char>(address), 0, 24);
}
inline std::string words(u32 address, int count, bool isFloat) {
    std::string text = "{";
    for (int i = 0; i < count; ++i) text += isFloat ? about(x32::gp<float>(address)[i]) + " " : nameOf(x32::gp<u32>(address)[i]) + " ";
    return text + "}";
}
template <int I> void noteCallee(Cpu& c) {
    const Callee& callee = callees[I];
    const char* letters = callee.arguments;
    std::string text = say("%X(%s", callee.address, nameOf(c.ecx).c_str());
    if (*letters == '*') { text += " edx " + nameOf(c.edx); ++letters; }
    int i = 0;
    for (; letters[i]; ++i) {
        const u32 value = argument(c, i + 1);
        text += " ";
        switch (letters[i]) {
            case 'b': text += say("%X", value & 0xFF); break;
            case 'h': text += say("%X", value & 0xFFFF); break;
            case 'f': text += about(std::bit_cast<float>(value)); break;
            case 'v': text += words(value, 3, true); break;
            case 'w': text += words(value, 6, false); break;
            case 't': text += textAt(value); break;
            case 'S': text += say(*x32::gp<String>(value)); break;
            case 'o': break;
            default: text += nameOf(value);
        }
    }
    const u32 hash = answer(text + ")");
    const u32 eax = answers[I] ? answers[I] : hash;
    if (callee.result == kNumber) leaveStubFloat(c, i, static_cast<float>(hash % 4000) * 0.25f);
    else leaveStub(c, i, callee.result == kYesNo ? (hash & 0xFFFFFF00) | (hash >> 8 & 1) : eax);
}
template <int... I> x32::Fn calleeNote(int which, std::integer_sequence<int, I...>) {
    static constexpr x32::Fn all[] = {&noteCallee<I>...};
    return all[which];
}
inline std::string without(std::string notes, std::initializer_list<const char*> calls) {        // leaves out notes that one of the two versions does not make
    for (const char* call : calls)
        for (size_t at; (at = notes.find(call)) != std::string::npos;) notes.erase(at, notes.find(';', at) + 2 - at);
    return notes;
}
struct ObjectMemory { u32 objects[kObjects][kObjectWords], table[256]; char texts[8][64]; };
class Scene {
public:
    Scene(Random& r, std::initializer_list<Callee> functions) : random_(r) {
        static ObjectMemory* kept = nullptr;
        if (!kept) {
            kept = fresh<ObjectMemory>();
            for (int i = 0; i < kMostCallees; ++i) slots_[i] = addressFor(calleeNote(i, std::make_integer_sequence<int, kMostCallees>()));
        }
        memory_ = kept;
        worldFirst = addressOf(memory_);
        worldEnd = addressOf(memory_ + 1);
        startNotes(r.next());
        calleeCount = 0;
        for (const Callee& f : functions) add(f);
        noteFunctions();
        putNotes = noteFunctions;
        for (auto& object : memory_->objects) for (u32& word : object) word = plainWord();
        for (u32& entry : memory_->table) entry = 0xBAD000;
        for (auto& object : memory_->objects) object[0] = addressOf(memory_->table);
    }
    u32 plainWord() {
        const int kind = random_.below(10);
        return kind < 2 ? 0 : kind < 4 ? static_cast<u32>(random_.below(12)) : std::bit_cast<u32>(random_.number(-50.0f, 50.0f));
    }
    void slot(int number, const char* arguments, Result result = kAny, u32 fixed = 0) {
        add({static_cast<u32>(number), arguments, result});
        answers[calleeCount - 1] = fixed;
        memory_->table[number] = slots_[calleeCount - 1];
    }
    void answerOf(u32 address, u32 fixed) { for (int i = 0; i < calleeCount; ++i) if (callees[i].address == address) answers[i] = fixed; }
    u32* at(int object, u32 offset = 0) { return &memory_->objects[object][offset / 4]; }
    u32& word(int object, u32 offset) { return *at(object, offset); }
    u8& byte(int object, u32 offset) { return reinterpret_cast<u8*>(memory_->objects[object])[offset]; }
    float& number(int object, u32 offset) { return *reinterpret_cast<float*>(at(object, offset)); }
    void link(int from, u32 offset, int to, u32 inside = 0) { word(from, offset) = addressOf(at(to, inside)); }
    void maybeLink(int from, u32 offset, int to, u32 inside = 0) { if (random_.chance(25)) word(from, offset) = 0; else link(from, offset, to, inside); }
    void text(int object, u32 offset, const char* t) {                    // a String there
        char* to = memory_->texts[nextText_++];
        std::snprintf(to, 64, "%s", t);
        word(object, offset) = static_cast<u32>(std::strlen(t));
        word(object, offset + 4) = *t ? addressOf(to) : 0;
    }
    std::string say(u32 eax = 0) {                                        // the notes and all that stands in the objects now
        std::string out = test::say("= %s ", nameOf(eax).c_str()) + notes;
        for (int i = 0; i < kObjects; ++i)
            for (int part = 0; part < kObjectWords; part += 0x20) {
                u32 sum = 0;
                for (int k = part; k < part + 0x20; ++k) sum = (sum ^ memory_->objects[i][k]) * 0x01000193;
                out += test::say("%X.%X:%X ", i, part * 4, sum & 0xFFFF);
            }
        return out;
    }
private:
    static void noteFunctions() {
        for (int i = 0; i < calleeCount; ++i)
            if (callees[i].address > 0x1000) x32::set_fn(callees[i].address, calleeNote(i, std::make_integer_sequence<int, kMostCallees>()), "note");
    }
    void add(const Callee& f) { answers[calleeCount] = 0; callees[calleeCount++] = f; }
    static inline u32 slots_[kMostCallees];
    ObjectMemory* memory_;
    int nextText_ = 0;
    Random& random_;
};
}  // namespace test
