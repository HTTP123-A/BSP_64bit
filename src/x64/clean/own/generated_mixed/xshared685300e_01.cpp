// xshared685300e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared685300e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared685300e {
namespace {
// 685300
// to polish: 63 places without a name
void LogoSequence_LoadTable(LogoSequence* self) {
    struct { String part; u8 rest[132]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 44) = addressOf(self);
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 4);
    string.construct(pointer<char>(kText_Scripts_datatables_Logos_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 120), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 120)), advance(&string, 72), kText_Szplessek));
    at<s32>(&string, 8) = 1;
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 72), advance(&string, 52), 1));
    s32 value = !isNil;
    exe::LuaObject_Destruct(advance(&string, 52), isNil);
    char local[20]{};
    if (u8(value) != 0) {
        do {
            exe::LuaObject_GetByIndex(advance(&string, 72), advance(&string, 92), at<s32>(&string, 8));
            const s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 92), advance(&string, 52), kText_fmv));
            string.construct(pointer<char>(string2));
            auto* characters = string.characters.get();
            exe::LuaObject_Destruct(advance(&string, 52), characters);
            const s32 userGeographyRegion = exe::Win32_GetUserGeographyRegion();
            advance(&string, 12)->construct(pointer<char>(userGeographyRegion));
            const s32 value2 = at<s32>(&string, 16);
            at<s32>(&string, 36) = 0;
            at<s32>(&string, 40) = 0;
            exe::NativeString_Resize(advance(&string, 36), 8, 1);
            const s32 value3 = at<s32>(&string, 40);
            const s32 value4 = at<s32>(&string, 36);
            if (value3 != 0) std::memcpy(pointer<void>(value3), pointer<void>(kText_region), u32(value4 + 1));
            exe::String_ReplaceSubstrings(&string, advance(&string, 36), advance(&string, 12), 0x7fffffff);
            if (value3 != 0) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, value3, value4 + 1, 1);
            }
            if (value2 != 0) {
                const s32 value5 = at<s32>(&string, 12) + 1;
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value2, value5, 1);
            }
            at<s32>(&string, 28) = 0;
            at<s32>(&string, 32) = 0;
            exe::NativeString_Resize(advance(&string, 28), 2, 1);
            const s32 value6 = at<s32>(&string, 32);
            const s32 value7 = at<s32>(&string, 28);
            if (value6 != 0) std::memcpy(pointer<void>(value6), pointer<void>(kText_PC), u32(value7 + 1));
            at<s32>(&string, 20) = 0;
            at<s32>(&string, 24) = 0;
            exe::NativeString_Resize(advance(&string, 20), 10, 1);
            const s32 value8 = at<s32>(&string, 24);
            const u32 value9 = at<s32>(&string, 20);
            if (value8 != 0) std::memcpy(pointer<void>(value8), pointer<void>(kText_platform), value9 + 1);
            exe::String_ReplaceSubstrings(&string, advance(&string, 20), advance(&string, 28), 0x7fffffff);
            if (value8 != 0) {
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, value8, value9 + 1, 1);
            }
            if (value6 != 0) {
                auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, value6, value7 + 1, 1);
            }
            LogoSequence* logoSequence = pointer<LogoSequence>(at<s32>(&string, 44));
            exe::STL_CheckedNativeStringVector_Append(&logoSequence->field_40, &string);
            at<float>(&string, 48) = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 92), local, kText_delay));
            const s32 value_4 = logoSequence->field_50.field_4;
            auto* object = &logoSequence->field_50;
            const u32 value10 = value_4 != 0 ? u32(s32(object->luaObject_8.address) - value_4 >> 2) : 0u;
            char* insertOne{};
            if (value_4 != 0 && value10 < u32(object->field_C - value_4 >> 2)) {
                auto* luaObject_8 = object->luaObject_8.get();
                at<float>(luaObject_8, 0) = at<float>(&string, 48);
                insertOne = luaObject_8 + 4;
                object->luaObject_8.address = addressOf(insertOne);
            }
            else {
                auto* luaObject_82 = object->luaObject_8.get();
                checked::checkIteratorRange(value_4, addressOf(luaObject_82));
                insertOne = exe::STL_CheckedFloatVector_InsertOne(object, advance(&string, 112), object, luaObject_82, advance(&string, 48));
            }
            auto* destruct = exe::LuaObject_Destruct(local, insertOne);
            string.destroy();
            exe::LuaObject_Destruct(advance(&string, 92), destruct);
            const s32 value11 = at<s32>(&string, 8) + 1;
            at<s32>(&string, 8) = value11;
            const bool isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 72), advance(&string, 52), value11));
            value = (value9 & 0xFFFFFF00u) | !isNil2;
            exe::LuaObject_Destruct(advance(&string, 52), isNil2);
        } while (u8(value) != 0);
        self = pointer<LogoSequence>(at<s32>(&string, 44));
    }
    self->field_60 = 0;
    exe::Game_OnInitOnce(g_E188A8, value, 1);
    exe::LuaObject_Destruct(advance(&string, 72), exe::LogoSequence_AdvanceOrFinish(self));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 693550
