// streams.cpp - what every stream can do through its table (single values, all of it as a text), holding and letting go, and the place in a stream that lies in memory.
#include "streams.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_streams";

// ---- single values. done = where the number of bytes goes, may be null
u32 writeWord(Stream* s, u32 value, u32* done) { return callVirtual(s, stream::kWrite, {&value, static_cast<u32>(sizeof value), done}); }                      // whole number or float
u16 readHalfWord(Stream* s, u32* done) {
    u16 value = 0;                                                        // at the end of the stream the game gave what its stack held
    callVirtual(s, stream::kRead, {&value, static_cast<u32>(sizeof value), done});
    return value;
}
u32 sizeInWords(Stream* s, u32* high) {                                   // the size of a file in two words, as Windows gives it; high may be null
    const u32 low = callVirtual(s, stream::kSize);
    if (high) *high = cpu().edx;
    return low;
}
String* readAllText(Stream* s, String* to) {                              // from where the stream stands, one character after another
    to->construct();
    for (;;) {
        u32 done = 0;
        char character = 0;
        callVirtual(s, stream::kRead, {&character, 1, &done});
        if (done == 0) return to;
        call(exe::fn::text::appendCharacter, to, {character});
    }
}

// ---- a holder
StreamRef* openInto(StreamRef* to, const String* name, u32 how) {         // through the file system: from an archive or from the disk; null = there is no such file
    constexpr int kOpen = 1;
    to->stream.address = callVirtual(owners::fileSystem<Ref<void>>().get(), kOpen, {name, how});
    return to;
}
void release(StreamRef* from) { if (from->stream) letGo(from->stream.get()); }                                                  // the holder ends with it: it keeps the old address

void setStream(StreamRef* to, Stream* s) {
    Stream* const old = to->stream.get();
    if (old == s) return;
    setRef(to->stream, s);
    if (s) hold(s);
    if (old) letGo(old);
}

// ---- a stream in memory
bool isOpen() { return true; }
u32 seekInMemory(MemoryStream* s, s32 offset, s32 /*offsetHigh*/, s32 from) {
    const u32 start = s->block->bytes.address, base = from == stream::kFromStart ? start : from == kFromHere ? s->position.address : s->end.address;
    const int64_t place = static_cast<int64_t>(base) + offset;
    s->position.address = static_cast<u32>(std::clamp<int64_t>(place, start, std::max(start, s->end.address)));                 // the game went anywhere: the next read then took what lay there
    return base;                                                          // nobody reads it as a place, only that it is not 0
}
int64_t placeInMemory(const MemoryStream* s) { return static_cast<s32>(s->position.address - s->block->bytes.address); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Stream_WriteDwordSlot50), kModule, "writeWord", GAME_MEMBER(writeWord)},
    {EXE_ROW(fn::scene::Stream_WriteDword), kModule, "writeWord", GAME_MEMBER(writeWord)},
    {EXE_ROW(fn::scene::Stream_WriteFloat), kModule, "writeWord", GAME_MEMBER(writeWord)},
    {EXE_ROW(fn::scene::Stream_ReadWord3C), kModule, "readHalfWord", GAME_MEMBER(readHalfWord)},
    {EXE_ROW(fn::scene::Stream_GetSizeLowAndOptionalHigh), kModule, "sizeInWords", GAME_MEMBER(sizeInWords)},
    {EXE_ROW(fn::scene::Stream_ReadToEndAsString), kModule, "readAllText", GAME_MEMBER(readAllText)},
    {EXE_ROW(fn::files::BSP_VFS_OpenStreamInto), kModule, "openInto", GAME_MEMBER(openInto)},
    {EXE_ROW(fn::files::BSP_VFS_ReleaseStream), kModule, "release", GAME_MEMBER(release)},
    {EXE_ROW(fn::files::BSP_StreamReader_AssignStream), kModule, "setStream", GAME_MEMBER(setStream)},
    {EXE_ROW(fn::shared::MemoryStream_IsOpen), kModule, "isOpen", GAME_STDCALL(isOpen)},
    {EXE_ROW(fn::scene::MemoryStream_Seek), kModule, "seekInMemory", GAME_MEMBER(seekInMemory)},
    {EXE_ROW(fn::scene::MemoryStream_GetPosition), kModule, "placeInMemory", GAME_MEMBER(placeInMemory)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BF0430 = GAME_MEMBER(::files::setStream); extern "C" void k3_00BF0430(x32::Cpu& c) { k3a_00BF0430(c); }   // K3 direct target
