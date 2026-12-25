// scene_record_preload_effects.cpp - a scene record makes its list of effect handles anew: one handle per effect name.
#include "kept_effects.h"
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/auto/auto_support.h"
#include "own/shared/owners.h"
#include "own/script/feature_tables.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <chrono>
#include <iterator>

namespace x32 { void glog(const char* format, ...); }
namespace ultra { int IniInt(const char* section, const char* key, int fallback); }

namespace effects_scene_record_preload {
namespace {
using namespace ::game;

struct NameEntry { u32 words[2]; };                              // 8 bytes, handed to the effect lookup by address
struct SceneRecord { u8 unknown000[0xC6C]; Ref<NameEntry> names; s32 nameCount; u8 unknownC74[0xDC]; u8 handles[1]; };
static_assert(offsetof(SceneRecord, names) == 0xC6C && offsetof(SceneRecord, nameCount) == 0xC70 && offsetof(SceneRecord, handles) == 0xD50);
struct Counted { u32 table; s32 references; };
struct LuaOfGame { u8 unknown0000[0x1A10]; u32 missionState; };               // Game::missionLua.state (game/script/lua_cpp/game_types.h)
static_assert(offsetof(LuaOfGame, missionState) == 0x1A10);
constexpr u32 kFrameBytes = 28, kLoopBytes = 4;                  // exception record 12, the handle, ebx, esi, edi; in the loop ebp
constexpr s32 kHandleBelowReturnAddress = -16;

// ours (script/feature_tables.h): does every feature that is on have its Lua table in the mission's state? One line per feature
void reportFeatureTables() {
    const LuaOfGame* const game = owners::game<Ref<LuaOfGame>>().get();
    script::feature_tables::report(game ? game->missionState : 0, [](const char* section, const char* key) { return ultra::IniInt(section, key, 0) != 0; },
                                   [](const std::string& line) { x32::glog("%s", line.c_str()); });
}

// 4D0EE0: the effects that the scene file names, then (ours) those that scripts and C++ may ask for in any mission (kept_effects.h). The table "Effects" is still
// there now and goes after loading. The record holds them all until the next scene makes its list anew.
// the temporary handle lives where the exe has it (it starts as the record's address: the exe's push ecx)
void preloadEffects(SceneRecord* self) {
    const u32 entry = cpu().esp;
    Ref<Counted>& handle = frameWord<Ref<Counted>>(entry, kHandleBelowReturnAddress);
    handle.address = addressOf(self);
    ExeFrame frame(kFrameBytes);
    call(::game::exe::fn::other::BSP_EffectHandleVector_Resize, self->handles, {0});
    ExeFrame loop(kLoopBytes);
    const auto hold = [&](const void* name, bool isOurs) {               // false: there is no such effect
        const u32 made = callRegisters(::game::exe::fn::other::BSP_EffectHandle_AcquireByName, &handle, name, {1});
        if (isOurs && !handle.address) return false;
        call(::game::exe::fn::other::BSP_EffectHandleVector_PushBack, self->handles, {made});
        if (Counted* counted = handle.get()) {
            if (call<s32>(imported(::game::exe::var::imports::interlockedDecrement), 0, {&counted->references}) == 0) callVirtual(counted, 0);
            handle.address = 0;
        }
        return true;
    };
    for (s32 i = 0; i < self->nameCount; ++i) hold(&self->names.get()[i], false);
    reportFeatureTables();
    const auto start = std::chrono::steady_clock::now();
    int held = 0;
    for (const effects::KeptEffect& effect : effects::kKeptEffects) {
        const OwnedString name(effect.name);
        if (hold(&name, true)) ++held;
        else x32::glog("effects: \"%s\" of kept_effects.h is not in the table Effects (wanted by %s)", effect.name, effect.wantedBy);
    }
    x32::glog("effects: %d of %d asked for by scripts and C++ are kept for this mission, %.1f ms", held, static_cast<int>(std::size(effects::kKeptEffects)),
              std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
}

x32::Rep rows[] = {
    {0x4D0EE0, "effects_scene_record_preload", "preloadEffects", GAME_MEMBER(preloadEffects)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace effects_scene_record_preload
