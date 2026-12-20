// xmenu61d770e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu61d770e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu61d770e {
namespace {
// 61D770
// to polish: block left with break
s32 RewardsScreen_OnWidgetRelease0C(RewardsScreen* self, Object_5* object) {
    if (callVirtual<s32>(object, 23) == 3) {
        const float x = object->field_D4 == 0 ? 1.0f : 0.5f;
        return callVirtual<s32>(object, 19, {x});
    }
    do {
        GuiScroller* guiScroller{};
        if (object != self->field_B8.get() && object != self->field_BC.get()) {
            if (object == self->field_C0.get()) {
                exe::GuiScroller_EndThumbDrag(&self->previousArrow);
                break;
            }
            if (object != self->field_110.get() && object != self->field_114.get()) {
                if (object == self->field_118.get()) {
                    exe::GuiScroller_EndThumbDrag(&self->field_11C);
                    break;
                }
                if (object != self->field_184.get() && object != self->field_188.get()) {
                    if (object != self->field_18C.get()) break;
                    exe::GuiScroller_EndThumbDrag(&self->field_190);
                    break;
                }
                guiScroller = &self->field_190;
            }
            else {
                guiScroller = &self->field_11C;
            }
        }
        else {
            guiScroller = &self->previousArrow;
        }
        exe::GuiScroller_SetAutoScroll(guiScroller, 0, 0, 0);
    } while (false);
    if (callVirtual<s32>(object, 23) == 6) return callVirtual<s32>(object, 34, {object->field_D4 != 0, 0, 1.0f});
    const s32 result = callVirtual<s32>(object, 23);
    if (result != 18) return result;
    const s32 result2 = callVirtual<s32>(object, 33, {object->field_D4 != 0});
    return result2;
}

// 61D8B0
u8 RewardsScreen_IsSelectedEntryFlagged(RewardsScreen* self) {
    auto* xenonSystemManager = g_F8ABE8.get();
    if (exe::XenonSystemManager_HasSelectedUser(xenonSystemManager) && exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) == 2) {
        const s32 result = callVirtual<s32>(g_F8A2FC.get(), 103);
        if (u8(result) == 0) {
            auto* guiListbox_D4 = self->guiListbox_D4.get();
            if (guiListbox_D4 && guiListbox_D4->field_85 != u8(result) && exe::GuiListbox_GetSelectedIndex(guiListbox_D4) != -1) {
                const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_D4);
                return self->items_230[selectedIndex];
            }
        }
    }
    return 0;
}

// 61E350
s32 function_61E350(Object_8* self) {
    checked::checkIteratorNode(at<u32>(self, 0), self->field_4);
    return self->field_4 + 12;
}

// 61E610
Object_9* function_61E610(Object_9* self, s32 arg1, s32 arg2) {
    self->field_0 = 0;
    checked::checkIterator(arg2 && at<u32>(pointer<u8>(arg2), 4) <= u32(arg1) && u32(arg1) <= at<u32>(pointer<u8>(arg2), 8));
    self->field_0 = arg2;
    self->field_4 = arg1;
    return self;
}

// 61EB80
bool Profile_HasPendingAwards(Profile* self) {
    const s32 value_C0 = self->field_C0;
    if (value_C0 == 0) return value_C0 != 0;
    const s32 value = self->field_C4 - value_C0;
    const s32 value2 = value / 28;
    return value2 != 0;
}

// 61F540
RewardsScoreRow* RewardsScoreRow_Assign(RewardsScoreRow* self, Object_13* object) {
    self->id0 = object->field_0;
    auto* string = &object->field_8;
    auto* string2 = &self->name;
    self->id4 = object->field_4;
    string2->assign(*string);
    auto* string3 = &object->field_10;
    auto* string4 = &self->clan;
    string4->assign(*string3);
    self->side = object->field_18;
    std::memcpy(&self->field_20, &object->field_20, 56u);
    self->rank = object->field_58;
    self->field_5C = object->field_5C;
    return self;
}

