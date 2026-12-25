// structured_file.h - a structured file (models, scenes, clouds): a tree of named parts, each with a count of its bytes that are not read yet.
// The functions that read out of an open part are in own/scene/structured_reader.cpp.
#pragma once
#include "own/files/streams.h"

namespace files {
constexpr s32 kMostOpenParts = 10;                                        // one inside the other
struct FileReader {
    StreamRef source;
    u32 unknown04, unknown08, unknown0C;
    String names[kMostOpenParts];                                         // of the parts that are open now, the outermost first
    s32 openParts;
    s32 unknown64;                                                        // ? -1 in a new reader
    u32 unknown68, unknown6C;
};
AT_OFFSET(FileReader, names, 0x10); AT_OFFSET(FileReader, openParts, 0x60); static_assert(sizeof(FileReader) == 0x70);

struct FilePart {
    Stream counted;                                                       // table and holders, as a stream has them
    Ref<FileReader> reader;                                               // null: the part is closed
    Ref<FilePart> parent;
    String name;
    s32 depth;
    u32 size, bytesLeft;
};
AT_OFFSET(FilePart, name, 0x10); AT_OFFSET(FilePart, bytesLeft, 0x20); static_assert(sizeof(FilePart) == 0x24);
struct PartHandle { Ref<FilePart> part; };                                // what the loaders of the game hold
}  // namespace files
