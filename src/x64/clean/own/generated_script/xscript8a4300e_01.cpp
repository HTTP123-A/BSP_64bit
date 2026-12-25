// xscript8a4300e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "own/script/dead_unit.h"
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
        global<u32>(game::exe::var::data::data_F87F9C) |= 1;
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
    if (::script::gone(fromLuaTable, "PilotRetreat")) {
        auto* resultCount = exe::LuaObject_ResultCount(&local.field_18);
        exe::LuaObject_Destruct(&local.field_18, resultCount);
        exe::LuaStateOwner_Close(&luaStateOwner);
        return resultCount;
    }
    const s32 value_54 = fromLuaTable->field_54;
    if (fromLuaTable->worldValid == 0) exe::EntityPose_RefreshWorld(fromLuaTable, destruct);
    auto* closestBorderZone = exe::World_FindClosestBorderZone(g_E188A8, &fromLuaTable->field_FC, value_54, 0, 0);
    if (::script::gone(closestBorderZone, "PilotRetreat", "the map has no way out")) {
        auto* resultCount = exe::LuaObject_ResultCount(&local.field_18);
        exe::LuaObject_Destruct(&local.field_18, resultCount);
        exe::LuaStateOwner_Close(&luaStateOwner);
        return resultCount;
    }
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
    exe::Entity_IssueCommand(fromLuaTable, game::exe::var::ai::returnToMap, &local, 1);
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
        global<u32>(game::exe::var::data::data_F88094) |= 1;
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
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0));
    exe::LuaObject_Destruct(&luaObject3, fromLuaTable);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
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
    word8 = game::exe::fn::eh::BSP_LuaBinding_PutTo;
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
    enter(c, entry - 0x578, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x38);  // NativeString_Resize
    edi = word558;
    if (edi == ebp) goto at8A9FF6;
    esi = word55C;
    esi += 1;
    word574 = esi;
    word578 = game::exe::var::text::luaMW_PutTo_failed;  // "luaMW_PutTo failed:"
    word57C = edi;
    enter(c, entry - 0x57C, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x53);  // _memcpy
    word574 = 1;
    word578 = esi;
    word57C = edi;
    enter(c, entry - 0x57C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x57C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x66);  // SizedStoragePool_ReturnBlock
at8A9FF6:
    edi |= 0xFFFFFFFFu;
    if ((memory<u8>(game::exe::var::data::data_F8811C) & 1) != 0) goto at8AA04A;
    memory<u32>(game::exe::var::data::data_F8811C) |= 1;
    word574 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x55C;
    word4 = ebp;
    enter(c, entry - 0x574, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x8E);  // NativeString_Assign
    ecx = word558;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F88118) = ebp;
    if (zero) goto at8AA043;
    eax = word55C;
    word574 = 1;
    eax += 1;
    word578 = eax;
    word57C = ecx;
    enter(c, entry - 0x57C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0xAC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x57C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0xB3);  // SizedStoragePool_ReturnBlock
at8AA043:
    word4 = edi;
at8AA04A:
    word574 = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x574, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0xC7);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x554;
    word574 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x574, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0xE3);  // LuaObject_OpenCallFrame
    word574 = ebp;
    ecx = entry - 0x520;
    word578 = ecx;
    ebx = 2;
    ecx = entry - 0x554;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x578, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0xFE);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x570, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x10D);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x520;
    esi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x11F);  // LuaObject_Destruct
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word574 = ebx;
    ecx = esi;
    enter(c, entry - 0x574, eax, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x129);
    if (u8(eax) == 0) goto at8AA0C4;
    ecx = esi;
    enter(c, entry - 0x570, game::exe::fn::unit::isFormationFollower, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x134);  // Unit_IsFormationFollower
