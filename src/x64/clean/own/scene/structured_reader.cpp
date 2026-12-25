// structured_reader.cpp - reading a structured file (models, scenes): a tree of named parts, each with a count of its bytes that are not read yet.
//   Every read goes through the FileReader to the stream below; the stream says how many bytes it took, and they go off the count of the part.
//   The FileWriter does the same the other way round.
#include "own/guest_field.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "stream_slots.h"

namespace scene_structured_reader {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct FileReader {
    Ref<void> stream;
    u8 unknown04[0x5C];
    s32 openParts;
    u32 headWord;                                                         // the first word of the file: its version
};
AT(FileReader, openParts, 0x60);
struct FileWriter { Ref<void> stream; };
struct FilePart {
    u32 table;
    s32 users;
    Ref<FileReader> reader;                                               // null: the part is closed
    Ref<FilePart> parent;
    u32 nameLength;
    Ref<char> name;
    s32 depth;
    u32 size;                                                             // bytes
    u32 bytesLeft;
};
AT(FilePart, bytesLeft, 0x20);
struct PartHandle { Ref<FilePart> part; };                                // what the loaders of the game hold

// ---- the reader and the writer. Where the stream writes its count, the exe has the size or the value itself: a stream that tells nothing takes off that much
void readBytes(FileReader* reader, void* to, u32 bytes, u32* bytesLeft) {
    u32 bytesRead = bytes;
    callVirtual(reader->stream.get(), stream::kRead, {to, bytes, &bytesRead});
    *bytesLeft -= bytesRead;
}
float readFloat(FileReader* reader, u32* bytesLeft) {
    u32 bytesRead = 0;
    const float value = callVirtualFloat(reader->stream.get(), stream::kReadFloat, {&bytesRead});
    *bytesLeft -= bytesRead;
    return value;
}
void writeBytes(FileWriter* writer, const void* from, u32 bytes, u32* bytesLeft) {
    u32 bytesWritten = bytes;
    callVirtual(writer->stream.get(), stream::kWrite, {from, bytes, &bytesWritten});
    *bytesLeft -= bytesWritten;
}
void writeWord(FileWriter* writer, u32 value, u32* bytesLeft) {
    u32 bytesWritten = value;
    callVirtual(writer->stream.get(), stream::kWriteWord, {value, &bytesWritten});
    *bytesLeft -= bytesWritten;
}
void writeFloat(FileWriter* writer, float value, u32* bytesLeft) {
    u32 bytesWritten = word(value);
    callVirtual(writer->stream.get(), stream::kWriteFloat, {value, &bytesWritten});
    *bytesLeft -= bytesWritten;
}

// ---- the same for a part of the file
void readPartBytes(PartHandle* handle, void* to, u32 bytes) {
    FilePart* const part = handle->part.get();
    readBytes(part->reader.get(), to, bytes, &part->bytesLeft);
}
float readPartFloat(PartHandle* handle) {
    FilePart* const part = handle->part.get();
    return readFloat(part->reader.get(), &part->bytesLeft);
}
PartHandle* readPartFloatTo(PartHandle* handle, float* to) {
    *to = readPartFloat(handle);
    return handle;
}
void readHeadWord(PartHandle* handle) {
    FilePart* const part = handle->part.get();
    FileReader* const reader = part->reader.get();
    reader->headWord = callVia(k3_00BF02A0, exe::fn::files::BSP_StreamReader_ReadDwordAndDebit, reader, {hot::guestField(handle->part, offsetof(FilePart, bytesLeft))});
}
u32 headWord(const PartHandle* handle) { return handle->part->reader->headWord; }

// what is not read of the part is skipped; for its parent the whole part counts as read
void closePart(PartHandle* handle) {
    FilePart* const part = handle->part.get();
    if (part->parent) part->parent->bytesLeft -= part->size;
    if (part->bytesLeft != 0) {
        u32 bytesSkipped = 0;                                             // nobody writes or reads it
        callVia(k3_00BF03E0, exe::fn::files::BSP_StreamReader_SkipRelative, part->reader, {part->bytesLeft, &bytesSkipped});
        part->bytesLeft = 0;
    }
    --part->reader->openParts;
    part->reader.address = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_StructuredReader_ReadRawBytesDebitActual), "scene_structured_reader", "readBytes", GAME_MEMBER(readBytes)},
    {EXE_ROW(fn::files::BSP_StreamWrapper_ReadFloatAndAccount), "scene_structured_reader", "readFloat", GAME_MEMBER(readFloat)},
    {EXE_ROW(fn::files::BSP_StreamWriter_WriteBytesAndDebit), "scene_structured_reader", "writeBytes", GAME_MEMBER(writeBytes)},
    {EXE_ROW(fn::files::BSP_StreamWriter_WriteDwordAndDebit), "scene_structured_reader", "writeWord", GAME_MEMBER(writeWord)},
    {EXE_ROW(fn::files::BSP_StreamWriter_WriteFloatAndDebit), "scene_structured_reader", "writeFloat", GAME_MEMBER(writeFloat)},
    {EXE_ROW(fn::scene::readBytes), "scene_structured_reader", "readPartBytes", GAME_MEMBER(readPartBytes)},
    {EXE_ROW(fn::scene::fileReadFloat), "scene_structured_reader", "readPartFloat", GAME_MEMBER(readPartFloat)},
    {EXE_ROW(fn::physics::readFloat), "scene_structured_reader", "readPartFloatTo", GAME_MEMBER(readPartFloatTo)},
    {EXE_ROW(fn::other::BSP_StructuredNode_ReadControlWord), "scene_structured_reader", "readHeadWord", GAME_MEMBER(readHeadWord)},
    {EXE_ROW(fn::other::BSP_StructuredNode_GetControlWord), "scene_structured_reader", "headWord", GAME_MEMBER(headWord)},
    {EXE_ROW(fn::scene::fileSkip), "scene_structured_reader", "closePart", GAME_MEMBER(closePart)},
};
extern "C" const x32::Fn k3a_00BE99D0 = GAME_MEMBER(readPartFloat); extern "C" void k3_00BE99D0(x32::Cpu& c) { k3a_00BE99D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9A40 = GAME_MEMBER(readHeadWord); extern "C" void k3_00BE9A40(x32::Cpu& c) { k3a_00BE9A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9A60 = GAME_MEMBER(readPartFloatTo); extern "C" void k3_00BE9A60(x32::Cpu& c) { k3a_00BE9A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9B20 = GAME_MEMBER(headWord); extern "C" void k3_00BE9B20(x32::Cpu& c) { k3a_00BE9B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9C40 = GAME_MEMBER(closePart); extern "C" void k3_00BE9C40(x32::Cpu& c) { k3a_00BE9C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF02C0 = GAME_MEMBER(readFloat); extern "C" void k3_00BF02C0(x32::Cpu& c) { k3a_00BF02C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF02F0 = GAME_MEMBER(readBytes); extern "C" void k3_00BF02F0(x32::Cpu& c) { k3a_00BF02F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF0340 = GAME_MEMBER(writeWord); extern "C" void k3_00BF0340(x32::Cpu& c) { k3a_00BF0340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF0360 = GAME_MEMBER(writeFloat); extern "C" void k3_00BF0360(x32::Cpu& c) { k3a_00BF0360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF03B0 = GAME_MEMBER(writeBytes); extern "C" void k3_00BF03B0(x32::Cpu& c) { k3a_00BF03B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace scene_structured_reader
