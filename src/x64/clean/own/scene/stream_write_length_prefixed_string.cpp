// by hand: fix_scene, 15.12.2026; the judge: proven
#include "stream_write_length_prefixed_string_calls.h"

namespace game::scene_stream_write_length_prefixed_string {
namespace {
// BE4460
void Stream_WriteLengthPrefixedString(MemoryStream* self, const String* string, s32 arg2) {
    const s32 length = string->length;
    callVirtual(self, 21 /* WriteDword */, {length, arg2});
    callVirtual(self, 10 /* Write */, {string->text(), length, arg2});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Stream_WriteLengthPrefixedString), "scene_stream_write_length_prefixed_string", "Stream_WriteLengthPrefixedString", GAME_MEMBER(Stream_WriteLengthPrefixedString)},
};
const bool installed = install(rows);
}  // namespace
}
