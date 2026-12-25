// cases_streams.cpp - own/scene/memory_streams.cpp and own/scene/structured_reader.cpp against the frozen translation
// modules: own/scene/memory_streams.cpp own/scene/structured_reader.cpp own/shared/memory.cpp
// lifted: BEF590 BEF600 BEF610 BEF6D0 BEF750 BEF840 BEF9C0 BEFA40 BF02F0 BF02C0 BF03B0 BF0340 BF0360 BE9A20 BE99D0 BE9A60 BE9A40 BE9B20 BE9C40 BE4360
#include "../effects_twin/twin.h"
using namespace twin;
#define DIRECT(VA) extern "C" void k3_00##VA(x32::Cpu& c) { x32::call(c, 0x##VA##u); }   // our C++ calls our C++ directly there: the twin answers it as it answers the exe
DIRECT(8D43C0) DIRECT(BD30F0) DIRECT(BF02A0) DIRECT(BF03E0)
enum : u32 { kNothing = 0xFFFFFFFF };                                     // a stream that does not say how many bytes it took

// the copy routine of the C library: the exe calls it, ours copies on the spot
static void copyIsKnown() {
    callee(0xBF7680, {"memcpy", "x x i i i", 3, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); }, Pops::None, false});
}
// a class table of a stream; the slots nobody may call are named so
static u32 newTable(std::initializer_list<std::pair<u32, u32>> slots) {
    const u32 vtable = arena(4 * 32), no = madeUp({"a slot not to be called", "x x"});
    for (u32 i = 0; i < 32; ++i) m32(vtable + 4 * i) = no;
    for (const auto& [slot, function] : slots) m32(vtable + 4 * slot) = function;
    return vtable;
}
// ---- a stream in memory {table, users, block, end, position} and its block {table, users, bytes, size} ----
struct Made { u32 stream, block, bytes, size, left; };
static Made newMemoryStream(u32 vtable, u32 size, u32 left) {
    Made m{arena(0x14), arena(0x10), arena(size + 32), size, left}; fill(m.bytes, size + 32);
    m32(m.block) = number(1000); m32(m.block + 4) = 1 + number(3); m32(m.block + 8) = m.bytes; m32(m.block + 12) = size;
    m32(m.stream) = vtable; m32(m.stream + 4) = 1 + number(3); m32(m.stream + 8) = m.block; m32(m.stream + 12) = m.bytes + size; m32(m.stream + 16) = m.bytes + size - left;
    return m;
}
TWIN(readMemory) {
    copyIsKnown(); const u32 size = chance() ? number(9) : number(5000), left = chance(0.3f) ? size : number(size + 1); const Made m = newMemoryStream(0, size, left);
    u32 wanted = oneOf<u32>({0, 1, 2, 3, 4, 5, 8, left, left + 1, left + 2, number(6000), 0x7FFFFFFF, 0xFFFFFFFF});
    if (chance(0.05f)) { m32(m.stream + 16) = m.bytes + size + 1 + number(8); wanted = number(9); }     // a position behind the end: the exe takes the rest for a very large one
    const u32 to = arena(size + 32), out = chance(0.25f) ? 0 : arena(4); fill(to, size + 32); if (out) m32(out) = number(1000);
    both({0xBEF590, "MemoryStream_Read", 3, Pops::All, Gives::Eax}, m.stream, 0, {to, wanted, out});
}
TWIN(sizeAndContent) {
    const u32 size = number(9000), left = number(size + 1); const Made m = newMemoryStream(0, size, left);
    if (chance(0.2f)) m32(m.stream + 12) = m.bytes - number(100);           // a size below 0: edx takes its sign
    m32(m.block + 12) = number(9000);                                      // the size is told by the end of the stream, not by the block
    both({0xBEF600, "MemoryStream_GetSize", 0, Pops::All, Gives::EdxEax}, m.stream, 0, {});
    both({0xBEF610, "MemoryStream_GetData", 0, Pops::All, Gives::Eax}, m.stream, 0, {});
}