// 61F9D0
void RewardsScreen_PlayTestSpeech(RewardsScreen* self, Object_14* object) {
    Ref<Object_14> local2{};
    local2.address = addressOf(object);
    Ref<Object_15> local{};
    auto* acquireByName = exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, local2);
    auto* acquireByName2 = (*acquireByName).get();
    auto* child_10 = self->field_10.get();
    if (child_10 != acquireByName2) {
        self->field_10.address = addressOf(acquireByName2);
        hold(acquireByName2);
        if (child_10 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_10->field_4}) == 0) callVirtual(child_10, 0);
    }
    auto* local3 = local.get();
    if (local3 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local3, 4)}) == 0) callVirtual(local3, 0);
    String string{};
    if (!(g_E196B4 & 1)) {
        global<u32>(game::exe::var::data::data_E196B4) |= 1;
        exe::NativeString_Assign(&string, kText_GUITestSpeech);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_E196B0 = classByName;
        if (characters) {
            void* p = pointer<void>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    string.construct(pointer<char>(kText_Normal));
    auto* soundManager = g_F8BBD8.get();
    const s32 value_10 = g_E198AC->field_60->field_10;
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
    auto* trackedSound = exe::SoundManager_CreateTrackedSound(soundManager, &local2, value_10, g_E196B0, typeByName, 1);
    auto* child_60 = g_E198AC->field_60.get();
    auto* trackedSound2 = (*trackedSound).get();
    auto* child_14 = child_60->field_14.get();
    auto* p2 = &child_60->field_14;
    if (child_14 != trackedSound2) {
        (*p2).address = addressOf(trackedSound2);
        hold(trackedSound2);
        if (child_14 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_14->field_4}) == 0) callVirtual(child_14, 0);
    }
    auto* local22 = local2.get();
    if (local22) {
        letGo(local22);
        local2.address = 0;
    }
    string.destroy();
}

// 621720
u32 RewardsScreen_Exit(RewardsScreen* self) {
    auto* object = &self->field_40;
    u32 value = 6u;
    u32 value2{};
    for (;;) {
        if (object->field_0) callVirtual(object->field_0.get(), 13, {0});
        object = advance(object, 4);
        value2 = value - 1;
        if (value == 1u) break;
        value = value2;
    }
    g_E188A8->field_610 = 0;
    exe::MissionPlayerRecords_Reset(g_E188A8->missionPlayerRecords_21A0);
    for (;;) {
        auto* child_FC = self->field_FC.get();
        if (!child_FC || value2 >= u32(s32(self->field_100.address - addressOf(child_FC)) >> 2)) break;
        checked::checkIndex<4>(advance(self, 248), value2);
        auto* child_FC2 = self->field_FC.get();
        Object_24* child_0 = pointer<Object_24>(child_FC2->items_0[s32(value2)]);
        auto* p = &child_FC2->items_0[s32(value2)];
        if (child_0) {
            callVirtual(child_0, 1, {1});
            *p = 0;
        }
        ++value2;
    }
    auto* child_100 = self->field_100.get();
    checked::checkIteratorRange(self->field_FC.address, addressOf(child_100));
    auto* child_FC3 = self->field_FC.get();
    checked::checkIteratorRange(addressOf(child_FC3), self->field_100.address);
    if (child_FC3 != child_100) {
        const s32 value3 = s32(self->field_100.address - addressOf(child_100)) >> 2;
        const s32 value4 = value3 * 4;
        auto* object2 = advance(child_FC3, value4);
        if (value3 > 0) exe::memmove_s(child_FC3, value4, child_100, value4);
        self->field_100.address = addressOf(object2);
    }
    auto* child_14 = self->field_14.get();
    u32 result = child_14 ? -1 : 0;
    if (result & 0xE19311u) result = callVirtual<u32>(child_14, 2, {0});
    auto* child_142 = self->field_14.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_142) {
        result = call<u32>(u32(global_CE2220), 0, {&child_142->field_4});
        if (result == 0u) result = callVirtual<u32>(child_142, 0);
        self->field_14.address = 0;
    }
    self->field_14.address = 0;
    auto* child_10 = self->field_10.get();
    if (child_10) {
        result = call<u32>(u32(global_CE2220), 0, {&child_10->field_4});
        if (result == 0u) result = callVirtual<u32>(child_10, 0);
    }
    self->field_10.address = 0;
    return result;
}

