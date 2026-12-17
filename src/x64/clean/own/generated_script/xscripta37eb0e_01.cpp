// xscripta37eb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta37eb0e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscripta37eb0e {
namespace {
// A37EB0
s32 LuaBinding_AISetSpawnSceneUnitsWeightMul(LuaBinding* self) {
    String string{};
    if (!(g_F8ABB0 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABB0) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const u32 characters = string.characters.address;
        g_F8ABAC = 0;
        if (characters != 0u) {
            Object_5* object = pointer<Object_5>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
    s32 resultCount{};
    float length2{};
    if (0.001f > floatOf(string.length)) {
        length2 = 0.001f;
    }
    else {
        length2 = floatOf(string.length);
        if (length2 > 1.0f) {
            g_E0E35C = 1.0f;
            exe::LuaObject_Destruct(&luaObject2, 0);
            resultCount = exe::LuaObject_ResultCount(&luaObject);
            exe::LuaObject_Destruct(&luaObject, resultCount);
            exe::LuaStateOwner_Close(&luaStateOwner);
            return resultCount;
        }
    }
    g_E0E35C = length2;
    exe::LuaObject_Destruct(&luaObject2, 0);
    resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A38010
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_A38010(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word514 = memory<u32>(entry - 0x514);
    u32 &word518 = memory<u32>(entry - 0x518), &word51C = memory<u32>(entry - 0x51C), &word520 = memory<u32>(entry - 0x520), &word524 = memory<u32>(entry - 0x524);
    u32 &word528 = memory<u32>(entry - 0x528), &word52C = memory<u32>(entry - 0x52C), &word530 = memory<u32>(entry - 0x530);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::LuaBinding_AISetQuickSpawnTargetPos;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    { const u8 result = u8(memory<u8>(game::exe::var::data::data_F8ABB8) & 1); zero = result == 0; }
    word520 = ebx;
    word524 = esi;
    esi = ecx;
    if (!zero) goto atA38086;
    memory<u32>(game::exe::var::data::data_F8ABB8) |= 1;
    ebx = 0;
    word528 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x51C;
    word4 = ebx;
    enter(c, entry - 0x528, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x46);  // NativeString_Assign
    ecx = word518;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F8ABB4) = ebx;
    if (zero) goto atA3807B;
    eax = word51C;
    word528 = 1;
    eax += 1;
    word52C = eax;
    word530 = ecx;
    enter(c, entry - 0x530, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x64);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x530, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x6B);  // SizedStoragePool_ReturnBlock
atA3807B:
    word4 = 0xFFFFFFFFu;
atA38086:
    word528 = esi;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x528, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x80);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x510;
    word528 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x528, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x99);  // LuaObject_OpenCallFrame
    word528 = 0;
    ecx = entry - 0x4FC;
    word52C = ecx;
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x52C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0xB1);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x524, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0xC0);  // LuaObject_GetInteger
    ecx = entry - 0x4FC;
    esi = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x524, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0xD3);  // LuaObject_Destruct
    word528 = 1;
    edx = entry - 0x4FC;
    word52C = edx;
    ecx = entry - 0x510;
    enter(c, entry - 0x52C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0xE3);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x524, game::exe::fn::mission::yesNo, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0xF2);  // LuaObject_GetBoolean
    ecx = entry - 0x4FC;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x524, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x105);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto atA3816D;
    word528 = 2;
    eax = entry - 0x4E8;
    word52C = eax;
    ecx = entry - 0x510;
    enter(c, entry - 0x52C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x119);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x4FC;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x524, game::exe::fn::script::BSP_LuaObject_ReadVector3, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x12C);  // LuaObject_ReadVector3
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word51C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word518 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x4E8;
    word514 = x0.u[0];
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x524, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x15D);  // LuaObject_Destruct
atA3816D:
    eax = esi * 8;
    eax -= esi;
    eax += eax;
    eax += eax;
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    memory<u8>(eax + game::exe::var::data::data_F8A8D4) = u8(u8(ebx));
    if (zero) goto atA381AE;
    { const u32 bits = word51C; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + game::exe::var::data::data_F8A8D8) = x0.u[0];
    { const u32 bits = word518; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + game::exe::var::data::data_F8A8DC) = x0.u[0];
    { const u32 bits = word514; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + game::exe::var::data::data_F8A8E0) = x0.u[0];
