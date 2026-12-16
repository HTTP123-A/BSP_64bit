// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h4689d0_calls.h"

namespace game::h4689d0 {
namespace {
// 4689D0
// the hash of a name without regard to case, as one of 64 buckets. Of long names only some letters count
s32 SceneNameHash_BucketInsensitive(const String* name) {
    u32 hash = name->length;
    const u32 step = (hash | 32) >> 5;
    const char* letter = name->text();
    for (u32 rest = hash; rest >= step; rest -= step)
        hash ^= exe::function_BF924E(*letter++) /* toupper */ + (hash << 5) + (hash >> 2);
    return hash & 63;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::SceneNameHash_BucketInsensitive), "auto_scene", "SceneNameHash_BucketInsensitive", GAME_STDCALL(SceneNameHash_BucketInsensitive)},
};
const bool installed = install(rows);
}  // namespace
}