// 621870
// to polish: 41 places without a name, block left with break
void RewardsScreen_OnListboxSelectionChanged(RewardsScreen* self, u32, s32 arg2) {
    const s32 value = part<u8>(self->field_14, 1);
    RewardsScreen* rewardsScreen = pointer<RewardsScreen>(u8(u8(value) != 0 ? 179 : 0));
    const s32 value2 = u8(value) != 0 ? kText_globals_navigate : s32(game::exe::var::strings::empty);
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, value2);
    char* characters{};
    char* singleton{};
    void* p{};
    if (arg2 != self->field_CC || self->field_50 != 1) {
        characters = string.characters.get();
        if (characters) {
            p = pointer<void>(string.length + 1);
            singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
        return;
    }
    char* p2{};
    s32 value3{};
    do {
        auto* rewardsScreen2 = advance(self, -8);
        if (!exe::RewardsScreen_IsSelectedEntryFlagged(rewardsScreen2)) {
            exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 16), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 32), kText_globals_continue);
            auto* mainMenuCommandBar = g_E1930C.get();
            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, advance(&string, 32), 0, rewardsScreen, &string, 1, 0, advance(&string, 24), 1, 0, advance(&string, 16), 1, 0, advance(&string, 8), 1);
            advance(&string, 32)->destroy();
            advance(&string, 24)->destroy();
        }
        else {
            auto* xenonSystemManager = g_F8ABE8.get();
            const u64 result = exe::function_61D710(rewardsScreen2);
            const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(xenonSystemManager);
            if (activeXuid != result) {
                exe::NativeString_Assign(advance(&string, 32), s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 24), kText_globals_showgamercard);
                exe::NativeString_Assign(advance(&string, 16), kText_globals_playerreview);
                exe::NativeString_Assign(advance(&string, 8), kText_globals_continue);
                auto* mainMenuCommandBar2 = g_E1930C.get();
                exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, -94, advance(&string, 8), 0, rewardsScreen, &string, 1, -89, advance(&string, 16), 1, -91, advance(&string, 24), 2, 0, advance(&string, 32), 1);
                advance(&string, 8)->destroy();
                advance(&string, 16)->destroy();
                advance(&string, 24)->destroy();
                p2 = pointer<char>(at<s32>(&string, 36));
                if (p2) {
                    value3 = at<s32>(&string, 32);
                    break;
                }
                characters = string.characters.get();
                if (characters) {
                    p = pointer<void>(string.length + 1);
                    singleton = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
                }
                return;
            }
            exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 16), kText_globals_showgamercard);
            exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 32), kText_globals_continue);
            auto* mainMenuCommandBar3 = g_E1930C.get();
            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar3, -94, advance(&string, 32), 0, rewardsScreen, &string, 1, 0, advance(&string, 24), 1, -91, advance(&string, 16), 2, 0, advance(&string, 8), 1);
            advance(&string, 32)->destroy();
            advance(&string, 24)->destroy();
        }
        advance(&string, 16)->destroy();
        p2 = pointer<char>(at<s32>(&string, 12));
        if (!p2) {
            characters = string.characters.get();
            if (characters) {
                p = pointer<void>(string.length + 1);
                singleton = exe::SizedStoragePool_GetSingleton(characters);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
            }
            return;
        }
        value3 = at<s32>(&string, 8);
    } while (false);
    auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p2, value3 + 1, 1);
    characters = string.characters.get();
    if (characters) {
        p = pointer<void>(string.length + 1);
        singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
}

