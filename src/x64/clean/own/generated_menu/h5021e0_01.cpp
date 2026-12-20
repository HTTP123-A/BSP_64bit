// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h5021e0_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5021e0 {
namespace {
// 5021E0
void TacticalLibraryScreen_LoadDownloadableClasses(TacticalLibraryScreen* self) {
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[20]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(advance(g_E188A8.get(), 6668), &luaObject), &luaObject2, kText_VehicleClass);
    exe::LuaObject_Destruct(&luaObject);
    u32 value = 0u;
    s32 value2 = 0;
    String string{};
    String string2{};
    String string3{};
    for (;;) {
        auto* sizedStoragePool_3F8 = self->sizedStoragePool_3F8.get();
        if (!sizedStoragePool_3F8) break;
        const u32 value3 = (self->field_3FC - s32(addressOf(sizedStoragePool_3F8))) / 108;
        if (value >= value3) break;
        string3.length = 0;
        string3.characters.address = 0;
        checked::checkIndex<108>(advance(self, 1012), value);
        exe::VehicleClassLua_GetUnlockDlcMinimum(at<s32>(self->sizedStoragePool_3F8, value2 + 72), &string3);
        string.construct(pointer<char>(game::exe::var::strings::empty));
        auto* characters = string.characters.get();
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, 11, 1);
        auto* characters2 = string2.characters.get();
        const s32 length2 = string2.length;
        if (characters2) std::memcpy(characters2, pointer<void>(kText_DL_Content), u32(length2 + 1));
        exe::String_ReplaceSubstrings(&string3, &string2, &string, 0x7fffffff);
        if (characters2) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters2, length2 + 1, 1);
        if (characters) {
            const s32 value4 = string.length + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value4, 1);
        }
        auto* characters3 = string3.characters.get();
        auto* p = characters3 ? characters3 : pointer<char>(game::exe::var::data::emptyText);
        const u64 value5 = shiftLeft(1ull, u8(exe::function_BF8417(p) - 1));
        auto* object_4 = g_E188A8.get();
        const s32 value6 = object_4->field_2064 & u32(value5 >> 32);
        const bool yes = (object_4->field_2060 & u32(value5)) == u32(value5) && value6 == s32(u32(value5 >> 32));
        checked::checkIndex<108>(advance(self, 1012), value);
        auto* sizedStoragePool_3F84 = self->sizedStoragePool_3F8.get();
        sizedStoragePool_3F84->items_46[value2] = yes;
        if (characters3) {
            const s32 value7 = string3.length + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_3F84), characters3, value7, 1);
        }
        ++value;
        value2 += 108;
    }
    exe::LuaObject_Destruct(&luaObject2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_LoadDownloadableClasse), "auto_menu", "TacticalLibraryScreen_LoadDownloadableClasses", GAME_MEMBER(TacticalLibraryScreen_LoadDownloadableClasses)},
};
extern "C" const x32::Fn k3a_005021E0 = GAME_MEMBER(TacticalLibraryScreen_LoadDownloadableClasses); extern "C" void k3_005021E0(x32::Cpu& c) { k3a_005021E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
