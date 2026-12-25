// xscript4af930e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript4af930e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript4af930e {
namespace {
// 4AF930
void SoldierClass_ClearLuaGlobal() {
    exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_SoldierClass_nil, 0, 0, 2);
}

// 4B0DE0
LuaObject* SoldierClass_ReadLua(SoldierClass* self, LuaObject* luaObject) {
    exe::NamedClassBase_ReadLua(self, luaObject);
    struct { LuaObject part; u8 rest[8]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject3, kText_LoopLengths);
    LuaObject* isNil = pointer<LuaObject>(exe::LuaObject_IsNil(&luaObject3));
    String string{};
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[12]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    if (u8(addressOf(isNil)) == 0) {
        exe::LuaObject_Construct(&luaObject2);
        exe::LuaObject_Construct(&luaObject4);
        exe::LuaObject_IterateFirst(&luaObject3, &luaObject2, &luaObject4);
        LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject2));
        auto* weatherFloatMap = &self->field_28;
        while (u8(addressOf(isUnbound)) == 0) {
            const s32 string2 = exe::LuaObject_GetString(&luaObject2);
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
            auto* characters = string.characters.get();
            Game* length2 = pointer<Game>(string.length);
            if (characters) std::memcpy(characters, pointer<void>(string2), addressOf(&length2->field_1));
            auto* orInsert = exe::WeatherFloatMap_LookupOrInsert(weatherFloatMap, &string);
            *orInsert = exe::LuaObject_GetNumber(&luaObject4);
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
            }
            exe::LuaObject_IterateNext(&luaObject3, &luaObject2, &luaObject4);
            isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject2));
        }
        isNil = exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject4, isUnbound));
    }
    return exe::LuaObject_Destruct(&luaObject3, isNil);
}

// 4B1890
void WreckClass_ClearLuaGlobal() {
    exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_WreckClass_nil, 0, 0, 2);
}

// 4B21E0
LuaObject* WreckClass_ReadLuaFields(WreckClass* self, LuaObject* luaObject) {
    EffectHandle effectHandle{};
    effectHandle.luaObject_0.address = addressOf(luaObject);
    auto* luaObject_0 = effectHandle.luaObject_0.get();
    exe::NamedClassBase_ReadLua(self, luaObject_0);
    struct { LuaObject part; u8 rest[8]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_Fire);
    struct { LuaObject part; u8 rest[8]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    if (exe::LuaObject_IsNil(&luaObject3) == 0) {
        self->field_2C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject3, &luaObject5, kText_Chance));
        exe::LuaObject_Destruct(&luaObject5, 0);
        auto* acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&luaObject3, &luaObject5, kText_EmitterEfx)), 1);
        auto* acquire2 = (*acquire).get();
        auto* child_34 = self->field_34.get();
        if (child_34 != acquire2) {
            self->field_34.address = addressOf(acquire2);
            hold(acquire2);
            if (child_34 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_34->field_4}) == 0) callVirtual(child_34, 0);
        }
        auto* luaObject_02 = effectHandle.luaObject_0.get();
        LuaObject* result{};
        if (!luaObject_02) {
            result = luaObject_02;
        }
        else {
            result = call<LuaObject*>(imported(kImport_InterlockedDecrement), 0, {&luaObject_02->kind});
            if (!result) result = callVirtual<LuaObject*>(luaObject_02, 0);
            effectHandle.luaObject_0.address = 0;
        }
        exe::LuaObject_Destruct(&luaObject5, result);
        self->field_3C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject3, &luaObject5, kText_TimeMin));
        exe::LuaObject_Destruct(&luaObject5, 0);
        self->field_40 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject3, &luaObject5, kText_TimeMax));
        exe::LuaObject_Destruct(&luaObject5, 0);
    }
    else {
        self->field_2C = 0.0f;
    }
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_Smoke);
    if (exe::LuaObject_IsNil(&luaObject2) == 0) {
        self->field_30 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject2, &luaObject5, kText_Chance));
        exe::LuaObject_Destruct(&luaObject5, 0);
        auto* acquire3 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&luaObject2, &luaObject5, kText_EmitterEfx)), 1);
        auto* acquire32 = (*acquire3).get();
        auto* child_38 = self->field_38.get();
        if (child_38 != acquire32) {
            self->field_38.address = addressOf(acquire32);
            hold(acquire32);
            if (child_38 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_38->field_4}) == 0) callVirtual(child_38, 0);
        }
        auto* luaObject_03 = effectHandle.luaObject_0.get();
        LuaObject* result2{};
        if (!luaObject_03) {
            result2 = luaObject_03;
        }
        else {
            result2 = call<LuaObject*>(imported(kImport_InterlockedDecrement), 0, {&luaObject_03->kind});
            if (!result2) result2 = callVirtual<LuaObject*>(luaObject_03, 0);
            effectHandle.luaObject_0.address = 0;
        }
        exe::LuaObject_Destruct(&luaObject5, result2);
        self->field_44 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject2, &luaObject5, kText_TimeMin));
        exe::LuaObject_Destruct(&luaObject5, 0);
        self->field_48 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject2, &luaObject5, kText_TimeMax));
        exe::LuaObject_Destruct(&luaObject5, 0);
    }
    else {
        self->field_30 = 0.0f;
    }
    struct { LuaObject part; u8 rest[8]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_GetByName(luaObject_0, &luaObject4, kText_Remain);
    self->field_4C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject4, &luaObject5, kText_TimeMin));
    exe::LuaObject_Destruct(&luaObject5, 0);
    self->field_50 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject4, &luaObject5, kText_TimeMax));
    return exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject5, 0))));
}

