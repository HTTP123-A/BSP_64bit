// name_bucket.cpp - the bucket (0..63) of a name in the game's hashed name tables, case ignored. Long names are sampled:
// one letter per 32 of length, so the hash costs at most about 32 steps. Letters go through the game's toupper (BF924E).
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_name_bucket {
namespace {
using namespace ::game;

// the game's hash: starts at the length; each sampled letter (upper case, by the game's own function) is mixed in
u32 bucketOf(const String& name, u32 emptyText) {
    const u8* letter = x32::gp<const u8>(name.characters ? name.characters.address : emptyText);
    const u32 length = static_cast<u32>(name.length);
    const u32 step = (length | 32u) >> 5;
    u32 hash = length;
    for (u32 rest = length; rest >= step; rest -= step) {
        const u32 upper = call(::game::exe::fn::other::fn_BF924E, 0, {s32(static_cast<signed char>(*letter++))}) & 0xFFu;
        hash ^= (hash << 5) + (hash >> 2) + upper;
    }
    return hash & 63u;
}

// 43B760
// bucket of a property key
u32 propertyKeyBucket(const String* key) { return bucketOf(*key, ::game::exe::var::data::data_E177E4); }

// 4689D0
// bucket of a name, the same hash with another empty text
u32 nameBucket(const String* name) { return bucketOf(*name, ::game::exe::var::data::data_E18560); }

x32::Rep rows[] = {
    {0x43B760, "scene_name_bucket", "propertyKeyBucket", GAME_STDCALL(propertyKeyBucket)},
    {0x4689D0, "scene_name_bucket", "nameBucket", GAME_STDCALL(nameBucket)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_0043B760 = GAME_STDCALL(propertyKeyBucket); extern "C" void k3_0043B760(x32::Cpu& c) { k3a_0043B760(c); }   // K3 direct target
}  // namespace
}  // namespace scene_name_bucket
