// stream_words.cpp - reading single numbers from a stream of any kind (in memory, a file, part of an archive).
#include "own/shared/game.h"
#include "own/exe/addresses.h"
#include "stream_slots.h"

namespace scene_stream_words {
namespace {
using namespace ::game;

// Font files are made of these. The exe reads into the word of its own argument: a stream at its end leaves the lower half of that address in the number.
u16 readWord(void* stream, u32* bytesRead) {
    u16 number = static_cast<u16>(addressOf(bytesRead));
    callVirtual(stream, stream::kRead, {&number, static_cast<s32>(sizeof number), bytesRead});
    return number;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Stream_ReadWord40), "scene_stream_words", "readWord", GAME_MEMBER(readWord)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace scene_stream_words
