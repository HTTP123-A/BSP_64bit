// sound_resource_cache.cpp - the loaded sound files (FMOD sounds and event projects) and the records by which they are found again.
//   SoundResource       one loaded file. Counted: whoever plays from it holds it, the last user deletes it
//   Cache               a record for each loaded file: its path, its other names, its date and the resource
//   SoundSample         one sound of a file with its settings; it keeps the event data of the file loaded and holds the resource
#include "own/shared/strings.h"
#include "own/shared/containers.h"
#include "own/shared/owners.h"
#include "own/exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace sound_resource_cache {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace var = ::game::exe::var;

struct FileDate { u32 parts[5]; };
struct SoundResource {
    u32 table;
    s32 users;
    Ref<void> eventProject, sound;                                        // FMOD objects: one of the two, by the kind of the file
    u32 unknown10;
    String path;
    u8 unknown1C[0xC];
    s32 bytes;                                                            // FMOD's memory for it
};
AT(SoundResource, eventProject, 0x8); AT(SoundResource, sound, 0xC); AT(SoundResource, path, 0x14); AT(SoundResource, bytes, 0x28);
using Aliases = List<String>;                                             // all names under which the file was asked for
struct Record {
    String path;
    Aliases aliases;
    FileDate date;
    Ref<SoundResource> resource;
};
AT(Record, aliases, 0x8); AT(Record, date, 0x14); AT(Record, resource, 0x28); static_assert(sizeof(Record) == 0x2C);
struct Cache {
    u32 table;
    Array<Record> records;
    s32 bytes;                                                            // of all resources, as their class counts them
};
AT(Cache, records, 0x4); AT(Cache, bytes, 0x10);
struct SoundSample {
    u32 table;
    s32 users;
    u8 unknown08[0x3C];
    Array<u32> parameters;                                                // of the events; four words each
    String name, unknown58, eventPath;
    Ref<void> eventGroup;                                                 // FMOD object, 0 = the sample is a file of its own
    Array<u32> unknown6C;                                                 // ? pointers
    Ref<SoundResource> resource;
};
AT(SoundSample, parameters, 0x44); AT(SoundSample, name, 0x50); AT(SoundSample, eventPath, 0x60); AT(SoundSample, eventGroup, 0x68); AT(SoundSample, unknown6C, 0x6C);
AT(SoundSample, resource, 0x78); static_assert(sizeof(SoundSample) == 0x7C);

// ---- class tables
enum CountedSlot { kDelete = 0 };
enum ResourceSlot { kBytes = 3 };
enum EventProjectSlot { kReleaseProject = 0 };                            // FMOD's objects: stdcall, the object is the first argument
enum EventGroupSlot { kFreeEventData = 2 };

// ---- texts
void assignText(String& to, const String& from) {
    if (&to == &from) return;
    call(fn::other::BSP_NativeString_Resize, &to, {from.length, true});
    if (from.length != 0) call(fn::other::memcpy, 0, {to.characters, from.characters, to.length});
}
void giveBack(const String& text) {
    if (!text.characters) return;
    void* const pool = call<void*>(fn::app::BSP_SizedStoragePool_GetSingleton, 0);
    call(fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {text.characters, text.length + 1, 1});
}
u32 textForLog(const String& text) { return text.characters ? text.characters.address : var::data::data_F8BBEC; }        // never null: an empty text

// ---- FMOD's memory
s32 fmodBytes() {
    s32 now;
    call(fn::other::fn_C2DDEE, 0, {&now, 0});
    return now;
}
void complainWhenFull(u32 fmodResult) {
    constexpr u32 kOutOfMemory = 43;                                      // FMOD_ERR_MEMORY
    if (fmodResult == kOutOfMemory) call(fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, owners::sounds<u32>(), {var::text::Out_of_sounjd_memory});
}

// ---- records
void copyDateAndResource(Record& to, const Record& from) {
    to.date = from.date;
    to.resource = from.resource;                                          // the record does not count as a user
}

