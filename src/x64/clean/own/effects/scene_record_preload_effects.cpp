// scene_record_preload_effects.cpp - a scene record makes its list of effect handles anew: one handle per effect name.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/auto/auto_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects_scene_record_preload {
namespace {
using namespace ::game;

struct NameEntry { u32 words[2]; };                              // 8 bytes, handed to the effect lookup by address
struct SceneRecord { u8 unknown000[0xC6C]; Ref<NameEntry> names; s32 nameCount; u8 unknownC74[0xDC]; u8 handles[1]; };
static_assert(offsetof(SceneRecord, names) == 0xC6C && offsetof(SceneRecord, nameCount) == 0xC70 && offsetof(SceneRecord, handles) == 0xD50);
struct Counted { u32 table; s32 references; };
constexpr u32 kFrameBytes = 28, kLoopBytes = 4;                  // exception record 12, the handle, ebx, esi, edi; in the loop ebp
constexpr s32 kHandleBelowReturnAddress = -16;

// 4D0EE0
// the temporary handle lives where the exe has it (it starts as the record's address: the exe's push ecx)
void preloadEffects(SceneRecord* self) {
    const u32 entry = cpu().esp;
    Ref<Counted>& handle = frameWord<Ref<Counted>>(entry, kHandleBelowReturnAddress);
    handle.address = addressOf(self);
    ExeFrame frame(kFrameBytes);
    call(::game::exe::fn::other::BSP_EffectHandleVector_Resize, self->handles, {0});
    ExeFrame loop(kLoopBytes);
    for (s32 i = 0; i < self->nameCount; ++i) {
        const u32 made = callRegisters(::game::exe::fn::other::BSP_EffectHandle_AcquireByName, &handle, &self->names.get()[i], {1});
        call(::game::exe::fn::other::BSP_EffectHandleVector_PushBack, self->handles, {made});
        if (Counted* counted = handle.get()) {
            if (call<s32>(imported(::game::exe::var::imports::interlockedDecrement), 0, {&counted->references}) == 0) callVirtual(counted, 0);
            handle.address = 0;
        }
    }
}

x32::Rep rows[] = {
    {0x4D0EE0, "effects_scene_record_preload", "preloadEffects", GAME_MEMBER(preloadEffects)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace effects_scene_record_preload
