// xscript8a4300e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8a4300e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8a4300e {
namespace {
// 8A4300
// to polish: 16 places without a name
EntityPose* LuaBinding_PilotRetreat(LuaBinding* self) {
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_luaMW_PilotRetreat_failed));
    string.destroy();
    if (!(g_F87F9C & 1)) {
        global<u32>(0xF87F9C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F87F98 = 0;
        if (characters != 0) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { Object_3 part; u8 rest[16]; } local_{};
    Object_3& local = local_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &local.field_18);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&local.field_18, &luaObject, 0));
    auto* destruct = exe::LuaObject_Destruct(&luaObject, fromLuaTable);
    const s32 value_54 = fromLuaTable->field_54;
    if (fromLuaTable->worldValid == 0) exe::EntityPose_RefreshWorld(fromLuaTable, destruct);
    auto* closestBorderZone = exe::World_FindClosestBorderZone(g_E188A8, &fromLuaTable->field_FC, value_54, 0, 0);
    at<float>(&string, 8) = closestBorderZone->field_10;
    at<float>(&string, 12) = closestBorderZone->field_18;
    local.field_0 = 0;
    part<u8>(local.field_0, 1) = 1;
    local.field_C = 0.0f;
    local.field_4 = 0;
    part<u8>(local.field_0, 0) = 0;
    local.field_2 = 0;
    string.length = bitsOf(at<float>(&string, 8) + 0.0f);
    local.field_14 = 0.0f;
    string.characters.address = bitsOf(0.0f + at<float>(&string, 12));
    at<float>(&string, 8) = closestBorderZone->field_1C;
    at<float>(&string, 12) = closestBorderZone->field_24;
    string.length = bitsOf(at<float>(&string, 8) + floatOf(string.length));
    string.characters.address = bitsOf(at<float>(&string, 12) + floatOf(string.characters.address));
    at<float>(&string, 8) = closestBorderZone->field_28;
    at<float>(&string, 12) = closestBorderZone->field_30;
    string.length = bitsOf(at<float>(&string, 8) + floatOf(string.length));
    string.characters.address = bitsOf(at<float>(&string, 12) + floatOf(string.characters.address));
    at<float>(&string, 16) = closestBorderZone->field_34;
    at<float>(&string, 8) = closestBorderZone->field_3C;
    string.length = bitsOf(at<float>(&string, 16) + floatOf(string.length));
    string.characters.address = bitsOf(at<float>(&string, 8) + floatOf(string.characters.address));
    string.length = bitsOf(floatOf(string.length) * 0.25f);
    string.characters.address = bitsOf(0.25f * floatOf(string.characters.address));
    local.field_8 = floatOf(string.length);
    local.field_10 = floatOf(string.characters.address);
    exe::Entity_IssueCommand(fromLuaTable, 0xE08F90u, &local, 1);
    auto* resultCount = exe::LuaObject_ResultCount(&local.field_18);
    exe::LuaObject_Destruct(&local.field_18, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8A7B00
EntityPose* LuaBinding_GetPosition(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_GetPosition_failed));
    string.destroy();
    if (!(g_F88094 & 1)) {
        global<u32>(0xF88094) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F88090 = 0;
        if (characters != 0) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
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
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0));
    exe::LuaObject_Destruct(&luaObject3, fromLuaTable);
    struct { LuaObject part; u8 rest[13]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_NewTable(&luaObject, &luaObject2);
    auto* result = exe::function_12526A3(fromLuaTable);
    if (result) {
        const s32 worldValid = fromLuaTable->worldValid;
        if (worldValid == 0) exe::EntityPose_RefreshWorld(fromLuaTable, result);
        exe::LuaObject_SetVector3Fields(&luaObject2, &fromLuaTable->field_FC);
    }
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, resultCount));
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8A9F90
// to be polished: plain form, because: plain form asked for
void enter_8A9F90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word50C = memory<u32>(entry - 0x50C);
    u32 &word558 = memory<u32>(entry - 0x558), &word55C = memory<u32>(entry - 0x55C), &word560 = memory<u32>(entry - 0x560), &word564 = memory<u32>(entry - 0x564);
    u32 &word568 = memory<u32>(entry - 0x568), &word56C = memory<u32>(entry - 0x56C), &word570 = memory<u32>(entry - 0x570), &word574 = memory<u32>(entry - 0x574);
    u32 &word578 = memory<u32>(entry - 0x578), &word57C = memory<u32>(entry - 0x57C);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC9C91Bu;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word564 = ebx;
    word568 = ebp;
    word56C = esi;
    word570 = edi;
    word574 = 1;
    ebx = ecx;
    ebp = 0;
    word578 = 0x13u;
    ecx = entry - 0x55C;
    word55C = ebp;
    word558 = ebp;
    enter(c, entry - 0x578, 0x41DD40u, 0x8A9FC8u);  // NativeString_Resize
    edi = word558;
    if (edi == ebp) goto at8A9FF6;
    esi = word55C;
    esi += 1;
    word574 = esi;
    word578 = 0xD13428u;  // "luaMW_PutTo failed:"
    word57C = edi;
    enter(c, entry - 0x57C, 0xBF7680u, 0x8A9FE3u);  // _memcpy
    word574 = 1;
    word578 = esi;
    word57C = edi;
    enter(c, entry - 0x57C, 0x419CC0u, 0x8A9FEFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x57C, 0xBD1510u, 0x8A9FF6u);  // SizedStoragePool_ReturnBlock