atA381AE:
    ecx = entry - 0x510;
    enter(c, entry - 0x524, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x1A7);  // LuaObject_ResultCount
    ecx = entry - 0x510;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x524, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x1BA);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x524, game::exe::fn::mission::endScripts, game::exe::fn::script::LuaBinding_AISetQuickSpawnTargetPos + 0x1CE);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    eax = esi;
    esi = word524;
    ebx = word520;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// A38200
s32 LuaBinding_AIGetTargetWeight(LuaBinding* self) {
    String string{};
    if (!(g_F8ABC0 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABC0) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const u32 characters = string.characters.address;
        g_F8ABBC = 0;
        if (characters != 0u) {
            Object_5* object = pointer<Object_5>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    const s32 orCreate = exe::VehicleClass_GetOrCreate(exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0)), 1, 2);
    exe::LuaObject_Destruct(&luaObject3, orCreate);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    const s32 orCreate2 = exe::VehicleClass_GetOrCreate(exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject4, 1)), 1, 2);
    exe::LuaObject_Destruct(&luaObject4, orCreate2);
    string.length = bitsOf(0.0f);
    if (orCreate != 0 && orCreate2 != 0) {
        string.length = 0;
        struct { LuaObject part; u8 rest[16]; } luaObject2_{};
        LuaObject& luaObject2 = luaObject2_.part;
        if (exe::NativeTaggedB6_ReadDword0C(&luaObject) == 3) {
            const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 2));
            string.length = integer;
            exe::LuaObject_Destruct(&luaObject2, integer);
        }
        bool yes{};
        if (exe::NativeTaggedB6_ReadDword0C(&luaObject) == 4) {
            yes = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 3));
            exe::LuaObject_Destruct(&luaObject2, yes);
        }
        else {
            yes = false;
        }
        string.length = bitsOf(exe::Ai_TargetWeight(orCreate, string.length, orCreate2, yes));
    }
    exe::LuaObject_PushFloat(&luaObject, string.length);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A38430
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_A38430(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word4D8 = memory<u32>(entry - 0x4D8);
    u32 &word4DC = memory<u32>(entry - 0x4DC), &word4E0 = memory<u32>(entry - 0x4E0), &word4E4 = memory<u32>(entry - 0x4E4), &word4E8 = memory<u32>(entry - 0x4E8);
    u32 &word4EC = memory<u32>(entry - 0x4EC), &word4F0 = memory<u32>(entry - 0x4F0), &word4F4 = memory<u32>(entry - 0x4F4), &word520 = memory<u32>(entry - 0x520);
    u32 &word524 = memory<u32>(entry - 0x524), &word528 = memory<u32>(entry - 0x528), &word52C = memory<u32>(entry - 0x52C), &word530 = memory<u32>(entry - 0x530);
    u32 &word534 = memory<u32>(entry - 0x534), &word538 = memory<u32>(entry - 0x538), &word53C = memory<u32>(entry - 0x53C), &word540 = memory<u32>(entry - 0x540);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::LuaBinding_AISetTargetWeight;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    { const u8 result = u8(memory<u8>(game::exe::var::data::data_F8ABC8) & 1); zero = result == 0; }
    word528 = esi;
    word52C = edi;
    esi = ecx;
    if (!zero) goto atA384A6;
    memory<u32>(game::exe::var::data::data_F8ABC8) |= 1;
    edi = 0;
    word530 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x524;
    word4 = edi;
    enter(c, entry - 0x530, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x46);  // NativeString_Assign
    ecx = word520;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F8ABC4) = edi;
    if (zero) goto atA3849B;
    eax = word524;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x64);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x6B);  // SizedStoragePool_ReturnBlock
atA3849B:
    word4 = 0xFFFFFFFFu;