at8AA0C4:
    word574 = 1;
    ecx = entry - 0x534;
    word578 = ecx;
    ecx = entry - 0x554;
    enter(c, entry - 0x578, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x144);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x540;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x570, game::exe::fn::script::BSP_LuaObject_ReadVector3, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x157);  // LuaObject_ReadVector3
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x167);  // LuaObject_Destruct
    x0 = {};
    ecx = entry - 0x554;
    part<u8>(word560, 3) = u8(0);
    word55C = x0.u[0];
    enter(c, entry - 0x570, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x17E);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (eax != 3) goto at8AA156;
    word574 = ebx;
    edx = entry - 0x534;
    word578 = edx;
    ecx = entry - 0x554;
    part<u8>(word560, 3) = u8(1);
    enter(c, entry - 0x578, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x197);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x570, game::exe::fn::scriptArgs::toNumber, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x1A6);  // LuaObject_GetNumber
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(u8(ebx));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    part<float>(word55C, 0) = float(fpu.pop());
    enter(c, entry - 0x570, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x1C6);  // LuaObject_Destruct
at8AA156:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word574 = ebx;
    ecx = esi;
    enter(c, entry - 0x574, edx, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x1D0);
    if (u8(eax) == 0) goto at8AA1DD;
    eax = memory<u32>(game::exe::var::theGame);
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
    enter(c, entry - 0x57C, game::exe::fn::other::position_message_construct_00888f30, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x1FF);  // position_message_construct_00888f30
    word574 = ebp;
    word578 = 1;
    word57C = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x57C, game::exe::fn::message::sendToHost, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x212);  // Session_RouteMessage
    part<u8>(word4, 0) = u8(u8(ebx));
    goto at8AA209;
at8AA1AB:
    edx = entry - 0x540;
    word578 = edx;
    ecx = entry - 0x50C;
    enter(c, entry - 0x578, game::exe::fn::message::constructPlace, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x229);  // SessionMessage_ENTITY_RELOCATE_ConstructPosition
    word574 = ebp;
    word578 = 1;
    word57C = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x57C, game::exe::fn::message::sendToHost, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x23C);  // Session_RouteMessage
    part<u8>(word4, 0) = u8(u8(ebx));
    word50C = game::exe::vtable::Message;
    goto at8AA209;
at8AA1DD:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x118);
    ecx = entry - 0x540;
    word574 = ecx;
    ecx = esi;
    enter(c, entry - 0x574, edx, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x25E);
    if (part<u8>(word560, 3) == 0) goto at8AA209;
    eax = memory<u32>(esi);
    fpu.push(part<float>(word55C, 0));
    edx = memory<u32>(eax + 0x11C);
    word574 = ecx;
    ecx = esi;
    part<float>(word574, 0) = float(fpu.pop());
    enter(c, entry - 0x574, edx, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x279);
at8AA209:
    ecx = entry - 0x554;
    enter(c, entry - 0x570, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x282);  // LuaObject_ResultCount
    ecx = entry - 0x554;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x570, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x295);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = edi;
    enter(c, entry - 0x570, game::exe::fn::mission::endScripts, game::exe::fn::camera::BSP_LuaBinding_PutTo + 0x2A8);  // LuaStateOwner_Close_00b669a0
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
    word8 = game::exe::fn::eh::BSP_LuaBinding_PutFormationTo;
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
    enter(c, entry - 0x578, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x38);  // NativeString_Resize
    edi = word558;
    if (edi == ebp) goto at8AA2C6;
    esi = word55C;
    esi += 1;
    word574 = esi;
    word578 = game::exe::var::text::luaMW_PutFormationTo_failed;  // "luaMW_PutFormationTo failed:"
    word57C = edi;
    enter(c, entry - 0x57C, game::exe::fn::other::memcpy, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x53);  // _memcpy
    word574 = 1;
    word578 = esi;
    word57C = edi;
    enter(c, entry - 0x57C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x57C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x66);  // SizedStoragePool_ReturnBlock
at8AA2C6:
    if ((memory<u8>(game::exe::var::data::data_F88124) & 1) != 0) goto at8AA31B;
    memory<u32>(game::exe::var::data::data_F88124) |= 1;
    word574 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x55C;
    word4 = ebp;
    enter(c, entry - 0x574, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x8B);  // NativeString_Assign
    ecx = word558;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F88120) = ebp;
    if (zero) goto at8AA310;
    eax = word55C;
    word574 = 1;
    eax += 1;
    word578 = eax;
    word57C = ecx;
    enter(c, entry - 0x57C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0xA9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x57C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0xB0);  // SizedStoragePool_ReturnBlock
at8AA310:
    word4 = 0xFFFFFFFFu;
