// cases_flag.cpp - own/effects/flag_cloth_lock.cpp against the frozen translation
// modules: own/effects/flag_cloth_lock.cpp own/shared/memory.cpp
// lifted: 70A710
#include "twin.h"
using namespace twin;
// the vertex stream {table, users, bytes +8, stride +C, place +10h, normal +1Ch, texture +28h, colour +34h, red .. alpha +38h .. 44h}
TWIN(sendFlagCloth) {
    constexpr u32 kWorld = 0xF8C274, kEnter = 0xCE2218, kLeave = 0xCE2210;
    const s32 columns = chance(0.05f) ? 1 : 2 + number(4), rows = chance(0.05f) ? 1 : 2 + number(3);
    const s32 points = chance(0.1f) ? -static_cast<s32>(number(2)) : columns * rows, room = points > 0 ? points : 0;
    const u32 world = arena(0x34), lock = arena(0x1C), otherLock = arena(0x1C), cloth = arena(0x7C), stream = arena(0x48), seen = arena(64);
    m32(kWorld) = world; m32(world + 0x30) = chance(0.3f) ? 0 : lock; m32(lock + 0x18) = number(3); m32(otherLock + 0x18) = 10;
    const auto note = [=](u32 what) { const u32 n = m32(seen)++; if (n < 15) m32(seen + 4 + 4 * n) = what; };
    // rdata is not put back between the rounds: every round sets both places
    m32(kEnter) = madeUp({"EnterCriticalSection", "x x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) { note(m32(argument(c, 0) + 0x18)); }});
    m32(kLeave) = madeUp({"LeaveCriticalSection", "x x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) { note(m32(argument(c, 0) + 0x18)); }});

    // vertices: place, normal, texture, colour (4 bytes or 4 floats) behind each other in one of three orders, a word of others between them
    const bool packed = chance(); const u32 order = number(3), colourBytes = packed ? 4 : 16;
    const u32 placeAt = order == 0 ? 0 : order == 1 ? 24 : 12 + colourBytes, normalAt = order == 0 ? 12 : order == 1 ? 36 : colourBytes, textureAt = order == 0 ? 28 : order == 1 ? 0 : 28 + colourBytes;
    const u32 colourAt = order == 0 ? 36 : order == 1 ? 8 : 0, stride = 40 + colourBytes;
    const u32 bytes = arena(stride * 2 * room + 16); fill(bytes, stride * 2 * room);
    for (s32 i = 0; i < 2 * room; ++i) floats(bytes + stride * i + textureAt, 2);
    m32(stream + 0xC) = stride; m32(stream + 0x10) = placeAt; m32(stream + 0x1C) = normalAt; m32(stream + 0x28) = textureAt; m32(stream + 0x34) = packed ? colourAt : 0xFFFFFFFFu;
    for (u32 i = 0; i < 4; ++i) m32(stream + 0x38 + 4 * i) = packed ? 0xFFFFFFFFu : colourAt + 4 * (3 - i);

    const u32 no = madeUp({"another slot", "x x"}), locked = chance(0.85f) ? bytes : 0, lockAfter = chance(0.8f) ? m32(world + 0x30) : oneOf<u32>({0, otherLock});
    m32(stream) = table({no, no, no, no, madeUp({"lock", "i x i i i", 3, Gives::Eax, [=](Cpu& c, Answer&) { m32(c.ecx + 8) = locked; m32(world + 0x30) = lockAfter; note(m32(lock + 0x18)); }}),
                         madeUp({"unlock", "i x", 0, Gives::Eax, [=](Cpu& c, Answer&) { m32(c.ecx + 8) = 0; note(m32(lock + 0x18) + m32(otherLock + 0x18)); }})});
    const u32 writable = chance(0.8f) ? oneOf<u32>({1, 0x100}) : 0;
    callee(0xCE1C00, {"isWritable", "x x i i", 2, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = writable; }});

    fill(cloth, 0x7C); m32(cloth + 4) = static_cast<u32>(points); m32(cloth + 0x3C) = columns; m32(cloth + 0x40) = rows; m32(cloth + 0x78) = stream;
    for (const u32 at : {0x8u, 0x1Cu}) { const u32 v = arena(12 * room + 4); m32(cloth + at) = v; for (s32 i = 0; i < 3 * room; ++i) mf(v + 4 * i) = at == 8 ? real(-20, 20) : real(-1, 1); }
    // corners of the picture as the game has them (0, 0 to 1, 1): rising from 0 or more. With 24 bits any corners are equal bit by bit; with 53 bits a sum that
    // cancels to nearly 0 would keep the exe's extra digits (up to 7e-5 of the value)
    for (u32 at = 0x64; at <= 0x70; at += 4) mf(cloth + at) = at < 0x6C ? real(0, 0.5f) : real(0.5f, 2);
    both({0x70A710, "FlagCloth_LockVertexBuffer", 0, Pops::All, Gives::Nothing}, cloth, 0, {});   // 8E2560 and 737870 above it do not read eax
}