// 4B6B00
s32 Game_AdjustScriptLoadDepth(Game* self, s32 arg1) {
    const s32 value = (u8(arg1) != 0) * 2 - 1;
    self->running += value;
    return value;
}

// 4B6B30
Object_1* Game_LeaveScriptLoadScope() {
    auto* object_1 = g_E188A8.get();
    --object_1->field_644;
    return object_1;
}

// 4C32E0
void TMPL_RefPtrRange_Fill(Ref<Object_13>* to, Ref<Object_13>* to2, Ref<Object_13>* to3) {
    for (; to != to2; ++to) {
        auto* to32 = (*to3).get();
        auto* to4 = (*to).get();
        if (to4 != to32) {
            (*to).address = addressOf(to32);
            hold(to32);
            if (to4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&to4->field_4}) == 0) callVirtual(to4, 0);
        }
    }
}

// 4C35C0
// to polish: 6 places without a name
Object_15* TMPL_RefPtrRange_CopyBackward(Object_14* object, Object_14* object2, Object_15* object3) {
    if (object != object2) {
        const s32 global_CE221C = g_CE221C;
        do {
            Object_16* object4 = pointer<Object_16>(at<s32>(object2, -4));
            Object_16* object5 = pointer<Object_16>(at<s32>(object3, -4));
            --object2;
            --object3;
            if (object5 != object4) {
                object3->field_0.address = addressOf(object4);
                if (object4) call(u32(global_CE221C), 0, {advance(object4, 4)});
                if (object5 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(object5, 4)}) == 0) callVirtual(object5, 0);
            }
        } while (object2 != object);
    }
    return object3;
}

// 4CC5A0
void function_4CC5A0(Object_14* object, Object_14* object2, Object_15* object3) {
    exe::TMPL_RefPtrRange_CopyBackward(object, object2, object3);
}

// 4CC6F0
void function_4CC6F0(Object_17* self, s32 extra, s32* to, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0 = 0;
            const s32 to2 = *to;
            if (to2 != 0) {
                self->field_0 = to2;
                call(u32(global_CE221C), 0, {to2 + 4});
            }
        }
        --extra;
        self = advance(self, 4);
    }
}

