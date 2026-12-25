// xscript898490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript898490e_calls.h"
#include "own/script/dead_unit.h"
#include "../auto/plain_support.h"

namespace game::xscript898490e {
namespace {
// 898490
// to polish: 3 places without a name
char* LuaBinding_ClearThink(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_ClearThink_failed));
    string.destroy();
    if (!(g_F87C74 & 1)) {
        global<u32>(game::exe::var::data::data_F87C74) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87C70 = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    LuaObject luaObject{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    LuaObject luaObject2{};
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, fromLuaTable);
    if (!::script::gone(fromLuaTable, "ClearThink")) {
        const s32 value = at<s32>(fromLuaTable, 472);
        if (value != 0) {
            exe::free(value);
            at<s32>(fromLuaTable, 472) = 0;
        }
        fromLuaTable[476] = 0;
    }
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 898750
// to polish: 6 places without a name
char* LuaBinding_CreateScript(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_CreateScript_failed));
    string.destroy();
    if (!(g_F87C84 & 1)) {
        global<u32>(game::exe::var::data::data_F87C84) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87C80 = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    Object_6 local{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &local.field_40);
    auto* new_ = exe::operator_new(484);
    std::memset(new_, 0, 484u);
    string.length = addressOf(new_);
    if (!new_) {
        new_ = nullptr;
    }
    else {
        exe::GameEntity_Construct(new_, 0, 0);
        at<s32>(new_, 0) = kTable_LuaBinding;
        at<s32>(&new_->field_1, 15) = kTable_LuaBinding_;
        at<s32>(&new_->field_1, 35) = kTable_LuaBinding__;
        at<s32>(&new_->field_1, 367) = kTable_LuaBinding___;
        at<s32>(&new_->field_1, 195) = 3;
    }
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    callVirtual(new_, 38, {0, g_E188A8->field_19CC, &local});
    exe::SentityInitNow(new_, 0);
    s32 value{};
    if (exe::LuaStateOwner_GetTop(&luaStateOwner) <= 1) {
        value = 0;
    }
    else {
        value = 2;
    }
    LuaObject luaObject{};
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&local.field_40, &luaObject, 0)));
    exe::MissionEntity_RegisterLuaScript(new_, 4, &string, 0, value, -1);
    auto* characters2 = string.characters.get();
    if (characters2) {
        char* p2 = pointer<char>(string.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
    }
    exe::LuaObject_Destruct(&luaObject, characters2);
    String string2{};
    const s32 fromInt = exe::NativeString_FromInt(&string2, at<u16>(&new_->field_1, 371));
    LuaObject luaObject2{};
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_PushValue(exe::LuaObject_GetByNativeString(exe::LuaObject_GetByLiteral(&local.field_40, &luaObject2, kText_thisTable), &luaObject, fromInt))));
    string2.destroy();
    auto* resultCount = exe::LuaObject_ResultCount(&local.field_40);
    exe::LuaObject_Destruct(&local.field_40, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 899D10
char* LuaBinding_JoinFormation(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_JoinFormation_failed));
    string.destroy();
    if (!(g_F87CDC & 1)) {
        global<u32>(game::exe::var::data::data_F87CDC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87CD8 = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    LuaObject luaObject{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    LuaObject luaObject2{};
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, fromLuaTable);
    LuaObject luaObject3{};
    auto* fromLuaTable2 = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 1));
    exe::LuaObject_Destruct(&luaObject3, fromLuaTable2);
    if (!::script::gone(fromLuaTable, "JoinFormation") && !::script::gone(fromLuaTable2, "JoinFormation", "the leader is dead or was never there")) exe::Entity_RequestJoinFormation(fromLuaTable, fromLuaTable2);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 89A660