at8AA31B:
    word574 = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x574, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0xC8);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x554;
    word574 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x574, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0xE4);  // LuaObject_OpenCallFrame
    word574 = ebp;
    ecx = entry - 0x520;
    word578 = ecx;
    ebx = 2;
    ecx = entry - 0x554;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x578, game::exe::fn::scriptArgs::argument, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0xFF);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x570, game::exe::fn::script::BSP_LuaTable_GetPtrField, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x10E);  // LuaTable_GetPtrField
    ecx = entry - 0x520;
    esi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x120);  // LuaObject_Destruct
    word574 = 1;
    edx = entry - 0x534;
    word578 = edx;
    ecx = entry - 0x554;
    enter(c, entry - 0x578, game::exe::fn::scriptArgs::argument, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x130);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x540;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x570, game::exe::fn::script::BSP_LuaObject_ReadVector3, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x143);  // LuaObject_ReadVector3
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x153);  // LuaObject_Destruct
    x0 = {};
    ecx = entry - 0x554;
    part<u8>(word560, 3) = u8(0);
    word55C = x0.u[0];
    enter(c, entry - 0x570, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x16A);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (eax != 4) goto at8AA413;
    word574 = 3;
    eax = entry - 0x534;
    word578 = eax;
    ecx = entry - 0x554;
    part<u8>(word560, 3) = u8(1);
    enter(c, entry - 0x578, game::exe::fn::scriptArgs::argument, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x184);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x570, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x193);  // LuaObject_GetNumber
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(u8(ebx));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    part<float>(word55C, 0) = float(fpu.pop());
    enter(c, entry - 0x570, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x1B3);  // LuaObject_Destruct
at8AA413:
    ecx = entry - 0x554;
    edi |= 0xFFFFFFFFu;
    enter(c, entry - 0x570, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x1BF);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (s32(eax) < 3) goto at8AA454;
    word574 = ebx;
    ecx = entry - 0x534;
    word578 = ecx;
    ecx = entry - 0x554;
    enter(c, entry - 0x578, game::exe::fn::scriptArgs::argument, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x1D3);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x570, game::exe::fn::scriptArgs::toInteger, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x1E2);  // LuaObject_GetInteger
    ecx = entry - 0x534;
    edi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x570, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x1F4);  // LuaObject_Destruct
at8AA454:
    edx = memory<u32>(game::exe::var::theGame);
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
    enter(c, entry - 0x57C, game::exe::fn::other::position_message_construct_00888f30, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x220);  // position_message_construct_00888f30
    word574 = ebp;
    word578 = 1;
    word57C = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x57C, game::exe::fn::message::sendToHost, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x233);  // Session_RouteMessage
    part<u8>(word4, 0) = u8(u8(ebx));
    goto at8AA511;
at8AA49C:
    ecx = entry - 0x540;
    word578 = ecx;
    ecx = entry - 0x50C;
    enter(c, entry - 0x578, game::exe::fn::message::constructPlace, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x24A);  // SessionMessage_ENTITY_RELOCATE_ConstructPosition
    word574 = ebp;
    word578 = 1;
    word57C = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x57C, game::exe::fn::message::sendToHost, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x25D);  // Session_RouteMessage
    part<u8>(word4, 0) = u8(u8(ebx));
    word50C = game::exe::vtable::Message;
    goto at8AA511;
at8AA4CE:
    edx = edi - 1;
    if (edx > ebx) goto at8AA4E5;
    ecx = ::units::roleOf(esi).group;
    if (ecx == ebp) goto at8AA4E5;
    word574 = edi;
    enter(c, entry - 0x574, game::exe::fn::unitGroup::applyFormationShape, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x285);  // UnitGroup_ApplyFormationShape
at8AA4E5:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x118);
    ecx = entry - 0x540;
    word574 = ecx;
    ecx = esi;
    enter(c, entry - 0x574, edx, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x296);
    if (part<u8>(word560, 3) == 0) goto at8AA511;
    eax = memory<u32>(esi);
    fpu.push(part<float>(word55C, 0));
    edx = memory<u32>(eax + 0x11C);
    word574 = ecx;
    ecx = esi;
    part<float>(word574, 0) = float(fpu.pop());
    enter(c, entry - 0x574, edx, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x2B1);