at8A9FF6:
    edi |= 0xFFFFFFFFu;
    if ((memory<u8>(0xF8811Cu) & 1) != 0) goto at8AA04A;
    memory<u32>(0xF8811Cu) |= 1;
    word574 = 0xD11294u;  // "luakod"
    ecx = entry - 0x55C;
    word4 = ebp;
    enter(c, entry - 0x574, 0x41E870u, 0x8AA01Eu);  // NativeString_Assign
    ecx = word558;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(0xF88118u) = ebp;
    if (zero) goto at8AA043;
    eax = word55C;
    word574 = 1;
    eax += 1;
    word578 = eax;
    word57C = ecx;
    enter(c, entry - 0x57C, 0x419CC0u, 0x8AA03Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x57C, 0xBD1510u, 0x8AA043u);  // SizedStoragePool_ReturnBlock
at8AA043:
    word4 = edi;
at8AA04A:
    word574 = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x574, 0xB66C00u, 0x8AA057u);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x554;
    word574 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x574, 0xB679B0u, 0x8AA073u);  // LuaObject_OpenCallFrame
    word574 = ebp;
    ecx = entry - 0x520;
    word578 = ecx;
    ebx = 2;
    ecx = entry - 0x554;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x578, 0xB677E0u, 0x8AA08Eu);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x570, 0x888AA0u, 0x8AA09Du);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x520;
    esi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, 0xB67700u, 0x8AA0AFu);  // LuaObject_Destruct
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word574 = ebx;
    ecx = esi;
    enter(c, entry - 0x574, eax, 0x8AA0B9u);
    if (u8(eax) == 0) goto at8AA0C4;
    ecx = esi;
    enter(c, entry - 0x570, 0x7788B0u, 0x8AA0C4u);  // Unit_IsFormationFollower
at8AA0C4:
    word574 = 1;
    ecx = entry - 0x534;
    word578 = ecx;
    ecx = entry - 0x554;
    enter(c, entry - 0x578, 0xB677E0u, 0x8AA0D4u);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x540;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x570, 0x888760u, 0x8AA0E7u);  // LuaObject_ReadVector3
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, 0xB67700u, 0x8AA0F7u);  // LuaObject_Destruct
    x0 = {};
    ecx = entry - 0x554;
    part<u8>(word560, 3) = u8(0);
    word55C = x0.u[0];
    enter(c, entry - 0x570, 0xB663F0u, 0x8AA10Eu);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (eax != 3) goto at8AA156;
    word574 = ebx;
    edx = entry - 0x534;
    word578 = edx;
    ecx = entry - 0x554;
    part<u8>(word560, 3) = u8(1);
    enter(c, entry - 0x578, 0xB677E0u, 0x8AA127u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x570, 0xB66270u, 0x8AA136u);  // LuaObject_GetNumber
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D28u));
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(u8(ebx));
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCE3D20u));
    part<float>(word55C, 0) = float(fpu.pop());
    enter(c, entry - 0x570, 0xB67700u, 0x8AA156u);  // LuaObject_Destruct
