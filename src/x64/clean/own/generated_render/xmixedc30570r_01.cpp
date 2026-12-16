// xmixedc30570r_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmixedc30570r_calls.h"

namespace game::xmixedc30570r {
namespace {
// C30570
// to polish: 29 places without a name
void TextureSource_PopulateAnimatedTextures(CausticsTextureSource* self, s32 arg1) {
    const s32 value_1C = self->field_1C;
    struct { String part; u8 rest[124]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    if (value_1C != 0) return;
    self->field_1C = 1;
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, exe::NativeString_Assign(&string, kText_shaderfx_animtextures_lua), 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 112), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 112)), advance(&string, 92), kText_AnimatedTexture));
    exe::LuaObject_GetByNativeString(advance(&string, 92), advance(&string, 72), arg1);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    self->shoreWaveTextureSource2 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 72), &luaObject, kText_FPS));
    exe::LuaObject_Destruct(&luaObject, 0);
    exe::LuaObject_GetByName(advance(&string, 72), advance(&string, 32), kText_Textures);
    exe::LuaObject_Construct(advance(&string, 52));
    exe::LuaObject_Construct(advance(&string, 12));
    exe::LuaObject_IterateFirst(advance(&string, 32), advance(&string, 52), advance(&string, 12));
    LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 12)));
    while (u8(addressOf(isUnbound)) == 0) {
        if (exe::LuaObject_IsInteger(advance(&string, 52))) {
            const s32 string2 = exe::LuaObject_GetString(advance(&string, 12));
            string.construct(pointer<char>(string2));
            const s32 result = callVirtual<s32>(g_F8D394.get(), 25, {&string, 0});
            string.destroy();
            CausticsTextureSource* causticsTextureSource = pointer<CausticsTextureSource>(at<s32>(&string, 8));
            const s32 value_18 = causticsTextureSource->field_18;
            auto* pointerArray = &causticsTextureSource->field_10;
            if (pointerArray->count == value_18) {
                s32 value = value_18 * 2;
                if (value <= 1) value = 1;
                exe::PointerArray_ReserveCurrentStorage(pointerArray, value);
            }
            s32* p = pointer<s32>(pointerArray->block + pointerArray->count * 4);
            if (p) *p = result;
            ++pointerArray->count;
            self = pointer<CausticsTextureSource>(at<s32>(&string, 8));
        }
        exe::LuaObject_IterateNext(advance(&string, 32), advance(&string, 52), advance(&string, 12));
        isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 12)));
    }
    self->shoreWaveTextureSource1 = 0;
    exe::LuaObject_Destruct(advance(&string, 92), exe::LuaObject_Destruct(advance(&string, 72), exe::LuaObject_Destruct(advance(&string, 32), exe::LuaObject_Destruct(advance(&string, 52), exe::LuaObject_Destruct(advance(&string, 12), isUnbound)))));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::TextureSource_PopulateAnimatedTextures), "auto_render", "TextureSource_PopulateAnimatedTextures", GAME_MEMBER(TextureSource_PopulateAnimatedTextures)},
};
const bool installed = install(rows);
}  // namespace
}
