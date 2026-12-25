// xmission97efa0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission97efa0e_calls.h"

namespace game::xmission97efa0e {
namespace {
// 980C10
void WarningManager_AddListener(WarningManager* self, WarningManager* warningManager, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(3);
    auto* child_24 = self->field_24.get();
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_CopyConstruct(&luaObject, &luaObject2);
    struct { Object_11 part; u8 rest[12]; } local_{};
    Object_11& local = local_.part;
    const s32 construct = exe::LuaReader_Construct_placed(&local.field_14, &luaObject);
    local.field_0 = kTable_LuaReader;
    exe::STL_inst(&local.field_4, construct + 4);
    local.field_14.vtable = kTable_LuaReader;
    exe::LuaObjectVector_Tidy(&local.field_18);
    local.field_14.vtable = kTable_LuaReader_;
    const auto made = exe::WarningManager_ParseEventBlock(warningManager, &local);
    if (made) *exe::function_978D60(exe::WarningManager_ChannelIndex(advance(self, 248), warningManager), arg2) = made;   // memreview: an event that does not exist listens to nothing
    local.field_0 = kTable_LuaReader;
    s32 tidy = exe::LuaObjectVector_Tidy(&local.field_4);
    local.field_0 = kTable_LuaReader_;
    if (child_24) {
        --child_24->field_18;
        tidy = call<s32>(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
    exe::LuaObject_Destruct(&luaObject2, tidy);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::warningManager::addListener), "auto_mission", "WarningManager_AddListener", GAME_MEMBER(WarningManager_AddListener)},
};
const bool installed = install(rows);
}  // namespace
}