at8AA156:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word574 = ebx;
    ecx = esi;
    enter(c, entry - 0x574, edx, 0x8AA160u);
    if (u8(eax) == 0) goto at8AA1DD;
    eax = memory<u32>(0xE188A8u);
    if (memory<u32>(eax + 0x1FE4) == ebp) goto at8AA1DD;
    { const u8 left = part<u8>(word560, 3), right = 0, result = u8(left - right); zero = result == 0; }
    word574 = ebp;
    if (zero) goto at8AA1AB;
    fpu.push(part<float>(word55C, 0));
    word578 = ecx;
    ecx = entry - 0x540;
    part<float>(word578, 0) = float(fpu.pop());
    word57C = ecx;
    ecx = entry - 0x50C;
    enter(c, entry - 0x57C, 0x888F30u, 0x8AA18Fu);  // position_message_construct_00888f30
    word574 = ebp;
    word578 = 1;
    word57C = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x57C, 0x77C2A0u, 0x8AA1A2u);  // Session_RouteMessage
    part<u8>(word4, 0) = u8(u8(ebx));
    goto at8AA209;
at8AA1AB:
    edx = entry - 0x540;
    word578 = edx;
    ecx = entry - 0x50C;
    enter(c, entry - 0x578, 0x7EDF00u, 0x8AA1B9u);  // SessionMessage_ENTITY_RELOCATE_ConstructPosition
    word574 = ebp;
    word578 = 1;
    word57C = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x57C, 0x77C2A0u, 0x8AA1CCu);  // Session_RouteMessage
    part<u8>(word4, 0) = u8(u8(ebx));
    word50C = 0xCE4974u;
    goto at8AA209;
at8AA1DD:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x118);
    ecx = entry - 0x540;
    word574 = ecx;
    ecx = esi;
    enter(c, entry - 0x574, edx, 0x8AA1EEu);
    if (part<u8>(word560, 3) == 0) goto at8AA209;
    eax = memory<u32>(esi);
    fpu.push(part<float>(word55C, 0));
    edx = memory<u32>(eax + 0x11C);
    word574 = ecx;
    ecx = esi;
    part<float>(word574, 0) = float(fpu.pop());
    enter(c, entry - 0x574, edx, 0x8AA209u);
at8AA209:
    ecx = entry - 0x554;
    enter(c, entry - 0x570, 0xB66400u, 0x8AA212u);  // LuaObject_ResultCount
    ecx = entry - 0x554;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x570, 0xB67700u, 0x8AA225u);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = edi;
    enter(c, entry - 0x570, 0xB669A0u, 0x8AA238u);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word570;
    eax = esi;
    esi = word56C;
    ebp = word568;
    ebx = word564;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 8AA260
