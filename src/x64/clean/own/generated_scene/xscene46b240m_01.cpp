// xscene46b240m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene46b240m_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene46b240m {
namespace {
// 46B240
// to polish: 8 places without a name
void SceneClassMap_Destruct(SceneClassMap* self) {
    auto* object = &self->value;
    s32 value = 64;
    s32 value2{};
    Object_3* object2{};
    s32 value4{};
    u32 value3{};
    String* string{};
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            for (;;) {
                value4 = at<s32>(child_0, 8);
                string = pointer<String>(at<s32>(child_0, 12));
                if (value4 != 0) {
                    exe::free(value4);
                    at<s32>(child_0, 8) = 0;
                }
                child_0->destroy();
                call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_E18520});
                ++g_E18538;
                value3 = at<s32>(child_0, 16);
                object2 = g_E1853C.get()[s32(value3)].get();
                value2 = s32(addressOf(child_0) - addressOf(object2)) / 20;
                at<u16>(object2, object2->field_580 * 2 + 1280) = u16(value2);
                object2->field_580 = u16(object2->field_580 + 1);
                if (value3 < g_E18548) g_E18548 = value3;
                --g_E18538;
                call(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_E18520});
                if (!string) break;
                child_0 = string;
            }
        }
        object->field_0.address = 0;
        object = advance(object, 4);
        const s32 value5 = value - 1;
        if (value == 1) {
            self->field_4 = 0;
            return;
        }
        value = value5;
    }
}

// 490D52
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_490D52(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &returnAddress = memory<u32>(entry), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word48 = memory<u32>(entry - 0x48), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54);
    word4 = game::exe::fn::eh::fn_490D52;
    eax = memory<u32>(x32::g_fs);
    word8 = eax;
    memory<u32>(x32::g_fs) = (entry - 8);
    word50 = 0x12u;
    word54 = game::exe::var::text::vector_T_too_long;  // "vector<T> too long"
    ecx = entry - 0x4C;
    word34 = 0xFu;
    word38 = 0;
    part<u8>(word48, 0) = u8(0);
    enter(c, entry - 0x54, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::shared::fn_490D52 + 0x3B);  // CharacterString_AssignCounted
    eax = entry - 0x4C;
    word50 = eax;
    ecx = entry - 0x30;
    returnAddress = 0;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, game::exe::fn::shared::fn_490D52 + 0x50);  // NativeLegacyLogicError_Construct
    word50 = game::exe::var::rdata::rdata_D83F98;
    ecx = entry - 0x30;
    word54 = ecx;
    word30 = game::exe::var::rdata::rdata_D69260;
    enter(c, entry - 0x54, game::exe::fn::other::fn_BF6885, game::exe::fn::shared::fn_490D52 + 0x67);
    x32::trap(c, game::exe::fn::shared::fn_490D52 + 0x67); return;
}

// 494850
void function_494850(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    Object_8& local4 = argumentObject<Object_8>(2);
    Object_9& local5 = argumentObject<Object_9>(8);
    const s32 value_14 = local4.field_14;
    const s32 value_10 = local4.field_10;
    const s32 value = (value_10 - local4.field_4 >> 2) * 32 - local4.field_8 + value_14;
    exe::function_48F4E0(&local5, arg1, value);
    const s32 value_0 = local5.field_0;
    Object_7 local3{};
    local3.field_0 = 0;
    local3.field_4 = local5.field_4;
    local3.field_8 = local5.field_8;
    local3.field_0 = value_0;
    Object_6 local2{};
    local2.field_4 = value_10;
    const s32 value_C = local4.field_C;
    local2.field_0 = 0;
    local2.field_8 = value_14;
    local2.field_0 = value_C;
    const s32 value_02 = local4.field_0;
    Object_5 local{};
    local.field_0 = 0;
    local.field_4 = local4.field_4;
    local.field_8 = local4.field_8;
    local.field_0 = value_02;
    const s32 value_03 = local3.field_0;
    const s32 value_4 = local3.field_4;
    const s32 value_8 = local3.field_8;
    exe::STL_BitVector_CopyBackward(&local4, local.field_0, local.field_4, local.field_8, local2.field_0, local2.field_4, local2.field_8, value_03, value_4, value_8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::SceneClassMap_Destruct), "auto_scene", "SceneClassMap_Destruct", GAME_MEMBER(SceneClassMap_Destruct)},
    {s32(game::exe::fn::shared::fn_490D52), "auto_scene", "sub_490D52", enter_490D52},
    {EXE_ROW(fn::shared::fn_494850), "auto_scene", "function_494850", GAME_CDECL(function_494850)},
};
extern "C" const x32::Fn k3a_00494850 = GAME_CDECL(function_494850); extern "C" void k3_00494850(x32::Cpu& c) { k3a_00494850(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
