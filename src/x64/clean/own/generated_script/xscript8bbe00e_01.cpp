// xscript8bbe00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/script/dead_unit.h"
#include "xscript8bbe00e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8bbe00e {
namespace {
// 8BBE00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_8BBE00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word648 = memory<u32>(entry - 0x648);
    u32 &word64C = memory<u32>(entry - 0x64C), &word660 = memory<u32>(entry - 0x660), &word664 = memory<u32>(entry - 0x664), &word6A4 = memory<u32>(entry - 0x6A4);
    u32 &word6A8 = memory<u32>(entry - 0x6A8), &word6AC = memory<u32>(entry - 0x6AC), &word6B0 = memory<u32>(entry - 0x6B0), &word6B4 = memory<u32>(entry - 0x6B4);
    u32 &word6B8 = memory<u32>(entry - 0x6B8), &word6BC = memory<u32>(entry - 0x6BC), &word6C0 = memory<u32>(entry - 0x6C0), &word6C4 = memory<u32>(entry - 0x6C4);
    u32 &word6C8 = memory<u32>(entry - 0x6C8), &word6CC = memory<u32>(entry - 0x6CC);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::LuaBinding_ScoringSetConditionMessage;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word6B4 = ebx;
    word6B8 = ebp;
    word6BC = esi;
    word6C0 = edi;
    word6C4 = 1;
    ebp = ecx;
    ebx = 0;
    word6C8 = 0x29u;
    ecx = entry - 0x6A8;
    word6A8 = ebx;
    word6A4 = ebx;
    enter(c, entry - 0x6C8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x38);  // NativeString_Resize
    edi = word6A4;
    if (edi == ebx) goto at8BBE66;
    esi = word6A8;
    esi += 1;
    word6C4 = esi;
    word6C8 = game::exe::var::text::luaMW_Scoring_SetConditionMessage_failed;  // "luaMW_Scoring_SetConditionMessage failed:"
    word6CC = edi;
    enter(c, entry - 0x6CC, game::exe::fn::other::memcpy, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x53);  // _memcpy
    word6C4 = 1;
    word6C8 = esi;
    word6CC = edi;
    enter(c, entry - 0x6CC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x6CC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x66);  // SizedStoragePool_ReturnBlock
at8BBE66:
    if ((memory<u8>(game::exe::var::data::data_F8852C) & 1) != 0) goto at8BBEBB;
    memory<u32>(game::exe::var::data::data_F8852C) |= 1;
    word6C4 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x6B0;
    word4 = ebx;
    enter(c, entry - 0x6C4, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x8B);  // NativeString_Assign
    ecx = word6AC;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F88528) = ebx;
    if (zero) goto at8BBEB0;
    eax = word6B0;
    word6C4 = 1;
    eax += 1;
    word6C8 = eax;
    word6CC = ecx;
    enter(c, entry - 0x6CC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0xA9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x6CC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0xB0);  // SizedStoragePool_ReturnBlock
at8BBEB0:
    word4 = 0xFFFFFFFFu;
at8BBEBB:
    word6C4 = ebp;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x6C4, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0xC8);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x6A0;
    word6C4 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x6C4, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0xE4);  // LuaObject_OpenCallFrame
    ecx = memory<u32>(game::exe::var::theGame);
    esi = memory<u32>(ecx + 0x18EC);
    eax = 0;
    { const u32 left = memory<u32>(ecx + 0x1FE4), right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at8BBF38;
    word6C4 = ebx;
    ecx = entry - 0x68C;
    word6C8 = ecx;
    ecx = entry - 0x6A0;
    enter(c, entry - 0x6C8, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x111);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x6C0, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x120);  // LuaObject_GetInteger
    ecx = entry - 0x68C;
    esi = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x6C0, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x133);  // LuaObject_Destruct
    eax = 1;
at8BBF38:
    word6C4 = eax;
    edx = entry - 0x678;
    word6C8 = edx;
    ecx = entry - 0x6A0;
    enter(c, entry - 0x6C8, game::exe::fn::scriptArgs::argument, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x147);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x6C0, game::exe::fn::lua::text, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x156);  // LuaObject_GetString
    word6C4 = eax;
    ecx = entry - 0x6B0;
    enter(c, entry - 0x6C4, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x160);  // NativeString_Assign
    ecx = entry - 0x678;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x6C0, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x171);  // LuaObject_Destruct
    eax = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + esi * 4 + 0x18CC);
    edi = memory<u32>(eax + 0x50);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word6AC;
    if (zero) goto at8BC047;
    word6C4 = 0x15u;
    ecx = entry - 0x664;
    enter(c, entry - 0x6C4, game::exe::fn::message::construct, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x197);  // SessionMessage_ConstructBase
    word660 = 1;
    word664 = game::exe::vtable::LuaBinding2;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    word64C = 0x15u;
    word648 = esi;
    ecx = ebp;
    if (!zero) goto at8BBFC6;
    ecx = game::exe::var::data::data_F8790C;