// A84680
Record* assignRecord(Record* self, const Record* from) {
    assignText(self->path, from->path);
    if (&self->aliases != &from->aliases) {
        Aliases& to = self->aliases;
        Aliases::Node* const end = from->aliases.head.get();
        Aliases::Node* const first = end->next.get();
        call(fn::other::BSP_PooledStringList_ClearStorage, &to);
        // checked iterators, each a list and a node: before which node, the first and the end of the copied ones; the last word has no meaning
        call(fn::render::BSP_RenderAliasList_InsertRange, &to, {&to, to.head->next, &from->aliases, first, &from->aliases, end, end});
    }
    copyDateAndResource(*self, *from);
    return self;
}

// A843A0
Record* copyRecord(Record* self, const Record* from) {                    // self is raw memory
    self->path.construct();
    assignText(self->path, from->path);
    call(fn::other::BSP_PooledStringList_CopyConstruct, &self->aliases, {&from->aliases});
    copyDateAndResource(*self, *from);
    return self;
}

// A842E0
void endRecord(Record* self) {
    call(fn::other::BSP_PooledStringList_ClearStorage, &self->aliases);
    call(fn::ship::deleteSlot, 0, {self->aliases.head});
    self->aliases.head.address = 0;
    giveBack(self->path);
}

// ---- the cache
bool isSameName(const String& a, const String& b) {
    return a.length == b.length && (a.length == 0 || call(fn::other::stricmp, 0, {a.characters, b.characters}) == 0);
}
// with the checks of the library's iterators: it complains when one stands at the head of the ring
bool hasAlias(const Record& record, const String& name) {
    const Aliases& aliases = record.aliases;
    const Aliases::Node* const end = aliases.head.get();
    const auto check = [&aliases](const Aliases::Node* node) { if (node == aliases.head.get()) call(fn::crt::invalidParameter, 0); };
    for (const Aliases::Node* node = end->next.get(); node != end; node = node->next.get()) {
        check(node);
        if (isSameName(node->value, name)) return true;
        check(node);
    }
    return false;
}
Record* findRecord(const Cache& cache, const String& name) {
    Record* const end = cache.records.items.get() + cache.records.count;
    for (Record* record = cache.records.items.get(); record != end; ++record) if (hasAlias(*record, name)) return record;
    return nullptr;
}

// A85560
// forgets the record of a resource that ends. The last record takes its place
void removeByAlias(Cache* self, const String* alias) {
    String name;
    name.construct();
    assignText(name, *alias);
    String normalized;                                                    // made and thrown away: the exe looks for the name as it was given
    callRegisters(fn::files::BSP_NativeResourcePath_CopyConstructNormalized, &normalized, &name);
    giveBack(normalized);

    if (Record* const record = findRecord(*self, name)) {
        self->bytes -= callVirtual<s32>(record->resource.get(), kBytes);
        call(fn::planes::complain, 0, {var::text::removing_s, textForLog(name), textForLog(record->path)});
        Array<Record>& records = self->records;
        Record* const last = records.items.get() + records.count - 1;
        if (record != last) assignRecord(record, last);
        endRecord(records.items.get() + records.count - 1);
        --records.count;
    } else {
        call(fn::planes::complain, 0, {var::text::WARNING_Resource_not_in_container_s, textForLog(*alias)});
    }
    giveBack(name);
}

// ---- the end of the objects
void logFreed(u32 format, const String& name, s32 change) { call(fn::planes::complain, 0, {format, textForLog(name), change}); }

