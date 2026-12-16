// xscript8af020e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8af020e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8af020e {
namespace {
// 8AF020
EntityPose* LuaBinding_IsInBorderZone(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_IsInBorderZone_failed));
    string.destroy();
    if (!(g_F8826C & 1)) {
        global<u32>(game::exe::var::data::data_F8826C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88268 = 0;
        if (characters) {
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
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &local.field_C);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    const bool isEntityHandle = exe::LuaValue_IsEntityHandle(exe::LuaObject_ArgumentAt(&local.field_C, &luaObject, 0));
    exe::LuaObject_Destruct(&luaObject, isEntityHandle);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    LuaObject* luaObject3{};
    EntityPose* vector3{};
    float x_8{};
    if (!isEntityHandle) {
        vector3 = exe::LuaObject_ReadVector3(&luaObject, exe::LuaObject_ArgumentAt(&local.field_C, &luaObject2, 0));
        local.field_0 = vector3->field_0;
        local.field_4 = vector3->field_4;
        x_8 = vector3->field_8;
        luaObject3 = &luaObject2;
    }
    else {
        auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&local.field_C, &luaObject, 0));
        if (fromLuaTable->worldValid == 0) {
            vector3 = exe::EntityPose_RefreshWorld(fromLuaTable, fromLuaTable);
        }
        else {
            vector3 = fromLuaTable;
        }
        local.field_0 = fromLuaTable->field_FC;
        local.field_4 = fromLuaTable->field_100;
        x_8 = fromLuaTable->field_104;
        luaObject3 = &luaObject;
    }
    local.field_8 = x_8;
    exe::LuaObject_Destruct(luaObject3, vector3);
    auto* game2 = g_E188A8.get();
    if (exe::Game_PointOutsideMapBounds(game2, &local)) {
        auto* result = exe::function_489C40(game2, &local);
        exe::LuaObject_PushInteger(&local.field_C, result->field_4);
    }
    auto* resultCount = exe::LuaObject_ResultCount(&local.field_C);
    exe::LuaObject_Destruct(&local.field_C, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8AF700
// to be polished: plain form, because: plain form asked for
void enter_8AF700(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word518 = memory<u32>(entry - 0x518);
    u32 &word51C = memory<u32>(entry - 0x51C), &word520 = memory<u32>(entry - 0x520), &word52C = memory<u32>(entry - 0x52C), &word534 = memory<u32>(entry - 0x534);
    u32 &word538 = memory<u32>(entry - 0x538), &word53C = memory<u32>(entry - 0x53C), &word540 = memory<u32>(entry - 0x540), &word544 = memory<u32>(entry - 0x544);
    u32 &word548 = memory<u32>(entry - 0x548), &word54C = memory<u32>(entry - 0x54C), &word550 = memory<u32>(entry - 0x550), &word554 = memory<u32>(entry - 0x554);
    u32 &word558 = memory<u32>(entry - 0x558), &word55C = memory<u32>(entry - 0x55C), &word560 = memory<u32>(entry - 0x560), &word564 = memory<u32>(entry - 0x564);
    u32 &word568 = memory<u32>(entry - 0x568), &word56C = memory<u32>(entry - 0x56C), &word570 = memory<u32>(entry - 0x570), &word574 = memory<u32>(entry - 0x574);
    u32 &word578 = memory<u32>(entry - 0x578), &word57C = memory<u32>(entry - 0x57C), &word580 = memory<u32>(entry - 0x580), &word584 = memory<u32>(entry - 0x584);
    u32 &word588 = memory<u32>(entry - 0x588), &word58C = memory<u32>(entry - 0x58C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_LuaBinding_GetBorderCross;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word568 = ebx;
    word56C = ebp;
    word570 = esi;
    word574 = edi;
    word578 = 1;
    ebx = ecx;
    ebp = 0;
    word57C = 0x1Cu;
    ecx = entry - 0x560;
    word560 = ebp;
    word55C = ebp;
    enter(c, entry - 0x57C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x38);  // NativeString_Resize
    edi = word55C;
    if (edi == ebp) goto at8AF766;
    esi = word560;
    esi += 1;
    word578 = esi;
    word57C = game::exe::var::text::luaMW_GetBorderCross_failed;  // "luaMW_GetBorderCross failed:"
    word580 = edi;
    enter(c, entry - 0x580, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x53);  // _memcpy
    word578 = 1;
    word57C = esi;
    word580 = edi;
    enter(c, entry - 0x580, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x580, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x66);  // SizedStoragePool_ReturnBlock
at8AF766:
    if ((memory<u8>(game::exe::var::data::data_F8827C) & 1) != 0) goto at8AF7BB;
    memory<u32>(game::exe::var::data::data_F8827C) |= 1;
    word578 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x560;
    word4 = ebp;
    enter(c, entry - 0x578, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x8B);  // NativeString_Assign
    ecx = word55C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F88278) = ebp;
    if (zero) goto at8AF7B0;
    eax = word560;
    word578 = 1;
    eax += 1;
    word57C = eax;
    word580 = ecx;
    enter(c, entry - 0x580, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0xA9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x580, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0xB0);  // SizedStoragePool_ReturnBlock
at8AF7B0:
    word4 = 0xFFFFFFFFu;
at8AF7BB:
    word578 = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x578, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0xC8);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x514;
    word578 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x578, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0xE4);  // LuaObject_OpenCallFrame
    word578 = ebp;
    ecx = entry - 0x534;
    word57C = ecx;
    ecx = entry - 0x514;
    part<u8>(word4, 0) = u8(2);
    esi = 0;
    enter(c, entry - 0x57C, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0xFD);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x574, game::exe::fn::script::BSP_LuaValue_IsEntityHandle, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x10C);  // LuaValue_IsEntityHandle
    ecx = entry - 0x534;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x574, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x11F);  // LuaObject_Destruct
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    word578 = ebp;
    ecx = entry - 0x514;
    if (zero) goto at8AF890;
    edx = entry - 0x534;
    word57C = edx;
    enter(c, entry - 0x57C, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x132);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x574, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x141);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x534;
    esi = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x574, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x154);  // LuaObject_Destruct
    if (memory<u8>(esi + 0xC8) != 0) goto at8AF864;
    ecx = esi;
    enter(c, entry - 0x574, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x164);  // EntityPose_RefreshWorld
