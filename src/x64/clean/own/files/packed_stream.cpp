// packed_stream.cpp - reading and moving in a file that is unpacked on the way. packed_stream.h says what it is; the unpacking itself is zlib (BBBF00 fills the window).
// The game's own weak point, kept: when the packed data is damaged the window stays empty although bytes are left, and read and seek ask for more for ever.
#include "own/files/packed_stream.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_packed_stream";
constexpr u32 kPackedWindow = 16 * 1024, kUnpackedWindow = 64 * 1024;     // bytes

struct Unpacker { u32 next, available, total, nextOut, availableOut, totalOut, message, state, allocate, free, opaque; u32 rest[3]; };
static_assert(sizeof(Unpacker) == 0x38);
constexpr s32 kRawData = -15;                                             // zlib: a window of 2^15 bytes; negative = no header around the packed bytes

u32 unread(const Window& w) { return w.filledTo - w.place; }
void fillWindow(PackedStream* s) { call(exe::fn::files::BSP_RawInflateStream_RefillOutput, s); }

// ---- questions
u8 isOpen(const PackedStream* s) { return s->isOpen; }
u64 sizeOf(const PackedStream* s) { return s->file.size; }
u64 placeOf(const PackedStream* s) { return s->position; }
void writeNothing(void*, u32, u32) {}                                     // (from, bytes, done): an archive is not written; done stays as it was

// ---- moving
void startAgain(PackedStream* s) {
    callVirtual(s->archive.get(), stream::kSeek, {s->file.start, 0, stream::kFromStart});
    s->position = 0;
    s->packedLeft = s->file.packedSize;
    s->left = s->file.size;
}
// The game does not empty the windows here: what was unpacked and not read before comes once more, now as the start of the file. Kept
void rewind(PackedStream* s) {
    call(exe::fn::scene::inflateReset, s->unpacker);
    startAgain(s);
}
void seek(PackedStream* s, s32 offset, s32 /*offsetHigh*/, u32 from) {
    const u32 wanted = offset + (from == stream::kFromStart ? 0 : from == kFromHere ? s->position : s->file.size);
    if (wanted < s->position) {
        Window& w = *s->unpacked.get();
        const u32 place = w.place - (s->position - wanted);
        if (place >= w.bytes.address && place <= w.filledTo) {
            w.place = place;
            s->position = wanted;
            return;
        }
        rewind(s);
    }
    while (s->position < wanted) {
        if (unread(*s->unpacked.get()) == 0) {
            if (s->left == 0) return;                                     // behind the end: it stands at the end
            fillWindow(s);
        }
        Window& w = *s->unpacked.get();
        const u32 step = std::min(unread(w), wanted - s->position);
        w.place += step;
        s->position += step;
    }
}

// ---- reading
void read(PackedStream* s, u8* to, u32 count, u32* done) {                // done = where the number of bytes goes, may be null
    u32 copied = 0;
    while (copied != count) {
        if (unread(*s->unpacked.get()) == 0) {
            if (s->left == 0) break;
            fillWindow(s);
        }
        Window& w = *s->unpacked.get();
        const u32 part = std::min(unread(w), count - copied);
        std::memcpy(to + copied, x32::gp<u8>(w.place), part);
        w.place += part;
        s->position += part;
        copied += part;
    }
    if (done) *done = copied;
}

// ---- beginning and end
Window* newWindow(u32 bytes) {
    Window* const w = static_cast<Window*>(allocate(sizeof(Window)));
    setRef(w->bytes, static_cast<u8*>(allocate(bytes)));
    w->filledTo = w->place = w->bytes.address;
    w->end = w->bytes.address + bytes;
    return w;
}
void freeWindow(Window* w) {
    if (!w) return;
    release(w->bytes.get());
    release(w);
}
// the callers give the sizes of both windows along; the game took its own, which are the same
PackedStream* construct(PackedStream* s, Stream* archive, const PackedPlace* file, u32 /*packedWindow*/, u32 /*unpackedWindow*/) {
    s->counted = {exe::vtable::PackedStream, 1};
    setRef(s->archive, archive);
    s->isOpen = true;
    s->file = *file;
    setRef(s->packed, newWindow(kPackedWindow));
    setRef(s->unpacked, newWindow(kUnpackedWindow));
    Unpacker* const unpacker = static_cast<Unpacker*>(allocate(sizeof(Unpacker)));
    unpacker->allocate = unpacker->free = unpacker->opaque = 0;           // zlib takes its own functions for memory
    unpacker->next = unpacker->available = 0;
    callRegisters(exe::fn::scene::inflateInit2, unpacker, kRawData, {exe::var::rdata::rdata_D643F8 /* "1.2.1" */, static_cast<u32>(sizeof(Unpacker))});
    s->unpacker.address = addressOf(unpacker);
    hold(archive);
    startAgain(s);
    return s;
}
void destroy(PackedStream* s) {
    s->counted.table = exe::vtable::PackedStream;
    if (s->archive) {
        letGo(s->archive.get());
        s->archive.address = 0;
    }
    call(exe::fn::scene::fn_BCACB0, s->unpacker);                         // inflateEnd
    release(s->unpacker.get());
    freeWindow(s->packed.get());
    freeWindow(s->unpacked.get());
    s->counted.table = exe::vtable::CountedObject;
    call(exe::fn::counted::end, s);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::RawInflateStream_IsOpen), kModule, "isOpen", GAME_MEMBER(isOpen)},
    {EXE_ROW(fn::scene::RawInflateStream_GetLength), kModule, "sizeOf", GAME_MEMBER(sizeOf)},
    {EXE_ROW(fn::scene::RawInflateStream_GetPosition), kModule, "placeOf", GAME_MEMBER(placeOf)},
    {EXE_ROW(fn::scene::RawInflateStream_WriteNoop), kModule, "writeNothing", GAME_STDCALL(writeNothing)},
    {EXE_ROW(fn::files::BSP_RawInflateStream_ResetDecoderAndCounters), kModule, "rewind", GAME_MEMBER(rewind)},
    {EXE_ROW(fn::scene::RawInflateStream_Seek), kModule, "seek", GAME_MEMBER(seek)},
    {EXE_ROW(fn::scene::RawInflateStream_Read), kModule, "read", GAME_MEMBER(read)},
    {EXE_ROW(fn::files::BSP_RawInflateStream_Construct), kModule, "construct", GAME_MEMBER(construct)},
    {EXE_ROW(fn::scene::RawInflateStream_Destroy), kModule, "destroy", GAME_MEMBER(destroy)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BBBE10 = GAME_MEMBER(::files::rewind); extern "C" void k3_00BBBE10(x32::Cpu& c) { k3a_00BBBE10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBC1D0 = GAME_MEMBER(::files::construct); extern "C" void k3_00BBC1D0(x32::Cpu& c) { k3a_00BBC1D0(c); }   // K3 direct target