// 621C60
// to polish: 63 places without a name, block left with break
void RewardsScreen_RefreshPage(RewardsScreen* self, s32 page) {
    s32 global_E196C0 = g_E196C0;
    struct { String part; u8 rest[76]; } string_{};
    String& string = string_.part;
    string.length = addressOf(self);
    checked::checkIterator(global_E196C0 && u32(page) < u32(s32(u32(g_E196C4) - u32(global_E196C0)) >> 3));
    exe::FrontEndFrame_SetTitle(global_E196C0 + page * 8, page);
    auto* object = &self->field_40;
    s32 value = 0;
    do {
        callVirtual(object->field_0.get(), 13, {value == page});
        ++value;
        object = advance(object, 4);
    } while (value < 6);
    RewardsScreen* length2 = pointer<RewardsScreen>(string.length);
    char* p{};
    s32 value2{};
    if (length2->field_258 == 0) {
        const s32 value_1D = length2->field_1D;
        part<u8>(string.length, 0) = u8(value_1D) != 0 ? 179 : 0;
        const s32 value3 = u8(value_1D) != 0 ? kText_globals_navigate : s32(game::exe::var::strings::empty);
        advance(&string, 8)->construct(pointer<char>(value3));
        do {
            char* p2{};
            s32 value4{};
            if (page == 1 && exe::RewardsScreen_IsSelectedEntryFlagged(length2)) {
                const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
                const u64 result = exe::function_61D710(length2);
                if (activeXuid == result) {
                    exe::NativeString_Assign(advance(&string, 48), s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(advance(&string, 56), kText_globals_showgamercard);
                    exe::NativeString_Assign(advance(&string, 64), s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(advance(&string, 72), kText_globals_continue);
                    RewardsScreen* length3 = pointer<RewardsScreen>(string.length);
                    auto* mainMenuCommandBar = g_E1930C.get();
                    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, advance(&string, 72), 0, length3, advance(&string, 8), 1, 0, advance(&string, 64), 1, -91, advance(&string, 56), 2, 0, advance(&string, 48), 1);
                    advance(&string, 72)->destroy();
                    advance(&string, 64)->destroy();
                }
                else {
                    exe::NativeString_Assign(advance(&string, 48), s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(advance(&string, 56), kText_globals_showgamercard);
                    exe::NativeString_Assign(advance(&string, 64), kText_globals_playerreview);
                    exe::NativeString_Assign(advance(&string, 72), kText_globals_continue);
                    RewardsScreen* length4 = pointer<RewardsScreen>(string.length);
                    auto* mainMenuCommandBar2 = g_E1930C.get();
                    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, -94, advance(&string, 72), 0, length4, advance(&string, 8), 1, -89, advance(&string, 64), 1, -91, advance(&string, 56), 2, 0, advance(&string, 48), 1);
                    advance(&string, 72)->destroy();
                    advance(&string, 64)->destroy();
                }
                advance(&string, 56)->destroy();
                p2 = pointer<char>(at<s32>(&string, 52));
                if (!p2) break;
                value4 = at<s32>(&string, 48);
            }
            else {
                advance(&string, 72)->construct(pointer<char>(game::exe::var::strings::empty));
                advance(&string, 64)->construct(pointer<char>(game::exe::var::strings::empty));
                advance(&string, 56)->construct(pointer<char>(game::exe::var::strings::empty));
                advance(&string, 48)->construct(pointer<char>(kText_globals_continue));
                RewardsScreen* length5 = pointer<RewardsScreen>(string.length);
                auto* mainMenuCommandBar3 = g_E1930C.get();
                exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar3, -94, advance(&string, 48), 0, length5, advance(&string, 8), 1, 0, advance(&string, 56), 1, 0, advance(&string, 64), 1, 0, advance(&string, 72), 1);
                advance(&string, 48)->destroy();
                advance(&string, 56)->destroy();
                advance(&string, 64)->destroy();
                p2 = pointer<char>(at<s32>(&string, 76));
                if (!p2) break;
                value4 = at<s32>(&string, 72);
            }
            auto* singleton = exe::SizedStoragePool_GetSingleton(p2);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, p2, value4 + 1, 1);
        } while (false);
        p = pointer<char>(at<s32>(&string, 12));
        if (!p) return;
        value2 = at<s32>(&string, 8);
    }
    else {
        advance(&string, 40)->construct(pointer<char>(game::exe::var::strings::empty));
        advance(&string, 32)->construct(pointer<char>(game::exe::var::strings::empty));
        advance(&string, 24)->construct(pointer<char>(game::exe::var::strings::empty));
        advance(&string, 16)->construct(pointer<char>(game::exe::var::strings::empty));
        string.construct(pointer<char>(game::exe::var::strings::empty));
        auto* mainMenuCommandBar4 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar4, 0, &string, 1, 0, advance(&string, 16), 1, 0, advance(&string, 24), 1, 0, advance(&string, 32), 1, 0, advance(&string, 40), 1);
        string.destroy();
        advance(&string, 16)->destroy();
        advance(&string, 24)->destroy();
        advance(&string, 32)->destroy();
        p = pointer<char>(at<s32>(&string, 44));
        if (!p) return;
        value2 = at<s32>(&string, 40);
    }
    auto* singleton2 = exe::SizedStoragePool_GetSingleton(p);
    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p, value2 + 1, 1);
}