s32 ObserverEndpoint_InvokeCallbackSlot04(ObserverEndpoint* self, Object_7* object) {
    return callVirtual<s32>(object, 1, {self});
}

// 693560
s32 ObserverEndpoint_InvokeCallbackSlot08(ObserverEndpoint* self, Object_8* object) {
    return callVirtual<s32>(object, 2, {self});
}

// 694EA0
ObserverLockOwner* CG_scalar_deleting_dtor_694EA0(ObserverLockOwner* self, u32 arg1) {
    self->field_0 = kTable_ObserverLockOwner;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_E198E0 = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 695ED0
ObserverDispatchOwner* ObserverDispatchOwner_Construct(ObserverDispatchOwner* self) {
    self->field_0 = kText_i;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    return self;
}

// 695F40
ObserverLockOwner* CG_scalar_deleting_dtor_695F40(ObserverLockOwner* self, u32 arg1) {
    const s32 value_8 = self->field_8;
    if (value_8 != 0) exe::free(value_8);
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    g_E198DC = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 696350
void Observer_NotifySlot0C(Observer* self, s32 slot, s32 arg) {
    exe::ObserverDispatch_Slot0C(self, slot, arg);
}

// 696590
void function_696590(GuiElement* self, s32 extra) {
    exe::GuiElement_ApplyHighlightPulse(self, extra, 0, 0, 1.0f);
}

// 69BA20
void SingletonBase_Destruct(SingletonBase* self) {
    g_E198E8 = 0;
    self->vtable = kText_A;
}

// 6AC220
s32 function_6AC220(Object_15* self) {
    return self->field_1F8;
}

// 6AD080
// to polish: 2 places without a name
s32 ObjectHandle_Resolve(ObjectHandle* self) {
    if (!self) return 0;
    const s32 value = u16(addressOf(self));
    if (value >= g_F89A10) return at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12);
}

// 6AD0C0
s32 ObjectHandle_FromObject(ObjectHandle* self) {
    if (!self) return 0;
    return self->field_174;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::LogoSequence_LoadTable), "auto_mixed", "LogoSequence_LoadTable", GAME_MEMBER(LogoSequence_LoadTable)},
    {EXE_ROW(fn::other::BSP_ObserverEndpoint_InvokeCallbackSlot04), "auto_mixed", "ObserverEndpoint_InvokeCallbackSlot04", GAME_REGISTERS(ObserverEndpoint_InvokeCallbackSlot04)},
    {EXE_ROW(fn::other::BSP_ObserverEndpoint_InvokeCallbackSlot08), "auto_mixed", "ObserverEndpoint_InvokeCallbackSlot08", GAME_REGISTERS(ObserverEndpoint_InvokeCallbackSlot08)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_694EA0), "auto_mixed", "CG_scalar_deleting_dtor_694EA0", GAME_MEMBER(CG_scalar_deleting_dtor_694EA0)},
    {EXE_ROW(fn::mixed::ObserverDispatchOwner_Construct), "auto_mixed", "ObserverDispatchOwner_Construct", GAME_MEMBER(ObserverDispatchOwner_Construct)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_695F40), "auto_mixed", "CG_scalar_deleting_dtor_695F40", GAME_MEMBER(CG_scalar_deleting_dtor_695F40)},
    {EXE_ROW(fn::entity::runsOut), "auto_mixed", "Observer_NotifySlot0C", GAME_REGISTERS(Observer_NotifySlot0C)},
    {EXE_ROW(fn::shared::fn_696590), "auto_mixed", "function_696590", GAME_REGISTERS(function_696590)},
    {EXE_ROW(fn::mixed::SingletonBase_Destruct), "auto_mixed", "SingletonBase_Destruct", GAME_MEMBER(SingletonBase_Destruct)},
    {EXE_ROW(fn::ai::buildingPadOccupant), "auto_mixed", "function_6AC220", GAME_MEMBER(function_6AC220)},
    {EXE_ROW(fn::other::BSP_ObjectHandle_Resolve), "auto_mixed", "ObjectHandle_Resolve", GAME_MEMBER(ObjectHandle_Resolve)},
    {EXE_ROW(fn::other::BSP_ObjectHandle_FromObject), "auto_mixed", "ObjectHandle_FromObject", GAME_MEMBER(ObjectHandle_FromObject)},
};
// k3_00696350 moved to shared/observers.cpp (17/12 lane B: laneE7 d1ab0ac94 made that row the winner; k3verify B10.62)
extern "C" const x32::Fn k3a_006AC220 = GAME_MEMBER(function_6AC220); extern "C" void k3_006AC220(x32::Cpu& c) { k3a_006AC220(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
