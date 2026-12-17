// flag_params_assign.cpp - the parameters of a flag copied from another: two numbers, a name, one more word.
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/x87_copy.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_flag_params_assign {
namespace {
using namespace ::game;

struct FlagParams { float a, b; String name; u32 word; };
static_assert(offsetof(FlagParams, b) == 0x4 && offsetof(FlagParams, name) == 0x8 && offsetof(FlagParams, word) == 0x10);

// 70BC50
FlagParams* assign(FlagParams* self, const FlagParams* from) {
    self->a = x87Copy(from->a);
    self->b = x87Copy(from->b);
    if (&self->name != &from->name) {
        call(::game::exe::fn::other::BSP_NativeString_Resize, &self->name, {from->name.length, 1});
        if (from->name.length != 0) call(::game::exe::fn::other::memcpy, 0, {self->name.characters, from->name.characters, self->name.length});
    }
    self->word = from->word;
    return self;
}

x32::Rep rows[] = {
    {0x70BC50, "scene_flag_params_assign", "assign", GAME_MEMBER(assign)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_0070BC50 = GAME_MEMBER(assign); extern "C" void k3_0070BC50(x32::Cpu& c) { k3a_0070BC50(c); }   // K3 direct target
}  // namespace
}  // namespace scene_flag_params_assign