// to be polished: plain form, because: plain form asked for
void enter_8AA260(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word50C = memory<u32>(entry - 0x50C);
    u32 &word558 = memory<u32>(entry - 0x558), &word55C = memory<u32>(entry - 0x55C), &word560 = memory<u32>(entry - 0x560), &word564 = memory<u32>(entry - 0x564);
    u32 &word568 = memory<u32>(entry - 0x568), &word56C = memory<u32>(entry - 0x56C), &word570 = memory<u32>(entry - 0x570), &word574 = memory<u32>(entry - 0x574);
    u32 &word578 = memory<u32>(entry - 0x578), &word57C = memory<u32>(entry - 0x57C);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC9C996u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word564 = ebx;
    word568 = ebp;
    word56C = esi;
    word570 = edi;
    word574 = 1;
    ebx = ecx;
    ebp = 0;
    word578 = 0x1Cu;
    ecx = entry - 0x55C;
    word55C = ebp;
    word558 = ebp;
    enter(c, entry - 0x578, 0x41DD40u, 0x8AA298u);  // NativeString_Resize
    edi = word558;
    if (edi == ebp) goto at8AA2C6;
    esi = word55C;
    esi += 1;
    word574 = esi;
    word578 = 0xD1343Cu;  // "luaMW_PutFormationTo failed:"
    word57C = edi;
    enter(c, entry - 0x57C, 0xBF7680u, 0x8AA2B3u);  // _memcpy
    word574 = 1;
    word578 = esi;
    word57C = edi;
    enter(c, entry - 0x57C, 0x419CC0u, 0x8AA2BFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x57C, 0xBD1510u, 0x8AA2C6u);  // SizedStoragePool_ReturnBlock
at8AA2C6:
    if ((memory<u8>(0xF88124u) & 1) != 0) goto at8AA31B;
    memory<u32>(0xF88124u) |= 1;
    word574 = 0xD11294u;  // "luakod"
    ecx = entry - 0x55C;
    word4 = ebp;
    enter(c, entry - 0x574, 0x41E870u, 0x8AA2EBu);  // NativeString_Assign
    ecx = word558;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(0xF88120u) = ebp;
    if (zero) goto at8AA310;
    eax = word55C;
    word574 = 1;
    eax += 1;
    word578 = eax;
    word57C = ecx;
    enter(c, entry - 0x57C, 0x419CC0u, 0x8AA309u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x57C, 0xBD1510u, 0x8AA310u);  // SizedStoragePool_ReturnBlock
at8AA310:
    word4 = 0xFFFFFFFFu;
at8AA31B:
    word574 = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x574, 0xB66C00u, 0x8AA328u);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x554;
    word574 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x574, 0xB679B0u, 0x8AA344u);  // LuaObject_OpenCallFrame
    word574 = ebp;
    ecx = entry - 0x520;
    word578 = ecx;
    ebx = 2;
    ecx = entry - 0x554;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x578, 0xB677E0u, 0x8AA35Fu);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x570, 0x888D20u, 0x8AA36Eu);  // LuaTable_GetPtrField
    ecx = entry - 0x520;
    esi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, 0xB67700u, 0x8AA380u);  // LuaObject_Destruct
    word574 = 1;
    edx = entry - 0x534;
    word578 = edx;
    ecx = entry - 0x554;
    enter(c, entry - 0x578, 0xB677E0u, 0x8AA390u);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x540;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x570, 0x888760u, 0x8AA3A3u);  // LuaObject_ReadVector3
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, 0xB67700u, 0x8AA3B3u);  // LuaObject_Destruct
    x0 = {};
    ecx = entry - 0x554;
    part<u8>(word560, 3) = u8(0);
    word55C = x0.u[0];
    enter(c, entry - 0x570, 0xB663F0u, 0x8AA3CAu);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (eax != 4) goto at8AA413;
    word574 = 3;
    eax = entry - 0x534;
    word578 = eax;
    ecx = entry - 0x554;
    part<u8>(word560, 3) = u8(1);
    enter(c, entry - 0x578, 0xB677E0u, 0x8AA3E4u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x570, 0xB66270u, 0x8AA3F3u);  // LuaObject_GetNumber
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D28u));
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(u8(ebx));
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCE3D20u));
    part<float>(word55C, 0) = float(fpu.pop());
    enter(c, entry - 0x570, 0xB67700u, 0x8AA413u);  // LuaObject_Destruct
at8AA413:
    ecx = entry - 0x554;
    edi |= 0xFFFFFFFFu;
    enter(c, entry - 0x570, 0xB663F0u, 0x8AA41Fu);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (s32(eax) < 3) goto at8AA454;
    word574 = ebx;
    ecx = entry - 0x534;
    word578 = ecx;
    ecx = entry - 0x554;
    enter(c, entry - 0x578, 0xB677E0u, 0x8AA433u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x570, 0xB66290u, 0x8AA442u);  // LuaObject_GetInteger
    ecx = entry - 0x534;
    edi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, 0xB67700u, 0x8AA454u);  // LuaObject_Destruct
