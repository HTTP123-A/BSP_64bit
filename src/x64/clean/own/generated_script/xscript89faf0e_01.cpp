// xscript89faf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript89faf0e_calls.h"
#include "own/script/dead_unit.h"
#include "../auto/plain_support.h"

namespace game::xscript89faf0e {
namespace {
// 89FAF0
EntityPose* LuaBinding_SquadronSetBaseUnsupported(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_SquadronSetBaseUnsupported_failed));
    string.destroy();
    if (!(g_F87E74 & 1)) {
        global<u32>(game::exe::var::data::data_F87E74) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87E70 = 0;
        if (characters) {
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
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, fromLuaTable);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    auto* fromLuaTable2 = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 1));
    exe::LuaObject_Destruct(&luaObject3, fromLuaTable2);
    if (!::script::gone(fromLuaTable, "SquadronSetBaseUnsupported") && !::script::gone(fromLuaTable2, "SquadronSetBaseUnsupported", "the base is gone")) {
        const bool result = callVirtual<bool>(fromLuaTable2, 23, {69});
        auto* airOpsBlock = &fromLuaTable2->field_72C;
        if (!result) airOpsBlock = &fromLuaTable2->field_1188;
        exe::AirOpsBlock_PushBackB8List(airOpsBlock, fromLuaTable);
    }
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8A0A10
// to polish: block left with break
EntityPose* LuaBinding_EntityTurnToEntity(LuaBinding* self) {
    Vector3 vector3{};
    vector3.field_14 = 0;
    String string{};
    string.construct(pointer<char>(kText_luaMW_EntityTurnToEntity_failed));
    string.destroy();
    if (!(g_F87EBC & 1)) {
        global<u32>(game::exe::var::data::data_F87EBC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87EB8 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { Matrix part; u8 rest[16]; } matrix_{};
    Matrix& matrix = matrix_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &matrix.field_40);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&matrix.field_40, &luaObject, 1));
    exe::LuaObject_Destruct(&luaObject, fromLuaTable);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* fromLuaTable2 = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&matrix.field_40, &luaObject2, 0));
    s32 destruct = exe::LuaObject_Destruct(&luaObject2, fromLuaTable2);
    if (::script::gone(fromLuaTable2, "EntityTurnToEntity") || ::script::gone(fromLuaTable, "EntityTurnToEntity", "the unit to look at is gone")) {
        auto* resultCount = exe::LuaObject_ResultCount(&matrix.field_40);
        exe::LuaObject_Destruct(&matrix.field_40, resultCount);
        exe::LuaStateOwner_Close(&luaStateOwner);
        return resultCount;
    }
    if (fromLuaTable2->worldValid == 0) destruct = exe::EntityPose_RefreshWorld(fromLuaTable2, destruct);
    const s32 worldValid = fromLuaTable->worldValid;
    vector3.field_0 = fromLuaTable2->field_FC;
    vector3.field_4 = fromLuaTable2->field_100;
    vector3.field_8 = fromLuaTable2->field_104;
    if (worldValid == 0) exe::EntityPose_RefreshWorld(fromLuaTable, destruct);
    u32 value2{};
    EntityPose* dword0C{};
    do {
        vector3.field_C = fromLuaTable->field_FC - vector3.field_0;
        string.length = bitsOf(fromLuaTable->field_100 - vector3.field_4);
        vector3.field_10 = fromLuaTable->field_104 - vector3.field_8;
        vector3.field_0 = vector3.field_C;
        vector3.field_4 = floatOf(string.length);
        vector3.field_8 = vector3.field_10;
        dword0C = exe::NativeTaggedB6_ReadDword0C(&matrix.field_40);
        if (dword0C == pointer<EntityPose>(0x3)) {
            auto* argumentAt = exe::LuaObject_ArgumentAt(&matrix.field_40, &luaObject, 2);
            vector3.field_14 = 1;
            dword0C = pointer<EntityPose>(exe::LuaObject_GetBoolean(argumentAt));
            if (u8(addressOf(dword0C)) != 0) {
                value2 = 0x1000000u;
                break;
            }
        }
        value2 = 0u;
    } while (false);
    if (part<u8>(vector3.field_14, 0) & 1) exe::LuaObject_Destruct(&luaObject, dword0C);
    if (value2 >> 24 == 0u) vector3.field_4 = 0.0f;
    matrix.forward = vector3.field_C;
    matrix.field_24 = vector3.field_4;
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    matrix.field_28 = vector3.field_10;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    exe::Matrix_OrthonormalizeBasisRows(&matrix);
    struct { SessionMessage part; u8 rest[52]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    if (g_E188A8->field_1FE4 != 0 && callVirtual<bool>(fromLuaTable2, 23, {2})) {
        if (!exe::Unit_IsFormationFollower(fromLuaTable2)) {
            string.length = bitsOf(-exe::Vector3_CompassHeading(&vector3));
            exe::Session_RouteMessage(fromLuaTable2, exe::SessionMessage_ENTITY_RELOCATE_ConstructHeading(&sessionMessage, string.length, 0), 1, 0);
        }
    }
    else {
        s32 result = callVirtual<s32>(fromLuaTable2, 23, {24});
        if (u8(result) == 0) {
            const s32 result2 = callVirtual<s32>(fromLuaTable2, 23, {6});
            if (u8(result2) == 0) {
                if (fromLuaTable2->worldValid == 0) exe::EntityPose_RefreshWorld(fromLuaTable2, result2);
                matrix.place = fromLuaTable2->field_FC;
                matrix.field_34 = fromLuaTable2->field_100;
                matrix.field_38 = fromLuaTable2->field_104;
                callVirtual(fromLuaTable2, 34, {&matrix});
            }
            else {
                if (fromLuaTable2->worldValid == 0) exe::EntityPose_RefreshWorld(fromLuaTable2, result2);
                matrix.place = fromLuaTable2->field_FC;
                matrix.field_34 = fromLuaTable2->field_100;
                matrix.field_38 = fromLuaTable2->field_104;
                callVirtual(fromLuaTable2, 34, {&matrix});
                exe::function_C336C0(&sessionMessage, &matrix);
                auto* partsObject = exe::UnitInstance_GetPartsObject(fromLuaTable2);
                exe::function_C56CF0(partsObject->field_2C, &sessionMessage);
            }
        }
        else {
            auto* p = &fromLuaTable2->field_3D0;
            for (s32 i = 0; i < fromLuaTable2->field_3CC; ++i) {
                auto* entityPose = u32(i) > 4u ? nullptr : p[i].get();
                if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result);
                matrix.place = entityPose->field_FC;
                matrix.field_34 = entityPose->field_100;
                matrix.field_38 = entityPose->field_104;
                result = callVirtual<s32>(entityPose, 34, {&matrix});
            }
        }
    }
    auto* resultCount = exe::LuaObject_ResultCount(&matrix.field_40);
    exe::LuaObject_Destruct(&matrix.field_40, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8A0F10
// to be polished: plain form, because: plain form asked for
void enter_8A0F10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word54C = memory<u32>(entry - 0x54C);
    u32 &word550 = memory<u32>(entry - 0x550), &word554 = memory<u32>(entry - 0x554), &word558 = memory<u32>(entry - 0x558), &word55C = memory<u32>(entry - 0x55C);
    u32 &word560 = memory<u32>(entry - 0x560), &word564 = memory<u32>(entry - 0x564), &word568 = memory<u32>(entry - 0x568), &word56C = memory<u32>(entry - 0x56C);
    u32 &word570 = memory<u32>(entry - 0x570), &word574 = memory<u32>(entry - 0x574), &word578 = memory<u32>(entry - 0x578), &word57C = memory<u32>(entry - 0x57C);
    u32 &word580 = memory<u32>(entry - 0x580), &word584 = memory<u32>(entry - 0x584), &word588 = memory<u32>(entry - 0x588), &word58C = memory<u32>(entry - 0x58C);
    u32 &word590 = memory<u32>(entry - 0x590), &word594 = memory<u32>(entry - 0x594), &word598 = memory<u32>(entry - 0x598), &word59C = memory<u32>(entry - 0x59C);
    u32 &word5A0 = memory<u32>(entry - 0x5A0), &word5A4 = memory<u32>(entry - 0x5A4), &word5A8 = memory<u32>(entry - 0x5A8), &word5AC = memory<u32>(entry - 0x5AC);
    u32 &word5B0 = memory<u32>(entry - 0x5B0), &word5B4 = memory<u32>(entry - 0x5B4), &word5B8 = memory<u32>(entry - 0x5B8), &word5BC = memory<u32>(entry - 0x5BC);
    u32 &word5C0 = memory<u32>(entry - 0x5C0), &word5C4 = memory<u32>(entry - 0x5C4), &word5C8 = memory<u32>(entry - 0x5C8);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_LuaBinding_EntityTurnToPosition;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word5B0 = ebx;
    word5B4 = ebp;
    word5B8 = esi;
    word5BC = edi;
    ebp = 0;
    esi = 1;
    word5C0 = esi;
    ebx = ecx;
    word590 = ebp;
    word5C4 = 0x22u;
    ecx = entry - 0x5A8;
    word5A8 = ebp;
    word5A4 = ebp;
    enter(c, entry - 0x5C4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x40);  // NativeString_Resize
    edi = word5A4;
    if (edi == ebp) goto at8A0F7F;
    ebp = word5A8;
    ebp += 1;
    word5C0 = ebp;
    word5C4 = game::exe::var::text::luaMW_EntityTurnToPosition_failed;  // "luaMW_EntityTurnToPosition failed:"
    word5C8 = edi;
    enter(c, entry - 0x5C8, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x5B);  // _memcpy
    word5C0 = esi;
    word5C4 = ebp;
    word5C8 = edi;
    enter(c, entry - 0x5C8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x66);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x6D);  // SizedStoragePool_ReturnBlock
    ebp = 0;