// 622360
s32 RewardsScreen_CollectVehicleUnlocks(RewardsScreen* self, s32 arg1, s32 arg2) {
    LuaObject luaObject{};
    luaObject.owned.address = addressOf(self);
    LuaObject luaObject2{};
    LuaObject luaObject7{};
    exe::LuaObject_Destruct(&luaObject7, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject7), &luaObject2, kText_VehicleClass));
    LuaObject luaObject4{};
    exe::LuaObject_Construct(&luaObject4);
    exe::LuaObject_Construct(&luaObject);
    LuaObject luaObject5{};
    exe::LuaObject_Construct(&luaObject5);
    exe::LuaObject_IterateFirst(&luaObject2, &luaObject4, &luaObject);
    s32 isUnbound = exe::LuaObject_IsUnbound(&luaObject);
    String string{};
    String string2{};
    LuaObject luaObject3{};
    LuaObject luaObject6{};
    LuaObject luaObject8{};
    s32 value{};
    if (u8(isUnbound) == 0) {
        value = 0;
        do {
            if (exe::LuaObject_IsTable(&luaObject)) {
                exe::LuaObject_GetByName(&luaObject, &luaObject6, kText_Unlock);
                s32 isBoolean = exe::LuaObject_IsBoolean(&luaObject6);
                if (u8(isBoolean) != 0) {
                    isBoolean = exe::LuaObject_GetBoolean(&luaObject6);
                    if (u8(isBoolean) == 1) {
                        exe::LuaObject_GetByName(&luaObject, &luaObject3, kText_UnlockID);
                        s32 isNil = exe::LuaObject_IsNil(&luaObject3);
                        if (u8(isNil) == 0) {
                            isNil = exe::LuaObject_IsString(&luaObject3);
                            if (u8(isNil) != 0) {
                                exe::NativeString_ToUpperAscii(&string2, exe::NativeString_Assign(&string2, exe::LuaObject_GetString(&luaObject3)));
                                isNil = exe::NativeString_ToUpperAscii(&string, exe::NativeString_CopyConstruct(&string, arg1));
                                auto* characters = string2.characters.get();
                                auto* characters2 = string.characters.get();
                                if (characters && characters2) {
                                    isNil = exe::strstr(characters, characters2);
                                    if (isNil != 0) {
                                        isNil -= s32(addressOf(characters));
                                        if (isNil != -1) {
                                            exe::LuaObject_Destruct(&luaObject8, exe::LuaObject_Assign(&luaObject5, exe::LuaObject_GetByName(&luaObject, &luaObject8, kText_Name)));
                                            isNil = exe::LuaObject_GetInteger(&luaObject4);
                                            ++value;
                                            if (u8(arg2) == 0) {
                                                auto* owned = luaObject.owned.get();
                                                const s32 value_4 = owned->field_238.field_4;
                                                auto* object = &owned->field_238;
                                                const s32 value2 = value_4 != 0 ? object->field_8 - value_4 >> 4 : 0;
                                                exe::function_61C960(object, value2 - value)->field_4 = isNil;
                                                const s32 value_42 = object->field_4;
                                                const s32 value3 = value_42 != 0 ? object->field_8 - value_42 >> 4 : 0;
                                                const s32 string3 = exe::LuaObject_GetString(&luaObject5);
                                                isNil = exe::NativeString_AssignCString(&exe::function_61C960(object, value3 - value)->field_8, string3);
                                                characters2 = string.characters.get();
                                            }
                                        }
                                    }
                                }
                                if (characters2) {
                                    void* p = pointer<void>(string.length + 1);
                                    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                                    isNil = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, p, 1);
                                }
                                if (characters) {
                                    void* p2 = pointer<void>(string2.length + 1);
                                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                                    isNil = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, p2, 1);
                                }
                            }
                        }
                        isBoolean = exe::LuaObject_Destruct(&luaObject3, isNil);
                    }
                }
                exe::LuaObject_Destruct(&luaObject6, isBoolean);
            }
            exe::LuaObject_IterateNext(&luaObject2, &luaObject4, &luaObject);
            isUnbound = exe::LuaObject_IsUnbound(&luaObject);
        } while (u8(isUnbound) == 0);
    }
    else {
        value = 0;
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject5, isUnbound))));
    return value;
}

