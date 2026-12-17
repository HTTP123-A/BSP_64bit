// xnetwork451e50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork451e50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork451e50e {
namespace {
// 451E50
void SessionMessage_StartDialog_Apply(SessionMessage* self, Object_2* object) {
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, g_E188A8->field_1A08->field_4->field_4);
    s32 value_28 = object->field_28;
    const s32 value_24 = object->field_24;
    if (value_28 == 0) value_28 = game::exe::var::data::noText;
    exe::LuaStateOwner_DoBuffer(&luaStateOwner, value_28, value_24);
    LuaObject luaObject3{};
    LuaObject luaObject4{};
    auto* byName = exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &luaObject3), &luaObject4, kText_Dialogues);
    auto* string2 = &object->field_18;
    LuaObject luaObject2{};
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_GetByNativeString(byName, &luaObject2, string2)));
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_CopyConstruct(&luaObject, &luaObject2);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    string.assign(*string2);
    exe::LuaObject_Destruct(&luaObject2, exe::PanelOwner_StartDialogFromLua_placed(self, string.length, string.characters, &luaObject));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 464500
bool SessionMessage46_IsKindOf(s32 type) {
    return type == 70;
}

// 464590
s32 SessionMessage49_IsKindOf(s32 type) {
    if (type != 73 && type != 70) return 0;
    return 1;
}

// 4645B0
void SessionBoolMessage_Write(SessionMessage148* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
}

// 4645D0
void SessionBoolMessage_Read(SessionMessage148* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    exe::BitCursor_ReadBoolean(arg1 + 4, &self->field_1C);
}

// 464710
SessionMessage7B* SessionMessage7B_Construct(SessionMessage7B* self, float x1) {
    exe::SessionMessage_ConstructBase(self, 123);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_0 = kTable_MovieAction;
    self->field_20 = x1;
    return self;
}

// 4647B0
s32 SessionMessage7B_IsKindOf(s32 type) {
    if (type != 123 && type != 73 && type != 70) return 0;
    return 1;
}

// 4B44F0
bool XenonSystemManager_IsSignedIntoLive(XenonSystemManager* self) {
    if (exe::XenonSystemManager_HasSelectedUser(self) && exe::XenonSystemManager_GetSelectedSignInState(self) == 2) return true;
    return false;
}

// 4B4E60
s32 function_4B4E60(Object_13* self, s32 index) {
    const s32 value_4 = self->field_4;
    return index * 1076 + self->field_4;
}

// 4B5C00
SessionMessage83* SessionMessage83_ConstructValue(SessionMessage83* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 83);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_20 = arg1;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage83;
    return self;
}

// 4B5C50
s32 SessionMessage83_MatchesType(s32 arg1) {
    if (arg1 != 83 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 4B5C70
void SessionMessage83_Write(SessionMessage83* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 5);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessage_StartDialog_Apply), "auto_network", "SessionMessage_StartDialog_Apply", GAME_MEMBER(SessionMessage_StartDialog_Apply)},
    {EXE_ROW(fn::network::SessionMessage46_IsKindOf), "auto_network", "SessionMessage46_IsKindOf", GAME_STDCALL(SessionMessage46_IsKindOf)},
    {EXE_ROW(fn::network::SessionMessage49_IsKindOf), "auto_network", "SessionMessage49_IsKindOf", GAME_STDCALL(SessionMessage49_IsKindOf)},
    {EXE_ROW(fn::network::SessionBoolMessage_Write), "auto_network", "SessionBoolMessage_Write", GAME_MEMBER(SessionBoolMessage_Write)},
    {EXE_ROW(fn::network::SessionBoolMessage_Read), "auto_network", "SessionBoolMessage_Read", GAME_MEMBER(SessionBoolMessage_Read)},
    {EXE_ROW(fn::network::BSP_SessionMessage7B_Construct), "auto_network", "SessionMessage7B_Construct", GAME_MEMBER(SessionMessage7B_Construct)},
    {EXE_ROW(fn::network::SessionMessage7B_IsKindOf), "auto_network", "SessionMessage7B_IsKindOf", GAME_STDCALL(SessionMessage7B_IsKindOf)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_IsSignedIntoLive), "auto_network", "XenonSystemManager_IsSignedIntoLive", GAME_MEMBER(XenonSystemManager_IsSignedIntoLive)},
    {EXE_ROW(fn::network::fn_4B4E60), "auto_network", "function_4B4E60", GAME_MEMBER(function_4B4E60)},
    {EXE_ROW(fn::network::SessionMessage83_ConstructValue), "auto_network", "SessionMessage83_ConstructValue", GAME_MEMBER(SessionMessage83_ConstructValue)},
    {EXE_ROW(fn::network::SessionMessage83_MatchesType), "auto_network", "SessionMessage83_MatchesType", GAME_STDCALL(SessionMessage83_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage83_Write), "auto_network", "SessionMessage83_Write", GAME_MEMBER(SessionMessage83_Write)},
};
extern "C" const x32::Fn k3a_00451E50 = GAME_MEMBER(SessionMessage_StartDialog_Apply); extern "C" void k3_00451E50(x32::Cpu& c) { k3a_00451E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00464710 = GAME_MEMBER(SessionMessage7B_Construct); extern "C" void k3_00464710(x32::Cpu& c) { k3a_00464710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B44F0 = GAME_MEMBER(XenonSystemManager_IsSignedIntoLive); extern "C" void k3_004B44F0(x32::Cpu& c) { k3a_004B44F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B4E60 = GAME_MEMBER(function_4B4E60); extern "C" void k3_004B4E60(x32::Cpu& c) { k3a_004B4E60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
