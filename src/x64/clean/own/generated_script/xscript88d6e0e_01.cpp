// xscript88d6e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript88d6e0e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript88d6e0e {
namespace {
// 88D6E0
// to be polished: plain form, because: plain form asked for
void enter_88D6E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word500 = memory<u32>(entry - 0x500);
    u32 &word504 = memory<u32>(entry - 0x504), &word508 = memory<u32>(entry - 0x508), &word50C = memory<u32>(entry - 0x50C), &word510 = memory<u32>(entry - 0x510);
    u32 &word514 = memory<u32>(entry - 0x514), &word518 = memory<u32>(entry - 0x518), &word51C = memory<u32>(entry - 0x51C), &word520 = memory<u32>(entry - 0x520);
    u32 &word524 = memory<u32>(entry - 0x524), &word528 = memory<u32>(entry - 0x528);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_LuaBinding_NetworkLog;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word510 = ebx;
    word514 = ebp;
    word518 = esi;
    word51C = edi;
    word520 = 1;
    ebx = ecx;
    ebp = 0;
    word524 = 0x18u;
    ecx = entry - 0x50C;
    word50C = ebp;
    word508 = ebp;
    enter(c, entry - 0x524, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x38);  // NativeString_Resize
    edi = word508;
    if (edi == ebp) goto at88D746;
    esi = word50C;
    esi += 1;
    word520 = esi;
    word524 = game::exe::var::text::luaMW_NetworkLog_failed;  // "luaMW_NetworkLog failed:"
    word528 = edi;
    enter(c, entry - 0x528, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x53);  // _memcpy
    word520 = 1;
    word524 = esi;
    word528 = edi;
    enter(c, entry - 0x528, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x528, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x66);  // SizedStoragePool_ReturnBlock
at88D746:
    if ((memory<u8>(game::exe::var::data::data_F8799C) & 1) != 0) goto at88D79B;
    memory<u32>(game::exe::var::data::data_F8799C) |= 1;
    word520 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x50C;
    word4 = ebp;
    enter(c, entry - 0x520, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x8B);  // NativeString_Assign
    ecx = word508;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F87998) = ebp;
    if (zero) goto at88D790;
    eax = word50C;
    word520 = 1;
    eax += 1;
    word524 = eax;
    word528 = ecx;
    enter(c, entry - 0x528, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0xA9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x528, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0xB0);  // SizedStoragePool_ReturnBlock
at88D790:
    word4 = 0xFFFFFFFFu;
at88D79B:
    word520 = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x520, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0xC5);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x4FC;
    word520 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x520, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0xDE);  // LuaObject_OpenCallFrame
    ecx = entry - 0x4FC;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x51C, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0xEF);  // NativeTaggedB6_ReadDword0C_00b663f0
    if (eax != 1) goto at88D875;
    word520 = ebp;
    ecx = entry - 0x4E8;
    word524 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x524, game::exe::fn::scriptArgs::argument, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x107);  // LuaObject_ArgumentAt
    setLow(ebx, 3);
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x51C, game::exe::fn::lua::text, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x117);  // LuaObject_GetString
    word520 = eax;
    ecx = entry - 0x504;
    enter(c, entry - 0x520, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x121);  // NativeString_Assign
    esi = eax;
    edi = memory<u32>(game::exe::var::data::data_F871B4);
    edi += game::exe::fn::other::fn_7649AC;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto at88D83E;
    eax = memory<u32>(esi);
    word520 = 1;
    word524 = eax;
    ecx = edi;
    enter(c, entry - 0x524, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x147);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto at88D83E;
    eax = memory<u32>(edi);
    edx = memory<u32>(esi + 4);
    word520 = eax;
    eax = memory<u32>(edi + 4);
    word524 = edx;
    word528 = eax;
    enter(c, entry - 0x528, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x15B);  // _memcpy
at88D83E:
    ecx = word500;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at88D864;
    eax = word504;
    word520 = 1;
    eax += 1;
    word524 = eax;
    word528 = ecx;
    enter(c, entry - 0x528, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x17D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x528, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x184);  // SizedStoragePool_ReturnBlock
at88D864:
    ecx = entry - 0x4E8;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x51C, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x195);  // LuaObject_Destruct
at88D875:
    ecx = memory<u32>(game::exe::var::data::data_F871B4);
    enter(c, entry - 0x51C, game::exe::fn::network::BSP_NetworkPacketStatistics_StartCsvLog, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x1A0);  // NetworkPacketStatistics_StartCsvLog
    part<u8>(word50C, 0) = u8(u8(eax));
    ecx = word50C;
    word520 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x520, game::exe::fn::planes::pushYesNo, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x1B2);  // LuaObject_PushBoolean
    ecx = entry - 0x4FC;
    enter(c, entry - 0x51C, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x1BB);  // LuaObject_ResultCount
    ecx = entry - 0x4FC;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x51C, game::exe::fn::lua::end, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x1CE);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x51C, game::exe::fn::mission::endScripts, game::exe::fn::camera::BSP_LuaBinding_NetworkLog + 0x1E2);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word51C;
    eax = esi;
    esi = word518;
    ebp = word514;
    ebx = word510;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 891FB0