atA384A6:
    word530 = ebx;
    word534 = ebp;
    word538 = esi;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x538, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x82);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x508;
    word538 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x538, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x9B);  // LuaObject_OpenCallFrame
    edi = 0;
    word538 = edi;
    ecx = entry - 0x51C;
    word53C = ecx;
    ecx = entry - 0x508;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x53C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0xB4);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x534, game::exe::fn::script::BSP_LuaObject_IsString, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0xC3);  // LuaObject_IsString
    ecx = entry - 0x51C;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x534, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0xD6);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto atA38613;
    word524 = edi;
    word520 = edi;
    word538 = edi;
    edx = entry - 0x51C;
    word53C = edx;
    ecx = entry - 0x508;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x53C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0xFD);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x534, game::exe::fn::lua::text, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x10C);  // LuaObject_GetString
    esi = eax;
    if (esi == edi) goto atA38552;
    edx = eax + 1;
atA38545:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA38545;
    eax -= edx;
    goto atA38554;
atA38552:
    eax = 0;
atA38554:
    word538 = edi;
    word53C = eax;
    ecx = entry - 0x524;
    enter(c, entry - 0x53C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x12F);  // NativeString_Resize
    ebp = word520;
    if (ebp == edi) goto atA38576;
    eax = word524;
    word538 = eax;
    word53C = esi;
    word540 = ebp;
    enter(c, entry - 0x540, game::exe::fn::other::memcpy, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x143);  // _memcpy
atA38576:
    ecx = entry - 0x51C;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x534, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x157);  // LuaObject_Destruct
    ecx = entry - 0x524;
    ebx |= 0xFFFFFFFFu;
    esi = 0;
    enter(c, entry - 0x534, game::exe::fn::other::BSP_NativeString_DataOrEmpty, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x165);  // NativeString_DataOrEmpty
    edi = eax;
    goto atA385A0;
atA385A0:
    edx = memory<u32>(esi * 4 + game::exe::var::data::data_E0CD80);
    ecx = edi;
atA385B0:
    setLow(eax, memory<u8>(ecx));
    { const u8 left = u8(eax), right = memory<u8>(edx), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA385D0;
    if (u8(eax) == 0) goto atA385CC;
    setLow(eax, memory<u8>(ecx + 1));
    { const u8 left = u8(eax), right = memory<u8>(edx + 1), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA385D0;
    ecx += 2;
    edx += 2;
    if (u8(eax) != 0) goto atA385B0;
atA385CC:
    eax = 0;
    goto atA385D5;
atA385D0:
    { const u64 left = eax, right = u64(eax) + u32(carry); const u32 result = u32(left - right); const int64_t exact = int64_t(s32(left)) - s32(eax) - int(carry); eax = result; carry = left < right; }
    eax = eax - 0xFFFFFFFFu - u32(carry);
atA385D5:
    if (eax == 0) goto atA385E3;
    esi += 1;
    if (s32(esi) < 97) goto atA385A0;
    goto atA385E5;
atA385E3:
    ebx = esi;
atA385E5:
    { const u32 result = u32(ebp); zero = result == 0; }
    word4F4 = ebx;
    part<u8>(word4D8, 1) = u8(0);
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atA3864B;
    eax = word524;
    word538 = 1;
    eax += 1;
    word53C = eax;
    word540 = ebp;
    enter(c, entry - 0x540, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x1DA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x540, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x1E1);  // SizedStoragePool_ReturnBlock
    goto atA3864B;
atA38613:
    word538 = edi;
    ecx = entry - 0x51C;
    word53C = ecx;
    ecx = entry - 0x508;
    enter(c, entry - 0x53C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x1F2);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x534, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x201);  // LuaObject_GetInteger
    ecx = entry - 0x51C;
    word4F4 = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x534, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x216);  // LuaObject_Destruct
    part<u8>(word4D8, 1) = u8(1);
atA3864B:
    word538 = 1;
    edx = entry - 0x51C;
    word53C = edx;
    ecx = entry - 0x508;
    enter(c, entry - 0x53C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x22B);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x534, game::exe::fn::script::BSP_LuaObject_IsString, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x23A);  // LuaObject_IsString
    ecx = entry - 0x51C;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x534, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x24D);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto atA38793;
    ebp = 0;
    word524 = ebp;
    word520 = ebp;
    word538 = 1;
    eax = entry - 0x51C;
    word53C = eax;
    ecx = entry - 0x508;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x53C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x277);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x534, game::exe::fn::lua::text, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x286);  // LuaObject_GetString
    ebx = eax;
    if (ebx == ebp) goto atA386FF;
    esi = ebx;
    ecx = esi + 1;
