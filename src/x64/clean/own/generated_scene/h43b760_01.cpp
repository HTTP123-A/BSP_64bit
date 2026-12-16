// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h43b760_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h43b760 {
namespace {
// 43B760
// the hash of a name without regard to case, as one of 64 buckets. Of long names only some letters count
s32 PropertyKey_ComputeBucket(const String* name) {
    u32 hash = name->length;
    const u32 step = (hash | 32) >> 5;
    const char* letter = name->text();
    for (u32 rest = hash; rest >= step; rest -= step)
        hash ^= exe::function_BF924E(*letter++) /* toupper */ + (hash << 5) + (hash >> 2);
    return hash & 63;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_PropertyKey_ComputeBucket), "auto_scene", "PropertyKey_ComputeBucket", GAME_STDCALL(PropertyKey_ComputeBucket)},
};
extern "C" const x32::Fn k3a_0043B760 = GAME_STDCALL(PropertyKey_ComputeBucket); extern "C" void k3_0043B760(x32::Cpu& c) { k3a_0043B760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
