// disk_folder.cpp - a folder of the disk as a place of files (file_system.h): when a file was changed, which files are there, reading while the game goes on.
#include "own/files/file_system.h"
#include "own/shared/library_objects.h"
#include "own/shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_disk_folder";
using Pairs = Tree<NamePair>;
struct PairPlace { Ref<Pairs> pairs; Ref<Pairs::Node> node; };

struct FolderReading {                                                    // a file that Windows reads while the game goes on
    u32 handle;
    Ref<void> overlapped;                                                 // of Windows
    u32 isReading;
    Ref<void> memory, content;                                            // content: the first place in the memory that is a multiple of 64 KB
    GAP(14, 18);
    u32 size[2];                                                          // in bytes, low word first
    String file, askedAs;
    u32 whenReady;                                                        // (content, file, askedAs)
    GAP(34, 38);
};
AT_OFFSET(FolderReading, size, 0x18); AT_OFFSET(FolderReading, whenReady, 0x30); static_assert(sizeof(FolderReading) == 0x38);

struct DiskFolder {
    FilePlace place;
    Array<FolderReading> readings;
    String unknown20;
    u8 isForSaving;                                                       // the folder "persistent_data": what the game writes
    Pairs names;                                                          // name in small letters and the name on the disk?
};
AT_OFFSET(DiskFolder, readings, 0x14); AT_OFFSET(DiskFolder, isForSaving, 0x28); AT_OFFSET(DiskFolder, names, 0x2C); static_assert(sizeof(DiskFolder) == 0x38);

