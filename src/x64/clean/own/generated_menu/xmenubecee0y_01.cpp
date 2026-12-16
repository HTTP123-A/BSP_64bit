// xmenubecee0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenubecee0y_calls.h"

namespace game::xmenubecee0y {
namespace {
// BECEE0
s32 Win32Platform_CreateWindowAndDevice(Object_1* object, String* string, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    object->field_34 = arg7;
    object->field_38 = arg8;
    object->field_48 = arg10;
    if (object->field_30 != 0) callVirtual(object, 2);
    Object_5 local3{};
    local3.field_0 = 8192;
    local3.field_4 = kFunction_Win32Platform_WindowProcThunk;
    local3.field_8 = 0;
    local3.field_C = 24;
    local3.field_10 = arg11;
    local3.field_14 = 0;
    local3.field_18 = call<s32>(imported(kImport_LoadCursorA), 0, {0, 32512});
    auto* characters = string->characters.get();
    local3.field_1C = 0;
    local3.field_20 = 0;
    local3.field_24.address = addressOf(characters);
    if (!characters) local3.field_24.address = addressOf(pointer<char>(game::exe::var::data::data_109DB8D));
    call(imported(kImport_RegisterClassA), 0, {&local3});
    Object_3 local{};
    local.field_4 = 0;
    local.field_0 = 0;
    local.field_8 = arg7;
    local.field_C = arg8;
    call(imported(kImport_AdjustWindowRect), 0, {&local, 0xc00000, 0});
    auto* characters2 = string->characters.get();
    const s32 value = local.field_8 - local.field_0;
    const s32 value2 = local.field_C - local.field_4;
    if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_109DB8D);
    const s32 result = call<s32>(imported(kImport_CreateWindowExA), 0, {0, characters2, characters2, 0xc00000, arg5, arg6, value, value2, 0, 0, arg11, object});
    object->field_30 = result;
    if (u8(arg3) == 0) {
        exe::function_CE1840(0, result);
    }
    else {
        const s32 global_CE2328 = g_CE2328;
        call(u32(global_CE2328), 0, {result, -16, INT32_MIN});
        call(u32(global_CE2328), 0, {object->field_30, -20, 8});
        call(imported(kImport_SetWindowPos), 0, {object->field_30, -1, 0, 0, arg7, arg8, 32});
    }
    auto* string2 = &object->field_4;
    string2->assign(*string);
    const s32 result2 = call<s32>(imported(kImport_GetDesktopWindow), 0);
    Object_4 local2{};
    call(imported(kImport_GetClientRect), 0, {result2, &local2});
    float x = float(local2.field_8 - local2.field_0) / float(local2.field_C - local2.field_4);
    object->field_24 = arg7;
    object->field_28 = arg8;
    object->field_C = u8(arg3);
    object->field_3C = x;
    if (u8(arg3) == 0) x = float(arg7) / float(arg8);
    object->field_10 = x;
    const bool yes = x > 1.3333334f;
    object->field_D = yes;
    const bool yes2 = arg7 == 1280 && arg8 == 720;
    object->field_14 = yes2;
    if (u8(arg3) == 0) {
        const s32 result3 = call<s32>(imported(kImport_GetDC), 0, {object->field_30});
        object->field_18 = call<s32>(imported(kImport_GetDeviceCaps), 0, {result3, 12});
        call(imported(kImport_ReleaseDC), 0, {object->field_30, result3});
        object->field_20 = arg6;
        object->field_1C = arg5;
    }
    else {
        object->field_18 = arg4;
        object->field_1C = 0;
        object->field_20 = 0;
    }
    object->field_42 = 1;
    call(imported(kImport_ShowWindow), 0, {object->field_30, 1});
    const s32 value_28 = object->field_28;
    const s32 value_24 = object->field_24;
    const s32 value_30 = object->field_30;
    callVirtual(g_F8D394.get(), 1, {value_30, arg3, value_24, value_28, 21, 1, arg9, 75, arg4 != 0, 0});
    auto* allocate2 = as<RenderEntryCache>(allocate(20u));
    if (allocate2) exe::RenderEntryCache_Construct(allocate2);
    exe::RenderEntryArray_ReallocateUnlessUsedCountMatches(g_108FE88 + 4, 40001);
    auto* p = &object->field_4C;
    *p = -1;
    if (!exe::function_C2DDDC(p)) return call<s32>(imported(kImport_SystemParametersInfoA), 0, {17, 0, 0, 0});
    void* p2 = &object->field_50;
    exe::function_C2DDD6(*p, p2);
    const s32 p3 = *p;
    void* p4 = &object->field_E0;
    std::memcpy(p4, p2, 144u);
    object->field_11C = 0;
    object->field_118 = 0;
    exe::function_C2DDD0(p3, 0, p4);
    return call<s32>(imported(kImport_SystemParametersInfoA), 0, {17, 0, 0, 0});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::Win32Platform_CreateWindowAndDevice), "auto_menu", "Win32Platform_CreateWindowAndDevice", GAME_CDECL(Win32Platform_CreateWindowAndDevice)},
};
const bool installed = install(rows);
}  // namespace
}
