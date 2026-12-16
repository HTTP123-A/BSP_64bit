// xscript88b6d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript88b6d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript88b6d0e {
namespace {
// 88B6D0
SessionMessage* named_message_e2_construct(SessionMessage* self, String* string, s32 arg2, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 226);
    self->field_4 = 1;
    auto* string2 = &self->name;
    self->vtable = kTable_SessionMessage;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->entries = arg2;
    self->field_24 = arg3;
    return self;
}

// 88B7B0
SessionMessage* named_message_e7_construct(SessionMessage* self, String* string) {
    exe::SessionMessage_ConstructBase(self, 231);
    self->field_4 = 1;
    auto* string2 = &self->name;
    self->vtable = kText_Wv;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

// 88B840
bool LuaObject_IsVector3Table(LuaObject* self) {
    if (!exe::LuaObject_IsTable(self)) return false;
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    struct { LuaObject part; u8 rest[20]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_IterateFirst(self, &luaObject, &luaObject2);
    s32 isUnbound = exe::LuaObject_IsUnbound(&luaObject);
    if (u8(isUnbound) != 0) {
        exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
        return false;
    }
    s32 value = 0;
    String string{};
    for (;;) {
        isUnbound = exe::LuaObject_IsString(&luaObject);
        if (u8(isUnbound) == 0) {
            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
            return false;
        }
        isUnbound = exe::LuaObject_IsNumber(&luaObject2);
        if (u8(isUnbound) == 0) {
            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
            return false;
        }
        exe::NativeString_Assign(&string, exe::LuaObject_GetString(&luaObject));
        auto* characters = string.characters.get();
        if ((!characters || exe::stricmp(characters, s32(game::exe::var::rdata::rdata_CEB488)) != 0) && !exe::NativeString_EqualsCStringInsensitive(&string, s32(game::exe::var::rdata::rdata_D045F8))) {
            isUnbound = exe::NativeString_EqualsCStringInsensitive(&string, s32(game::exe::var::rdata::rdata_CFD718));
            if (u8(isUnbound) == 0) {
                if (!characters) {
                    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
                    return false;
                }
                const s32 value2 = string.length + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                isUnbound = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
                exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
                return false;
            }
        }
        ++value;
        if (characters) {
            const s32 value3 = string.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value3, 1);
        }
        exe::LuaObject_IterateNext(self, &luaObject, &luaObject2);
        isUnbound = exe::LuaObject_IsUnbound(&luaObject);
        if (u8(isUnbound) != 0) {
            if (value != 3) {
                exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
                return false;
            }
            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
            return true;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::named_message_e2_construct), "auto_script", "named_message_e2_construct", GAME_MEMBER(named_message_e2_construct)},
    {EXE_ROW(fn::other::named_message_e7_construct_0088b7b0), "auto_script", "named_message_e7_construct", GAME_MEMBER(named_message_e7_construct)},
    {EXE_ROW(fn::luaObject::isVector3Table), "auto_script", "LuaObject_IsVector3Table", GAME_MEMBER(LuaObject_IsVector3Table)},
};
extern "C" const x32::Fn k3a_0088B7B0 = GAME_MEMBER(named_message_e7_construct); extern "C" void k3_0088B7B0(x32::Cpu& c) { k3a_0088B7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088B840 = GAME_MEMBER(LuaObject_IsVector3Table); extern "C" void k3_0088B840(x32::Cpu& c) { k3a_0088B840(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