// ---- structures of Windows
struct FileTime { u32 low, high; };
struct FileAttributes { u32 attributes; FileTime made, read, written; u32 size[2]; };
struct SystemTime { u16 year, month, dayOfWeek, day, hour, minute, second, thousandth; };
struct FoundFile { u32 attributes; FileTime made, read, written; u32 size[2], reserved[2]; char name[260], shortName[14]; };
constexpr u32 kFolderFlag = 0x10;                                         // of attributes
static_assert(sizeof(FileAttributes) == 0x24 && sizeof(SystemTime) == 0x10 && sizeof(FoundFile) == 0x140);
template <class R = u32> R windows(u32 import, std::initializer_list<Word> arguments) { return call<R>(global<u32>(import), 0, arguments); }
u32 textOf(const String& path) { return path.characters ? path.characters.address : u32(exe::var::data::data_109DBEC); }     // ""
}  // namespace
}  // namespace files
template <> struct game::Element<files::FolderReading> {
    using Reading = files::FolderReading;
    static void numbers(Reading& to, const Reading& from) {               // the gaps stay as they are
        to.handle = from.handle;
        to.overlapped = from.overlapped;
        to.isReading = from.isReading;
        to.memory = from.memory;
        to.content = from.content;
        to.size[0] = from.size[0];
        to.size[1] = from.size[1];
        to.whenReady = from.whenReady;
    }
    static void begin(Reading& reading) { numbers(reading, Reading{}); reading.file.construct(); reading.askedAs.construct(); }
    static void copy(Reading& to, const Reading& from) { numbers(to, from); to.file.construct(from.file); to.askedAs.construct(from.askedAs); }
    static void assign(Reading& to, const Reading& from) { numbers(to, from); to.file.assign(from.file); to.askedAs.assign(from.askedAs); }
    static void end(Reading& reading) { reading.askedAs.destroy(); reading.file.destroy(); }
};
namespace files {
namespace {
// ---- what is being read
FolderReading* copyReading(FolderReading* to, const FolderReading* from) { Element<FolderReading>::copy(*to, *from); return to; }
FolderReading* assignReading(FolderReading* to, const FolderReading* from) { Element<FolderReading>::assign(*to, *from); return to; }
void reserveReadings(Array<FolderReading>* readings, s32 wanted) { readings->reserve(wanted); }
void resizeReadings(Array<FolderReading>* readings, s32 wanted) { readings->resize(wanted); }
void appendReading(Array<FolderReading>* readings, const FolderReading* reading) { readings->append(*reading); }
void removeReading(Array<FolderReading>* readings, s32 number) {          // the others keep their order
    for (; number < readings->count - 1; ++number) assignReading(&(*readings)[number], &(*readings)[number + 1]);
    Element<FolderReading>::end((*readings)[readings->count - 1]);
    --readings->count;
}

// ---- beginning and end. constructPlace, destroyPlace: what every place of files has
FilePlace* constructPlace(FilePlace* place, const String* systemName) {
    place->table = exe::var::rdata::rdata_D641A0;
    place->users = 1;
    place->systemName.construct(*systemName);
    place->device = -1;
    return place;
}
void destroyPlace(FilePlace* place) {
    place->table = exe::var::rdata::rdata_D641A0;
    place->systemName.destroy();
    call(exe::fn::counted::end, place);
}
DiskFolder* construct(DiskFolder* folder, const String* systemName, u8 isForSaving) {
    constructPlace(&folder->place, systemName);
    folder->place.table = exe::var::rdata::rdata_D69168;
    folder->readings = {};
    folder->unknown20.construct();
    folder->isForSaving = isForSaving;
    folder->names.construct();
    return folder;
}
void destroy(DiskFolder* folder) {
    folder->place.table = exe::var::rdata::rdata_D69168;
    PairPlace next;
    call(exe::fn::nativePhysicalIndex::eraseRange, &folder->names, {&next, &folder->names, folder->names.first(), &folder->names, folder->names.endNode()});
    release(folder->names.endNode());
    folder->names.head.address = 0;
    folder->names.count = 0;
    folder->unknown20.destroy();
    folder->readings.destroy();
    destroyPlace(&folder->place);
}
DiskFolder* deleteFolder(DiskFolder* folder, u8 flags) {
    destroy(folder);
    if (flags & 1) call(exe::fn::physicalProviderPool::returnSlot, exe::var::physicalProviderPool::pool, {folder});
    return folder;
}

// ---- the factory
struct FolderFactory { u32 table, tableOfLifetime; };
FolderFactory* deleteFactory(FolderFactory* factory, u8 flags) {
    global<u32>(owners::directoryFactoryPlace()) = 0;
    *factory = {exe::vtable::FileStoreFactory, exe::vtable::NoTable};
    if (flags & 1) release(factory);
    return factory;
}
DiskFolder* open(FolderFactory*, const String* systemName, const String* mountedAt) {                  // null = no name of a folder: these end with a backslash
    if (static_cast<u32>(systemName->length) == 0 || systemName->characters.get()[systemName->length - 1] != '\\') return nullptr;
    const bool isForSaving = call<bool>(exe::fn::nativeString::equalsCStringInsensitive, mountedAt, {exe::var::text::persistent_data});
    auto* const folder = call<DiskFolder*>(exe::fn::other::BSP_PhysicalProviderPool_AcquireSlot, exe::var::physicalProviderPool::pool);
    return folder ? construct(folder, systemName, isForSaving) : nullptr;
}

// ---- questions of the file system
PairPlace* findName(Pairs* names, PairPlace* to, const String* name) {
    auto* const node = names->find(*name, [](const auto& a, const auto& b) {
        if constexpr (std::is_same_v<decltype(a), const String&>) return compareNames(a, b.name) < 0;
        else return compareNames(a.name, b) < 0;
    });
    setRef(to->pairs, names);
    setRef(to->node, node);
    return to;
}
FileDate* dateOf(DiskFolder* folder, FileDate* to, const String* name) {  // year, month, day, second of the day, thousandth of the second; all 0 = no such file
    *to = {};
    if (theFileSystem()->tellsPolicy) return to;                          // then files are not looked at one by one
    String path;
    path.construct(*name);
    callVirtual(folder, kContainsName, {&path});                          // the name becomes the one on the disk
    FileAttributes file;
    if (windows(exe::var::import::kernel32_GetFileAttributesExA, {textOf(path), 0, &file}) != 0) {
        SystemTime time;
        windows(exe::var::import::kernel32_FileTimeToSystemTime, {&file.written, &time});
        *to = {{time.year, time.month, time.day, (time.hour * 60 + time.minute) * 60 + time.second, time.thousandth}};
    }
    path.destroy();
    return to;
}
void list(DiskFolder* folder, const String* beginning, const String* ending, u8 below, Array<String>* to) {                          // the names of the files in the folder "beginning"
    String path, pattern, star;
    callVirtual(folder, kNameInside, {&path, beginning});
    if (path.characters.get()[path.length - 1] != '\\') call(exe::fn::text::appendCharacter, &path, {'\\'});
    pattern.construct(path);
    star.construct("*");
    pattern.resize(path.length + star.length, true);
    std::memcpy(pattern.characters.get() + path.length, star.characters.get(), static_cast<u32>(star.length));
    star.destroy();
    FoundFile file;
    const u32 search = windows(exe::var::imports::findFirst, {textOf(pattern), &file});
    if (search != kNoHandle) {
        do {
            const s32 length = static_cast<s32>(std::strlen(file.name));
            const bool isFolder = (file.attributes & kFolderFlag) != 0;
            if (file.name[0] == '.') continue;
            if (isFolder ? !below : static_cast<u32>(length) <= static_cast<u32>(ending->length)) continue;
            if (!isFolder && !call<bool>(exe::fn::nativeString::equalsCStringInsensitive, ending, {file.name + length - ending->length})) continue;
            if (!isFolder && compareNames(file.name, "MidwayDL_Content") == 0) continue;                                              // the list of the downloads is no content
            String name, whole;
            name.construct(std::string_view(file.name));
            callRegisters(exe::fn::other::BSP_Path_JoinCanonicalName, &whole, addressOf(beginning), {&name});
            if (isFolder) callVirtual(folder, kList, {&whole, ending, below, to});
            else call(exe::fn::stringArray::append, to, {&whole});
            whole.destroy();
            name.destroy();
        } while (windows(exe::var::imports::findNext, {search, &file}) != 0);
        windows(exe::var::imports::findClose, {search});
    }
    pattern.destroy();
    path.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_PhysicalReadRequest_CopyConstruct), kModule, "copyReading", GAME_MEMBER(copyReading)},
    {EXE_ROW(fn::other::BSP_PhysicalPendingRecord_Assign), kModule, "assignReading", GAME_MEMBER(assignReading)},
    {EXE_ROW(fn::other::BSP_PhysicalPendingQueue_Reserve), kModule, "reserveReadings", GAME_MEMBER(reserveReadings)},
    {EXE_ROW(fn::physicalPendingQueue::resize), kModule, "resizeReadings", GAME_MEMBER(resizeReadings)},
    {EXE_ROW(fn::scene::PhysicalReadQueue_Append), kModule, "appendReading", GAME_MEMBER(appendReading)},
    {EXE_ROW(fn::scene::PhysicalPendingQueue_Erase), kModule, "removeReading", GAME_MEMBER(removeReading)},
    {EXE_ROW(fn::other::BSP_FileProviderBase_Construct), kModule, "constructPlace", GAME_MEMBER(constructPlace)},
    {EXE_ROW(fn::other::BSP_FileProviderBase_Destroy), kModule, "destroyPlace", GAME_MEMBER(destroyPlace)},
    {EXE_ROW(fn::other::BSP_NativePhysicalProvider_Construct), kModule, "construct", GAME_MEMBER(construct)},
    {EXE_ROW(fn::other::BSP_PhysicalDirectory_Destroy), kModule, "destroy", GAME_MEMBER(destroy)},
    {EXE_ROW(fn::scene::NativePhysicalProvider_DeletingDestroy), kModule, "deleteFolder", GAME_MEMBER(deleteFolder)},
    {EXE_ROW(fn::other::BSP_PhysicalDirectoryFactory_Delete), kModule, "deleteFactory", GAME_MEMBER(deleteFactory)},
    {EXE_ROW(fn::scene::PhysicalDirectoryFactory_Create), kModule, "open", GAME_MEMBER(open)},
    {EXE_ROW(fn::scene::PhysicalDirectory_FindIndexedName), kModule, "findName", GAME_MEMBER(findName)},
    {EXE_ROW(fn::scene::PhysicalDirectory_GetFileDate), kModule, "dateOf", GAME_MEMBER(dateOf)},
    {EXE_ROW(fn::scene::PhysicalDirectory_EnumerateNames), kModule, "list", GAME_MEMBER(list)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BF3C10 = GAME_MEMBER(::files::copyReading); extern "C" void k3_00BF3C10(x32::Cpu& c) { k3a_00BF3C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF3D00 = GAME_MEMBER(::files::assignReading); extern "C" void k3_00BF3D00(x32::Cpu& c) { k3a_00BF3D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF3DA0 = GAME_MEMBER(::files::reserveReadings); extern "C" void k3_00BF3DA0(x32::Cpu& c) { k3a_00BF3DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF3ED0 = GAME_MEMBER(::files::resizeReadings); extern "C" void k3_00BF3ED0(x32::Cpu& c) { k3a_00BF3ED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB5590 = GAME_MEMBER(::files::constructPlace); extern "C" void k3_00BB5590(x32::Cpu& c) { k3a_00BB5590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB5380 = GAME_MEMBER(::files::destroyPlace); extern "C" void k3_00BB5380(x32::Cpu& c) { k3a_00BB5380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF4D30 = GAME_MEMBER(::files::construct); extern "C" void k3_00BF4D30(x32::Cpu& c) { k3a_00BF4D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF4C70 = GAME_MEMBER(::files::destroy); extern "C" void k3_00BF4C70(x32::Cpu& c) { k3a_00BF4C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BED950 = GAME_MEMBER(::files::deleteFactory); extern "C" void k3_00BED950(x32::Cpu& c) { k3a_00BED950(c); }   // K3 direct target
