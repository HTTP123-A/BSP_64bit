// by hand: fix_scene, 15.12.2026; the judge: proven
#include "shader_descriptor_read_combiner_entry_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_shader_descriptor_read_combiner_entry {
namespace {
// B437F0
// {number, name}: the name goes to its place in the list
void ShaderDescriptor_ReadCombinerEntry(String* names, LuaObject* entry) {
    LuaObject key{}, value{};
    exe::LuaObject_Construct(&key);
    exe::LuaObject_Construct(&value);
    {
        OwnedString name;
        s32 number = 0;                                                   // the exe leaves it unset
        exe::LuaObject_IterateFirst(entry, &key, &value);
        for (s32 i = 0; !exe::LuaObject_IsUnbound(&value); ++i) {
            if (exe::LuaObject_IsInteger(&key)) {
                if (i == 0) number = exe::LuaReference_GetIntegerOrDefault(&value, 13);
                else if (i == 1) {
                    OwnedString read;
                    const String* text = exe::LuaObject_ConstructStringOrDefault(&value, &read, s32(game::exe::var::strings::empty) /* "" */);
                    if (text != &name) name.assign(*text);
                }
            }
            exe::LuaObject_IterateNext(entry, &key, &value);
        }
        constexpr s32 kCombiners = 14;                                    // memreview: ReadShaderTable's list at +48h; the number is the first word of the entry in the .mshd
        if (number >= 0 && number < kCombiners) names[number].assign(name);
        else x32::glog("shader description: there is no combiner %d (\"%s\")", number, name.text());
    }
    exe::LuaObject_Destruct(&value);
    exe::LuaObject_Destruct(&key);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderDescriptor_ReadCombinerEntry), "render_shader_descriptor_read_combiner_entry", "ShaderDescriptor_ReadCombinerEntry", GAME_STDCALL(ShaderDescriptor_ReadCombinerEntry)},
};
extern "C" const x32::Fn k3a_00B437F0 = GAME_STDCALL(ShaderDescriptor_ReadCombinerEntry); extern "C" void k3_00B437F0(x32::Cpu& c) { k3a_00B437F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
