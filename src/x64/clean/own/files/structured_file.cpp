// structured_file.cpp - opening a structured file and its outermost part; the whole numbers and texts of a part. structured_file.h says what such a file is.
#include "own/files/structured_file.h"
#include "own/guest_field.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_structured_file";
constexpr u32 kBytesOfHead = 1000;                                        // name and size of the outermost part are taken off a count that nobody looks at

// ---- the reader
FileReader* clearHead(FileReader* r) {
    r->source.stream.address = 0;
    r->unknown04 = r->unknown08 = r->unknown0C = 0;
    return r;
}
FileReader* constructReader(FileReader* r) {
    clearHead(r);
    for (String& name : r->names) name.construct();
    r->openParts = 0;
    r->unknown64 = -1;
    r->unknown68 = r->unknown6C = 0;
    return r;
}
FileReader* constructReaderOf(FileReader* r, Stream* source) {
    constructReader(r);
    call(exe::fn::files::BSP_StreamReader_AssignStream, r, {source});
    return r;
}
void destroyNames(String* names) { call(exe::fn::other::fn_BF7C6E, 0, {names, static_cast<u32>(sizeof(String)), kMostOpenParts, exe::fn::other::BSP_NativeString_DestroyStorage}); }           // from the last to the first; runs when the making of a reader failed
void skip(FileReader* r, u32 bytes, u32* /*skipped*/) { callVirtual(r->source.stream.get(), stream::kSeek, {bytes, 0, kFromHere}); }

// ---- the outermost part: its name, its size
u32 readNumberFor(FileReader* r, u32* bytesLeft) { return call(exe::fn::files::BSP_StreamReader_ReadDwordSlot34AndDebit, r, {bytesLeft}); }
FilePart* constructRoot(FilePart* p, FileReader* r) {
    p->counted = {exe::var::rdata::rdata_D68BB4, 1};
    setRef(p->reader, r);
    p->parent.address = 0;
    p->name.construct();
    p->depth = 0;
    u32 count = kBytesOfHead;
    String name;
    p->name.assign(*call<const String*>(exe::fn::files::BSP_StreamReader_ReadStringAndDebit, r, {&name, &count}));
    name.destroy();
    p->size = p->bytesLeft = readNumberFor(r, &count);
    const s32 place = r->openParts++;
    if (place >= 0 && place < kMostOpenParts) r->names[place].assign(p->name);                        // the game wrote an eleventh name over the count itself
    return p;
}
PartHandle* openRoot(FileReader* r, PartHandle* to) {
    setRef(to->part, call<FilePart*>(exe::fn::other::BSP_StructuredNode_ConstructRoot, allocate(sizeof(FilePart)), {r}));
    return to;
}

// ---- values of an open part
u32* bytesLeftOf(const PartHandle* h) { return Ref<u32>{hot::guestField(h->part, offsetof(FilePart, bytesLeft))}.get(); }
u32 readNumber(PartHandle* h) { return readNumberFor(h->part->reader.get(), bytesLeftOf(h)); }
u32 readNumberB(PartHandle* h) { return call(exe::fn::files::BSP_StreamReader_ReadDwordAndDebit, h->part->reader, {bytesLeftOf(h)}); }                     // the same through the second of two equal functions of the stream
String* readText(PartHandle* h, String* to) {
    call(exe::fn::other::BSP_StructuredNode_ReadString, h->part, {to});
    return to;
}
PartHandle* readTextOfLibrary(PartHandle* h, void* to) {                  // to = a std::string of the game
    String text;
    const char* const characters = call<const String*>(exe::fn::scene::fileReadText, h, {&text})->text();
    call(exe::fn::other::BSP_CharacterString_AssignCounted, to, {characters, static_cast<u32>(std::strlen(characters))});
    text.destroy();
    return h;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamReader_Construct), kModule, "clearHead", GAME_MEMBER(clearHead)},
    {EXE_ROW(fn::other::BSP_StructuredReader_Construct), kModule, "constructReader", GAME_MEMBER(constructReader)},
    {EXE_ROW(fn::scene::StructuredReader_ConstructWithStream), kModule, "constructReaderOf", GAME_MEMBER(constructReaderOf)},
    {EXE_ROW(fn::scene::StructuredReader_DestroyNameStack), kModule, "destroyNames", GAME_MEMBER(destroyNames)},
    {EXE_ROW(fn::files::BSP_StreamReader_SkipRelative), kModule, "skip", GAME_MEMBER(skip)},
    {EXE_ROW(fn::other::BSP_StructuredNode_ConstructRoot), kModule, "constructRoot", GAME_MEMBER(constructRoot)},
    {EXE_ROW(fn::other::BSP_StructuredReader_CreateRoot), kModule, "openRoot", GAME_MEMBER(openRoot)},
    {EXE_ROW(fn::scene::fileReadNumber), kModule, "readNumber", GAME_MEMBER(readNumber)},
    {EXE_ROW(fn::other::BSP_StructuredNodeHandle_SkipU32), kModule, "readNumberB", GAME_MEMBER(readNumberB)},
    {EXE_ROW(fn::scene::fileReadText), kModule, "readText", GAME_MEMBER(readText)},
    {EXE_ROW(fn::other::BSP_StructuredNode_ReadCharacterString), kModule, "readTextOfLibrary", GAME_REGISTERS(readTextOfLibrary)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BF09A0 = GAME_MEMBER(::files::clearHead); extern "C" void k3_00BF09A0(x32::Cpu& c) { k3a_00BF09A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEA150 = GAME_MEMBER(::files::constructReader); extern "C" void k3_00BEA150(x32::Cpu& c) { k3a_00BEA150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF03E0 = GAME_MEMBER(::files::skip); extern "C" void k3_00BF03E0(x32::Cpu& c) { k3a_00BF03E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEA380 = GAME_MEMBER(::files::constructRoot); extern "C" void k3_00BEA380(x32::Cpu& c) { k3a_00BEA380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEA700 = GAME_MEMBER(::files::openRoot); extern "C" void k3_00BEA700(x32::Cpu& c) { k3a_00BEA700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9A00 = GAME_MEMBER(::files::readNumber); extern "C" void k3_00BE9A00(x32::Cpu& c) { k3a_00BE9A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9A10 = GAME_MEMBER(::files::readNumberB); extern "C" void k3_00BE9A10(x32::Cpu& c) { k3a_00BE9A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEA010 = GAME_MEMBER(::files::readText); extern "C" void k3_00BEA010(x32::Cpu& c) { k3a_00BEA010(c); }   // K3 direct target