at8AF864:
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    word54C = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    word548 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x104); x0 = {}; x0.u[0] = bits; }
    word544 = x0.u[0];
    goto at8AF8E4;
at8AF890:
    eax = entry - 0x4E8;
    word57C = eax;
    enter(c, entry - 0x57C, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x19D);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x574, game::exe::fn::script::BSP_LuaObject_ReadVector3, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x1B0);  // LuaObject_ReadVector3
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word54C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word548 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x4E8;
    word544 = x0.u[0];
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x574, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x1E4);  // LuaObject_Destruct
at8AF8E4:
    word578 = 1;
    ecx = entry - 0x4E8;
    word57C = ecx;
    ecx = entry - 0x514;
    enter(c, entry - 0x57C, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x1F7);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x574, game::exe::fn::scriptArgs::toNumber, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x206);  // LuaObject_GetNumber
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    ecx = entry - 0x4E8;
    part<u8>(word4, 0) = u8(2);
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    part<float>(word558, 0) = float(fpu.pop());
    enter(c, entry - 0x574, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x22A);  // LuaObject_Destruct
    if (esi == ebp) goto at8AF987;
    if (memory<u8>(esi + 0xC8) != 0) goto at8AF93E;
    ecx = esi;
    enter(c, entry - 0x574, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x23E);  // EntityPose_RefreshWorld
at8AF93E:
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    edi = esi + 0xCC;
    ebx = edi;
    if (!zero) goto at8AF956;
    ecx = esi;
    enter(c, entry - 0x574, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x256);  // EntityPose_RefreshWorld
at8AF956:
    fpu.push(memory<float>(edi + 0x28));
    part<float>(word560, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x20));
    part<float>(word554, 0) = float(fpu.pop());
    fpu.push(part<float>(word560, 0));
    fpu.push(part<float>(word554, 0));
    fpu[1] = std::atan2(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word560, 0) = float(fpu.pop());
    fpu.push(part<float>(word560, 0));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3830));
    fpu[0] = fpu.add(fpu[0], part<float>(word558, 0));
    part<float>(word558, 0) = float(fpu.pop());