at8BBFC6:
    edx = entry - 0x5E8;
    ecx = ecx;
at8BBFD0:
    setLow(eax, memory<u8>(ecx));
    memory<u8>(edx) = u8(u8(eax));
    ecx += 1;
    edx += 1;
    if (u8(eax) != u8(ebx)) goto at8BBFD0;
    eax = memory<u32>(game::exe::var::theGame);
    esi = memory<u32>(eax + esi * 4 + 0x18CC);
    if (memory<u8>(esi + 0xB) == u8(ebx)) goto at8BC002;
    ecx = entry - 0x664;
    word6C4 = ecx;
    word6C8 = edi;
    ecx = eax + 0x1EF0;
    enter(c, entry - 0x6C8, game::exe::fn::mission::sendToPeer, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x200);  // Session_SendMessageToNonlocalPeer
    goto at8BC037;
at8BC002:
    edx = entry - 0x6B0;
    ecx = (entry - 0x6C8);
    word6A8 = (entry - 0x6C8);
    word6CC = edx;
    enter(c, entry - 0x6CC, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x215);  // NativeString_CopyConstruct
    ecx = memory<u32>(game::exe::var::theGame);
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x6C8, game::exe::fn::missionScoring::getCommitRecord, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x228);  // MissionScoring_GetCommitRecord
    ecx = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x6C8, game::exe::fn::missionScoreRecord::setConditionMessage, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x237);  // MissionScoreRecord_SetConditionMessage
at8BC037:
    part<u8>(word4, 0) = u8(6);
    word664 = game::exe::vtable::Message;
at8BC047:
    ecx = entry - 0x6A0;
    enter(c, entry - 0x6C0, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x250);  // LuaObject_ResultCount
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = eax;
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at8BC075;
    eax = word6B0;
    word6C4 = 1;
    eax += 1;
    word6C8 = eax;
    word6CC = ebp;
    enter(c, entry - 0x6CC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x26E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x6CC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x275);  // SizedStoragePool_ReturnBlock
at8BC075:
    ecx = entry - 0x6A0;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x6C0, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x286);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x6C0, game::exe::fn::mission::endScripts, game::exe::fn::script::LuaBinding_ScoringSetConditionMessage + 0x29D);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word6C0;
    eax = esi;
    esi = word6BC;
    ebp = word6B8;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word6B4;
    c.esp = entry + 4; return;
}


