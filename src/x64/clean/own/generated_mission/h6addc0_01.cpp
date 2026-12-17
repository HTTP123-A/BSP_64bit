// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h6addc0_calls.h"
#include "../auto/plain_support.h"

namespace game::h6addc0 {
namespace {
constexpr u32 kGlobalsOwner = 0x1A0C;        // in the game
constexpr s32 kToTheEnd = 0x7FFFFFFF;

// takes the next part off the path ("|name" or "|#number") and replaces the table by its field
void enterNext(String& path, LuaObject& table) {
    bool isNumber{};
    {
        OwnedString mark;
        const String* first = exe::NativeString_Substring(&path, &mark, 1, 1);
        isNumber = first->characters && exe::stricmp(first->characters, kText_number) == 0;
    }
    const s32 start = isNumber ? 2 : 1;
    s32 end = path.length;
    if (path.characters && path.length != 0) {
        const s32 found = exe::strcspn(path.characters.get() + 1, kText_separator) + 1;
        if (found != -1) end = found;
    }
    OwnedString key;
    exe::NativeString_Substring(&path, &key, start, end - start);
    {
        OwnedString rest;
        path.assign(*exe::NativeString_Substring(&path, &rest, end, kToTheEnd));
    }
    LuaObject field{};
    if (isNumber) {
        const s32 index = s32(exe::atof(key.characters ? Word(key.characters) : Word(kText_empty)));
        exe::LuaObject_Assign(&table, exe::LuaObject_GetByIndex(&table, &field, index));
    }
    else {
        exe::LuaObject_Assign(&table, exe::LuaObject_GetByNativeString(&table, &field, &key));
    }
    exe::LuaObject_Destruct(&field);
}

// 6ADDC0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_6ADDC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    u32 &word9C = memory<u32>(entry - 0x9C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionLoad_ResolveTableRefByStringKey;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = entry + 0x18;
    word88 = eax;
    ecx = entry - 0x48;
    word8C = ecx;
    ecx = entry + 4;
    word4 = 1;
    enter(c, entry - 0x8C, game::exe::fn::units::valueAtString, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x3C);  // LuaObject_GetByNativeString_00b68100
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x84, game::exe::fn::lua::text, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x4D);  // LuaObject_GetString
    word88 = eax;
    ecx = entry - 0x74;
    enter(c, entry - 0x88, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x57);  // NativeString_Assign
    word88 = 0x7FFFFFFFu;
    word8C = 3;
    edx = entry - 0x84;
    word90 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x90, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x72);  // NativeString_Substring
    eax = word70;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at6ADE59;
    ecx = word74;
    word88 = 1;
    ecx += 1;
    word8C = ecx;
    word90 = eax;
    enter(c, entry - 0x90, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x92);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x90, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x99);  // SizedStoragePool_ReturnBlock
at6ADE59:
    ecx = memory<u32>(game::exe::var::theGame);
    eax = entry - 0x5C;
    ecx += 0x1A0Cu;
    word88 = eax;
    enter(c, entry - 0x88, game::exe::fn::lua::globals, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0xAF);  // LuaStateOwner_GetGlobals
    { const u32 left = word84, right = 0, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at6AE05C;
    word88 = ebx;
    word8C = esi;
    word90 = edi;
at6ADE84:
    word94 = 1;
    word98 = 1;
    ecx = entry - 0x6C;
    word9C = ecx;
    ecx = entry - 0x84;
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0xD6);  // NativeString_Substring
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto at6ADEA1;
    setLow(ebx, 0);
    goto at6ADEB4;
at6ADEA1:
    word94 = game::exe::var::rdata::rdata_CF828C;
    word98 = eax;
    enter(c, entry - 0x98, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0xEC);  // __stricmp
    setLow(ebx, (eax == 0) ? 1 : 0);
at6ADEB4:
    ecx = word68;
    if (ecx == 0) goto at6ADED3;
    eax = word6C;
    word94 = 1;
    eax += 1;
    word98 = eax;
    word9C = ecx;
    enter(c, entry - 0x9C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x10C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x113);  // SizedStoragePool_ReturnBlock