at8AA454:
    edx = memory<u32>(0xE188A8u);
    if (memory<u32>(edx + 0x1FE4) == ebp) goto at8AA4CE;
    { const u8 left = part<u8>(word560, 3), right = 0, result = u8(left - right); zero = result == 0; }
    word574 = edi;
    if (zero) goto at8AA49C;
    fpu.push(part<float>(word55C, 0));
    word578 = ecx;
    eax = entry - 0x540;
    part<float>(word578, 0) = float(fpu.pop());
    word57C = eax;
    ecx = entry - 0x50C;
    enter(c, entry - 0x57C, 0x888F30u, 0x8AA480u);  // position_message_construct_00888f30
    word574 = ebp;
    word578 = 1;
    word57C = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x57C, 0x77C2A0u, 0x8AA493u);  // Session_RouteMessage
    part<u8>(word4, 0) = u8(u8(ebx));
    goto at8AA511;
at8AA49C:
    ecx = entry - 0x540;
    word578 = ecx;
    ecx = entry - 0x50C;
    enter(c, entry - 0x578, 0x7EDF00u, 0x8AA4AAu);  // SessionMessage_ENTITY_RELOCATE_ConstructPosition
    word574 = ebp;
    word578 = 1;
    word57C = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x57C, 0x77C2A0u, 0x8AA4BDu);  // Session_RouteMessage
    part<u8>(word4, 0) = u8(u8(ebx));
    word50C = 0xCE4974u;
    goto at8AA511;
at8AA4CE:
    edx = edi - 1;
    if (edx > ebx) goto at8AA4E5;
    ecx = memory<u32>(esi + 0x284);
    if (ecx == ebp) goto at8AA4E5;
    word574 = edi;
    enter(c, entry - 0x574, 0x70EFD0u, 0x8AA4E5u);  // UnitGroup_ApplyFormationShape
at8AA4E5:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x118);
    ecx = entry - 0x540;
    word574 = ecx;
    ecx = esi;
    enter(c, entry - 0x574, edx, 0x8AA4F6u);
    if (part<u8>(word560, 3) == 0) goto at8AA511;
    eax = memory<u32>(esi);
    fpu.push(part<float>(word55C, 0));
    edx = memory<u32>(eax + 0x11C);
    word574 = ecx;
    ecx = esi;
    part<float>(word574, 0) = float(fpu.pop());
    enter(c, entry - 0x574, edx, 0x8AA511u);
at8AA511:
    ecx = entry - 0x554;
    enter(c, entry - 0x570, 0xB66400u, 0x8AA51Au);  // LuaObject_ResultCount
    ecx = entry - 0x554;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x570, 0xB67700u, 0x8AA52Du);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x570, 0xB669A0u, 0x8AA544u);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word570;
    eax = esi;
    esi = word56C;
    ebp = word568;
    ebx = word564;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 8AA560