// 8BC9B0
// to polish: 21 places without a name, block left with break
EntityPose* LuaBinding_ScoringGetPlayerShotDown(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Scoring_GetPlayerShotDown_failed));
    string.destroy();
    String string2{};
    if (!(g_F8854C & 1)) {
        global<u32>(game::exe::var::data::data_F8854C) |= 1;
        exe::NativeString_Assign(&string2, kText_luakod);
        const s32 characters = string2.characters.address;
        g_F88548 = 0;
        if (characters != 0) {
            Object_9* object = pointer<Object_9>(string2.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    s32 value{};
    EntityPose* dword0C{};
    u32 value2{};
    do {
        exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
        exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
        dword0C = exe::NativeTaggedB6_ReadDword0C(&luaObject);
        if (dword0C == pointer<EntityPose>(0x1)) {
            dword0C = pointer<EntityPose>(exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
            if (u8(addressOf(dword0C)) != 0) {
                value2 = 1u;
                value = 1;
                break;
            }
            value2 = 1u;
        }
        else {
            value2 = 0u;
        }
        value = 0;
    } while (false);
    if (value2 & 1) exe::LuaObject_Destruct(&luaObject2, dword0C);
    EntityPose* integerOrDefault{};
    if (u8(value) == 0) {
        integerOrDefault = nullptr;
    }
    else {
        integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0), 0);
        exe::LuaObject_Destruct(&luaObject2, integerOrDefault);
    }
    if (::script::noPlayer(s32(addressOf(integerOrDefault)), "Scoring_GetPlayerShotDown")) integerOrDefault = nullptr;
    Object_15* object2 = pointer<Object_15>(g_E188A8->field_21A0 + 4);
    s32 value_8 = s32(addressOf(integerOrDefault) * 644u);
    s32 characters2 = at<s32>(pointer<u8>(at<s32>(object2, s32(u32(value_8) + 184u))), 0);
    s32 length2 = addressOf(advance(&object2->items_B4[0], value_8));
    Object_14 local{};
    local.field_8 = value_8;
    string.length = length2;
    string.characters.address = characters2;
    s32 value3 = 0;
    s32 value4{};
    Object_17* child_4{};
    s32 characters3{};
    s32 value5{};
    Object_17* object3{};
    for (;;) {
        Object_18* object4 = pointer<Object_18>(g_E188A8->field_21A0 + 4);
        const s32 value6 = at<s32>(object4, s32(u32(value_8) + 184u));
        checked::checkIteratorOwner(u32(length2), addressOf(object4) + u32(value_8) + 180u);
        if (characters2 == value6) break;
        checked::checkIteratorNode(u32(length2), u32(characters2));
        if (at<s32>(pointer<char>(characters2), 12) == 1) {
            checked::checkIterator(u32(characters2) != at<u32>(pointer<char>(length2), 4));
            s32* child_0 = pointer<s32>(characters2 + 16);
            local.field_4.address = at<s32>(pointer<u8>(at<s32>(pointer<char>(characters2), 20)), 0);
            local.field_0.address = addressOf(child_0);
            for (;;) {
                checked::checkIterator(u32(characters2) != at<u32>(pointer<char>(length2), 4));
                object3 = pointer<Object_17>(at<s32>(pointer<char>(characters2), 20));
                checked::checkIteratorOwner(addressOf(child_0), u32(characters2) + 16u);
                child_4 = local.field_4.get();
                if (child_4 == object3) break;
                checked::checkIteratorNode(addressOf(child_0), addressOf(child_4));
                characters3 = at<s32>(pointer<u8>(at<s32>(child_4, 20)), 0);
                value4 = addressOf(child_4) + 16u;
                string2.characters.address = characters3;
                string2.length = value4;
                for (;;) {
                    checked::checkIterator(local.field_4.address != at<u32>(child_0, 4));
                    value5 = at<s32>(pointer<char>(value4), 4);
                    checked::checkIteratorOwner(u32(string2.length), u32(value4));
                    if (characters3 == value5) break;
                    checked::checkIteratorNode(u32(string2.length), u32(characters3));
                    if (at<s32>(pointer<char>(characters3), 12) == 7 ||
                            (checked::checkIterator(u32(characters3) != at<u32>(pointer<char>(string2.length), 4)), at<s32>(pointer<char>(characters3), 12) == 9) ||
                            (checked::checkIterator(u32(characters3) != at<u32>(pointer<char>(string2.length), 4)), at<s32>(pointer<char>(characters3), 12) == 8) ||
                            (checked::checkIterator(u32(characters3) != at<u32>(pointer<char>(string2.length), 4)), at<s32>(pointer<char>(characters3), 12) == 10) ||
                            (checked::checkIterator(u32(characters3) != at<u32>(pointer<char>(string2.length), 4)), at<s32>(pointer<char>(characters3), 12) == 11) ||
                            (checked::checkIterator(u32(characters3) != at<u32>(pointer<char>(string2.length), 4)), at<s32>(pointer<char>(characters3), 12) == 12)) {
                        checked::checkIterator(u32(characters3) != at<u32>(pointer<char>(string2.length), 4));
                        value3 = value3 + at<s32>(pointer<char>(characters3), 16);
                    }
                    exe::function_57F4A0(&string2);
                    characters3 = string2.characters.address;
                    child_0 = local.field_0.get();
                }
                exe::function_57F920(&local);
                characters2 = string.characters.address;
                child_0 = local.field_0.get();
                length2 = string.length;
            }
            value_8 = local.field_8;
        }
        exe::function_57F3C0(&string);
        characters2 = string.characters.address;
        length2 = string.length;
    }
    exe::LuaObject_PushInteger(&luaObject, value3);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8BCD80
// to polish: 2 places without a name
EntityPose* LuaBinding_Multi_GetPlayers(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Multi_GetPlayers_failed));
    string.destroy();
    if (!(g_F88554 & 1)) {
        global<u32>(game::exe::var::data::data_F88554) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F88550 = 0;
        if (characters != 0) {
            Object_9* object = pointer<Object_9>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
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
    exe::LuaObject_NewTable(&luaObject, &luaObject2);
    s32 value = 6348;
    s32 value2 = 0;
    do {
        Object_19* object2 = pointer<Object_19>(at<s32>(g_E188A8, value));
        if (object2->field_9 == 0) exe::LuaObject_SetIntegerAtIndex(&luaObject2, value2, object2->field_28);
        value += 4;
        ++value2;
    } while (value < 6380);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, resultCount));
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8BF460
EntityPose* LuaBinding_GetCameraRelPosL(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_luaMW_GetCameraRelPosL_failed));
    string.destroy();
    if (!(g_F885D4 & 1)) {
        global<u32>(game::exe::var::data::data_F885D4) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F885D0 = 0;
        if (characters != 0) {
            Object_9* object = pointer<Object_9>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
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
    if (::script::gone(fromLuaTable, "GetCameraRelPosL")) {
        auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
        exe::LuaObject_Destruct(&luaObject, resultCount);
        exe::LuaStateOwner_Close(&luaStateOwner);
        return resultCount;
    }
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_NewTable(&luaObject, &luaObject2);
    auto* missionScoring = g_E188A8.get();
    auto* child_18CC = as<Transform>(missionScoring->items_18CC[76].get());
    if (!(child_18CC->flags & 2)) missionScoring = exe::Transform_RefreshWorldMatrix(child_18CC);
    const s32 clearedOnRefresh = fromLuaTable->clearedOnRefresh;
    const float x_124 = child_18CC->field_124;
    const float x_128 = child_18CC->field_128;
    string.length = bitsOf(child_18CC->field_120);
    string.characters.address = bitsOf(x_124);
    at<float>(&string, 8) = x_128;
    if (clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(fromLuaTable, missionScoring);
        fromLuaTable->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&fromLuaTable->field_110, &fromLuaTable->world);
    }
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(&string, &place, &fromLuaTable->field_110);
    string.length = bitsOf(place.x);
    string.characters.address = bitsOf(place.y);
    at<float>(&string, 8) = place.z;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_SetVector3Fields(&luaObject2, &string));
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8BFD50
EntityPose* LuaBinding_GetInputOn(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_GetInputOn_failed));
    string.destroy();
    if (!(g_F885EC & 1)) {
        global<u32>(game::exe::var::data::data_F885EC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F885E8 = 0;
        if (characters != 0) {
            Object_9* object = pointer<Object_9>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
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
    auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    auto* singleton2 = exe::InputManager_GetSingleton(0);
    const s32 number = s32(addressOf(integer));
    bool yes = false;                                                      // memreview: a number that is no input is not on; the exe read beside the list
    if (number >= 0 && number < at<s32>(singleton2, 8)) {
        Object_22* object2 = pointer<Object_22>(number * 48 + singleton2->field_4);
        yes = object2->field_28 != 0 && object2->field_24 > 0.0f;
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_PushBoolean(&luaObject, yes));
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8C2970
EntityPose* LuaBinding_InsertFishSchool(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_InsertFishSchool_failed));
    string.destroy();
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, integer);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_ReadVector3(&luaObject3, exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1)));
    exe::FishSchool_CreateFromDesc(integer, &luaObject3);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_ScoringSetConditionMessage), "auto_script", "LuaBinding_ScoringSetConditionMessage", enter_8BBE00},
    {EXE_ROW(fn::script::LuaBinding_ScoringGetPlayerShotDown), "auto_script", "LuaBinding_ScoringGetPlayerShotDown", GAME_MEMBER(LuaBinding_ScoringGetPlayerShotDown)},
    {EXE_ROW(fn::script::LuaBinding_Multi_GetPlayers), "auto_script", "LuaBinding_Multi_GetPlayers", GAME_MEMBER(LuaBinding_Multi_GetPlayers)},
    {EXE_ROW(fn::script::LuaBinding_GetCameraRelPosL), "auto_script", "LuaBinding_GetCameraRelPosL", GAME_MEMBER(LuaBinding_GetCameraRelPosL)},
    {EXE_ROW(fn::script::LuaBinding_GetInputOn), "auto_script", "LuaBinding_GetInputOn", GAME_MEMBER(LuaBinding_GetInputOn)},
    {EXE_ROW(fn::script::LuaBinding_InsertFishSchool), "auto_script", "LuaBinding_InsertFishSchool", GAME_MEMBER(LuaBinding_InsertFishSchool)},
};
const bool installed = install(rows);
}  // namespace
}