char* LuaBinding_Order(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Order_failed));
    string.destroy();
    if (!(g_F87D04 & 1)) {
        global<u32>(game::exe::var::data::data_F87D04) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87D00 = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    LuaObject luaObject2{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject2);
    LuaObject luaObject4{};
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject4, 0));
    exe::LuaObject_Destruct(&luaObject4, fromLuaTable);
    LuaObject luaObject3{};
    auto* byName = exe::CommandRegistry_FindByName(exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject3, 1)));
    exe::LuaObject_Destruct(&luaObject3, byName);
    LuaObject luaObject{};
    LuaObject luaObject5{};
    LuaObject* luaObject6{};
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject2) == 2) {
        luaObject.index = g_F87574;
        luaObject.accuracy20percentRange = g_F87578;
        luaObject.tracked = g_F8757C;
        luaObject.words = 0;
        luaObject.kind = 0;
        part<u8>(luaObject.words, 0) = 0;
        luaObject.field_2 = 0;
        luaObject.owned = 0.0f;
        luaObject6 = &luaObject;
    }
    else {
        exe::LuaObject_Destruct(&luaObject, exe::LuaObject_ReadCommandTarget(&luaObject5, exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 2)));
        luaObject6 = &luaObject5;
    }
    if (!::script::gone(fromLuaTable, "Order") && !::script::gone(byName, "Order", "there is no order of that name")) exe::Entity_IssueCommand(fromLuaTable, byName, luaObject6, 1);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject2);
    exe::LuaObject_Destruct(&luaObject2, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 89A8B0
// to be polished: plain form, because: plain form asked for
void enter_89A8B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word500 = memory<u32>(entry - 0x500);
    u32 &word504 = memory<u32>(entry - 0x504), &word508 = memory<u32>(entry - 0x508), &word50C = memory<u32>(entry - 0x50C), &word510 = memory<u32>(entry - 0x510);
    u32 &word514 = memory<u32>(entry - 0x514), &word518 = memory<u32>(entry - 0x518), &word51C = memory<u32>(entry - 0x51C), &word520 = memory<u32>(entry - 0x520);
    u32 &word524 = memory<u32>(entry - 0x524), &word528 = memory<u32>(entry - 0x528), &word52C = memory<u32>(entry - 0x52C), &word530 = memory<u32>(entry - 0x530);
    u32 &word534 = memory<u32>(entry - 0x534), &word538 = memory<u32>(entry - 0x538), &word53C = memory<u32>(entry - 0x53C), &word55C = memory<u32>(entry - 0x55C);
    u32 &word560 = memory<u32>(entry - 0x560), &word564 = memory<u32>(entry - 0x564), &word568 = memory<u32>(entry - 0x568), &word56C = memory<u32>(entry - 0x56C);
    u32 &word570 = memory<u32>(entry - 0x570), &word574 = memory<u32>(entry - 0x574), &word578 = memory<u32>(entry - 0x578), &word57C = memory<u32>(entry - 0x57C);
    u32 &word580 = memory<u32>(entry - 0x580), &word584 = memory<u32>(entry - 0x584), &word588 = memory<u32>(entry - 0x588), &word58C = memory<u32>(entry - 0x58C);
    u32 &word590 = memory<u32>(entry - 0x590);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_LuaBinding_SetFireTarget;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word574 = ebx;
    word578 = ebp;
    word57C = esi;
    word580 = edi;
    word584 = 1;
    ebx = ecx;
    ebp = 0;
    word588 = 0x1Bu;
    ecx = entry - 0x56C;
    word56C = ebp;
    word568 = ebp;
    enter(c, entry - 0x588, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x38);  // NativeString_Resize
    edi = word568;
    if (edi == ebp) goto at89A916;
    esi = word56C;
    esi += 1;
    word584 = esi;
    word588 = game::exe::var::text::luaMW_SetFireTarget_failed;  // "luaMW_SetFireTarget failed:"
    word58C = edi;
    enter(c, entry - 0x58C, game::exe::fn::other::memcpy, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x53);  // _memcpy
    word584 = 1;
    word588 = esi;
    word58C = edi;
    enter(c, entry - 0x58C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x58C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x66);  // SizedStoragePool_ReturnBlock
at89A916:
    if ((memory<u8>(game::exe::var::data::data_F87D0C) & 1) != 0) goto at89A96B;
    memory<u32>(game::exe::var::data::data_F87D0C) |= 1;
    word584 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x56C;
    word4 = ebp;
    enter(c, entry - 0x584, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x8B);  // NativeString_Assign
    ecx = word568;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F87D08) = ebp;
    if (zero) goto at89A960;
    eax = word56C;
    word584 = 1;
    eax += 1;
    word588 = eax;
    word58C = ecx;
    enter(c, entry - 0x58C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0xA9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x58C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0xB0);  // SizedStoragePool_ReturnBlock
at89A960:
    word4 = 0xFFFFFFFFu;
at89A96B:
    word584 = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x584, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0xC8);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x550;
    word584 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x584, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0xE4);  // LuaObject_OpenCallFrame
    word584 = ebp;
    ecx = entry - 0x4E8;
    word588 = ecx;
    ebx = 2;
    ecx = entry - 0x550;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x588, game::exe::fn::scriptArgs::argument, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x102);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x580, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x111);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x4E8;
    edi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x580, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x126);  // LuaObject_Destruct
    word584 = 1;
    edx = entry - 0x564;
    word588 = edx;
    ecx = entry - 0x550;
    esi = 0;
    enter(c, entry - 0x588, game::exe::fn::scriptArgs::argument, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x138);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x580, game::exe::fn::planes::luaIsNil, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x147);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x564;
    part<u8>(word570, 3) = u8((zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x580, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x15E);  // LuaObject_Destruct
    if (part<u8>(word570, 3) == 0) goto at89ABCB;
    word584 = 1;
    eax = entry - 0x564;
    word588 = eax;
    ecx = entry - 0x550;
    enter(c, entry - 0x588, game::exe::fn::scriptArgs::argument, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x179);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x580, game::exe::fn::script::BSP_LuaValue_IsEntityHandle, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x188);  // LuaValue_IsEntityHandle
    ecx = entry - 0x564;
    part<u8>(word570, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x580, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x19C);  // LuaObject_Destruct
    { const u8 left = part<u8>(word570, 3), right = 0, result = u8(left - right); zero = result == 0; }
    word584 = 1;
    if (zero) goto at89AA89;
    ecx = entry - 0x564;
    word588 = ecx;
    ecx = entry - 0x550;
    enter(c, entry - 0x588, game::exe::fn::scriptArgs::argument, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x1B3);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x580, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x1C2);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x564;
    esi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x580, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x1D4);  // LuaObject_Destruct
    goto at89ABCB;
