// xscript8c7950e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8c7950e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8c7950e {
namespace {
// 8C7950
s32 LuaBinding_StartMeasure(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_StartMeasure_failed));
    string.destroy();
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    g_F887EC = g_E188A8->field_648;
    g_F887E8 = g_F876A4;
    Object_3 local{};
    call(imported(kImport_QueryPerformanceCounter), 0, {&local});
    g_F887E0 = local.field_0;
    g_F887E4 = local.field_4;
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8C7A70
// to polish: 3 places without a name
s32 LuaBinding_StopMeasure(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_StopMeasure_failed));
    string.destroy();
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    const s32 value = g_E188A8->field_648 - g_F887EC;
    string.length = value;
    Object_7 local{};
    call(imported(kImport_QueryPerformanceCounter), 0, {&local});
    const u32 value_0 = local.field_0;
    const u32 global_F887E0 = g_F887E0;
    Object_8 local2{};
    local2.field_0 = value_0 - global_F887E0;
    local2.field_4 = local.field_4 - g_F887E4 - (value_0 < global_F887E0);
    u64 local3{};
    call(imported(kImport_QueryPerformanceFrequency), 0, {&local3});
    const float x = float(double(std::int64_t(at<u64>(&local2, 0))) / double(std::int64_t(local3)));
    const float x2 = float(string.length) / x;
    const float x3 = x * 1e+03f;
    u32 local4[50]{};
    exe::sprintf(local4, kText_tickcount_d_realtime_f_ms_fps_f, value, lowWord(x3), highWord(x3), lowWord(x2), highWord(x2));
    call(imported(kImport_OutputDebugStringA), 0, {local4});
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8C7BE0
s32 LuaBinding_MemoryStatus(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_MemoryStatus_failed));
    string.destroy();
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    auto* object_9 = g_109CEFC.get();
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0);
    string.length = callVirtual<s32>(object_9, 1);
    const s32 string2 = exe::LuaObject_GetString(argumentAt);
    exe::function_4254B0(string2);
    exe::LuaObject_Destruct(&luaObject2, string2);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8C7D20
s32 LuaBinding_Region(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Region_failed));
    string.destroy();
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    exe::LuaObject_PushCString(&luaObject, exe::Win32_GetUserGeographyRegion());
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8C7E10
// to be polished: plain form, because: argument nobody takes at 8C7ECF
void enter_8C7E10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word500 = memory<u32>(entry - 0x500);
    u32 &word504 = memory<u32>(entry - 0x504), &word508 = memory<u32>(entry - 0x508), &word50C = memory<u32>(entry - 0x50C), &word510 = memory<u32>(entry - 0x510);
    u32 &word514 = memory<u32>(entry - 0x514), &word518 = memory<u32>(entry - 0x518), &word51C = memory<u32>(entry - 0x51C), &word520 = memory<u32>(entry - 0x520);
    u32 &word524 = memory<u32>(entry - 0x524), &word528 = memory<u32>(entry - 0x528);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_LuaBinding_dprintf;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word508 = ebx;
    word50C = ebp;
    word510 = esi;
    word514 = edi;
    word518 = 1;
    ebp = ecx;
    ebx = 0;
    word51C = 0x15u;
    ecx = entry - 0x504;
    word504 = ebx;
    word500 = ebx;
    enter(c, entry - 0x51C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0x38);  // NativeString_Resize
    edi = word500;
    if (edi == ebx) goto at8C7E76;
    esi = word504;
    esi += 1;
    word518 = esi;
    word51C = game::exe::var::text::luaMW_dprintf_failed;  // "luaMW_dprintf failed:"
    word520 = edi;
    enter(c, entry - 0x520, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0x53);  // _memcpy
    word518 = 1;
    word51C = esi;
    word520 = edi;
    enter(c, entry - 0x520, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0x5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x520, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0x66);  // SizedStoragePool_ReturnBlock
at8C7E76:
    word518 = ebp;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x518, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0x70);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x4FC;
    word518 = eax;
    ecx = entry - 0x4D4;
    word4 = ebx;
    enter(c, entry - 0x518, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0x85);  // LuaObject_OpenCallFrame
    word518 = ebx;
    ecx = entry - 0x4E8;
    word51C = ecx;
    ecx = entry - 0x4FC;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x51C, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0x9C);  // LuaObject_ArgumentAt
    fpu.push(memory<float>(game::exe::var::gameTime));
    ecx = eax;
    part<float>(word504, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x514, game::exe::fn::lua::text, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0xB5);  // LuaObject_GetString
    fpu.push(part<float>(word504, 0));
    edx = memory<u32>(game::exe::var::theGame);
    word518 = eax;
    eax = memory<u32>(edx + 0x648);
    memory<double>(entry - 0x520) = fpu.pop();
    word524 = eax;
    word528 = game::exe::var::text::tick_d_time_3f_s;  // "[tick: %d, time: %.3f] %s"
    enter(c, entry - 0x528, game::exe::fn::planes::complain, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0xD7);
    ecx = entry - 0x4E8;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x514, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0xEB);  // LuaObject_Destruct
    ecx = entry - 0x4FC;
    enter(c, entry - 0x514, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0xF4);  // LuaObject_ResultCount
    ecx = entry - 0x4FC;
    esi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x514, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0x106);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x514, game::exe::fn::mission::endScripts, game::exe::fn::camera::BSP_LuaBinding_dprintf + 0x11A);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word514;
    eax = esi;
    esi = word510;
    ebp = word50C;
    ebx = word508;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 8C8250
// to polish: 2 places without a name
s32 LuaBinding_TerminateExecution(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    string.construct(pointer<char>(kText_luaMW_TerminateExecution_failed));
    string.destroy();
    if (!(g_F887F8 & 1)) {
        global<u32>(game::exe::var::data::data_F887F8) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F887F4 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, at<s32>(&string, 8));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    g_E1AE75 = 1;
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_StartMeasure), "auto_script", "LuaBinding_StartMeasure", GAME_MEMBER(LuaBinding_StartMeasure)},
    {EXE_ROW(fn::script::LuaBinding_StopMeasure), "auto_script", "LuaBinding_StopMeasure", GAME_MEMBER(LuaBinding_StopMeasure)},
    {EXE_ROW(fn::script::LuaBinding_MemoryStatus), "auto_script", "LuaBinding_MemoryStatus", GAME_MEMBER(LuaBinding_MemoryStatus)},
    {EXE_ROW(fn::script::LuaBinding_Region), "auto_script", "LuaBinding_Region", GAME_MEMBER(LuaBinding_Region)},
    {s32(game::exe::fn::camera::BSP_LuaBinding_dprintf), "auto_script", "LuaBinding_dprintf", enter_8C7E10},
    {EXE_ROW(fn::script::LuaBinding_TerminateExecution), "auto_script", "LuaBinding_TerminateExecution", GAME_MEMBER(LuaBinding_TerminateExecution)},
};
const bool installed = install(rows);
}  // namespace
}