at8AF987:
    fpu.push(part<float>(word558, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word554, 0) = float(fpu.pop());
    fpu.push(part<float>(word558, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word560, 0) = float(fpu.pop());
    esi = memory<u32>(game::exe::var::theGame);
    edx = entry - 0x54C;
    word578 = edx;
    ecx = esi;
    enter(c, entry - 0x578, game::exe::fn::planes::isOutsideMap, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x2AD);  // Game_PointOutsideMapBounds
    if (u8(eax) != 0) goto at8AFA0D;
    fpu.push(part<float>(word554, 0));
    fpu[0] = -fpu[0];
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D139A8));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word534, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word560, 0));
    part<float>(word52C, 0) = float(fpu.pop());
    fpu.push(part<float>(word534, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word54C, 0));
    part<float>(word560, 0) = float(fpu.pop());
    fpu.push(part<float>(word548, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    part<float>(word554, 0) = float(fpu.pop());
    fpu.push(part<float>(word52C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word544, 0));
    part<float>(word558, 0) = float(fpu.pop());
    fpu.push(part<float>(word560, 0));
    part<float>(word540, 0) = float(fpu.pop());
    fpu.push(part<float>(word554, 0));
    part<float>(word53C, 0) = float(fpu.pop());
    fpu.push(part<float>(word558, 0));
    part<float>(word538, 0) = float(fpu.pop());
    goto at8AFA28;
at8AFA0D:
    x0 = {};
    { const u32 bits = word548; x1 = {}; x1.u[0] = bits; }
    word540 = x0.u[0];
    word53C = x1.u[0];
    word538 = x0.u[0];
at8AFA28:
    eax = entry - 0x561;
    word578 = eax;
    ecx = entry - 0x4F4;
    word57C = ecx;
    edx = entry - 0x500;
    word580 = edx;
    eax = entry - 0x520;
    word584 = eax;
    ecx = entry - 0x540;
    word588 = ecx;
    edx = entry - 0x54C;
    word58C = edx;
    ecx = esi;
    enter(c, entry - 0x58C, game::exe::fn::world::firstBoxEdgeCrossing, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x350);  // World_FirstBoxEdgeCrossing
    { const u8 left = part<u8>(word564, 3), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = entry - 0x514;
    if (!zero) goto at8AFA65;
    enter(c, entry - 0x574, game::exe::fn::lua::pushNil, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x360);  // LuaObject_PushNil
    goto at8AFB7F;
at8AFA65:
    eax = entry - 0x534;
    word578 = eax;
    enter(c, entry - 0x578, game::exe::fn::luaObject::newTable, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x36F);  // LuaObject_NewTable
    setLow(ebx, 7);
    word578 = game::exe::var::rdata::rdata_CEB488;
    ecx = entry - 0x560;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x578, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x386);  // NativeString_Assign
    fpu.push(part<float>(word520, 0));
    word578 = ecx;
    ecx = entry - 0x560;
    part<float>(word578, 0) = float(fpu.pop());
    word57C = ecx;
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x57C, game::exe::fn::mission::setNumberAtName, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x3A4);  // LuaObject_SetNumberField
    ecx = word55C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at8AFACA;
    eax = word560;
    word578 = 1;
    eax += 1;
    word57C = eax;
    word580 = ecx;
    enter(c, entry - 0x580, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x3C3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x580, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x3CA);  // SizedStoragePool_ReturnBlock
at8AFACA:
    word578 = game::exe::var::rdata::rdata_D045F8;
    ecx = entry - 0x560;
    enter(c, entry - 0x578, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x3D8);  // NativeString_Assign
    fpu.push(part<float>(word51C, 0));
    word578 = ecx;
    edx = entry - 0x560;
    part<float>(word578, 0) = float(fpu.pop());
    word57C = edx;
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x57C, game::exe::fn::mission::setNumberAtName, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x3F6);  // LuaObject_SetNumberField
    ecx = word55C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at8AFB1C;
    eax = word560;
    word578 = 1;
    eax += 1;
    word57C = eax;
    word580 = ecx;
    enter(c, entry - 0x580, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x415);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x580, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x41C);  // SizedStoragePool_ReturnBlock
at8AFB1C:
    word578 = game::exe::var::rdata::rdata_CFD718;
    ecx = entry - 0x554;
    enter(c, entry - 0x578, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x42A);  // NativeString_Assign
    fpu.push(part<float>(word518, 0));
    word578 = ecx;
    eax = entry - 0x554;
    part<float>(word578, 0) = float(fpu.pop());
    word57C = eax;
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x57C, game::exe::fn::mission::setNumberAtName, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x448);  // LuaObject_SetNumberField
    ecx = word550;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at8AFB6E;
    eax = word554;
    word578 = 1;
    eax += 1;
    word57C = eax;
    word580 = ecx;
    enter(c, entry - 0x580, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x467);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x580, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x46E);  // SizedStoragePool_ReturnBlock