// 4D30F0
void Game_RefillScriptedNameList(Game* self) {
    auto* object = &self->field_1930;
    exe::NativeStringSet_EraseSubtree(object, self->field_1930.luaObject_4->kind);
    auto* luaObject_4 = object->luaObject_4.get();
    luaObject_4->kind.address = addressOf(luaObject_4);
    auto* luaObject_42 = object->luaObject_4.get();
    object->field_8 = 0;
    luaObject_42->table = addressOf(luaObject_42);
    auto* luaObject_43 = object->luaObject_4.get();
    luaObject_43->index.address = addressOf(luaObject_43);
    struct { LuaObject part; u8 rest[8]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    struct { LuaObject part; u8 rest[12]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Construct(&luaObject3);
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaStateOwner_GetGlobals(&self->lua, &luaObject2);
    exe::LuaObject_IterateFirst(&luaObject2, &luaObject, &luaObject3);
    LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject));
    String string{};
    u32 local[3]{};
    while (u8(addressOf(isUnbound)) == 0) {
        if (exe::LuaObject_IsFunction(&luaObject3)) {
            const s32 string2 = exe::LuaObject_GetString(&luaObject);
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
            auto* characters = string.characters.get();
            Game* length2 = pointer<Game>(string.length);
            if (characters) std::memcpy(characters, pointer<void>(string2), addressOf(&length2->field_1));
            exe::STL_NativeStringSetCI_Insert(object, local, &string);
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
            }
        }
        exe::LuaObject_IterateNext(&luaObject2, &luaObject, &luaObject3);
        isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject));
    }
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, isUnbound)));
}