at8A0F7F:
    if ((memory<u8>(game::exe::var::data::data_F87EC4) & 1) != 0) goto at8A0FD2;
    memory<u32>(game::exe::var::data::data_F87EC4) |= esi;
    word5C0 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x5A8;
    word4 = ebp;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x93);  // NativeString_Assign
    ecx = word5A4;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F87EC0) = ebp;
    if (zero) goto at8A0FC7;
    eax = word5A8;
    word5C0 = esi;
    eax += 1;
    word5C4 = eax;
    word5C8 = ecx;
    enter(c, entry - 0x5C8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0xB0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0xB7);  // SizedStoragePool_ReturnBlock
at8A0FC7:
    word4 = 0xFFFFFFFFu;
at8A0FD2:
    word5C0 = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x5C0, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0xCF);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x548;
    word5C0 = eax;
    ecx = entry - 0x4D4;
    word4 = esi;
    enter(c, entry - 0x5C0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0xE7);  // LuaObject_OpenCallFrame
    word5C0 = ebp;
    ecx = entry - 0x520;
    word5C4 = ecx;
    ebx = 2;
    ecx = entry - 0x548;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C4, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x105);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x5BC, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x114);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x520;
    edi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5BC, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x129);  // LuaObject_Destruct
    word5C0 = esi;
    edx = entry - 0x534;
    word5C4 = edx;
    ecx = entry - 0x548;
    enter(c, entry - 0x5C4, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x13B);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x5A0;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x5BC, game::exe::fn::script::BSP_LuaObject_ReadVector3, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x14E);  // LuaObject_ReadVector3
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5BC, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x161);  // LuaObject_Destruct
    if (memory<u8>(edi + 0xC8) != 0) goto at8A1081;
    ecx = edi;
    enter(c, entry - 0x5BC, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x171);  // EntityPose_RefreshWorld