at8AFB6E:
    ecx = entry - 0x534;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x574, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x47F);  // LuaObject_Destruct
at8AFB7F:
    ecx = entry - 0x514;
    enter(c, entry - 0x574, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x488);  // LuaObject_ResultCount
    ecx = entry - 0x514;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x574, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x49B);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x574, game::exe::fn::mission::endScripts, game::exe::fn::camera::BSP_LuaBinding_GetBorderCross + 0x4B2);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word574;
    eax = esi;
    esi = word570;
    ebp = word56C;
    ebx = word568;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 8AFFC0
s32 LuaBinding_EndSCore() {
    String string{};
    string.construct(pointer<char>(kText_luaMW_EndSCore_failed));
    string.destroy();
    if (!(g_F8829C & 1)) {
        global<u32>(game::exe::var::data::data_F8829C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88298 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    auto* game2 = g_E188A8.get();
    if (game2->sessionMode == 1 && game2->field_1EF4 == 0) {
        game2->field_1EF4 = 1;
        struct { SessionMessageE4 part; u8 rest[8]; } sessionMessageE4_{};
        SessionMessageE4& sessionMessageE4 = sessionMessageE4_.part;
        const s32 buildSessionManager = exe::SessionMessageE4_BuildSessionManager(&sessionMessageE4, g_E188A8->localSlot, 1);
        exe::function_76A9F0(&g_E188A8->session, buildSessionManager, 0);
        sessionMessageE4.field_0 = kText_bL;
        if (sessionMessageE4.field_18 == 3) exe::function_4C0FD0(&sessionMessageE4.field_1C);
        exe::function_4C1F70(&sessionMessageE4.field_1C);
        sessionMessageE4.field_0 = kTable_SessionMessageRoot;
        auto* object = &g_E188A8->field_751;
        s32 value2 = 0;
        s32 value3 = 2;
        for (;;) {
            if (at<u8>(object, -1) != 0 && (object->field_0 == 0 || object->field_1 != 0)) ++value2;
            if (object->field_117 != 0 && (object->field_118 == 0 || object->field_119 != 0)) ++value2;
            if (object->field_22F != 0 && (object->field_230 == 0 || object->field_231 != 0)) ++value2;
            if (object->field_347 != 0 && (object->field_348 == 0 || object->field_349 != 0)) ++value2;
            object = advance(object, 1120);
            const s32 value4 = value3 - 1;
            if (value3 == 1) break;
            value3 = value4;
        }
        if (value2 == 1) {
            auto* object_12 = g_F8A2FC.get();
            if (object_12 && callVirtual<bool>(object_12, 102)) callVirtual(g_F8A2FC.get(), 97);
        }
    }
    return 0;
}

// 8B01B0
s32 LuaGame_EndScene() {
    String string2{};
    string2.construct(pointer<char>(kText_luaMW_EndScene_failed));
    string2.destroy();
    String string6{};
    if (!(g_F882A4 & 1)) {
        global<u32>(game::exe::var::data::data_F882A4) |= 1;
        exe::NativeString_Assign(&string6, kText_luakod);
        auto* characters = string6.characters.get();
        g_F882A0 = 0;
        if (characters) {
            const s32 value = string6.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    auto* game2 = g_E188A8.get();
    auto* scoring = game2->scoring.get();
    if (at<s32>(scoring, scoring->field_1424 * 644 + 4) != 0 || game2->sessionMode != 0) {
        exe::Game_EndScene(game2, 0);
        return 0;
    }
    String string{};
    if (!exe::function_7F8D60(&game2->profile, &game2->field_2198)) {
        exe::NativeString_Assign(&string6, s32(game::exe::var::strings::empty));
        String string5{};
        exe::NativeString_Assign(&string5, kText_globals_restartmission_FE_xbox_ingame_qu);
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton2, 4, &string5, 1, kFunction_end_scene_choice, 0, &string6, 0, 0, string.length, string.characters, 1);
        string5.destroy();
        string6.destroy();
        exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
        return 0;
    }
    String string4{};
    exe::NativeString_Assign(&string4, s32(game::exe::var::strings::empty));
    String string3{};
    exe::NativeString_Assign(&string3, kText_globals_restartfromcheckpoint);
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton3, 5, &string3, 4, kFunction_end_scene_choice, 0, &string4, 0, 0, string.length, string.characters, 1);
    string3.destroy();
    string4.destroy();
    exe::FrontEndPrompt_FocusFirstNavigation(exe::MenuPromptScreen_GetSingleton(0));
    return 0;
}

// 8B0470
s32 LuaBinding_TraingingGroundEndScene() {
    String string{};
    string.construct(pointer<char>(kText_luaMW_TraingingGroundEndScene_failed));
    string.destroy();
    if (!(g_F882AC & 1)) {
        global<u32>(game::exe::var::data::data_F882AC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F882A8 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    exe::Game_EndScene(g_E188A8, 1);
    return 0;
}

// 8B0E10
s32 LuaBinding_MissionNarrativeUrgent(LuaBinding* self) {
    String string2{};
    string2.construct(pointer<char>(kText_luaMW_MissionNarrativeUrgent_failed));
    string2.destroy();
    if (!(g_F882DC & 1)) {
        global<u32>(game::exe::var::data::data_F882DC) |= 1;
        exe::NativeString_Assign(&string2, kText_luakod);
        auto* characters = string2.characters.get();
        g_F882D8 = 0;
        if (characters) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateHolder part; u8 rest[8]; } luaStateHolder_{};
    LuaStateHolder& luaStateHolder = luaStateHolder_.part;
    exe::LuaStateHolder_Construct(&luaStateHolder, self);
    struct { LuaScriptOverrideList part; u8 rest[4]; } luaScriptOverrideList_{};
    LuaScriptOverrideList& luaScriptOverrideList = luaScriptOverrideList_.part;
    exe::LuaScriptOverrideList_Construct(&luaScriptOverrideList, &luaStateHolder);
    exe::result_sink_collect(&luaScriptOverrideList, -1, 4);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    bool leave = false;
    LuaVariantVector* allocate2{};
    if (luaScriptOverrideList.field_C >= 2) {
        auto* child_1C = luaScriptOverrideList.field_8->field_1C.get();
        string.assign(*child_1C);
        if (luaScriptOverrideList.field_C >= 3) {
            allocate2 = as<LuaVariantVector>(allocate(12u));
            if (!allocate2) {
                allocate2 = nullptr;
            }
            else {
                allocate2->data = 0;
                allocate2->size = 0;
                allocate2->capacity = 0;
            }
            if (luaScriptOverrideList.field_C <= 2) {
                leave = true;
            }
            else {
                s32 value2 = 40;
                s32 value3 = 2;
                for (;;) {
                    exe::LuaVariantVector_PushBack(allocate2, advance(luaScriptOverrideList.field_8.get(), value2));
                    ++value3;
                    value2 += 20;
                    if (value3 >= luaScriptOverrideList.field_C) {
                        leave = true;
                        break;
                    }
                }
            }
        }
    }
    if (!leave) allocate2 = nullptr;
    exe::NarrativeList_PushFrontUnlessSame(g_E188A8->subtitles, luaScriptOverrideList.field_8->field_8, &string, allocate2);
    string.destroy();
    exe::LuaVariantVector_Tidy(&luaScriptOverrideList);
    exe::LuaStateHolder_Destruct(&luaStateHolder);
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_IsInBorderZone), "auto_script", "LuaBinding_IsInBorderZone", GAME_MEMBER(LuaBinding_IsInBorderZone)},
    {s32(game::exe::fn::camera::BSP_LuaBinding_GetBorderCross), "auto_script", "LuaBinding_GetBorderCross", enter_8AF700},
    {EXE_ROW(fn::script::LuaBinding_EndSCore), "auto_script", "LuaBinding_EndSCore", GAME_STDCALL(LuaBinding_EndSCore)},
    {EXE_ROW(fn::script::LuaGame_EndScene), "auto_script", "LuaGame_EndScene", GAME_STDCALL(LuaGame_EndScene)},
    {EXE_ROW(fn::script::LuaBinding_TraingingGroundEndScene), "auto_script", "LuaBinding_TraingingGroundEndScene", GAME_STDCALL(LuaBinding_TraingingGroundEndScene)},
    {EXE_ROW(fn::script::LuaBinding_MissionNarrativeUrgent), "auto_script", "LuaBinding_MissionNarrativeUrgent", GAME_MEMBER(LuaBinding_MissionNarrativeUrgent)},
};
const bool installed = install(rows);
}  // namespace
}
