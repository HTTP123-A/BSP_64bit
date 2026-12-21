// archive_text.cpp - writes an archive as Lua text: [...] = value lines in tables. It goes to the storage (saves) or to an open file (other archives).
#include "../shared/owners.h"
#include "archive.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "storage.h"

namespace mission {
namespace {
// kinds of values that only the writer knows, next to those of Archive
enum Kind : u32 { kReference = 4, kVector3 = 5, kVector2 = 6, kMatrix = 7, kVector4 = 8, kNumberAsText = 10 };
bool isScrambled() { return game::global<u8>(exe::var::mission::scrambled) != 0; }

struct TextWriter {                                                       // FileWriter in archive.h is the same without a file
    u32 table;
    s32 depth;
    u32 unknown08, file;
};
// the file the text goes to is a global of the game (0 = the storage); a writer to a file sets it around each of its writes (BD8D10)

class ToFile {
public:
    explicit ToFile(u32 file) { owners::archiveFilePlace<u32>() = file; }
    ~ToFile() { owners::archiveFilePlace<u32>() = 0; }
};
void send(const std::string& text) {                                      // BD6BD0
    std::string out = text;
    if (isScrambled()) {                                                  // without blanks, the halves of every byte exchanged (a signed shift: sar)
        out.clear();
        for (const char c : text) if (c != ' ' && c != '\r' && c != '\n' && c != '\t') out += static_cast<char>(static_cast<signed char>(c) >> 4 | static_cast<u8>(c) << 4);
    }
    if (out.empty()) return;
    const OwnedString data(out);
    if (isScrambled() || owners::archiveFile<u32>()) {
        const s32 chunk = isScrambled() ? 1 : data.length;                // BD618B writes each encoded byte separately
        for (s32 i = 0; i < data.length; i += chunk)
            call(exe::fn::mission::writeToFile, 0, {data.text() + i, 1, chunk, owners::archiveFile<u32>()});
    } else call(exe::fn::mission::appendText, owners::storage<Ref<Storage>>().get(), {&data});
}

// ---- numbers as the game prints them
std::string textOf(s32 value) { return std::to_string(value); }
// "%f" of the game's old runtime: a value in the middle between two texts is rounded away from zero, today's runtimes take the even digit (985.6328125)
std::string textOf(float value) {
    constexpr int kKept = 6, kExact = 24;                                 // digits behind the point
    char digits[80];
    std::string text(digits, static_cast<size_t>(std::snprintf(digits, sizeof digits, "%.*f", kExact, static_cast<double>(value))));
    const size_t point = text.find('.');
    if (point == std::string::npos) return text;                          // no number
    const bool isUp = text[point + kKept + 1] >= '5';
    text.resize(point + kKept + 1);
    if (!isUp) return text;
    for (size_t i = text.size(); i-- > 0;) {
        if (text[i] == '.') continue;
        if (text[i] == '-') return text.insert(1, "1");
        if (text[i] != '9') return ++text[i], text;
        text[i] = '0';
    }
    return text.insert(0, "1");
}
float floatOf(u32 bits) { return std::bit_cast<float>(bits); }
std::string row(const float* values, int count) {
    std::string text = "{ ";
    for (int i = 0; i < count; ++i) text += (i ? ", " : "") + textOf(values[i]);
    return text + " }";
}
std::string matrix(const float* values) {
    std::string text = "{ ";
    for (int y = 0; y < 4; ++y) {
        text += "{ ";
        for (int x = 0; x < 4; ++x) text += textOf(*values++) + ", ";
        text += "}, ";
    }
    return text + "}";
}
std::string quoted(const char* value) {
    std::string text = "\"";
    for (; value && *value; ++value) {
        if (*value == '\\' || *value == '"') text += '\\';
        text += *value;
    }
    return text + "\"";
}
std::string valueText(u32 kind, u32 value) {
    const auto* numbers = reinterpret_cast<const float*>(static_cast<uintptr_t>(value));
    switch (kind) {
    case Archive::kText: return quoted(x32::gp<char>(value));
    case Archive::kWhole: return textOf(static_cast<s32>(value));
    case Archive::kFloat: return textOf(floatOf(value));
    case Archive::kYesNo: return value & 0xFF ? "true" : "false";
    case kReference: return textOf(call<s32>(game::global<u32>(exe::var::mission::numberOfReference), value));
    case kVector3: return row(numbers, 3);
    case kVector2: return row(numbers, 2);
    case kMatrix: return matrix(numbers);
    case kVector4: return row(numbers, 4);
    case kNumberAsText: return "\"" + textOf(static_cast<s32>(value)) + "\"";
    }
    return "";
}
// a name at the top is a global variable, below it is a key of a table
std::string keyText(const TextWriter& writer, u32 kind, u32 value) {
    const std::string name = kind == Archive::kName || writer.depth == 0 ? x32::gp<char>(value) : "";
    if (writer.depth == 0) return name + " = ";
    return "[" + (kind == Archive::kName ? "\"" + name + "\"" : kind == Archive::kWhole ? textOf(static_cast<s32>(value)) : kind == Archive::kFloat ? textOf(floatOf(value)) : "") + "] = ";
}
std::string indent(const TextWriter& writer) { return std::string(static_cast<size_t>(std::max(writer.depth, 0)), '\t'); }
const char* lineEnd(const TextWriter& writer) { return writer.depth == 0 ? "\n" : ",\n"; }

void open(TextWriter* writer, u32 keyKind, u32 key) {
    send(indent(*writer) + keyText(*writer, keyKind, key) + "{\n");
    ++writer->depth;
}
void close(TextWriter* writer) {
    --writer->depth;
    send(indent(*writer) + "}" + lineEnd(*writer));
}
void write(TextWriter* writer, u32 keyKind, u32 key, u32 kind, u32 value) {
    send(indent(*writer));
    send(keyText(*writer, keyKind, key));
    send(valueText(kind, value));
    send(lineEnd(*writer));
}
class Scrambled {
public:
    Scrambled() { game::global<u8>(exe::var::mission::scrambled) = 1; }
    ~Scrambled() { game::global<u8>(exe::var::mission::scrambled) = 0; }
};

// "InStorage" writes go wherever textFile() points (0 = the storage); "InFile" ones set it to their file for the time of the write
void openInStorage(TextWriter* writer, u32 keyKind, u32 key) { open(writer, keyKind, key); }
void closeInStorage(TextWriter* writer) { close(writer); }
void writeInStorage(TextWriter* writer, u32 keyKind, u32 key, u32 kind, u32 value) { write(writer, keyKind, key, kind, value); }
void openInFile(TextWriter* writer, u32 keyKind, u32 key) { const ToFile to(writer->file); open(writer, keyKind, key); }
void closeInFile(TextWriter* writer) { const ToFile to(writer->file); close(writer); }
void writeInFile(TextWriter* writer, u32 keyKind, u32 key, u32 kind, u32 value) { const ToFile to(writer->file); write(writer, keyKind, key, kind, value); }
void writePlain(TextWriter* writer, const String* text) {                // BD6DB0: by the string's length; plain text goes straight to the file, never to the storage
    const ToFile to(writer->file);
    if (isScrambled()) { send(text->characters ? std::string(text->characters.get(), static_cast<size_t>(text->length)) : std::string()); return; }
    if (writer->file) call(exe::fn::mission::writeToFile, 0, {text->characters ? text->characters.address : exe::var::data::data_109CEE5, 1, text->length, writer->file});
}
void openScrambled(TextWriter* writer, u32 keyKind, u32 key) { const Scrambled scrambled; openInFile(writer, keyKind, key); }
void writeScrambled(TextWriter* writer, u32 keyKind, u32 key, u32 kind, u32 value) { const Scrambled scrambled; writeInFile(writer, keyKind, key, kind, value); }

// ---- a part of an archive that closes when the last copy of this object is gone
struct SharedPart { u32 table; Ref<s32> users; Ref<const Archive> archive; };
template <u32 kTable> SharedPart* openPart(SharedPart* part, const Archive* archive, u32 keyKind, u32 key) {
    part->table = kTable;
    setRef(part->users, static_cast<s32*>(game::allocate(sizeof(s32))));
    *part->users.get() = 1;
    setRef(part->archive, archive);
    archive->open({keyKind, key});
    return part;
}
template <u32 kTable> SharedPart* partOf(const Archive* archive, SharedPart* part, u32 keyKind, u32 key) { return openPart<kTable>(part, archive, keyKind, key); }

x32::Rep rows[] = {
    {0xBD8C80, "mission_archive_text", "openInStorage", GAME_MEMBER(openInStorage)},
    {0xBD6CC0, "mission_archive_text", "closeInStorage", GAME_MEMBER(closeInStorage)},
    {0xBD8CD0, "mission_archive_text", "writeInStorage", GAME_MEMBER(writeInStorage)},
    {0xBD8D10, "mission_archive_text", "openInFile", GAME_MEMBER(openInFile)},
    {0xBD6D00, "mission_archive_text", "closeInFile", GAME_MEMBER(closeInFile)},
    {0xBD8D70, "mission_archive_text", "writeInFile", GAME_MEMBER(writeInFile)},
    {0xBD6DB0, "mission_archive_text", "writePlain", GAME_MEMBER(writePlain)},
    {0xBD8DD0, "mission_archive_text", "openScrambled", GAME_MEMBER(openScrambled)},
    {0xBD8DF0, "mission_archive_text", "writeScrambled", GAME_MEMBER(writeScrambled)},
    {0xBD4EB0, "mission_archive_text", "openPart (reading)", GAME_MEMBER(openPart<exe::vtable::ReadPart>)},
    {0xBD4F30, "mission_archive_text", "openPart (writing)", GAME_MEMBER(openPart<exe::vtable::WritePart>)},
    {0xBD4FE0, "mission_archive_text", "partOf (reading)", GAME_MEMBER(partOf<exe::vtable::ReadPart>)},
    {0xBD5010, "mission_archive_text", "partOf (writing)", GAME_MEMBER(partOf<exe::vtable::WritePart>)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
extern "C" const x32::Fn k3a_00BD5010 = &x32::FnT<decltype(&::mission::partOf<13514644>)>::adapt<x32::CC_THISCALL, &::mission::partOf<13514644>>; extern "C" void k3_00BD5010(x32::Cpu& c) { k3a_00BD5010(c); }   // K3 direct target (batch 6: adapter of this module)