at89AA89:
    edx = entry - 0x4FC;
    word588 = edx;
    ecx = entry - 0x550;
    enter(c, entry - 0x588, game::exe::fn::scriptArgs::argument, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x1EA);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x564;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x580, game::exe::fn::script::BSP_LuaObject_ReadVector3, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x1FD);  // LuaObject_ReadVector3
    ecx = entry - 0x4FC;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x580, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x210);  // LuaObject_Destruct
    word584 = 0x1E4u;
    enter(c, entry - 0x584, game::exe::fn::memory::takeBytes, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x21A);  // operator_new
    word588 = 0x1E4u;
    esi = eax;
    word58C = ebp;
    word590 = esi;
    enter(c, entry - 0x590, game::exe::fn::other::memset, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x228);  // _memset
    word56C = esi;
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at89AAF7;
    word584 = ebp;
    ecx = esi;
    enter(c, entry - 0x584, game::exe::fn::navPoint::construct, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x243);  // NavPoint_Construct
    esi = eax;
    goto at89AAF9;
at89AAF7:
    esi = 0;
at89AAF9:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    edx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(esi);
    ecx = entry - 0x53C;
    word584 = ecx;
    word53C = x1.u[0];
    word538 = x0.u[0];
    word534 = x0.u[0];
    word530 = x0.u[0];
    word52C = x0.u[0];
    word528 = x1.u[0];
    word524 = x0.u[0];
    word520 = x0.u[0];
    word51C = x0.u[0];
    word518 = x0.u[0];
    word514 = x1.u[0];
    word510 = x0.u[0];
    word50C = x0.u[0];
    word508 = x0.u[0];
    word504 = x0.u[0];
    word500 = x1.u[0];
    ecx = memory<u32>(edx + 0x19CC);
    edx = memory<u32>(eax + 0x98);
    word588 = ecx;
    word58C = ebp;
    ecx = esi;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x58C, edx, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x2E0);
    { const u32 bits = word564; x0 = {}; x0.u[0] = bits; }
    memory<u8>(esi + 0xC8) = u8(1);
    memory<u8>(esi + 0x10C) = u8(0);
    memory<u32>(esi + 0xFC) = x0.u[0];
    { const u32 bits = word560; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x100) = x0.u[0];
    { const u32 bits = word55C; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x104) = x0.u[0];
    memory<u32>(esi + 0x54) = ebx;
at89ABCB:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x114);
    ecx = edi;
    enter(c, entry - 0x580, edx, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x327);
    word584 = 1;
    word588 = esi;
    ecx = eax;
    enter(c, entry - 0x588, game::exe::fn::weaponDirector::setFireTarget, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x331);  // WeaponDirector_SetFireTarget
    ecx = entry - 0x550;
    enter(c, entry - 0x580, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x33A);  // LuaObject_ResultCount
    ecx = entry - 0x550;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x580, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x34D);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x580, game::exe::fn::mission::endScripts, game::exe::fn::ai::BSP_LuaBinding_SetFireTarget + 0x364);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word580;
    eax = esi;
    esi = word57C;
    ebp = word578;
    ebx = word574;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_ClearThink), "auto_script", "LuaBinding_ClearThink", GAME_MEMBER(LuaBinding_ClearThink)},
    {EXE_ROW(fn::script::LuaBinding_CreateScript), "auto_script", "LuaBinding_CreateScript", GAME_MEMBER(LuaBinding_CreateScript)},
    {EXE_ROW(fn::script::LuaBinding_JoinFormation), "auto_script", "LuaBinding_JoinFormation", GAME_MEMBER(LuaBinding_JoinFormation)},
    {EXE_ROW(fn::script::LuaBinding_Order), "auto_script", "LuaBinding_Order", GAME_MEMBER(LuaBinding_Order)},
    {s32(game::exe::fn::ai::BSP_LuaBinding_SetFireTarget), "auto_script", "LuaBinding_SetFireTarget", enter_89A8B0},
};
const bool installed = install(rows);
}  // namespace
}