// 4D32A0
// to polish: 6 places without a name
void Game_NilScriptAddedGlobals(Game* self) {
    const s32 value_8 = self->field_1930.field_8;
    String string{};
    string.length = addressOf(self);
    if (value_8 == 0) return;
    Object_18 local2{};
    local2.field_0.address = 0;
    local2.field_4 = 0;
    local2.field_8 = 0;
    struct { LuaObject part; u8 rest[8]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    struct { LuaObject part; u8 rest[12]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Construct(&luaObject3);
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaStateOwner_GetGlobals(&self->lua, &luaObject2);
    exe::LuaObject_IterateFirst(&luaObject2, &luaObject, &luaObject3);
    String string2{};
    u32 local[2]{};
    if (exe::LuaObject_IsUnbound(&luaObject) == 0) {
        do {
            const s32 string3 = exe::LuaObject_GetString(&luaObject);
            string2.construct(pointer<char>(string3));
            auto* characters = string2.characters.get();
            if (exe::LuaObject_IsFunction(&luaObject3)) {
                Game* length2 = pointer<Game>(string.length);
                auto* luaObject_4 = length2->field_1930.luaObject_4.get();
                auto* object = &length2->field_1930;
                auto* find = exe::NativeStringSet_Find(object, local, &string2);
                checked::checkIteratorOwner(at<u32>(find, 0), addressOf(object));
                if (find->luaObject_4.get() == luaObject_4) exe::NativeStringVector_Append(&local2, &string2);
            }
            if (characters) {
                void* p = pointer<void>(string2.length + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
            }
            exe::LuaObject_IterateNext(&luaObject2, &luaObject, &luaObject3);
        } while (exe::LuaObject_IsUnbound(&luaObject) == 0);
        self = pointer<Game>(string.length);
    }
    if (local2.field_4 != 0) {
        s32 value_4{};
        do {
            string2.length = 0;
            string2.characters.address = 0;
            exe::NativeString_Resize(&string2, 6, 1);
            auto* characters2 = string2.characters.get();
            Game* length3 = pointer<Game>(string2.length);
            if (characters2) std::memcpy(characters2, pointer<void>(kText_nil), addressOf(&length3->field_1));
            exe::LuaStateOwner_ExecuteString(&self->lua, 0, exe::NativeString_Concat(advance(local2.field_0.get(), local2.field_4 * 8 + -8), &string, &string2));
            string.destroy();
            if (characters2) {
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, &length3->field_1, 1);
            }
            value_4 = local2.field_4;
            if (value_4 == 0) break;
            auto* child_0 = local2.field_0.get();
            char* p2 = pointer<char>(at<s32>(child_0, value_4 * 8 + -4));
            if (p2) {
                void* p3 = pointer<void>(at<s32>(child_0, value_4 * 8 + -8) + 1);
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(p2);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, p2, p3, 1);
                value_4 = local2.field_4;
            }
            local2.field_4 = value_4 - 1;
        } while (value_4 != 1);
    }
    auto* object2 = &self->field_1930;
    exe::NativeStringSet_EraseSubtree(object2, self->field_1930.luaObject_4->kind);
    auto* luaObject_42 = object2->luaObject_4.get();
    luaObject_42->kind.address = addressOf(luaObject_42);
    auto* luaObject_43 = object2->luaObject_4.get();
    object2->field_8 = 0;
    luaObject_43->table = addressOf(luaObject_43);
    auto* luaObject_44 = object2->luaObject_4.get();
    luaObject_44->index.address = addressOf(luaObject_44);
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, luaObject_43)));
    exe::NativeStringVector_Resize(&local2, 0);
    exe::free(local2.field_0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_SoldierClass_ClearLuaGlobal), "auto_script", "SoldierClass_ClearLuaGlobal", GAME_STDCALL(SoldierClass_ClearLuaGlobal)},
    {EXE_ROW(fn::script::SoldierClass_ReadLua), "auto_script", "SoldierClass_ReadLua", GAME_MEMBER(SoldierClass_ReadLua)},
    {EXE_ROW(fn::script::BSP_WreckClass_ClearLuaGlobal), "auto_script", "WreckClass_ClearLuaGlobal", GAME_STDCALL(WreckClass_ClearLuaGlobal)},
    {EXE_ROW(fn::script::WreckClass_ReadLuaFields), "auto_script", "WreckClass_ReadLuaFields", GAME_MEMBER(WreckClass_ReadLuaFields)},
    {EXE_ROW(fn::script::Game_AdjustScriptLoadDepth), "auto_script", "Game_AdjustScriptLoadDepth", GAME_MEMBER(Game_AdjustScriptLoadDepth)},
    {EXE_ROW(fn::script::Game_LeaveScriptLoadScope), "auto_script", "Game_LeaveScriptLoadScope", GAME_STDCALL(Game_LeaveScriptLoadScope)},
    {EXE_ROW(fn::other::TMPL_RefPtrRange_Fill), "auto_script", "TMPL_RefPtrRange_Fill", GAME_CDECL(TMPL_RefPtrRange_Fill)},
    {EXE_ROW(fn::other::TMPL_RefPtrRange_CopyBackward), "auto_script", "TMPL_RefPtrRange_CopyBackward", GAME_CDECL(TMPL_RefPtrRange_CopyBackward)},
    {EXE_ROW(fn::script::fn_4CC5A0), "auto_script", "function_4CC5A0", GAME_CDECL(function_4CC5A0)},
    {EXE_ROW(fn::script::function_4CC6F0), "auto_script", "function_4CC6F0", GAME_REGISTERS(function_4CC6F0)},
    {EXE_ROW(fn::script::BSP_Game_RefillScriptedNameList), "auto_script", "Game_RefillScriptedNameList", GAME_MEMBER(Game_RefillScriptedNameList)},
    {EXE_ROW(fn::script::BSP_Game_NilScriptAddedGlobals), "auto_script", "Game_NilScriptAddedGlobals", GAME_MEMBER(Game_NilScriptAddedGlobals)},
};
extern "C" const x32::Fn k3a_004D30F0 = GAME_MEMBER(Game_RefillScriptedNameList); extern "C" void k3_004D30F0(x32::Cpu& c) { k3a_004D30F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D32A0 = GAME_MEMBER(Game_NilScriptAddedGlobals); extern "C" void k3_004D32A0(x32::Cpu& c) { k3a_004D32A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004AF930 = GAME_STDCALL(SoldierClass_ClearLuaGlobal); extern "C" void k3_004AF930(x32::Cpu& c) { k3a_004AF930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B1890 = GAME_STDCALL(WreckClass_ClearLuaGlobal); extern "C" void k3_004B1890(x32::Cpu& c) { k3a_004B1890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C32E0 = GAME_CDECL(TMPL_RefPtrRange_Fill); extern "C" void k3_004C32E0(x32::Cpu& c) { k3a_004C32E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C35C0 = GAME_CDECL(TMPL_RefPtrRange_CopyBackward); extern "C" void k3_004C35C0(x32::Cpu& c) { k3a_004C35C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CC5A0 = GAME_CDECL(function_4CC5A0); extern "C" void k3_004CC5A0(x32::Cpu& c) { k3a_004CC5A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