at8AA511:
    ecx = entry - 0x554;
    enter(c, entry - 0x570, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x2BA);  // LuaObject_ResultCount
    ecx = entry - 0x554;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x570, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x2CD);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x570, game::exe::fn::mission::endScripts, game::exe::fn::ai::BSP_LuaBinding_PutFormationTo + 0x2E4);  // LuaStateOwner_Close_00b669a0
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
    word8 = game::exe::fn::eh::BSP_LuaBinding_PutRelTo;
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
    enter(c, entry - 0x590, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x38);  // NativeString_Resize
    edi = word574;
    if (edi == ebp) goto at8AA5C6;
    esi = word578;
    esi += 1;
    word58C = esi;
    word590 = game::exe::var::text::luaMW_PutRelTo_failed;  // "luaMW_PutRelTo failed:"
    word594 = edi;
    enter(c, entry - 0x594, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x53);  // _memcpy
    word58C = 1;
    word590 = esi;
    word594 = edi;
    enter(c, entry - 0x594, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x594, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x66);  // SizedStoragePool_ReturnBlock
at8AA5C6:
    if ((memory<u8>(game::exe::var::data::data_F8812C) & 1) != 0) goto at8AA61B;
    memory<u32>(game::exe::var::data::data_F8812C) |= 1;
    word58C = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x578;
    word4 = ebp;
    enter(c, entry - 0x58C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x8B);  // NativeString_Assign
    ecx = word574;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F88128) = ebp;
    if (zero) goto at8AA610;
    eax = word578;
    word58C = 1;
    eax += 1;
    word590 = eax;
    word594 = ecx;
    enter(c, entry - 0x594, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0xA9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x594, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0xB0);  // SizedStoragePool_ReturnBlock
at8AA610:
    word4 = 0xFFFFFFFFu;
at8AA61B:
    word58C = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x58C, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0xC8);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x570;
    word58C = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x58C, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0xE4);  // LuaObject_OpenCallFrame
    word58C = ebp;
    ecx = entry - 0x528;
    word590 = ecx;
    ecx = entry - 0x570;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x590, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0xFB);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x588, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x10A);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x528;
    ebp = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x588, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x11D);  // LuaObject_Destruct
    word58C = 1;
    edx = entry - 0x55C;
    word590 = edx;
    ecx = entry - 0x570;
    enter(c, entry - 0x590, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x12D);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x588, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x13C);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x55C;
    ebx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x588, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x14F);  // LuaObject_Destruct
    word58C = 2;
    eax = entry - 0x53C;
    word590 = eax;
    ecx = entry - 0x570;
    enter(c, entry - 0x590, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x15F);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x548;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x588, game::exe::fn::script::BSP_LuaObject_ReadVector3, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x172);  // LuaObject_ReadVector3
    ecx = entry - 0x53C;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x588, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x183);  // LuaObject_Destruct
    if (memory<u8>(ebx + 0xC8) == 0) goto at8AA6FA;
    eax = ebx + 0xCC;
    word578 = eax;
    esi = eax;
    goto at8AA70D;
at8AA6FA:
    ecx = ebx;
    enter(c, entry - 0x588, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x1A1);  // EntityPose_RefreshWorld
    esi = ebx + 0xCC;
    word578 = esi;
    eax = esi;
at8AA70D:
    ecx = 0x10u;
    edi = entry - 0x514;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    if (memory<u8>(ebx + 0xC8) != 0) goto at8AA72C;
    ecx = ebx;
    enter(c, entry - 0x588, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x1C8);  // EntityPose_RefreshWorld
    eax = word578;
at8AA72C:
    word58C = eax;
    ecx = entry - 0x53C;
    word590 = ecx;
    ecx = entry - 0x548;
    enter(c, entry - 0x590, game::exe::fn::ship::showImpact, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x1DB);  // Vector3f_TransformAffinePoint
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
    enter(c, entry - 0x58C, eax, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x210);
    if (u8(eax) == 0) goto at8AA790;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x5C);
    word58C = 8;
    ecx = ebp;
    enter(c, entry - 0x58C, eax, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x220);
    if (u8(eax) != 0) goto at8AA790;
    x0 = {};
    word4E0 = x0.u[0];