// to be polished: plain form, because: plain form asked for
void enter_8AA560(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word4DC = memory<u32>(entry - 0x4DC);
    u32 &word4E0 = memory<u32>(entry - 0x4E0), &word4E4 = memory<u32>(entry - 0x4E4), &word574 = memory<u32>(entry - 0x574), &word578 = memory<u32>(entry - 0x578);
    u32 &word57C = memory<u32>(entry - 0x57C), &word580 = memory<u32>(entry - 0x580), &word584 = memory<u32>(entry - 0x584), &word588 = memory<u32>(entry - 0x588);
    u32 &word58C = memory<u32>(entry - 0x58C), &word590 = memory<u32>(entry - 0x590), &word594 = memory<u32>(entry - 0x594);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC9C9F0u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word57C = ebx;
    word580 = ebp;
    word584 = esi;
    word588 = edi;
    word58C = 1;
    ebx = ecx;
    ebp = 0;
    word590 = 0x16u;
    ecx = entry - 0x578;
    word578 = ebp;
    word574 = ebp;
    enter(c, entry - 0x590, 0x41DD40u, 0x8AA598u);  // NativeString_Resize
    edi = word574;
    if (edi == ebp) goto at8AA5C6;
    esi = word578;
    esi += 1;
    word58C = esi;
    word590 = 0xD1345Cu;  // "luaMW_PutRelTo failed:"
    word594 = edi;
    enter(c, entry - 0x594, 0xBF7680u, 0x8AA5B3u);  // _memcpy
    word58C = 1;
    word590 = esi;
    word594 = edi;
    enter(c, entry - 0x594, 0x419CC0u, 0x8AA5BFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x594, 0xBD1510u, 0x8AA5C6u);  // SizedStoragePool_ReturnBlock
at8AA5C6:
    if ((memory<u8>(0xF8812Cu) & 1) != 0) goto at8AA61B;
    memory<u32>(0xF8812Cu) |= 1;
    word58C = 0xD11294u;  // "luakod"
    ecx = entry - 0x578;
    word4 = ebp;
    enter(c, entry - 0x58C, 0x41E870u, 0x8AA5EBu);  // NativeString_Assign
    ecx = word574;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(0xF88128u) = ebp;
    if (zero) goto at8AA610;
    eax = word578;
    word58C = 1;
    eax += 1;
    word590 = eax;
    word594 = ecx;
    enter(c, entry - 0x594, 0x419CC0u, 0x8AA609u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x594, 0xBD1510u, 0x8AA610u);  // SizedStoragePool_ReturnBlock
at8AA610:
    word4 = 0xFFFFFFFFu;
at8AA61B:
    word58C = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x58C, 0xB66C00u, 0x8AA628u);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x570;
    word58C = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x58C, 0xB679B0u, 0x8AA644u);  // LuaObject_OpenCallFrame
    word58C = ebp;
    ecx = entry - 0x528;
    word590 = ecx;
    ecx = entry - 0x570;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x590, 0xB677E0u, 0x8AA65Bu);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x588, 0x888AA0u, 0x8AA66Au);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x528;
    ebp = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x588, 0xB67700u, 0x8AA67Du);  // LuaObject_Destruct
    word58C = 1;
    edx = entry - 0x55C;
    word590 = edx;
    ecx = entry - 0x570;
    enter(c, entry - 0x590, 0xB677E0u, 0x8AA68Du);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x588, 0x888AA0u, 0x8AA69Cu);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x55C;
    ebx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x588, 0xB67700u, 0x8AA6AFu);  // LuaObject_Destruct
    word58C = 2;
    eax = entry - 0x53C;
    word590 = eax;
    ecx = entry - 0x570;
    enter(c, entry - 0x590, 0xB677E0u, 0x8AA6BFu);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x548;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x588, 0x888760u, 0x8AA6D2u);  // LuaObject_ReadVector3
    ecx = entry - 0x53C;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x588, 0xB67700u, 0x8AA6E3u);  // LuaObject_Destruct
    if (memory<u8>(ebx + 0xC8) == 0) goto at8AA6FA;
    eax = ebx + 0xCC;
    word578 = eax;
    esi = eax;
    goto at8AA70D;
at8AA6FA:
    ecx = ebx;
    enter(c, entry - 0x588, 0x414DB0u, 0x8AA701u);  // EntityPose_RefreshWorld
    esi = ebx + 0xCC;
    word578 = esi;
    eax = esi;
at8AA70D:
    ecx = 0x10u;
    edi = entry - 0x514;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    if (memory<u8>(ebx + 0xC8) != 0) goto at8AA72C;
    ecx = ebx;
    enter(c, entry - 0x588, 0x414DB0u, 0x8AA728u);  // EntityPose_RefreshWorld
    eax = word578;
at8AA72C:
    word58C = eax;
    ecx = entry - 0x53C;
    word590 = ecx;
    ecx = entry - 0x548;
    enter(c, entry - 0x590, 0x4142E0u, 0x8AA73Bu);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word4E4 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word4E0 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    word4DC = x0.u[0];
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x5C);
    word58C = 6;
    ecx = ebp;
    enter(c, entry - 0x58C, eax, 0x8AA770u);
    if (u8(eax) == 0) goto at8AA790;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x5C);
    word58C = 8;
    ecx = ebp;
    enter(c, entry - 0x58C, eax, 0x8AA780u);
    if (u8(eax) != 0) goto at8AA790;
    x0 = {};
    word4E0 = x0.u[0];