at8A1081:
    fpu.push(part<float>(word5A0, 0));
    ecx = entry - 0x548;
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    part<float>(word594, 0) = float(fpu.pop());
    fpu.push(part<float>(word59C, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x100));
    part<float>(word5A8, 0) = float(fpu.pop());
    fpu.push(part<float>(word598, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    part<float>(word58C, 0) = float(fpu.pop());
    fpu.push(part<float>(word594, 0));
    part<float>(word5A0, 0) = float(fpu.pop());
    fpu.push(part<float>(word5A8, 0));
    part<float>(word59C, 0) = float(fpu.pop());
    fpu.push(part<float>(word58C, 0));
    part<float>(word598, 0) = float(fpu.pop());
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x1BC);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (eax != 3) goto at8A10FF;
    word5C0 = ebx;
    eax = entry - 0x534;
    word5C4 = eax;
    ecx = entry - 0x548;
    enter(c, entry - 0x5C4, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x1D3);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    word590 = esi;
    enter(c, entry - 0x5BC, game::exe::fn::mission::yesNo, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x1E6);  // LuaObject_GetBoolean
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    part<u8>(word5AC, 3) = u8(1);
    if (!zero) goto at8A1104;
at8A10FF:
    part<u8>(word5AC, 3) = u8(0);
at8A1104:
    { const u8 result = u8(part<u8>(word590, 0) & 1); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at8A111E;
    ecx = entry - 0x534;
    enter(c, entry - 0x5BC, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x20E);  // LuaObject_Destruct
at8A111E:
    { const u8 left = part<u8>(word5AC, 3), right = 0, result = u8(left - right); zero = result == 0; }
    x0 = {};
    if (!zero) goto at8A112E;
    word59C = x0.u[0];
at8A112E:
    { const u32 bits = word594; x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    word568 = x2.u[0];
    { const u32 bits = word59C; x2 = {}; x2.u[0] = bits; }
    word564 = x2.u[0];
    { const u32 bits = word58C; x2 = {}; x2.u[0] = bits; }
    ecx = entry - 0x588;
    word588 = x1.u[0];
    word584 = x0.u[0];
    word580 = x0.u[0];
    word57C = x0.u[0];
    word56C = x0.u[0];
    word55C = x0.u[0];
    word558 = x0.u[0];
    word554 = x0.u[0];
    word550 = x0.u[0];
    word54C = x1.u[0];
    word560 = x2.u[0];
    word578 = x0.u[0];
    word574 = x1.u[0];
    word570 = x0.u[0];
    enter(c, entry - 0x5BC, game::exe::fn::math::makeSquare, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x2A1);  // Matrix_OrthonormalizeBasisRows
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(ecx + 0x1FE4) == ebp) goto at8A121E;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word5C0 = ebx;
    ecx = edi;
    enter(c, entry - 0x5C0, eax, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x2B9);
    if (u8(eax) == 0) goto at8A121E;
    ecx = edi;
    enter(c, entry - 0x5BC, game::exe::fn::unit::isFormationFollower, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x2C4);  // Unit_IsFormationFollower
    if (u8(eax) != 0) goto at8A137A;
    ecx = entry - 0x5A0;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_Vector3_CompassHeading, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x2D5);  // Vector3_CompassHeading
    fpu[0] = -fpu[0];
    word5C0 = ebp;
    part<float>(word5A8, 0) = float(fpu.pop());
    fpu.push(part<float>(word5A8, 0));
    word5C4 = ecx;
    ecx = entry - 0x50C;
    part<float>(word5C4, 0) = float(fpu.pop());
    enter(c, entry - 0x5C4, game::exe::fn::place::sendHeading, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x2F0);  // SessionMessage_ENTITY_RELOCATE_ConstructHeading
    word5C0 = ebp;
    word5C4 = esi;
    word5C8 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x5C8, game::exe::fn::message::sendToHost, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x302);  // Session_RouteMessage
    part<u8>(word4, 0) = u8(u8(ebx));
    goto at8A137A;
