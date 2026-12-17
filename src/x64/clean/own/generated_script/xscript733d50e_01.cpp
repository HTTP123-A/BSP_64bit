// xscript733d50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript733d50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript733d50e {
namespace {
// 733D50
void LuaArgsHolder_Destroy(LuaArgsHolder* self) {
    auto* luaVariantVector_0 = self->luaVariantVector_0.get();
    if (luaVariantVector_0) {
        exe::LuaVariantVector_Resize(luaVariantVector_0, 0);
        exe::free(luaVariantVector_0->data);
        exe::free_BF65AC(luaVariantVector_0);
        self->luaVariantVector_0.address = 0;
    }
}

// 73BF80
// to polish: 17 places without a name
void ShaderCache_PreloadFromScript(ShaderCache* self) {
    exe::ShaderBinaryCache_CreatePublished();
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    struct { String part; u8 rest[80]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_shaderfx_shaderpreload_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 68), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 68)), advance(&string, 28), kText_FileNames));
    exe::LuaObject_Construct(advance(&string, 48));
    exe::function_4254B0(exe::LuaObject_Construct(advance(&string, 8)), kText_SHADER_LOADING_BEGIN);
    exe::LuaObject_IterateFirst(advance(&string, 28), advance(&string, 48), advance(&string, 8));
    s32 isUnbound = exe::LuaObject_IsUnbound(advance(&string, 8));
    auto* appPointerVector = &self->field_8;
    while (u8(isUnbound) == 0) {
        const s32 string2 = exe::LuaObject_GetString(advance(&string, 8));
        string.construct(pointer<char>(string2));
        const s32 result = callVirtual<s32>(g_F8D394.get(), 18, {&string});
        const s32 value_8 = appPointerVector->field_8;
        if (appPointerVector->field_4 == value_8) {
            s32 value = value_8 * 2;
            if (value <= 1) value = 1;
            exe::AppPointerVector_Reserve(appPointerVector, value);
        }
        s32* p = pointer<s32>(appPointerVector->field_0 + appPointerVector->field_4 * 4);
        if (p) *p = result;
        auto* characters = string.characters.get();
        ++appPointerVector->field_4;
        if (characters) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        }
        exe::LuaObject_IterateNext(advance(&string, 28), advance(&string, 48), advance(&string, 8));
        isUnbound = exe::LuaObject_IsUnbound(advance(&string, 8));
    }
    exe::function_4254B0(isUnbound, kText_SHADER_LOADING_END);
    exe::LuaObject_Destruct(advance(&string, 28), exe::LuaObject_Destruct(advance(&string, 48), exe::LuaObject_Destruct(advance(&string, 8), exe::ShaderBinaryCache_ReleasePublished())));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::endArguments), "auto_script", "LuaArgsHolder_Destroy", GAME_MEMBER(LuaArgsHolder_Destroy)},
    {EXE_ROW(fn::render::BSP_ShaderCache_PreloadFromScript), "auto_script", "ShaderCache_PreloadFromScript", GAME_MEMBER(ShaderCache_PreloadFromScript)},
};
extern "C" const x32::Fn k3a_0073BF80 = GAME_MEMBER(ShaderCache_PreloadFromScript); extern "C" void k3_0073BF80(x32::Cpu& c) { k3a_0073BF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00733D50 = GAME_MEMBER(LuaArgsHolder_Destroy); extern "C" void k3_00733D50(x32::Cpu& c) { k3a_00733D50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
