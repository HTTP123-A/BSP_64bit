// disk_streams.cpp - files of the disk: the stream over a file of Windows, the pool of closed streams, and the text file that settings are written into.
// Opening and reading are functions of the game still (BSP_PhysicalStream_Open, _Read).
#include "streams.h"
#include "own/shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_disk_streams";

// ---- the stream
DiskStream* construct(DiskStream* s) {
    s->counted = {exe::var::rdata::rdata_D691B0, 1};
    s->handle = kNoHandle;
    s->position = s->size = 0;
    return s;
}
void open(DiskStream* s, const String* name, u32 how) { call(exe::fn::files::BSP_PhysicalStream_Open, s, {name, how}); }        // how = Opening of streams.h
u32 isOpen(const DiskStream* s) { return s->handle != kNoHandle; }
int64_t sizeOf(const DiskStream* s) { return s->size; }
int64_t placeOf(const DiskStream* s) { return s->position; }
u32 seek(DiskStream* s, u32 offsetLow, u32 offsetHigh, u32 from) {        // from: the numbers of Windows and of the game are the same
    return call(global<u32>(exe::var::import::kernel32_SetFilePointerEx), 0, {s->handle, offsetLow, offsetHigh, &s->position, from});
}
u32 write(DiskStream* s, const void* from, u32 bytes, u32* done) {
    u32 written = bytes;
    call(global<u32>(exe::var::imports::writeFile), 0, {s->handle, from, bytes, &written, 0});
    s->position += written;
    if (done) *done = written;
    return written;
}

// ---- the pool
void emptyPool(Array<Ref<DiskStream>>* unused) {
    for (s32 i = 0; i < unused->count; ++i) call(exe::fn::ship::deleteSlot, 0, {(*unused)[i]});                                // plain free: their files are closed long ago
    call(exe::fn::files::BSP_PhysicalStreamPool_ResizeSlots, unused, {0});
    call(exe::fn::crt::free, 0, {unused->items});
}
DiskStreamPool* pool() {
    Ref<DiskStreamPool>& made = global<Ref<DiskStreamPool>>(owners::reportingClientPlace());
    const auto singletonsOfGame = [] { return call<Singletons*>(exe::fn::shared::getSingletons, 0); };
    if (made) return made.get();
    Guard guard(singletonsOfGame()->lock.get());
    if (!made) {                                                          // another thread may have been faster
        auto* fresh = static_cast<DiskStreamPool*>(allocate(sizeof(DiskStreamPool)));
        fresh->unused = {};
        fresh->table = exe::var::rdata::rdata_D68EC0;
        setRef(made, fresh);
        call(exe::fn::scene::endSingleton, singletonsOfGame(), {made});                               // it is deleted with the others at the end of the game
    }
    return made.get();
}
DiskStreamPool* endPool(DiskStreamPool* p, u32 flags) {
    constexpr u32 kFreeMemoryFlag = 0x1;
    global<Ref<DiskStreamPool>>(owners::reportingClientPlace()).address = 0;
    p->table = exe::vtable::NoTable;
    emptyPool(&p->unused);
    if (flags & kFreeMemoryFlag) call(exe::fn::ship::deleteSlot, 0, {p});
    return p;
}

// ---- the text file of an archive: settings, bindings of the keys. own/mission/archive_text.cpp writes into it, plain or scrambled
TextFile* constructAs(TextFile* f, const String* name, u32 table) {
    f->depth = 0;
    f->unknown08 = 0;
    f->table = exe::var::rdata::rdata_D68340;
    const u32 text = name->characters ? name->characters.address : exe::var::data::data_109CEE5;                               // "" of the game
    f->file.address = call(exe::fn::mission::openFile, 0, {text, exe::var::text::wb});
    f->table = table;
    return f;
}
TextFile* constructPlain(TextFile* f, const String* name) { return constructAs(f, name, exe::var::rdata::rdata_D68340); }
TextFile* constructScrambled(TextFile* f, const String* name) { return constructAs(f, name, exe::var::rdata::rdata_D68350); }
void destroyFile(TextFile* f) {                                           // closes null, too, when the file could not be made: the C library refuses that
    f->table = exe::var::rdata::rdata_D68340;
    call(exe::fn::mission::closeFile, 0, {f->file});
    f->table = exe::vtable::WriteArchive;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::PhysicalStream_Construct), kModule, "construct", GAME_MEMBER(construct)},
    {EXE_ROW(fn::scene::PhysicalStream_OpenThunk), kModule, "open", GAME_MEMBER(open)},
    {EXE_ROW(fn::scene::PhysicalStream_IsValid), kModule, "isOpen", GAME_MEMBER(isOpen)},
    {EXE_ROW(fn::scene::PhysicalStream_GetSize), kModule, "sizeOf", GAME_MEMBER(sizeOf)},
    {EXE_ROW(fn::scene::PhysicalStream_GetPosition), kModule, "placeOf", GAME_MEMBER(placeOf)},
    {EXE_ROW(fn::scene::PhysicalStream_Seek), kModule, "seek", GAME_MEMBER(seek)},
    {EXE_ROW(fn::scene::PhysicalStream_Write), kModule, "write", GAME_MEMBER(write)},
    {EXE_ROW(fn::files::BSP_PhysicalStreamPool_DestroySlots), kModule, "emptyPool", GAME_MEMBER(emptyPool)},
    {EXE_ROW(fn::scene::PhysicalStreamPool_GetSingleton), kModule, "pool", GAME_STDCALL(pool)},
    {EXE_ROW(fn::files::BSP_PhysicalStreamPool_DeletingDestructor), kModule, "endPool", GAME_MEMBER(endPool)},
    {EXE_ROW(fn::scene::StdioFileStream_Construct_BD5CE0), kModule, "constructPlain", GAME_MEMBER(constructPlain)},
    {EXE_ROW(fn::scene::StdioFileStream_Construct_BD5D60), kModule, "constructScrambled", GAME_MEMBER(constructScrambled)},
    {EXE_ROW(fn::files::BSP_StdioFileStream_Destroy), kModule, "destroyFile", GAME_MEMBER(destroyFile)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