at8A121E:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word5C0 = 0x18u;
    ecx = edi;
    enter(c, entry - 0x5C0, eax, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x319);
    if (u8(eax) == 0) goto at8A12A9;
    if (s32(memory<u32>(edi + 0x3CC)) <= 0) goto at8A137A;
    ebx = edi + 0x3D0;
at8A1240:
    if (ebp > 4) goto at8A1249;
    esi = memory<u32>(ebx);
    goto at8A124B;
at8A1249:
    esi = 0;
at8A124B:
    if (memory<u8>(esi + 0xC8) != 0) goto at8A125B;
    ecx = esi;
    enter(c, entry - 0x5BC, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x34B);  // EntityPose_RefreshWorld
at8A125B:
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    word558 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    word554 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x104); x0 = {}; x0.u[0] = bits; }
    word550 = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x88);
    eax = entry - 0x588;
    word5C0 = eax;
    ecx = esi;
    enter(c, entry - 0x5C0, edx, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x386);
    ebp += 1;
    ebx += 4;
    if (s32(ebp) < s32(memory<u32>(edi + 0x3CC))) goto at8A1240;
    goto at8A137A;
at8A12A9:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    word5C0 = 6;
    ecx = edi;
    enter(c, entry - 0x5C0, edx, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x3A4);
    if (u8(eax) == 0) goto at8A132F;
    if (memory<u8>(edi + 0xC8) != 0) goto at8A12C8;
    ecx = edi;
    enter(c, entry - 0x5BC, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x3B8);  // EntityPose_RefreshWorld
