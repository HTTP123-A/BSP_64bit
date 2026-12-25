// xscript980e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/script/dead_unit.h"
#include "xscript980e00e_calls.h"

namespace game::xscript980e00e {
namespace {
// 980E00
bool function_980E00(s32 value, s32 arg1, s32 arg2) {
    auto* channelIndex = exe::WarningManager_ChannelIndex(value + 248, arg1);
    const s32 value_4 = channelIndex->field_4;
    u32 local[2]{};
    auto* result = exe::function_96D6F0(channelIndex, local, arg2);
    checked::checkIteratorOwner(at<u32>(result, 0), addressOf(channelIndex));
    return result->field_4 != value_4;
}

// A13340
// to polish: block left with break, long
AiCommand* AiCommand_CreateFromLua(float self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    LuaObject& luaObject7 = argumentObject<LuaObject>(1);
    String string{};
    LuaObject luaObject4{};
    char* characters{};
    bool leave{};
    AiCommand* allocate2{};
    AiCommand* allocate3{};
    bool yes{};
    do {
        exe::LuaObject_Destruct(&luaObject4, exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject7, &luaObject4, kText_commandType))));
        characters = string.characters.get();
        auto* global_E0E308 = g_E0E308.get();
        leave = false;
        if (!characters) {
            if (global_E0E308) {
                auto* p = global_E0E308 + 1;
                u8* p2{};
                for (;;) {
                    p2 = global_E0E308 + 1;
                    if (*global_E0E308 == 0) break;
                    global_E0E308 = p2;
                }
                if (p2 != p) break;
            }
        }
        else if (!global_E0E308) {
            if (string.length != 0) break;
        }
        else if (exe::stricmp(characters, global_E0E308) != 0) break;
        allocate3 = as<AiCommand>(allocate(8u));
        if (!allocate3) {
            allocate2 = nullptr;
            yes = !characters;
            if (yes) {
                exe::LuaObject_Destruct(&luaObject7, allocate3);
                return allocate2;
            }
            leave = true;
        }
        else {
            allocate3->ownerGroup = self;
            allocate3->type = kTable_AiCommand;
            allocate2 = allocate3;
            yes = !characters;
            if (yes) {
                exe::LuaObject_Destruct(&luaObject7, allocate3);
                return allocate2;
            }
            leave = true;
        }
    } while (false);
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    LuaObject luaObject2{};
    LuaObject luaObject3{};
    LuaObject luaObject5{};
    LuaObject luaObject6{};
    if (!leave) {
        if (!exe::NativeString_EqualsCStringInsensitive(&string, g_E0E30C)) {
            bool yes2{};
            if (!exe::NativeString_EqualsCStringInsensitive(&string, g_E0E314)) {
                if (!exe::NativeString_EqualsCStringInsensitive(&string, g_E0E318)) {
                    if (exe::NativeString_EqualsCStringInsensitive(&string, g_E0E31C)) {
                        auto* allocate4 = as<AiCommand>(allocate(20u));
                        u32 value{};
                        if (!allocate4) {
                            value = 0u;
                            allocate2 = nullptr;
                        }
                        else {
                            allocate4 = exe::AiCommand_RegroupingMove_Construct(allocate4, self, exe::LuaObject_ReadVector3(&luaObject3, exe::LuaObject_GetByName(&luaObject7, &luaObject6, kText_targetPos)));
                            value = 4u;
                            allocate2 = allocate4;
                        }
                        if (!(value & 4)) {
                            allocate3 = exe::NativeString_DestroyStorage(&string);
                            exe::LuaObject_Destruct(&luaObject7, allocate3);
                            return allocate2;
                        }
                        exe::LuaObject_Destruct(&luaObject6, allocate4);
                        allocate3 = exe::NativeString_DestroyStorage(&string);
                        exe::LuaObject_Destruct(&luaObject7, allocate3);
                        return allocate2;
                    }
                    if (!exe::NativeString_EqualsCStringInsensitive(&string, g_E0E324)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(&string, g_E0E328)) {
                            if (!exe::NativeString_EqualsCStringInsensitive(&string, g_E0E32C)) {
                                if (!exe::NativeString_EqualsCStringInsensitive(&string, g_E0E334)) {
                                    const bool result = exe::NativeString_EqualsCStringInsensitive(&string, g_E0E33C);
                                    luaObject.tracked = 8;
                                    if (!result) {
                                        allocate2 = as<AiCommand>(allocate(u32(luaObject.tracked)));
                                        if (allocate2) {
                                            allocate2->ownerGroup = self;
                                            allocate2->type = kTable_AiCommand_;
                                            allocate3 = exe::NativeString_DestroyStorage(&string);
                                            exe::LuaObject_Destruct(&luaObject7, allocate3);
                                            return allocate2;
                                        }
                                    }
                                    else {
                                        allocate2 = as<AiCommand>(allocate(u32(luaObject.tracked)));
                                        if (allocate2) {
                                            allocate2->ownerGroup = self;
                                            allocate2->type = kTable_AiCommand__;
                                            allocate3 = exe::NativeString_DestroyStorage(&string);
                                            exe::LuaObject_Destruct(&luaObject7, allocate3);
                                            return allocate2;
                                        }
                                    }
                                }
                                else {
                                    allocate2 = as<AiCommand>(allocate(8u));
                                    if (allocate2) {
                                        allocate2->ownerGroup = self;
                                        allocate2->type = kTable_AiCommand___;
                                        allocate3 = exe::NativeString_DestroyStorage(&string);
                                        exe::LuaObject_Destruct(&luaObject7, allocate3);
                                        return allocate2;
                                    }
                                }
                            }
                            else {
                                auto* allocate5 = as<AiCommand>(allocate(32u));
                                if (allocate5) {
                                    exe::LuaObject_GetByName(&luaObject7, &luaObject, kText_target);
                                    const auto target = exe::AiGroup_FromLuaEntityArgument_placed(&luaObject);
                                    if (::script::gone(pointer<void>(target), "AISetCommand", "the target has no group")) allocate2 = nullptr, call<s32>(::game::exe::fn::ship::deleteSlot, 0, {allocate5});
                                    else allocate2 = exe::AiCommand_CloseAttack_Construct(allocate5, self, target);
                                    allocate3 = exe::NativeString_DestroyStorage(&string);
                                    exe::LuaObject_Destruct(&luaObject7, allocate3);
                                    return allocate2;
                                }
                            }
                        }
                        else {
                            auto* allocate6 = as<AiCommand>(allocate(44u));
                            if (allocate6) {
                                exe::LuaObject_GetByName(&luaObject7, &luaObject, kText_target);
                                const auto target = exe::AiGroup_FromLuaEntityArgument_placed(&luaObject);
                                if (::script::gone(pointer<void>(target), "AISetCommand", "the target has no group")) allocate2 = nullptr, call<s32>(::game::exe::fn::ship::deleteSlot, 0, {allocate6});
                                else allocate2 = exe::AiCommand_CautiousAttack_Construct(allocate6, self, target);
                                allocate3 = exe::NativeString_DestroyStorage(&string);
                                exe::LuaObject_Destruct(&luaObject7, allocate3);
                                return allocate2;
                            }
                        }
                    }
                    else {
                        auto* allocate7 = as<AiCommand>(allocate(32u));
                        if (allocate7) {
                            exe::LuaObject_GetByName(&luaObject7, &luaObject, kText_target);
                            const auto target = exe::AiGroup_FromLuaEntityArgument_placed(&luaObject);
                            if (::script::gone(pointer<void>(target), "AISetCommand", "the target has no group")) allocate2 = nullptr, call<s32>(::game::exe::fn::ship::deleteSlot, 0, {allocate7});
                            else allocate2 = exe::AiCommand_MoveToAttack_Construct(allocate7, self, target);
                            allocate3 = exe::NativeString_DestroyStorage(&string);
                            exe::LuaObject_Destruct(&luaObject7, allocate3);
                            return allocate2;
                        }
                    }
                    allocate2 = nullptr;
                    allocate3 = exe::NativeString_DestroyStorage(&string);
                    exe::LuaObject_Destruct(&luaObject7, allocate3);
                    return allocate2;
                }
                allocate3 = as<AiCommand>(allocate(32u));
                u32 value2{};
                if (!allocate3) {
                    value2 = 0u;
                    allocate2 = nullptr;
                }
                else {
                    allocate3 = exe::AiCommand_CautiousMove_Construct(allocate3, self, exe::LuaObject_ReadVector3(&luaObject2, exe::LuaObject_GetByName(&luaObject7, &luaObject5, kText_targetPos)));
                    value2 = 2u;
                    allocate2 = allocate3;
                }
                yes2 = !(value2 & 2);
            }
            else {
                allocate3 = as<AiCommand>(allocate(20u));
                u32 value3{};
                if (!allocate3) {
                    value3 = 0u;
                    allocate2 = nullptr;
                }
                else {
                    auto* vector3 = exe::LuaObject_ReadVector3(&luaObject2, exe::LuaObject_GetByName(&luaObject7, &luaObject5, kText_targetPos));
                    allocate3->field_8 = floatOf(vector3->type);
                    allocate3->ownerGroup = self;
                    const float ownerGroup = vector3->ownerGroup;
                    allocate3->type = kTable_AiCommand____;
                    allocate3->targetPosition = ownerGroup;
                    allocate3->field_10 = vector3->field_8;
                    value3 = 1u;
                    allocate2 = allocate3;
                    allocate3 = vector3;
                }
                yes2 = !(value3 & 1);
            }
            if (yes2) {
                yes = !characters;
                if (yes) {
                    exe::LuaObject_Destruct(&luaObject7, allocate3);
                    return allocate2;
                }
            }
            else {
                allocate3 = exe::LuaObject_Destruct(&luaObject5, allocate3);
                yes = !characters;
                if (yes) {
                    exe::LuaObject_Destruct(&luaObject7, allocate3);
                    return allocate2;
                }
            }
        }
        else {
            allocate3 = as<AiCommand>(allocate(8u));
            if (!allocate3) {
                allocate2 = nullptr;
                yes = !characters;
                if (yes) {
                    exe::LuaObject_Destruct(&luaObject7, allocate3);
                    return allocate2;
                }
            }
            else {
                allocate3->ownerGroup = self;
                allocate3->type = kTable_AiCommand_;
                allocate2 = allocate3;
                yes = !characters;
                if (yes) {
                    exe::LuaObject_Destruct(&luaObject7, allocate3);
                    return allocate2;
                }
            }
        }
    }
    const s32 value4 = string.length + 1;
    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
    allocate3 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value4, 1);
    exe::LuaObject_Destruct(&luaObject7, allocate3);
    return allocate2;
}

// ---- functions whose arguments come in registers
void enter_A13340(Cpu& c) { enterPrivate(c, 5, [&] { return AiCommand_CreateFromLua(incoming<float>(c.ecx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3), incomingArgument<s32>(c, 4)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::hasListenerCall), "auto_script", "function_980E00", GAME_MEMBER(function_980E00)},
    {s32(game::exe::fn::script::BSP_AiCommand_CreateFromLua), "auto_script", "AiCommand_CreateFromLua", enter_A13340},
};
const bool installed = install(rows);
}  // namespace
}