at8AA790:
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x114);
    ecx = ebp;
    enter(c, entry - 0x588, eax, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x23D);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x5C);
    word58C = 2;
    ecx = ebp;
    enter(c, entry - 0x58C, eax, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x249);
    if (u8(eax) == 0) goto at8AA7B4;
    ecx = ebp;
    enter(c, entry - 0x588, game::exe::fn::unit::isFormationFollower, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x254);  // Unit_IsFormationFollower
at8AA7B4:
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx + 0x120);
    eax = entry - 0x514;
    word58C = eax;
    ecx = ebp;
    enter(c, entry - 0x58C, edx, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x266);
    ecx = entry - 0x570;
    enter(c, entry - 0x588, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x26F);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (eax != 4) goto at8AA829;
    word58C = 3;
    eax = entry - 0x55C;
    word590 = eax;
    ecx = entry - 0x570;
    enter(c, entry - 0x590, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x284);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x588, game::exe::fn::scriptArgs::toNumber, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x293);  // LuaObject_GetNumber
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    ecx = entry - 0x55C;
    part<u8>(word4, 0) = u8(2);
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    part<float>(word578, 0) = float(fpu.pop());
    enter(c, entry - 0x588, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x2B4);  // LuaObject_Destruct
    fpu.push(part<float>(word578, 0));
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x11C);
    word58C = ecx;
    ecx = ebp;
    part<float>(word58C, 0) = float(fpu.pop());
    enter(c, entry - 0x58C, eax, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x2C9);
at8AA829:
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0xD8);
    ecx = ebp;
    enter(c, entry - 0x588, eax, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x2D6);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x5C);
    word58C = 2;
    ecx = ebp;
    enter(c, entry - 0x58C, eax, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x2E2);
    if (u8(eax) == 0) goto at8AA899;
    ecx = ebp;
    enter(c, entry - 0x588, game::exe::fn::entity::isOccupantOwner, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x2ED);  // UnitInstance_IsOccupantOwner
    if (u8(eax) == 0) goto at8AA899;
    eax = ::units::roleOf(ebp).group;
    ebx = memory<u32>(eax + 0x4F8);
    edi = 0;
    if (s32(ebx) <= 0) goto at8AA899;
at8AA863:
    ecx = ::units::roleOf(ebp).group;
    word58C = edi;
    enter(c, entry - 0x58C, game::exe::fn::unitGroup::memberAt, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x30F);  // UnitGroup_MemberAt
    esi = eax;
    if (esi == ebp) goto at8AA892;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x118);
    word58C = game::exe::var::nowhere;
    ecx = esi;
    enter(c, entry - 0x58C, eax, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x326);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xD8);
    ecx = esi;
    enter(c, entry - 0x588, eax, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x332);
at8AA892:
    edi += 1;
    if (s32(edi) < s32(ebx)) goto at8AA863;
at8AA899:
    ecx = entry - 0x570;
    enter(c, entry - 0x588, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x342);  // LuaObject_ResultCount
    ecx = entry - 0x570;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x588, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x355);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x588, game::exe::fn::mission::endScripts, game::exe::fn::camera::BSP_LuaBinding_PutRelTo + 0x36C);  // LuaStateOwner_Close_00b669a0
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
    {EXE_ROW(fn::script::LuaBinding_PilotRetreat), "auto_script", "LuaBinding_PilotRetreat", GAME_MEMBER(LuaBinding_PilotRetreat)},
    {EXE_ROW(fn::script::LuaBinding_GetPosition), "auto_script", "LuaBinding_GetPosition", GAME_MEMBER(LuaBinding_GetPosition)},
    {s32(game::exe::fn::camera::BSP_LuaBinding_PutTo), "auto_script", "LuaBinding_PutTo", enter_8A9F90},
    {s32(game::exe::fn::ai::BSP_LuaBinding_PutFormationTo), "auto_script", "LuaBinding_PutFormationTo", enter_8AA260},
    {s32(game::exe::fn::camera::BSP_LuaBinding_PutRelTo), "auto_script", "LuaBinding_PutRelTo", enter_8AA560},
};
const bool installed = install(rows);
}  // namespace
}
