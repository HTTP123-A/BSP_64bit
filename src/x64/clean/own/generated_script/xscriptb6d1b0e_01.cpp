// xscriptb6d1b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscriptb6d1b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptb6d1b0e {
namespace {
// B6D1B0
void LuaScriptCache_BuildCompressed(LuaScriptCache* self, s32 extra) {
    Object_3 local2{};
    local2.field_8 = extra;
    Object_4 local3{};
    local3.field_4 = 0;
    local3.field_8 = 0;
    local3.field_C = 0;
    for (u32 i = 0u; i < exe::NativeStringVector_Size(self); ++i) {
        checked::checkIndexShift<3>(self, i);
        const s32 value = i * 8;
        exe::NativeStringVector_Append(&local3.field_4, self->field_4 + value);
        checked::checkIndexShift<3>(self, i);
        exe::VfsManager_AppendLuaScriptOverrides(g_109CEEC, self->field_4 + value, &local3.field_4);
    }
    Object_2 local{};
    local.field_4 = 0;
    if (local3.field_8 > 0) {
        s32 value2{};
        do {
            auto* result = callVirtual<Object_5*>(g_109CEEC.get(), 1, {local3.field_4 + local.field_4 * 8, 2});
            const s32 result2 = callVirtual<s32>(result, 12);
            const s32 new_ = exe::operator_new(result2);
            callVirtual(result, 9, {new_, result2, &local3});
            letGo(result);
            local2.field_0 = result2;
            float x = float(local2.field_0);
            if (result2 < 0) x += 4.2949673e+09f;
            local2.field_0 = part<u16>(local.field_0, 0) | 0xC00u;
            local2.field_0 = s32(s64(x * -0.001f));
            const s32 value3 = result2 - local2.field_0 + 12;
            local.field_0 = value3;
            const s32 new_2 = exe::operator_new(value3);
            exe::function_BC9610(new_2, &local, new_, result2);
            exe::free(new_);
            const s32 new_3 = exe::operator_new(local.field_0);
            std::memcpy(pointer<void>(new_3), pointer<void>(new_2), u32(local.field_0));
            exe::free(new_2);
            local3.field_10 = new_3;
            local3.field_14 = local.field_0;
            local3.field_18 = value3;
            exe::function_B6CEF0(local2.field_8, &local3.field_10);
            value2 = local.field_4 + 1;
            local.field_4 = value2;
        } while (value2 < local3.field_8);
    }
    exe::NativeStringVector_Resize(&local3.field_4, 0);
    exe::free(local3.field_4);
}

// B8A040
s32 TrackItem_GetTypeDescriptor() {
    return g_1090268;
}

// B922C0
s32 CompactTrackItem_GetTypeDescriptor() {
    return g_109042C;
}

// BD20A0
void String_SplitNonemptyOnByte(String* self, s32 extra, s32* to) {
    s32 length2 = self->length;
    const s32 value = u8(extra);
    u32 value2 = 0u;
    String string{};
    while (value2 < u32(length2)) {
        auto* characters = self->characters.get();
        while (characters[s32(value2)] == u8(value)) {
            ++value2;
            if (value2 >= u32(length2)) break;
        }
        if (value2 < u32(length2)) {
            auto* characters2 = self->characters.get();
            u32 value3 = value2;
            while (characters2[s32(value3)] != u8(value)) {
                ++value3;
                if (value3 >= u32(length2)) break;
            }
            if (value2 < u32(length2)) {
                exe::NativeStringVector_Append(to, exe::NativeString_Substring(self, &string, value2, value3 - value2));
                string.destroy();
                value2 = value3;
            }
        }
        length2 = self->length;
    }
}

// BD4270
void LuaStateOwner_Destruct(LuaStateOwner* self) {
    self->ownsState = kTable_LuaStateOwner;
    self->field_528.destroy();
    const s32 value_514 = self->field_514;
    if (value_514 != 0) exe::free_BF65AC(value_514);
    self->field_514 = 0;
    self->field_518 = 0;
    self->field_51C = 0;
    self->field_500.destroy();
    exe::LuaStateOwner_Close(advance(self, 56));
    self->field_24.destroy();
    self->places.destroy();
    exe::SingletonLifetimeClient_Destruct(self);
}

// ---- functions whose arguments come in registers

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaScriptCache_BuildCompressed), "auto_script", "LuaScriptCache_BuildCompressed", GAME_REGISTERS(LuaScriptCache_BuildCompressed)},
    {EXE_ROW(fn::scene::typeTrack), "auto_script", "TrackItem_GetTypeDescriptor", GAME_STDCALL(TrackItem_GetTypeDescriptor)},
    {EXE_ROW(fn::scene::typePackedTrack), "auto_script", "CompactTrackItem_GetTypeDescriptor", GAME_STDCALL(CompactTrackItem_GetTypeDescriptor)},
    {EXE_ROW(fn::other::BSP_String_SplitNonemptyOnByte), "auto_script", "String_SplitNonemptyOnByte", GAME_REGISTERS(String_SplitNonemptyOnByte)},
    {EXE_ROW(fn::mission::storageBaseEnd), "auto_script", "LuaStateOwner_Destruct", GAME_MEMBER(LuaStateOwner_Destruct)},
};
extern "C" const x32::Fn k3a_00BD20A0 = GAME_REGISTERS(String_SplitNonemptyOnByte); extern "C" void k3_00BD20A0(x32::Cpu& c) { k3a_00BD20A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
