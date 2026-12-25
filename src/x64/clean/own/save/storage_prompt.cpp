// storage_prompt.cpp - the player answers a question of the storage ("overwrite?", "no room"); the storage works on, step by step.
#include "own/mission/storage.h"
#include "own/shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace save {
namespace {
using namespace game;
namespace exe = ::game::exe;
using mission::Storage;
constexpr char kModule[] = "save_storage_prompt";
enum Button : s32 { kNoButton = 0, kYesButton = 1 };                      // what the window of a question gives; everything else is its only button, "ok"
enum Answer : s32 { kYes = 1, kNo = 2, kOk = 3 };                         // what the storage is told
constexpr u32 kUpdateSlot = 17;

void giveAnswer(s32 button) {
    call(exe::fn::other::BSP_StorageOperation_SetResponse, owners::storage<Ref<Storage>>(), {button == kYesButton ? kYes : button == kNoButton ? kNo : kOk});
    Storage::afterwards(global<u32>(exe::var::data::data_E198F8));        // what was to follow the request, once more
}
void update(Storage* storage) { callVirtual(storage, kUpdateSlot); }

// set while the storage makes a step outside its turn (6ADB50). Nobody asks for it
u8& isStepping() { return global<u8>(exe::var::data::data_E194B8); }
void beginStep() { if (!isStepping()) isStepping() = 1; }
void endStep() { if (isStepping()) isStepping() = 0; }

x32::Rep rows[] = {
    {EXE_ROW(fn::save::StorageOperation_BeginUpdateGuard), kModule, "beginStep", GAME_STDCALL(beginStep)},
    {EXE_ROW(fn::save::StorageOperation_EndUpdateGuard), kModule, "endStep", GAME_STDCALL(endStep)},
    {EXE_ROW(fn::save::StorageOperation_RespondPrompt), kModule, "giveAnswer", GAME_MEMBER(giveAnswer)},
    {EXE_ROW(fn::save::StorageOperation_Update), kModule, "update", GAME_MEMBER(update)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace save
