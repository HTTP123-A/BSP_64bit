// xscripta70000e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta70000e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscripta70000e {
namespace {
// AC3910
// to polish: 7 places without a name
void FontRegistry_LoadLuaDescriptors(FontRegistry* self, s32 arg1, s32 arg2, s32 arg3) {
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, arg2, 0);
    LuaObject luaObject3{};
    LuaObject luaObject6{};
    exe::LuaObject_Destruct(&luaObject6, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &luaObject6), &luaObject3, kText_Fonts));
    LuaObject luaObject4{};
    exe::LuaObject_Construct(&luaObject4);
    LuaObject luaObject{};
    exe::LuaObject_Construct(&luaObject);
    exe::LuaObject_IterateFirst(&luaObject3, &luaObject4, &luaObject);
    LuaReference* isUnbound = pointer<LuaReference>(exe::LuaObject_IsUnbound(&luaObject));
    float local{};
    String string{};
    String string2{};
    struct { String part; u8 rest[4]; } string3_{};
    String& string3 = string3_.part;
    LuaObject luaObject2{};
    Object_5 local2{};
    LuaObject luaObject5{};
    LuaObject luaObject7{};
    LuaObject luaObject8{};
    LuaObject luaObject9{};
    LuaObject luaObject10{};
    LuaObject luaObject11{};
    if (u8(addressOf(isUnbound)) == 0) {
        at<s32>(&string3, 8) = addressOf(&self->field_4);
        u32 value = 0u;
        do {
            local = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&luaObject, &luaObject2, kText_scale_ratio), 1.0f);
            exe::LuaObject_Destruct(&luaObject2, 0);
            luaObject.owned = bitsOf(exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&luaObject, &luaObject2, kText_alphatexturescale), 1.0f));
            exe::LuaObject_Destruct(&luaObject2, 0);
            const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(&luaObject, &luaObject2, kText_uppercase_only), 0);
            luaObject.accuracy50percentRange = booleanOrDefault;
            exe::LuaObject_Destruct(&luaObject2, booleanOrDefault);
            const s32 allocate2 = addressOf(allocate(172u));
            luaObject5.owned = allocate2;
            s32 provisional{};
            if (allocate2 == 0) {
                provisional = 0;
            }
            else {
                const s32 string4 = exe::LuaObject_GetString(&luaObject4);
                string.construct(pointer<char>(string4));
                value = u8(value | 1);
                provisional = exe::FontDescriptor_Construct_Provisional(allocate2, &string, local, luaObject.owned, at<s32>(&luaObject, 24));
            }
            local = floatOf(provisional);
            if (value & 1) {
                auto* characters = string.characters.get();
                value &= 0xFEu;
                if (characters) {
                    char* p = pointer<char>(string.length + 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
                }
            }
            Object_8* object = pointer<Object_8>(at<s32>(pointer<u8>(at<s32>(&string3, 8)), 4));
            auto* result = exe::function_AC3490(object, object->field_4, &local);
            exe::function_AC37F0(at<s32>(&string3, 8), 1);
            object->field_4.address = addressOf(result);
            (*result->field_4.get()).address = addressOf(result);
            exe::LuaObject_GetByName(&luaObject, &luaObject5, kText_datafiles);
            const s32 string5 = exe::LuaObject_GetString(exe::LuaObject_GetByName(exe::LuaObject_GetByIndex(&luaObject5, &luaObject11, 1), &luaObject2, kText_Data));
            string3.construct(pointer<char>(string5));
            auto* characters2 = string3.characters.get();
            exe::LuaObject_Destruct(&luaObject11, exe::LuaObject_Destruct(&luaObject2, characters2));
            const s32 string6 = exe::LuaObject_GetString(exe::LuaObject_GetByName(exe::LuaObject_GetByIndex(&luaObject5, &luaObject7, 1), &luaObject9, kText_GFX));
            string2.construct(pointer<char>(string6));
            auto* characters3 = string2.characters.get();
            exe::LuaObject_Destruct(&luaObject7, exe::LuaObject_Destruct(&luaObject9, characters3));
            exe::Font_LoadGlyphDataAndTextures(provisional, arg1, &string3, &string2, exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(exe::LuaObject_GetByIndex(&luaObject5, &luaObject10, 1), &luaObject8, kText_AlphaTexture), 0, &local2, kText_white_tga), arg3);
            auto* sizedStoragePool_4 = local2.sizedStoragePool_4.get();
            if (sizedStoragePool_4) {
                char* p2 = pointer<char>(local2.field_0 + 1);
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
                sizedStoragePool_4 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool_4, p2, 1);
            }
            exe::LuaObject_Destruct(&luaObject10, exe::LuaObject_Destruct(&luaObject8, sizedStoragePool_4));
            auto* characters4 = string2.characters.get();
            if (characters4) {
                char* p3 = pointer<char>(string2.length + 1);
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(p3);
                characters4 = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, p3, 1);
            }
            string3.destroy();
            exe::LuaObject_Destruct(&luaObject5, characters4);
            exe::LuaObject_IterateNext(&luaObject3, &luaObject4, &luaObject);
            isUnbound = pointer<LuaReference>(exe::LuaObject_IsUnbound(&luaObject));
        } while (u8(addressOf(isUnbound)) == 0);
    }
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject, isUnbound)));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// AC53B0
void function_AC53B0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_AC4BD0(0, arg1, arg2, arg3, arg3, 0, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_FontRegistry_LoadLuaDescriptors), "auto_script", "FontRegistry_LoadLuaDescriptors", GAME_MEMBER(FontRegistry_LoadLuaDescriptors)},
    {EXE_ROW(fn::script::function_AC53B0), "auto_script", "function_AC53B0", GAME_CDECL(function_AC53B0)},
};
extern "C" const x32::Fn k3a_00AC3910 = GAME_MEMBER(FontRegistry_LoadLuaDescriptors); extern "C" void k3_00AC3910(x32::Cpu& c) { k3a_00AC3910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