at8AA790:
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x114);
    ecx = ebp;
    enter(c, entry - 0x588, eax, 0x8AA79Du);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x5C);
    word58C = 2;
    ecx = ebp;
    enter(c, entry - 0x58C, eax, 0x8AA7A9u);
    if (u8(eax) == 0) goto at8AA7B4;
    ecx = ebp;
    enter(c, entry - 0x588, 0x7788B0u, 0x8AA7B4u);  // Unit_IsFormationFollower
at8AA7B4:
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx + 0x120);
    eax = entry - 0x514;
    word58C = eax;
    ecx = ebp;
    enter(c, entry - 0x58C, edx, 0x8AA7C6u);
    ecx = entry - 0x570;
    enter(c, entry - 0x588, 0xB663F0u, 0x8AA7CFu);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (eax != 4) goto at8AA829;
    word58C = 3;
    eax = entry - 0x55C;
    word590 = eax;
    ecx = entry - 0x570;
    enter(c, entry - 0x590, 0xB677E0u, 0x8AA7E4u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x588, 0xB66270u, 0x8AA7F3u);  // LuaObject_GetNumber
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D28u));
    ecx = entry - 0x55C;
    part<u8>(word4, 0) = u8(2);
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCE3D20u));
    part<float>(word578, 0) = float(fpu.pop());
    enter(c, entry - 0x588, 0xB67700u, 0x8AA814u);  // LuaObject_Destruct
    fpu.push(part<float>(word578, 0));
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x11C);
    word58C = ecx;
    ecx = ebp;
    part<float>(word58C, 0) = float(fpu.pop());
    enter(c, entry - 0x58C, eax, 0x8AA829u);
at8AA829:
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0xD8);
    ecx = ebp;
    enter(c, entry - 0x588, eax, 0x8AA836u);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x5C);
    word58C = 2;
    ecx = ebp;
    enter(c, entry - 0x58C, eax, 0x8AA842u);
    if (u8(eax) == 0) goto at8AA899;
    ecx = ebp;
    enter(c, entry - 0x588, 0x778890u, 0x8AA84Du);  // UnitInstance_IsOccupantOwner
    if (u8(eax) == 0) goto at8AA899;
    eax = memory<u32>(ebp + 0x284);
    ebx = memory<u32>(eax + 0x4F8);
    edi = 0;
    if (s32(ebx) <= 0) goto at8AA899;
at8AA863:
    ecx = memory<u32>(ebp + 0x284);
    word58C = edi;
    enter(c, entry - 0x58C, 0x70D060u, 0x8AA86Fu);  // UnitGroup_MemberAt
    esi = eax;
    if (esi == ebp) goto at8AA892;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x118);
    word58C = 0xF87574u;
    ecx = esi;
    enter(c, entry - 0x58C, eax, 0x8AA886u);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xD8);
    ecx = esi;
    enter(c, entry - 0x588, eax, 0x8AA892u);
at8AA892:
    edi += 1;
    if (s32(edi) < s32(ebx)) goto at8AA863;
at8AA899:
    ecx = entry - 0x570;
    enter(c, entry - 0x588, 0xB66400u, 0x8AA8A2u);  // LuaObject_ResultCount
    ecx = entry - 0x570;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x588, 0xB67700u, 0x8AA8B5u);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x588, 0xB669A0u, 0x8AA8CCu);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word588;
    eax = esi;
    esi = word584;
    ebp = word580;
    ebx = word57C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x8A4300, "auto_script", "LuaBinding_PilotRetreat", GAME_MEMBER(LuaBinding_PilotRetreat)},
    {0x8A7B00, "auto_script", "LuaBinding_GetPosition", GAME_MEMBER(LuaBinding_GetPosition)},
    {0x8A9F90, "auto_script", "LuaBinding_PutTo", enter_8A9F90},
    {0x8AA260, "auto_script", "LuaBinding_PutFormationTo", enter_8AA260},
    {0x8AA560, "auto_script", "LuaBinding_PutRelTo", enter_8AA560},
};
const bool installed = install(rows);
}  // namespace
}
