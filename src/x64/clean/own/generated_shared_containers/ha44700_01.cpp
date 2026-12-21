// by hand: fix_network, 15.12.2026; the judge: weak
#include "ha44700_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha44700 {
namespace {
// A44700
// std::string::erase(first, last) with the checked iterators of the game's compiler: {string, character}
void* LegacySboString_EraseRange(LegacySboString* self, void* result, u32, u32 first, u32, u32 last) {
    const u32 characters = self->capacity < 16u ? addressOf(&self->text) : self->text.address;
    const s32 position = first != 0 ? s32(first - characters) : 0;
    exe::LegacySboString_Erase(self, position, last != 0 ? last - first : 0);
    const u32 now = self->capacity < 16u ? addressOf(&self->text) : self->text.address;
    exe::function_98E340(result, now + position, self);
    return result;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_A44700), "auto_shared_containers", "LegacySboString_EraseRange", GAME_MEMBER(LegacySboString_EraseRange)},
};
extern "C" const x32::Fn k3a_00A44700 = GAME_MEMBER(LegacySboString_EraseRange); extern "C" void k3_00A44700(x32::Cpu& c) { k3a_00A44700(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