at8A12C8:
    { const u32 bits = memory<u32>(edi + 0xFC); x0 = {}; x0.u[0] = bits; }
    word558 = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x100); x0 = {}; x0.u[0] = bits; }
    word554 = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x104); x0 = {}; x0.u[0] = bits; }
    word550 = x0.u[0];
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x88);
    ecx = entry - 0x588;
    word5C0 = ecx;
    ecx = edi;
    enter(c, entry - 0x5C0, edx, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x3F3);
    eax = entry - 0x588;
    word5C0 = eax;
    ecx = entry - 0x50C;
    enter(c, entry - 0x5C0, game::exe::fn::planes::makePhysicsPose, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x404);
    ecx = edi;
    enter(c, entry - 0x5BC, game::exe::fn::unitInstance::getPartsObject, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x40B);  // UnitInstance_GetPartsObject
    eax = memory<u32>(eax + 0x2C);
    ecx = entry - 0x50C;
    word5C0 = ecx;
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::planes::setPhysicsPose, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x41D);
    goto at8A137A;
at8A132F:
    if (memory<u8>(edi + 0xC8) != 0) goto at8A133F;
    ecx = edi;
    enter(c, entry - 0x5BC, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x42F);  // EntityPose_RefreshWorld
at8A133F:
    { const u32 bits = memory<u32>(edi + 0xFC); x0 = {}; x0.u[0] = bits; }
    word558 = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x100); x0 = {}; x0.u[0] = bits; }
    word554 = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x104); x0 = {}; x0.u[0] = bits; }
    word550 = x0.u[0];
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x88);
    eax = entry - 0x588;
    word5C0 = eax;
    ecx = edi;
    enter(c, entry - 0x5C0, edx, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x46A);
at8A137A:
    ecx = entry - 0x548;
    enter(c, entry - 0x5BC, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x473);  // LuaObject_ResultCount
    ecx = entry - 0x548;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x5BC, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x486);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x5BC, game::exe::fn::mission::endScripts, game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition + 0x49D);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word5BC;
    eax = esi;
    esi = word5B8;
    ebp = word5B4;
    ebx = word5B0;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_SquadronSetBaseUnsupported), "auto_script", "LuaBinding_SquadronSetBaseUnsupported", GAME_MEMBER(LuaBinding_SquadronSetBaseUnsupported)},
    {EXE_ROW(fn::script::LuaBinding_EntityTurnToEntity), "auto_script", "LuaBinding_EntityTurnToEntity", GAME_MEMBER(LuaBinding_EntityTurnToEntity)},
    {s32(game::exe::fn::camera::BSP_LuaBinding_EntityTurnToPosition), "auto_script", "LuaBinding_EntityTurnToPosition", enter_8A0F10},
};
const bool installed = install(rows);
}  // namespace
}
