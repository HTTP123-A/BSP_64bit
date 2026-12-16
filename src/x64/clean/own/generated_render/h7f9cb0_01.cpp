// by hand: fix_scene, 15.12.2026; the judge: weak
#include "h7f9cb0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7f9cb0 {
namespace {
// 7F9CB0
// the name in the Lua table NoseArt.<part>.Texture, with its folder; empty when the table has none
String* NoseArt_GetTexturePath(String* result, s32 part) {
    LuaObject texture{};
    {
        OwnedString ending, start, joined, path;
        ending.construct(pointer<char>(kText_Texture));
        start.construct(pointer<char>(kText_NoseArt));
        const String* full = exe::NativeString_Concat(exe::NativeString_ConcatInt(&start, &joined, part), &path, &ending);
        LuaObject globals{};
        u8 failed = 0;
        exe::LuaObject_ResolveDotPath(exe::LuaStateOwner_GetGlobals(g_E188A8 + 0x1A0C, &globals), &texture, full, &failed);
        exe::LuaObject_Destruct(&globals);
    }
    if (exe::LuaObject_IsString(&texture)) {
        OwnedString name, folder;
        exe::NativeString_Assign(&name, exe::LuaObject_GetString(&texture));
        exe::NativeString_Concat(exe::NativeString_Assign(&folder, kText_models_Textures_noseart), result, &name);
    }
    else {
        exe::NativeString_Assign(result, s32(game::exe::var::strings::empty));                       // ""
    }
    exe::LuaObject_Destruct(&texture);
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_NoseArt_GetTexturePath), "auto_render", "NoseArt_GetTexturePath", GAME_REGISTERS(NoseArt_GetTexturePath)},
};
extern "C" const x32::Fn k3a_007F9CB0 = GAME_REGISTERS(NoseArt_GetTexturePath); extern "C" void k3_007F9CB0(x32::Cpu& c) { k3a_007F9CB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
