// archive_parts.cpp - the functions of a part of an archive that is held by copies (shared_part.h): each question goes on to the archive itself, the last copy closes the part.
#include "own/save/shared_part.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace save {
namespace {
using namespace game;
namespace exe = ::game::exe;
using mission::Archive; using mission::SharedPart;
constexpr char kModule[] = "save_archive_parts";
enum ReadingSlot : u32 { kOpen = 1, kClose = 2, kRead = 4, kHas = 5, kList = 6 };                       // the table of an archive that is read ..
constexpr u32 kWrite = 3;                                                                               // .. and the one function that an archive that is written has in its place

template <u32 kTable, u32 kBareTable> void letGo(SharedPart* part) {
    part->table = kTable;
    if (--*part->users.get() == 0) {
        release(part->users.get());
        part->archive->close();
    }
    part->table = kBareTable;
}
// one entry of the game for reading and one for writing: they are equal, only the types differed there
void open(SharedPart* part, u32 keyKind, u32 key) { callVirtual(part->archive.get(), kOpen, {keyKind, key}); }
void close(SharedPart* part) { callVirtual(part->archive.get(), kClose); }

// reading. The game gives a value for "not there" along (otherwiseKind, otherwise), but does not look at it: a part asked this way leaves "to" as it was
void readOr(SharedPart* part, u32 keyKind, u32 key, u32 kind, u32 to, u32 /*otherwiseKind*/, u32 /*otherwise*/) { callVirtual(part->archive.get(), kRead, {keyKind, key, kind, to}); }
u32 has(SharedPart* part, u32 keyKind, u32 key) { return callVirtual(part->archive.get(), kHas, {keyKind, key}); }
void list(SharedPart* part, Archive::Names* names) { callVirtual(part->archive.get(), kList, {names}); }
// writing
void write(SharedPart* part, u32 keyKind, u32 key, u32 kind, u32 value) { callVirtual(part->archive.get(), kWrite, {keyKind, key, kind, value}); }

constexpr u32 kFreeToo = 1;                                               // flag of a deleting destructor: the object stood alone in memory
u32* destroyWriting(u32* archive, u32 how) {
    *archive = exe::vtable::WriteArchive;
    if (how & kFreeToo) release(archive);
    return archive;
}

void letGoReading(SharedPart* part) { letGo<exe::vtable::ReadPart, exe::vtable::ReadArchive>(part); }
void letGoWriting(SharedPart* part) { letGo<exe::vtable::WritePart, exe::vtable::WriteArchive>(part); }

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_ArchiveReaderRef_Destroy), kModule, "letGoReading", GAME_MEMBER(letGoReading)},
    {EXE_ROW(fn::files::BSP_ArchiveWriterRef_Destroy), kModule, "letGoWriting", GAME_MEMBER(letGoWriting)},
    {EXE_ROW(fn::render::ArchiveReaderRef_ForwardSlot04), kModule, "open (reading)", GAME_MEMBER(open)},
    {EXE_ROW(fn::physics::ArchiveWriterRef_ForwardSlot04), kModule, "open (writing)", GAME_MEMBER(open)},
    {EXE_ROW(fn::files::BSP_ArchiveReaderRef_ForwardSlot08), kModule, "close (reading)", GAME_MEMBER(close)},
    {EXE_ROW(fn::files::BSP_ArchiveWriterRef_ForwardSlot08), kModule, "close (writing)", GAME_MEMBER(close)},
    {EXE_ROW(fn::render::ArchiveReaderRef_ForwardSlot10), kModule, "readOr", GAME_MEMBER(readOr)},
    {EXE_ROW(fn::save::ArchiveReaderRef_ForwardSlot14), kModule, "has", GAME_MEMBER(has)},
    {EXE_ROW(fn::files::BSP_ArchiveReaderRef_ForwardSlot18), kModule, "list", GAME_MEMBER(list)},
    {EXE_ROW(fn::save::ArchiveWriterRef_ForwardSlot0C), kModule, "write", GAME_MEMBER(write)},
    {EXE_ROW(fn::weapons::ArchiveWriter_ScalarDeletingDestructor), kModule, "destroyWriting", GAME_MEMBER(destroyWriting)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace save
extern "C" const x32::Fn k3a_00410630 = GAME_MEMBER(::save::letGoReading); extern "C" void k3_00410630(x32::Cpu& c) { k3a_00410630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004107B0 = GAME_MEMBER(::save::letGoWriting); extern "C" void k3_004107B0(x32::Cpu& c) { k3a_004107B0(c); }   // K3 direct target