// ---- making and ending streams: the heap, the maker of a block and the counting of its users are answered here
static void usersAreCounted() {
    m32(0xCE221C) = madeUp({"InterlockedIncrement", "x x p4", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }});
    m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x p4", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = --m32(argument(c, 0)); }});
}
static u32 blockTable() { return table({madeUp({"delete the block", "i x", 0, Gives::Nothing})}); }
static void heapIsKnown() {
    constexpr const char* why = "operator new (BF681B) never answers null: it throws. With null the exe reads address 8";
    for (u32 label : {0xBEF706u, 0xBEF7F3u, 0xBEF899u, 0xBEFA9Au}) unreached(label, why);
    unreached(0xBEF725, "a new stream has no block yet that would have to be let go"); unreached(0xBEF728, "the same");
    usersAreCounted(); const u32 heap = arena(256), used = arena(4), vtable = blockTable(); fill(heap, 256); const int users = static_cast<int>(number(3));   // 0: the block goes when the stream lets go of it
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = heap + 32 * m32(used)++; }, Pops::None});
    const u32 bytes = arena(1024);
    callee(0x8D43C0, {"MemoryBacking_Construct", "i x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) {
        a.eax = c.ecx; m32(c.ecx) = vtable; m32(c.ecx + 4) = users; m32(c.ecx + 8) = bytes; m32(c.ecx + 12) = argument(c, 0);
    }});
}
TWIN(openBlock) {
    heapIsKnown(); const Made m = newMemoryStream(0, number(5000), 0); m32(m.block) = blockTable();
    both({0xBEF6D0, "MemoryStream_CreateFromBacking", 0, Pops::All, Gives::Eax}, m.block, 0, {});
}
static u32 newFile(u32 isInMemory, u32 size) {                             // a stream of any class; its block (+8) is one only when it lies in memory
    const u32 isOfType = madeUp({"isOfType", "i x i", 1, Gives::Al, [=](Cpu&, Answer& a) { a.eax = (a.eax & ~0xFFu) | isInMemory; }});
    const u32 seek = madeUp({"seek", "i x i i i", 3, Gives::Nothing}), sizeOf = madeUp({"size", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = size; }});
    const u32 read = madeUp({"read", "i x i i i", 3, Gives::Nothing, [](Cpu& c, Answer&) { for (u32 i = 0; i < argument(c, 1); ++i) m8(argument(c, 0) + i) = static_cast<u8>(i * 11); }});
    const u32 stream = newMemoryStream(newTable({{3, isOfType}, {7, seek}, {9, read}, {12, sizeOf}}), 40, 40).stream; m32(m32(stream + 8)) = blockTable(); return stream;
}
TWIN(toMemory) {
    heapIsKnown(); through(0xBEF6D0); m32(0x109DBA0) = number(1000);
    const u32 stream = chance(0.1f) ? 0 : newFile(chance(0.4f) ? oneOf<u32>({1, 0x80}) : 0, chance(0.1f) ? 0 : number(1024));
    both({0xBEF750, "Stream_ConvertToMemory", 0, Pops::All, Gives::Eax}, stream, 0, {});
}
TWIN(rangeToMemory) {
    heapIsKnown(); through(0xBEF6D0);
    both({0xBEF840, "Stream_CopyRangeToMemory", 4, Pops::All, Gives::Eax}, newFile(0, 0), 0, {number(100000), number(3), chance(0.1f) ? 0 : number(1024), number(3)});
}
TWIN(copyToStream) {
    heapIsKnown(); copyIsKnown(); through(0xBEF6D0); const u32 from = chance(0.1f) ? 0 : arena(1024); if (from) fill(from, 1024);
    both({0xBEFA40, "MemoryStream_CreateFromCopy", 2, Pops::All, Gives::Eax}, from, 0, {chance(0.1f) ? 0 : number(1024), number(3)});
}
TWIN(destroy) {
    usersAreCounted(); const Made m = newMemoryStream(0, 40, 10); m32(m.block) = blockTable(); if (chance(0.3f)) m32(m.stream + 8) = 0;
    const u32 stream = m.stream; callee(0xBD30F0, {"RefCounted_DestroyBase", "p20 x", 0, Gives::Nothing, [=](Cpu&, Answer&) { m32(stream) = 0xCEB130; }});
    both({0xBEF9C0, "MemoryStream_Destroy", 0, Pops::All, Gives::Nothing}, m.stream, 0, {});
}