atA386C1:
    setLow(eax, memory<u8>(esi));
    esi += 1;
    if (u8(eax) != 0) goto atA386C1;
    esi -= ecx;
    if (esi == ebp) goto atA386FF;
    edi = esi + 1;
    enter(c, entry - 0x534, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x2A8);  // SizedStoragePool_GetSingleton
    word538 = 1;
    word53C = edi;
    ecx = eax;
    enter(c, entry - 0x53C, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x2B2);  // SizedStoragePool_AllocateBlock
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = eax;
    word520 = ebp;
    word524 = esi;
    memory<u8>(eax + esi) = u8(0);
    if (zero) goto atA386FF;
    word538 = esi;
    word53C = ebx;
    word540 = eax;
    enter(c, entry - 0x540, game::exe::fn::other::memcpy, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x2CC);  // _memcpy
atA386FF:
    ecx = entry - 0x51C;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x534, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x2E0);  // LuaObject_Destruct
    ecx = entry - 0x524;
    ebx |= 0xFFFFFFFFu;
    esi = 0;
    enter(c, entry - 0x534, game::exe::fn::other::BSP_NativeString_DataOrEmpty, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x2EE);  // NativeString_DataOrEmpty
    edi = eax;
atA38720:
    edx = memory<u32>(esi * 4 + game::exe::var::data::data_E0CD80);
    ecx = edi;
atA38730:
    setLow(eax, memory<u8>(ecx));
    { const u8 left = u8(eax), right = memory<u8>(edx), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA38750;
    if (u8(eax) == 0) goto atA3874C;
    setLow(eax, memory<u8>(ecx + 1));
    { const u8 left = u8(eax), right = memory<u8>(edx + 1), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA38750;
    ecx += 2;
    edx += 2;
    if (u8(eax) != 0) goto atA38730;
atA3874C:
    eax = 0;
    goto atA38755;
atA38750:
    { const u64 left = eax, right = u64(eax) + u32(carry); const u32 result = u32(left - right); const int64_t exact = int64_t(s32(left)) - s32(eax) - int(carry); eax = result; carry = left < right; }
    eax = eax - 0xFFFFFFFFu - u32(carry);
atA38755:
    if (eax == 0) goto atA38763;
    esi += 1;
    if (s32(esi) < 97) goto atA38720;
    goto atA38765;
atA38763:
    ebx = esi;
atA38765:
    { const u32 result = u32(ebp); zero = result == 0; }
    word4F0 = ebx;
    part<u8>(word4D8, 2) = u8(0);
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atA387CC;
    eax = word524;
    word538 = 1;
    eax += 1;
    word53C = eax;
    word540 = ebp;
    enter(c, entry - 0x540, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x35A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x540, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x361);  // SizedStoragePool_ReturnBlock
    goto atA387CC;
atA38793:
    word538 = 1;
    ecx = entry - 0x51C;
    word53C = ecx;
    ecx = entry - 0x508;
    enter(c, entry - 0x53C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x373);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x534, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x382);  // LuaObject_GetInteger
    ecx = entry - 0x51C;
    word4F0 = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x534, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x397);  // LuaObject_Destruct
    part<u8>(word4D8, 2) = u8(1);