// to polish: 12 places without a name, block left with break
Vec3* LuaBinding_GameCameraLookAtTarget(s32 value) {
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_luaMW_GameCameraLookAtTarget_failed));
    string.destroy();
    if (!(g_F87AD4 & 1)) {
        global<u32>(game::exe::var::data::data_F87AD4) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87AD0 = 0;
        if (characters) {
            const s32 value2 = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
    }
    LuaObject luaObject{};
    LuaObject luaObject2{};
    LuaObject luaObject3{};
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    u32 value3{};
    Vec3* p{};
    do {
        exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, value);
        exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
        at<float>(&string, 8) = 99999.0f;
        string.length = bitsOf(2.0f);
        at<float>(&string, 16) = 0.0f;
        at<float>(&string, 12) = 0.0f;
        const bool isEntityHandle = exe::LuaValue_IsEntityHandle(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0));
        const u32 value4 = isEntityHandle * 0x1000000;
        exe::LuaObject_Destruct(&luaObject3, isEntityHandle);
        LuaObject* luaObject4{};
        Vec3* vector3{};
        if (value4 >> 24 == 0u) {
            const bool isVector3Table = exe::LuaObject_IsVector3Table(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0));
            value3 = (value4 & 0xFFFFFFu) | isVector3Table * 0x1000000;
            exe::LuaObject_Destruct(&luaObject3, isVector3Table);
            if (value3 >> 24 == 0u) {
                p = nullptr;
                break;
            }
            value3 &= 0xFF00FFFFu;
            vector3 = exe::LuaObject_ReadVector3(&luaObject3, exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
            luaObject.owned = vector3->x;
            luaObject.accuracy50percentRange = vector3->y;
            luaObject.accuracy60percentRange = vector3->z;
            luaObject4 = &luaObject2;
            p = nullptr;
        }
        else {
            value3 = (value4 & 0xFF00FFFFu) | 0x10000u;
            vector3 = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0));
            luaObject4 = &luaObject3;
            p = vector3;
        }
        exe::LuaObject_Destruct(luaObject4, vector3);
    } while (false);
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject) > 1) {
        string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1)));
        exe::LuaObject_Destruct(&luaObject2, 0);
    }
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject) > 2) {
        at<float>(&string, 8) = exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 2));
        exe::LuaObject_Destruct(&luaObject2, 0);
    }
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject) > 3) {
        at<float>(&string, 16) = exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 3));
        exe::LuaObject_Destruct(&luaObject2, 0);
    }
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject) > 4) {
        at<float>(&string, 12) = exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 4));
        exe::LuaObject_Destruct(&luaObject2, 0);
    }
    auto* object_5 = g_E188A8.get();
    if (object_5) {
        auto* child_1ED4 = object_5->field_1ED4.get();
        if (child_1ED4) {
            const float x = at<float>(&string, 12);
            if (u8(value3 >> 16) == 0) {
                callVirtual(child_1ED4, 70, {luaObject.owned, luaObject.accuracy50percentRange, luaObject.accuracy60percentRange, string.length, at<s32>(&string, 8), at<s32>(&string, 16), x});
            }
            else {
                callVirtual(child_1ED4, 71, {p, string.length, at<s32>(&string, 8), at<s32>(&string, 16), x});
            }
        }
    }
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 892660
// to polish: 10 places without a name
Vec3* LuaBinding_FreeCameraGetPos(s32 value) {
    float local{};
    local = floatOf(value);
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_luaMW_FreeCameraGetPos_failed));
    string.destroy();
    if (!(g_F87AE4 & 1)) {
        global<u32>(game::exe::var::data::data_F87AE4) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87AE0 = 0;
        if (characters) {
            const s32 value2 = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, local);
    LuaObject luaObject{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    auto* child_24 = g_E198C4->field_90->field_24.get();
    at<float>(&string, 8) = 0.0f;
    at<float>(&string, 12) = 0.0f;
    at<float>(&string, 16) = 0.0f;
    local = 0.0f;
    float local2{};
    local2 = 0.0f;
    if (child_24) {
        auto* matrix = as<Matrix>(advance(child_24, 116));
        at<float>(&string, 8) = child_24->field_A4;
        at<float>(&string, 12) = matrix->field_34;
        at<float>(&string, 16) = matrix->field_38;
        exe::Matrix_ExtractNormalizedBasisAngles(matrix, &local2, &local, &string);
    }
    const s32 value3 = s32(1.8e+02f * local / 3.1415927f);
    const s32 value4 = s32(at<float>(&string, 8));
    const s32 value5 = s32(at<float>(&string, 16));
    u32 local3[64]{};
    exe::sprintf(local3, kText_pos_d_d_d_horiz_angle_d_vert_angle_d, value4, s32(at<float>(&string, 12)), value5, value3, s32(local2 / 3.1415927f * 1.8e+02f));
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::camera::BSP_LuaBinding_NetworkLog), "auto_script", "LuaBinding_NetworkLog", enter_88D6E0},
    {EXE_ROW(fn::script::LuaBinding_GameCameraLookAtTarget), "auto_script", "LuaBinding_GameCameraLookAtTarget", GAME_MEMBER(LuaBinding_GameCameraLookAtTarget)},
    {EXE_ROW(fn::script::LuaBinding_FreeCameraGetPos), "auto_script", "LuaBinding_FreeCameraGetPos", GAME_MEMBER(LuaBinding_FreeCameraGetPos)},
};
const bool installed = install(rows);
}  // namespace
}