static u32 newStream(std::initializer_list<std::pair<u32, u32>> slots) { const u32 stream = arena(16); fill(stream, 16); m32(stream) = newTable(slots); return stream; }
static u32 newReader(u32 stream) { const u32 reader = arena(0x70); fill(reader, 0x70); m32(reader) = stream; return reader; }
static u32 newHandle(u32 reader, u32 parent = 0) {
    const u32 part = arena(0x24), handle = arena(4); fill(part, 0x24); m32(part + 8) = reader; m32(part + 12) = parent; m32(part + 0x20) = chance(0.2f) ? 0 : number(100000); m32(handle) = part; return handle;
}
// a reader to read bytes from: the exe's memory stream, or a made up one that takes any number of bytes
struct Source { u32 reader, to, bytes; };
static Source newSource() {
    const u32 bytes = oneOf<u32>({0, 1, 2, 3, 4, 5, number(300)}), to = arena(320); fill(to, 320);
    if (chance()) { copyIsKnown(); through(0xBEF590); const u32 size = number(300); return {newReader(newMemoryStream(newTable({{9, 0xBEF590}}), size, number(size + 1)).stream), to, bytes}; }
    const u32 taken = chance(0.2f) ? kNothing : chance() ? bytes : number(bytes + 1);
    const u32 read = madeUp({"read", "i x i i p4", 3, Gives::Nothing, [=](Cpu& c, Answer&) {
        for (u32 i = 0; i < bytes; ++i) m8(argument(c, 0) + i) = static_cast<u8>(i * 7);
        if (taken != kNothing) m32(argument(c, 2)) = taken;
    }});
    return {newReader(newStream({{9, read}})), to, bytes};
}
TWIN(readBytes) {
    const Source s = newSource(); const u32 left = arena(4); m32(left) = number(1000);
    both({0xBF02F0, "StructuredReader_ReadRawBytesDebitActual", 3, Pops::All, Gives::Nothing}, s.reader, 0, {s.to, s.bytes, left});
}
// a reader to read a float from; the made up stream always tells its count, as those of the game do (BE4360 on BEF590, BBC140, BF1000, BF5030)
static u32 newFloatReader() {
    if (chance()) {
        copyIsKnown(); through(0xBEF590); through(0xBE4360); const u32 size = 4 + number(60), left = 4 + number(size - 3);
        const Made m = newMemoryStream(newTable({{9, 0xBEF590}, {17, 0xBE4360}}), size, left); mf(m32(m.stream + 16)) = real(-1000, 1000); return newReader(m.stream);
    }
    const float value = oneOf({real(-1000, 1000), 0.0f, -0.0f, 1e-40f, 3e38f, INFINITY, NAN}); const u32 taken = chance(0.8f) ? 4 : number(9);
    return newReader(newStream({{17, madeUp({"readFloat", "i x o4", 1, Gives::Float, [=](Cpu& c, Answer& a) { m32(argument(c, 0)) = taken; a.st0 = value; }})}}));
}
TWIN(readFloat) {
    const u32 reader = newFloatReader(), left = arena(4); m32(left) = number(1000);
    both({0xBF02C0, "StreamWrapper_ReadFloatAndAccount", 1, Pops::All, Gives::Float}, reader, 0, {left});
}
TWIN(readPartFloat) {
    const u32 handle = newHandle(newFloatReader()), to = arena(4); through(0xBF02C0); fill(to, 4);
    both({0xBE99D0, "StructuredNode_ReadFloat", 0, Pops::All, Gives::Float}, handle, 0, {});
    both({0xBE9A60, "StructuredNodeHandle_ReadFloat", 1, Pops::All, Gives::Eax}, handle, 0, {to});
}
TWIN(headWord) {
    const u32 handle = newHandle(newReader(0)); callee(0xBF02A0, {"readWord", "i x p4", 1, Gives::Eax, [](Cpu& c, Answer&) { m32(argument(c, 0)) -= 4; }});
    both({0xBE9A40, "StructuredNode_ReadControlWord", 0, Pops::All, Gives::Nothing}, handle, 0, {});
    both({0xBE9B20, "StructuredNode_GetControlWord", 0, Pops::All, Gives::Eax}, handle, 0, {});
}
TWIN(closePart) {
    const u32 parent = chance(0.3f) ? 0 : m32(newHandle(0)); callee(0xBF03E0, {"skip", "i x i p4", 2, Gives::Nothing});
    both({0xBE9C40, "StructuredNode_SkipAndDetach", 0, Pops::All, Gives::Nothing}, newHandle(newReader(0), parent), 0, {});
}
TWIN(write) {
    const u32 taken = chance(0.3f) ? kNothing : number(9), left = arena(4), from = arena(16); m32(left) = number(1000);   // kNothing: the memory stream has no way to write (BEF5F0 does nothing)
    const auto tell = [=](u32 where) { if (taken != kNothing) m32(where) = taken; };
    const u32 bytes = madeUp({"write", "i x i i p4", 3, Gives::Nothing, [=](Cpu& c, Answer&) { tell(argument(c, 2)); }});
    const u32 whole = madeUp({"writeWord", "i x i p4", 2, Gives::Nothing, [=](Cpu& c, Answer&) { tell(argument(c, 1)); }});
    const u32 real1 = madeUp({"writeFloat", "i x f p4", 2, Gives::Nothing, [=](Cpu& c, Answer&) { tell(argument(c, 1)); }});
    const u32 writer = arena(4); m32(writer) = newStream({{10, bytes}, {21, whole}, {22, real1}});
    both({0xBF03B0, "StreamWriter_WriteBytesAndDebit", 3, Pops::All, Gives::Nothing}, writer, 0, {from, oneOf<u32>({0, 1, 2, 3, 4, 5, number(5000)}), left});
    both({0xBF0340, "StreamWriter_WriteDwordAndDebit", 2, Pops::All, Gives::Nothing}, writer, 0, {0x80000000u + number(0x70000000), left});
    both({0xBF0360, "StreamWriter_WriteFloatAndDebit", 2, Pops::All, Gives::Nothing}, writer, 0, {bits(oneOf({real(-1000, 1000), 0.0f, INFINITY, NAN})), left});
}
TWIN(readPartBytes) {
    const Source s = newSource(); through(0xBF02F0);                       // the exe calls it, ours is an ordinary C++ call
    both({0xBE9A20, "StructuredNode_ReadRawBytes", 2, Pops::All, Gives::Nothing}, newHandle(s.reader), 0, {s.to, s.bytes});
}
