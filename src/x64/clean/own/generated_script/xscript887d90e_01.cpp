// xscript887d90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript887d90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript887d90e {
namespace {
// 887D90
void MissionLuaCallQueue_Clear(MissionLuaCallQueue* self) {
    auto* prev = self->prev.get();
    auto* child_0 = prev->field_0.get();
    prev->field_0.address = addressOf(prev);
    auto* prev2 = self->prev.get();
    prev2->field_4.address = addressOf(prev2);
    self->size = 0;
    if (child_0 != self->prev.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::MissionLuaDeferredCall_Destruct(&child_0->field_8);
            exe::free(child_0);
            if (child_02 == self->prev.get()) break;
            child_0 = child_02;
        }
    }
}

// 887E50
void MissionLuaHost_CallNamedThreadSafe(MissionLuaHost* self, Object_6* object, String* string, Object_8* object2, s32 arg4, s32 arg5) {
    const char* name = string->characters ? as<char>(string->characters.get()) : "";
    if (name[std::strspn(name, ".")] == 0) {                                 // memreview: no piece of a name: the game read the first one at address 4
        x32::glog("script: a callback without a name (\"%s\") is not called", name);
        return;
    }
    if (g_E188A8->field_1FE4 != 2) {
        auto* singleton = exe::FrameJobPool_GetSingleton(self);
        VfsFileBlockScope vfsFileBlockScope{};
        Object_10 local{};
        if (!call<bool>(u32(singleton->field_4->field_10), &singleton->field_4)) {
            auto* child_14 = g_109CEEC->field_14.get();
            vfsFileBlockScope.vptr = kTable_MissionLuaHost;
            vfsFileBlockScope.savedDepth.address = addressOf(child_14);
            if (g_E188A8->field_1FE4 != 2) {
                const s32 top = exe::LuaMachine_GetTop(self->luaMachine);
                if (arg4 != 0) {
                    exe::LuaMachine_GetTop(self->luaMachine);
                    if (arg4 < 0) arg4 = exe::LuaMachine_GetTop(self->luaMachine) + arg4 + 1;
                    if (arg5 < 0) arg5 = exe::LuaMachine_GetTop(self->luaMachine) + arg5 + 1;
                }
                exe::LuaMachine_GetGlobal(self->luaMachine, kText_debugtrap);
                const s32 top2 = exe::LuaMachine_GetTop(self->luaMachine);
                ++g_F87900;
                local.field_0.address = 0;
                local.field_4 = 0;
                local.field_8 = 0;
                exe::String_SplitNonemptyOnByte(string, 46, &local);
                s32 value_4 = local.field_0->field_4;
                if (value_4 == 0) value_4 = game::exe::var::data::data_F87904;
                exe::LuaMachine_GetGlobal(self->luaMachine, value_4);
                for (s32 i = 1; i < local.field_4; ++i) {
                    s32 value = at<s32>(local.field_0, i * 8 + 4);
                    if (value == 0) value = game::exe::var::data::data_F87904;
                    exe::LuaMachine_PushString(self->luaMachine, value);
                    exe::LuaMachine_GetTable(self->luaMachine, -2);
                    exe::LuaMachine_Remove(self->luaMachine, -2);
                }
                s32 value2{};
                if (object && object->field_0 != 0) {
                    exe::LuaMachine_GetGlobal(self->luaMachine, kText_thisTable);
                    s32 value_42 = object->field_4;
                    if (value_42 == 0) value_42 = game::exe::var::data::data_F87904;
                    exe::LuaMachine_PushString(self->luaMachine, value_42);
                    exe::LuaMachine_GetTable(self->luaMachine, -2);
                    exe::LuaMachine_Remove(self->luaMachine, -2);
                    value2 = 1;
                }
                else {
                    value2 = 0;
                }
                if (object2) {
                    auto* missionLua_0 = object2->missionLua_0.get();
                    auto* missionLua = advance(missionLua_0, object2->field_4 * 20);
                    for (; missionLua_0 != missionLua; missionLua_0 += 5) exe::MissionLua_PushArgumentRecord(missionLua_0, self->luaMachine);
                    value2 += object2->field_4;
                }
                if (arg4 != 0 && arg4 <= arg5) {
                    value2 = value2 + arg5 - arg4 + 1;
                    do {
                        exe::LuaMachine_PushValue(self->luaMachine, arg4);
                        ++arg4;
                    } while (arg4 <= arg5);
                }
                const s32 top3 = exe::LuaMachine_GetTop(self->luaMachine);
                auto* object_11 = g_E188A8.get();
                object_11->field_1A18 += top3;
                exe::LuaMachine_ProtectedCall(self->luaMachine, value2, -1, top2);
                auto* object_112 = g_E188A8.get();
                object_112->field_1A18 -= top3;
                exe::LuaMachine_GetTop(self->luaMachine);
                exe::LuaMachine_SetTop(self->luaMachine, top);
                --g_F87900;
                exe::NativeStringVector_Resize(&local, 0);
                exe::free_BF6989(local.field_0);
            }
            exe::VfsFileBlockScope_Destruct(&vfsFileBlockScope, 0);
        }
        else {
            auto* get = exe::MissionEntityLock_Get(0);
            auto* child_4 = get->field_4.get();
            vfsFileBlockScope.vptr = kTable_WarningManager;
            vfsFileBlockScope.savedDepth.address = addressOf(child_4);
            if (child_4) {
                call(imported(kImport_EnterCriticalSection), 0, {child_4});
                ++child_4->field_18;
            }
            struct { MissionLuaDeferredCall part; u8 rest[8]; } missionLuaDeferredCall_{};
            MissionLuaDeferredCall& missionLuaDeferredCall = missionLuaDeferredCall_.part;
            missionLuaDeferredCall.table = 0;
            missionLuaDeferredCall.field_4 = 0;
            missionLuaDeferredCall.function = 0;
            missionLuaDeferredCall.field_C = 0;
            missionLuaDeferredCall.arguments = 0;
            missionLuaDeferredCall.field_14 = 0;
            missionLuaDeferredCall.field_18 = 0;
            auto* child_42 = self->deferredCalls.field_4.get();
            auto* length_error_std = &self->deferredCalls;
            auto* insertNode = exe::MissionLuaCallQueue_InsertNode(child_42, child_42->field_4, &missionLuaDeferredCall);
            exe::function_885F10(length_error_std, 1);
            child_42->field_4.address = addressOf(insertNode);
            (*insertNode->field_4.get()).address = addressOf(insertNode);
            auto* child_43 = length_error_std->field_4.get();
            auto* child_44 = child_43->field_4.get();
            checked::checkIterator(addressOf(child_44) != addressOf(child_43));
            checked::checkIterator(addressOf(child_44) != length_error_std->field_4.address);
            auto* string2 = as<String>(advance(child_44, 8));
            if (object) exe::NativeString_AssignHeader(string2, object);
            auto* string3 = advance(string2, 8);
            string3->assign(*string);
            at<s32>(string2, 32) = arg5;
            at<s32>(string2, 28) = arg4;
            if (object2) exe::MissionLuaDeferredCall_CopyArguments(advance(string2, 16), object2);
            exe::MissionLuaDeferredCall_Destruct(&missionLuaDeferredCall);
            if (child_4) {
                --child_4->field_18;
                call(imported(kImport_LeaveCriticalSection), 0, {child_4});
            }
        }
    }
}

// 8882B0
void call_queue_destroy(MissionLuaCallQueue* self) {
    exe::MissionLuaCallQueue_Clear(self);
    exe::free(self->prev);
    self->prev.address = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLuaCallQueue_Clear), "auto_script", "MissionLuaCallQueue_Clear", GAME_MEMBER(MissionLuaCallQueue_Clear)},
    {EXE_ROW(fn::menu::callLua), "auto_script", "MissionLuaHost_CallNamedThreadSafe", GAME_MEMBER(MissionLuaHost_CallNamedThreadSafe)},
    {EXE_ROW(fn::script::call_queue_destroy), "auto_script", "call_queue_destroy", GAME_MEMBER(call_queue_destroy)},
};
extern "C" const x32::Fn k3a_00887E50 = GAME_MEMBER(MissionLuaHost_CallNamedThreadSafe); extern "C" void k3_00887E50(x32::Cpu& c) { k3a_00887E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00887D90 = GAME_MEMBER(MissionLuaCallQueue_Clear); extern "C" void k3_00887D90(x32::Cpu& c) { k3a_00887D90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