at6ADED3:
    eax = word80;
    ecx = word84;
    edx = 0;
    setLow(edx, (u8(ebx) != 0) ? 1 : 0);
    edx += 1;
    { const u32 result = u32(eax); zero = result == 0; }
    edi = edx;
    if (zero) goto at6ADF17;
    if (ecx == 0) goto at6ADF17;
    if (ecx < 1) goto at6ADF17;
    eax += 1;
    word94 = game::exe::var::rdata::rdata_CF100C;
    word98 = eax;
    enter(c, entry - 0x98, game::exe::fn::other::strcspn, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x142);  // _strcspn
    ecx = word84;
    eax += 1;
    if (eax == ecx) goto at6ADF17;
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    esi = eax;
    if (!zero) goto at6ADF19;
at6ADF17:
    esi = ecx;
at6ADF19:
    eax = esi;
    eax -= edi;
    word94 = eax;
    word98 = edi;
    ecx = entry - 0x7C;
    word9C = ecx;
    ecx = entry - 0x84;
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x16D);  // NativeString_Substring
    word94 = 0x7FFFFFFFu;
    word98 = esi;
    edx = entry - 0x64;
    word9C = edx;
    ecx = entry - 0x84;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x189);  // NativeString_Substring
    esi = eax;
    eax = entry - 0x84;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at6ADF84;
    eax = memory<u32>(esi);
    word94 = 1;
    word98 = eax;
    ecx = entry - 0x84;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x1A9);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at6ADF84;
    ecx = word84;
    edx = memory<u32>(esi + 4);
    eax = word80;
    word94 = ecx;
    word98 = edx;
    word9C = eax;
    enter(c, entry - 0x9C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x1C1);  // _memcpy
at6ADF84:
    ecx = word60;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto at6ADFAB;
    eax = word64;
    word94 = 1;
    eax += 1;
    word98 = eax;
    word9C = ecx;
    enter(c, entry - 0x9C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x1E4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x1EB);  // SizedStoragePool_ReturnBlock
at6ADFAB:
    if (u8(ebx) == 0) goto at6ADFF1;
    eax = word78;
    if (eax != 0) goto at6ADFBC;
    eax = game::exe::var::data::data_E198FC;
at6ADFBC:
    word94 = eax;
    enter(c, entry - 0x94, game::exe::fn::other::fn_BFA66C, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x202);
    eax = truncated(fpu.pop());  // to a whole number
    word94 = eax;
    ecx = entry - 0x34;
    word98 = ecx;
    ecx = entry - 0x5C;
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x219);  // LuaObject_GetByIndex
    word94 = eax;
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x94, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x22B);  // LuaObject_Assign
    ecx = entry - 0x34;
    goto at6AE01A;
at6ADFF1:
    edx = entry - 0x7C;
    word94 = edx;
    eax = entry - 0x20;
    word98 = eax;
    ecx = entry - 0x5C;
    enter(c, entry - 0x98, game::exe::fn::units::valueAtString, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x244);  // LuaObject_GetByNativeString_00b68100
    word94 = eax;
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x94, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x256);  // LuaObject_Assign
    ecx = entry - 0x20;
at6AE01A:
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x267);  // LuaObject_Destruct
    ecx = word78;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at6AE04E;
    eax = word7C;
    word94 = 1;
    eax += 1;
    word98 = eax;
    word9C = ecx;
    enter(c, entry - 0x9C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x287);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x28E);  // SizedStoragePool_ReturnBlock
at6AE04E:
    if (word84 != 0) goto at6ADE84;
    edi = word90;
    esi = word8C;
    ebx = word88;
at6AE05C:
    ecx = entry - 0x5C;
    word88 = ecx;
    edx = entry + 0x18;
    word8C = edx;
    ecx = entry + 4;
    enter(c, entry - 0x8C, game::exe::fn::mission::setValueAtName, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x2B5);  // LuaObject_SetObject
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x84, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x2C6);  // LuaObject_Destruct
    ecx = word80;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at6AE0AC;
    eax = word84;
    word88 = 1;
    eax += 1;
    word8C = eax;
    word90 = ecx;
    enter(c, entry - 0x90, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x2E5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x90, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x2EC);  // SizedStoragePool_ReturnBlock
at6AE0AC:
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x84, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x2FD);  // LuaObject_Destruct
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x84, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x311);  // LuaObject_Destruct
    ecx = arg7;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at6AE101;
    eax = arg6;
    word88 = 1;
    eax += 1;
    word8C = eax;
    word90 = ecx;
    enter(c, entry - 0x90, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x33A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x90, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey + 0x341);  // SizedStoragePool_ReturnBlock
at6AE101:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x20; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLoad_ResolveTableRefByStringKey), "auto_mission", "MissionLoad_ResolveTableRefByStringKey", enter_6ADDC0},
};
const bool installed = install(rows);
}  // namespace
}