// A85790
void endResource(SoundResource* self) {
    self->table = var::rdata::rdata_D5B118;
    if (self->sound) {
        const s32 before = fmodBytes();
        complainWhenFull(call(fn::other::fn_C2DEC6, 0, {self->sound}));
        logFreed(var::text::SOUND_s_mem_d_D5B1FC, self->path, fmodBytes() - before);
    }
    if (self->eventProject) {
        const s32 before = fmodBytes();
        void* const project = self->eventProject.get();
        complainWhenFull(callVirtual(project, kReleaseProject, {project}));
        logFreed(var::text::SOUND_s_mem_d_D5B1FC, self->path, fmodBytes() - before);
    }
    Cache* const cache = call<Cache*>(fn::files::BSP_SoundSystem_GetResourceOwner, owners::sounds<u32>());
    removeByAlias(cache, &self->path);
    self->eventProject.address = 0;
    self->sound.address = 0;
    self->unknown10 = 0;
    global<s32>(var::data::data_F8BBE4) -= self->bytes;                   // the memory of all loaded files
    giveBack(self->path);
    call(fn::counted::end, self);
}

void freeEventData(SoundSample* self) {
    constexpr u32 kAllEvents = 0, kWaitUntilReady = 1;
    void* const group = self->eventGroup.get();
    complainWhenFull(callVirtual(group, kFreeEventData, {group, kAllEvents, kWaitUntilReady}));
}
void letGo(SoundResource* resource) {
    if (call(global<u32>(var::imports::interlockedDecrement), 0, {addressOf(resource) + static_cast<u32>(offsetof(SoundResource, users))}) == 0) callVirtual(resource, kDelete);
}
void freeArray(Array<u32>& array, u32 resize) {
    call(resize, &array, {0});
    call(fn::crt::free, 0, {array.items});
}

// A82C60
void endSample(SoundSample* self) {
    self->table = var::rdata::rdata_D5B074;
    if (self->eventGroup) {
        const s32 before = fmodBytes();
        freeEventData(self);
        freeEventData(self);                                              // twice, as in the exe
        const s32 change = fmodBytes() - before;
        self->resource->bytes += change;
        logFreed(var::text::SOUND_s_mem_d, self->name, change);
    }
    call(fn::sound::BSP_SoundSampleCache_RemoveByPointer, global<u32>(owners::soundSamplesPlace()), {self});
    if (SoundResource* const resource = self->resource.get()) {
        letGo(resource);
        self->resource.address = 0;
    }
    freeArray(self->unknown6C, fn::sound::BSP_SoundSamplePointers_Resize);
    giveBack(self->eventPath);
    giveBack(self->unknown58);
    giveBack(self->name);
    freeArray(self->parameters, fn::sound::BSP_SoundSampleParameters_Resize);
    call(fn::counted::end, self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundResourceCacheRecord_Assign_Provisional), "sound_resource_cache", "assignRecord", GAME_MEMBER(assignRecord)},
    {EXE_ROW(fn::files::BSP_SoundResourceCacheRecord_CopyConstruct), "sound_resource_cache", "copyRecord", GAME_MEMBER(copyRecord)},
    {EXE_ROW(fn::files::BSP_SoundResourceCacheRecord_DestroyStorage_Prov), "sound_resource_cache", "endRecord", GAME_MEMBER(endRecord)},
    {EXE_ROW(fn::files::BSP_SoundResourceCache_RemoveByAlias_Provisional), "sound_resource_cache", "removeByAlias", GAME_MEMBER(removeByAlias)},
    {EXE_ROW(fn::sound::SoundResource_Destroy), "sound_resource_cache", "endResource", GAME_MEMBER(endResource)},
    {EXE_ROW(fn::sound::SoundSample_Destruct), "sound_resource_cache", "endSample", GAME_MEMBER(endSample)},
};
extern "C" const x32::Fn k3a_00A843A0 = GAME_MEMBER(copyRecord); extern "C" void k3_00A843A0(x32::Cpu& c) { k3a_00A843A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A842E0 = GAME_MEMBER(endRecord); extern "C" void k3_00A842E0(x32::Cpu& c) { k3a_00A842E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A85560 = GAME_MEMBER(removeByAlias); extern "C" void k3_00A85560(x32::Cpu& c) { k3a_00A85560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace sound_resource_cache
