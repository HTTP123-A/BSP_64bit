// path_names.cpp - names of files: one form for all ("./Maps\\old/../USN01.scn" is "maps/usn01.scn"), two names put together, a name for a file block.
#include "own/files/file_system.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_path_names";
bool isSlash(char c) { return c == '/' || c == '\\'; }
char smallLetter(char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 'a' - 'A') : c; }

// Small letters, "/" for every kind and number of slashes, "." and ".." resolved. ".." at the start of a name that does not begin with "/" stays; so does the "/" at the end
String* cleanPath(String* to, const String* from) {
    constexpr u32 kShortName = 256;                                       // characters; a longer one gets a block of its own
    char onStack[kShortName + 4];                                             // 4: a name of ".." parts only grows by one character
    const bool isLong = static_cast<u32>(from->length) >= kShortName;
    char* const work = isLong ? static_cast<char*>(allocate(static_cast<u32>(from->length) + 1)) : onStack;
    std::strcpy(work, from->text());
    const char *in = work, *const end = work + from->length;
    char *out = work, *root = work;                                       // root: what ".." does not go behind
    if (isSlash(*work)) {
        *work = '/';
        in = out = root = work + 1;
    }
    bool atStart = true;                                                  // of a part of the name
    while (in != end) {
        const s32 left = static_cast<s32>(end - in);
        if (isSlash(*in)) {
            ++in;
            if (!atStart) *out++ = '/';
            atStart = true;
        } else if (atStart && *in == '.' && left == 1) {                  // "maps/." is "maps"
            ++in;
            if (out > work) --out;
            atStart = false;
        } else if (atStart && *in == '.' && isSlash(in[1])) {
            in += 2;
        } else if (atStart && *in == '.' && in[1] == '.' && (left == 2 || isSlash(in[2]))) {
            in += 2;
            if (out == root) {
                *out++ = '.';
                *out++ = '.';
                if (!isLong || out < end) *out++ = '/';                   // a long name of ".." parts only has no room for one more
                root = out;
            } else {
                --out;
                while (out != work && out[-1] != '/') --out;
            }
        } else {
            *out++ = smallLetter(*in++);
            atStart = false;
        }
    }
    *out = '\0';
    to->construct(std::string_view(work));
    if (isLong) release(work);
    return to;
}
String* joinPath(String* to, const String* folder, const String* name) {
    if (folder->isEmpty()) return cleanPath(to, name);
    if (name->isEmpty()) return cleanPath(to, folder);
    String slash, folderAndSlash, whole, clean;
    slash.construct("/");
    call(exe::fn::other::BSP_NativeString_Concat, folder, {&folderAndSlash, &slash});
    call(exe::fn::other::BSP_NativeString_Concat, &folderAndSlash, {&whole, name});
    cleanPath(&clean, &whole);
    whole.destroy();
    folderAndSlash.destroy();
    slash.destroy();
    to->construct(clean);
    clean.destroy();
    return to;
}

// ---- the name of a file block becomes part of a file name. "USN_1942_midway_mission" is "U_1942_m_m": of a long one the numbers and the first letters are left
bool isNumber(const String& text) { return call<s32>(exe::fn::other::fn_BF8417, 0, {text.characters ? text.characters.address : u32(exe::var::data::data_109DBEC)}) != 0; }                                        // atoi, so 0 is none
void append(String* to, const String& piece) {
    const s32 before = to->length;
    to->resize(before + piece.length, true);
    std::memcpy(to->characters.get() + before, piece.characters.get(), static_cast<u32>(piece.length));
}
void prepareBlockName(FileBlock* block) {
    constexpr u32 kLong = 32;
    constexpr s32 kKept = 64;                                             // characters
    String& name = block->name;
    for (char& c : std::span(name.characters.get(), static_cast<size_t>(name.length))) if (std::strchr(" <>=?:;\"*+,./\\|", c)) c = '_';
    if (static_cast<u32>(name.length) <= kLong) return;
    Array<String> parts{};
    callRegisters(exe::fn::text::splitAt, &name, '_', {&parts});
    if (parts.count >= 3 && 3 * parts.count - 1 <= static_cast<s32>(kLong)) {
        name.resize(0, false);
        for (s32 i = 0; i < parts.count; ++i) {
            const bool isLast = i == parts.count - 1;
            const String& part = parts[i];
            if (isLast && isNumber(part)) append(&name, part);
            else if (isLast) call(exe::fn::text::appendCharacter, &name, {static_cast<u8>(*part.characters.get())});
            else {
                String line, piece, whole;                                // "1942_"
                if (isNumber(part)) {
                    line.construct("_");
                    piece.construct(part);
                } else {
                    line.construct("_");
                    call(exe::fn::text::constructCharacter, &piece, {static_cast<u8>(*part.characters.get())});
                }
                call(exe::fn::other::BSP_NativeString_Concat, &piece, {&whole, &line});
                append(&name, whole);
                whole.destroy();
                piece.destroy();
                line.destroy();
            }
        }
    } else {                                                              // meant was: the first 64 characters and the last 64; a place before the start takes its share off, so the second part is empty
        String last, first, whole;
        call(exe::fn::other::BSP_NativeString_Substring, &name, {&last, -kKept, kKept});
        call(exe::fn::other::BSP_NativeString_Substring, &name, {&first, 0, kKept});
        call(exe::fn::other::BSP_NativeString_Concat, &first, {&whole, &last});
        name.assign(whole);
        whole.destroy();
        first.destroy();
        last.destroy();
    }
    call(exe::fn::stringArray::resize, &parts, {0});
    release(parts.items.get());
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::cleanPath), kModule, "cleanPath", GAME_REGISTERS(cleanPath)},
    {EXE_ROW(fn::other::BSP_Path_JoinCanonicalName), kModule, "joinPath", GAME_REGISTERS(joinPath)},
    {EXE_ROW(fn::other::BSP_FileBlock_PrepareIdentifier), kModule, "prepareBlockName", GAME_MEMBER(prepareBlockName)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BEE390 = GAME_REGISTERS(::files::cleanPath); extern "C" void k3_00BEE390(x32::Cpu& c) { k3a_00BEE390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEE520 = GAME_REGISTERS(::files::joinPath); extern "C" void k3_00BEE520(x32::Cpu& c) { k3a_00BEE520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDF950 = GAME_MEMBER(::files::prepareBlockName); extern "C" void k3_00BDF950(x32::Cpu& c) { k3a_00BDF950(c); }   // K3 direct target
