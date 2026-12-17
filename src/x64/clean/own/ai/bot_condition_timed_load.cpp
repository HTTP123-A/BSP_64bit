// bot_condition_timed_load.cpp - a pilot's timed condition loaded from a save: the time left is stored, the end time is
// that plus the mission time. The timed condition also loads the condition it decorates.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ai_bot_condition_timed_load {
namespace {
using namespace ::game;

// the save reader, through its table; a name goes by value as {0, text}, a value as {kind, where}
constexpr int kOpenBlock = 1, kCloseBlock = 2, kReadValue = 4, kHasBlock = 5;
constexpr u32 kFloatValue = 2;
struct Archive;
bool hasBlock(Archive* archive, u32 name) { return callVirtual<bool>(archive, kHasBlock, {0, name}); }
void openBlock(Archive* archive, u32 name) { callVirtual(archive, kOpenBlock, {0, name}); }
void closeBlock(Archive* archive) { callVirtual(archive, kCloseBlock); }
void readFloat(Archive* archive, u32 name, float* to) { callVirtual(archive, kReadValue, {0, name, kFloatValue, to}); }

struct SimpleTimed { u32 table; float endTime; };
struct Timed { u32 table; Ref<void> decorated; float endTime; };
static_assert(offsetof(SimpleTimed, endTime) == 0x4 && offsetof(Timed, decorated) == 0x4 && offsetof(Timed, endTime) == 0x8);

// the exe's slot for the time left starts with the condition's own address (push ecx); a save without it leaves that
float startValue(const void* self) { return std::bit_cast<float>(addressOf(self)); }

// 996390
// end time = mission time + time left
void loadSimpleTimed(SimpleTimed* self, Archive* archive) {
    float timeLeft = startValue(self);
    readFloat(archive, ::game::exe::var::text::timeLeft, &timeLeft);
    self->endTime = global<float>(::game::exe::var::gameTime) + timeLeft;
}

// 996C00
// the decorated condition first (a block of its own, when the save has one), then the end time
void loadTimed(Timed* self, Archive* archive) {
    if (hasBlock(archive, ::game::exe::var::text::decorated)) {
        openBlock(archive, ::game::exe::var::text::decorated);
        self->decorated.address = call(::game::exe::fn::files::BSP_BotCondition_CreateFromArchive, archive);
        closeBlock(archive);
    }
    float timeLeft = startValue(self);
    readFloat(archive, ::game::exe::var::text::timeLeft, &timeLeft);
    self->endTime = global<float>(::game::exe::var::gameTime) + timeLeft;
}

x32::Rep rows[] = {
    {0x996390, "ai_bot_condition_timed_load", "loadSimpleTimed", GAME_MEMBER(loadSimpleTimed)},
    {0x996C00, "ai_bot_condition_timed_load", "loadTimed", GAME_MEMBER(loadTimed)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_bot_condition_timed_load