// 622790
RewardsScoreRow* RewardsScoreRow_CopyConstruct(RewardsScoreRow* self, Object_29* object) {
    self->id0 = object->field_0;
    auto* string = &self->name;
    auto* string2 = &object->field_8;
    self->id4 = object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->clan;
    auto* string4 = &object->field_10;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    self->side = object->field_18;
    std::memcpy(&self->field_20, &object->field_20, 56u);
    self->rank = object->field_58;
    self->field_5C = object->field_5C;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::RewardsScreen_OnWidgetRelease0C), "auto_menu", "RewardsScreen_OnWidgetRelease0C", GAME_MEMBER(RewardsScreen_OnWidgetRelease0C)},
    {EXE_ROW(fn::other::BSP_RewardsScreen_IsSelectedEntryFlagged), "auto_menu", "RewardsScreen_IsSelectedEntryFlagged", GAME_MEMBER(RewardsScreen_IsSelectedEntryFlagged)},
    {EXE_ROW(fn::menu::fn_61E350), "auto_menu", "function_61E350", GAME_MEMBER(function_61E350)},
    {EXE_ROW(fn::menu::fn_61E610), "auto_menu", "function_61E610", GAME_MEMBER(function_61E610)},
    {EXE_ROW(fn::files::BSP_Profile_HasPendingAwards), "auto_menu", "Profile_HasPendingAwards", GAME_MEMBER(Profile_HasPendingAwards)},
    {EXE_ROW(fn::other::BSP_RewardsScoreRow_Assign), "auto_menu", "RewardsScoreRow_Assign", GAME_MEMBER(RewardsScoreRow_Assign)},
    {EXE_ROW(fn::rewardsScreen::playTestSpeech), "auto_menu", "RewardsScreen_PlayTestSpeech", GAME_MEMBER(RewardsScreen_PlayTestSpeech)},
    {EXE_ROW(fn::menu::RewardsScreen_Exit), "auto_menu", "RewardsScreen_Exit", GAME_MEMBER(RewardsScreen_Exit)},
    {EXE_ROW(fn::menu::RewardsScreen_OnListboxSelectionChanged), "auto_menu", "RewardsScreen_OnListboxSelectionChanged", GAME_MEMBER(RewardsScreen_OnListboxSelectionChanged)},
    {EXE_ROW(fn::other::BSP_RewardsScreen_RefreshPage), "auto_menu", "RewardsScreen_RefreshPage", GAME_MEMBER(RewardsScreen_RefreshPage)},
    {EXE_ROW(fn::other::BSP_RewardsScreen_CollectVehicleUnlocks), "auto_menu", "RewardsScreen_CollectVehicleUnlocks", GAME_MEMBER(RewardsScreen_CollectVehicleUnlocks)},
    {EXE_ROW(fn::other::BSP_RewardsScoreRow_CopyConstruct), "auto_menu", "RewardsScoreRow_CopyConstruct", GAME_MEMBER(RewardsScoreRow_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00621C60 = GAME_MEMBER(RewardsScreen_RefreshPage); extern "C" void k3_00621C60(x32::Cpu& c) { k3a_00621C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061D8B0 = GAME_MEMBER(RewardsScreen_IsSelectedEntryFlagged); extern "C" void k3_0061D8B0(x32::Cpu& c) { k3a_0061D8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061E350 = GAME_MEMBER(function_61E350); extern "C" void k3_0061E350(x32::Cpu& c) { k3a_0061E350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061E610 = GAME_MEMBER(function_61E610); extern "C" void k3_0061E610(x32::Cpu& c) { k3a_0061E610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061F540 = GAME_MEMBER(RewardsScoreRow_Assign); extern "C" void k3_0061F540(x32::Cpu& c) { k3a_0061F540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061F9D0 = GAME_MEMBER(RewardsScreen_PlayTestSpeech); extern "C" void k3_0061F9D0(x32::Cpu& c) { k3a_0061F9D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00622790 = GAME_MEMBER(RewardsScoreRow_CopyConstruct); extern "C" void k3_00622790(x32::Cpu& c) { k3a_00622790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061EB80 = GAME_MEMBER(Profile_HasPendingAwards); extern "C" void k3_0061EB80(x32::Cpu& c) { k3a_0061EB80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