atA387CC:
    word538 = 2;
    edx = entry - 0x51C;
    word53C = edx;
    ecx = entry - 0x508;
    enter(c, entry - 0x53C, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x3AC);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x534, game::exe::fn::mission::yesNo, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x3BB);  // LuaObject_GetBoolean
    ecx = entry - 0x51C;
    part<u8>(word4EC, 0) = u8(u8(eax));
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x534, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x3D0);  // LuaObject_Destruct
    ecx = entry - 0x508;
    enter(c, entry - 0x534, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x3D9);  // NativeTaggedB6_ReadDword0C_00b663f0
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ebp = word534;
    ebx = word530;
    word530 = 3;
    if (less || zero) goto atA388CF;
    eax = entry - 0x51C;
    word534 = eax;
    ecx = entry - 0x508;
    part<u8>(word4E4, 0) = u8(1);
    enter(c, entry - 0x534, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x3F9);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x52C, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x408);  // LuaObject_GetInteger
    ecx = entry - 0x51C;
    word4E0 = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x52C, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x41D);  // LuaObject_Destruct
    word530 = 4;
    ecx = entry - 0x51C;
    word534 = ecx;
    ecx = entry - 0x508;
    enter(c, entry - 0x534, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x42D);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x52C, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x43C);  // LuaObject_GetInteger
    ecx = entry - 0x51C;
    word4DC = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x52C, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x451);  // LuaObject_Destruct
    word530 = 5;
    edx = entry - 0x51C;
    word534 = edx;
    ecx = entry - 0x508;
    enter(c, entry - 0x534, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x461);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x52C, game::exe::fn::mission::yesNo, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x470);  // LuaObject_GetBoolean
    ecx = entry - 0x51C;
    part<u8>(word4D8, 0) = u8(u8(eax));
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x52C, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x485);  // LuaObject_Destruct
    word530 = 6;
    eax = entry - 0x51C;
    word534 = eax;
    ecx = entry - 0x508;
    enter(c, entry - 0x534, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x495);  // LuaObject_ArgumentAt
    part<u8>(word4, 0) = u8(0xFu);
    goto atA388EA;
atA388CF:
    ecx = entry - 0x51C;
    word534 = ecx;
    ecx = entry - 0x508;
    part<u8>(word4E4, 0) = u8(0);
    enter(c, entry - 0x534, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x4B2);  // LuaObject_ArgumentAt
    part<u8>(word4, 0) = u8(0x10u);
atA388EA:
    ecx = eax;
    enter(c, entry - 0x52C, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x4C1);  // LuaObject_GetNumber
    part<float>(word4E8, 0) = float(fpu.pop());
    ecx = entry - 0x51C;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x52C, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x4D6);  // LuaObject_Destruct
    word530 = 0xFFFFFFFFu;
    setLow(edx, 1);
    ecx = entry - 0x4F4;
    enter(c, entry - 0x530, game::exe::fn::ai::BSP_Ai_ForcedTargetWeightInsert, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x4E3);  // Ai_ForcedTargetWeightInsert
    ecx = entry - 0x508;
    enter(c, entry - 0x52C, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x4EC);  // LuaObject_ResultCount
    ecx = entry - 0x508;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x52C, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x4FF);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x52C, game::exe::fn::mission::endScripts, game::exe::fn::script::LuaBinding_AISetTargetWeight + 0x513);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word52C;
    eax = esi;
    esi = word528;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// A38960
s32 LuaBinding_AIReloadGlobals(LuaBinding* self) {
    if (!(g_F8ABD0 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABD0) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_luakod);
        const u32 characters = string.characters.address;
        g_F8ABCC = 0;
        if (characters != 0u) {
            Object_5* object = pointer<Object_5>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    exe::AiGlobals_Reload();
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_AISetSpawnSceneUnitsWeightMul), "auto_script", "LuaBinding_AISetSpawnSceneUnitsWeightMul", GAME_MEMBER(LuaBinding_AISetSpawnSceneUnitsWeightMul)},
    {EXE_ROW(fn::script::LuaBinding_AISetQuickSpawnTargetPos), "auto_script", "LuaBinding_AISetQuickSpawnTargetPos", enter_A38010},
    {EXE_ROW(fn::script::LuaBinding_AIGetTargetWeight), "auto_script", "LuaBinding_AIGetTargetWeight", GAME_MEMBER(LuaBinding_AIGetTargetWeight)},
    {EXE_ROW(fn::script::LuaBinding_AISetTargetWeight), "auto_script", "LuaBinding_AISetTargetWeight", enter_A38430},
    {EXE_ROW(fn::script::LuaBinding_AIReloadGlobals), "auto_script", "LuaBinding_AIReloadGlobals", GAME_MEMBER(LuaBinding_AIReloadGlobals)},
};
const bool installed = install(rows);
}  // namespace
}
