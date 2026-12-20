// xmenu45f110e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu45f110e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu45f110e {
namespace {
// 45F110
// to polish: 13 places without a name
MovieRecord* MovieRecord_CopyConstruct(MovieRecord* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = &self->field_8;
    auto* string3 = advance(string, 8);
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string3);
    auto* string4 = &self->field_14;
    auto* string5 = advance(string, 20);
    self->field_10 = at<u8>(string, 16);
    string4->length = 0;
    string4->characters.address = 0;
    string4->assign(*string5);
    auto* string6 = &self->field_20;
    auto* string7 = advance(string, 32);
    self->field_1C = at<u8>(string, 28);
    string6->length = 0;
    string6->characters.address = 0;
    string6->assign(*string7);
    auto* string8 = &self->field_2C;
    auto* string9 = advance(string, 44);
    self->field_28 = at<u8>(string, 40);
    string8->length = 0;
    string8->characters.address = 0;
    string8->assign(*string9);
    auto* string10 = &self->field_38;
    auto* string11 = advance(string, 56);
    self->field_34 = at<u8>(string, 52);
    string10->length = 0;
    string10->characters.address = 0;
    string10->assign(*string11);
    auto* string12 = &self->field_40;
    auto* string13 = advance(string, 64);
    string12->length = 0;
    string12->characters.address = 0;
    string12->assign(*string13);
    auto* string14 = &self->field_4C;
    auto* string15 = advance(string, 76);
    self->field_48 = at<u8>(string, 72);
    string14->length = 0;
    string14->characters.address = 0;
    string14->assign(*string15);
    self->field_54 = at<u8>(string, 84);
    return self;
}

// 45F3A0
s32 function_45F3A0(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 88;
    const s32 value2 = arg3 - value * 88;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 88;
            exe::MovieRecord_Assign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 45F600
void EngineMovie_Stop(EngineMovie* self) {
    self->field_4 = bitsOf(self->field_0);
    self->field_60 = 4;
    exe::StreamedDialogManager_SetAllPaused(g_F8BBCC, 1);
    auto* soundManager = g_F8BBD8.get();
    if (soundManager->field_6C != 0.0f) {
        soundManager->field_6C = 0.0f;
        auto* soundManager2 = g_F8BBD8.get();
        exe::SoundManager_ApplyGlobalLevel(soundManager2, soundManager2->field_4C);
    }
    callVirtual(g_F8BBCC.get(), 1 /* Update */, {0});
    exe::SoundFrame_ServiceInline();
    auto* sceneDatabase = g_E18680.get();
    if (sceneDatabase) exe::SceneDatabase_KillPass(sceneDatabase);
    exe::PanelOwner_Reset(g_E188A8->dialogue);
    if (g_E18680) exe::Game_CallLuaEntryPointForced(g_E188A8, kText_luaPrecacheUnits, 0);
    exe::VehicleClassRegistry_ClearLuaClassTables();
    exe::DeviceClassRegistry_ClearLuaClassTables();
    exe::BulletClasses_ReloadFromLua();
    exe::Stationary_ResetLuaClassTable();
    exe::WreckClass_ClearLuaGlobal();
    exe::SoldierClass_ClearLuaGlobal();
    exe::BuoyClass_ResetLuaTable();
    exe::CloudClass_ResetLuaTable();
    exe::function_4708A0();
    exe::PlanePartClass_ClearLuaGlobal();
    exe::MarkerClasses_ResetLuaTable();
    exe::Effects_ClearLuaTable();
    auto* game2 = g_E188A8.get();
    auto* luaMachine_4 = game2->scriptHost->luaMachine_4.get();
    if (luaMachine_4) {
        exe::LuaMachine_RunString(luaMachine_4, kText_collectgarbage_collect, 0, 0, 2);
        game2 = g_E188A8.get();
    }
    game2->controlsUnit = 0;
    exe::Game_BuildLocalPlayerUnitLists(game2);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[13]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const bool isFunction = exe::LuaObject_IsFunction(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&g_E188A8->lua, &luaObject2), &luaObject, kText_luaStageInit));
    const bool yes = isFunction && g_E18680;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, isFunction));
    if (yes) {
        auto* game3 = g_E188A8.get();
        String string3{};
        u32 value{};
        String* assign{};
        if (game3->mission == 0) {
            assign = exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
            value = 4u;
        }
        else {
            assign = pointer<String>(game3->mission + 2316);
            value = 0u;
        }
        struct { Scene part; u8 rest[4]; } scene_{};
        Scene& scene = scene_.part;
        const s32 deriveShortName = exe::Scene_DeriveShortName(&scene, assign, 1);
        String string{};
        String string2{};
        struct { FileBlock part; u8 rest[24]; } fileBlock_{};
        FileBlock& fileBlock = fileBlock_.part;
        exe::FileBlock_Construct(&fileBlock, exe::NativeString_Concat(exe::NativeString_Assign(&string2, kText__4), &string, deriveShortName), 1);
        string.destroy();
        string2.destroy();
        as<String>(&scene)->destroy();
        if (value & 4) string3.destroy();
        exe::Game_CallLuaEntryPointForced(g_E188A8, kText_luaStageInitMulti, 0);
        exe::Game_CallLuaEntryPointThreadSafe(g_E188A8, kText_luaStageInit, 0);
        exe::FileBlock_Destroy(&fileBlock);
    }
    callVirtual(g_E198C4->field_84->field_20.get(), 13, {0});
    callVirtual(g_E198C4->field_84->field_70.get(), 13, {0});
    exe::StreamedDialogManager_SetAllPaused(g_F8BBCC, 0);
    exe::Scene_BuildQuadTreesForType(g_E188A8->effects);
    exe::AllocatorList_TrimAll();
}

// 45FAF0
void function_45FAF0(MovieRecord* movieRecord, MovieRecord* movieRecord2, s32 arg3) {
    for (; movieRecord != movieRecord2; ++movieRecord) exe::MovieRecord_Assign(movieRecord, arg3);
}

// 45FC30
void function_45FC30() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 45FCA0
void function_45FCA0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4600E0
s32 function_4600E0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_45FD40(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 88 + arg1;
}

// 4601B0
void function_4601B0(SceneRecord* sceneRecord, SceneRecord* sceneRecord2) {
    for (; sceneRecord != sceneRecord2; sceneRecord += 22) exe::SceneRecord_DestroyEightStrings(sceneRecord);
}

// 4602C0
// to be polished: plain form, because: plain form asked for
void enter_4602C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word418 = memory<u32>(entry - 0x418), &word41C = memory<u32>(entry - 0x41C), &word420 = memory<u32>(entry - 0x420), &word424 = memory<u32>(entry - 0x424);
    u32 &word42C = memory<u32>(entry - 0x42C), &word430 = memory<u32>(entry - 0x430), &word434 = memory<u32>(entry - 0x434), &word438 = memory<u32>(entry - 0x438);
    u32 &word43C = memory<u32>(entry - 0x43C), &word440 = memory<u32>(entry - 0x440), &word444 = memory<u32>(entry - 0x444), &word448 = memory<u32>(entry - 0x448);
    u32 &word44C = memory<u32>(entry - 0x44C), &word450 = memory<u32>(entry - 0x450), &word454 = memory<u32>(entry - 0x454);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_EngineMovie_ParseFile;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word434 = ebx;
    word438 = ebp;
    word43C = esi;
    esi = arg1;
    ebp = 0;
    eax = entry - 0x430;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    word440 = edi;
    ebx = ecx;
    word430 = ebp;
    word42C = ebp;
    if (zero) goto at460322;
    eax = memory<u32>(esi);
    word444 = 1;
    word448 = eax;
    ecx = entry - 0x430;
    enter(c, entry - 0x448, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x48);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto at460322;
    ecx = word430;
    edx = memory<u32>(esi + 4);
    eax = word42C;
    word444 = ecx;
    word448 = edx;
    word44C = eax;
    enter(c, entry - 0x44C, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x5F);  // _memcpy
at460322:
    ecx = entry - 0x430;
    word444 = ecx;
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    word4 = ebp;
    enter(c, entry - 0x444, game::exe::fn::effects::resolveName, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x79);  // VFS_ResolveExistingName
    if (u8(eax) != 0) goto at460349;
    memory<u32>(ebx + 0x60) = 5;
    goto at4606FF;
at460349:
    word444 = 0x838u;
    enter(c, entry - 0x444, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x93);  // operator_new_00bf681b
    edi = eax;
    word418 = edi;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at460393;
    esi = memory<u32>(esi + 4);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    word444 = game::exe::var::rdata::rdata_CE4F40;  // ";{}=:(,)"
    if (!zero) goto at460379;
    esi = game::exe::var::data::data_E18511;
at460379:
    ecx = (entry - 0x44C);
    word41C = (entry - 0x44C);
    word450 = esi;
    enter(c, entry - 0x450, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0xC8);  // NativeString_Assign
    ecx = edi;
    enter(c, entry - 0x44C, game::exe::fn::other::BSP_SceneTokenizer_Construct, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0xCF);  // SceneTokenizer_Construct
    esi = eax;
    goto at460395;
at460393:
    esi = 0;
at460395:
    word444 = game::exe::var::text::Animations;  // "Animations"
    ecx = esi;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0xE9);  // SceneTokenizer_ExpectToken
    word444 = game::exe::var::rdata::rdata_CE4D38;
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0xF5);  // SceneTokenizer_ExpectToken
    ecx = ebx;
    enter(c, entry - 0x440, game::exe::fn::planes::BSP_EngineMovie_Reset, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0xFC);  // EngineMovie_Reset
    word444 = game::exe::var::text::Movielen;  // "Movielen"
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x108);  // SceneTokenizer_ExpectToken
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x10F);  // SceneTokenizer_ReadToken
    edx = entry - 0x425;
    word444 = edx;
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ReadFloat, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x11B);  // SceneTokenizer_ReadFloat
    memory<float>(ebx) = float(fpu.pop());
    word444 = game::exe::var::text::AspectR;  // "AspectR"
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x129);  // SceneTokenizer_ExpectToken
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x130);  // SceneTokenizer_ReadToken
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x137);  // SceneTokenizer_ReadToken
    word444 = eax;
    ecx = entry - 0x424;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x141);  // NativeString_Assign
    edi = ebx + 0x58;
    eax = entry - 0x424;
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at46043C;
    ecx = word424;
    word444 = 1;
    word448 = ecx;
    ecx = edi;
    enter(c, entry - 0x448, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x162);  // NativeString_Resize
    if (word424 == ebp) goto at46043C;
    eax = memory<u32>(edi);
    edx = word420;
    word444 = eax;
    eax = memory<u32>(edi + 4);
    word448 = edx;
    word44C = eax;
    enter(c, entry - 0x44C, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x179);  // _memcpy
at46043C:
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x183);  // SceneTokenizer_PeekToken
    edx = game::exe::var::text::Animation;  // "Animation"
    ecx = eax;
    enter(c, entry - 0x440, game::exe::fn::cString::compareInsensitive, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x18F);  // CString_CompareInsensitive
    if (eax != 0) goto at46067B;
    goto at460460;
at460460:
    word444 = game::exe::var::text::Animation;  // "Animation"
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x1AC);  // SceneTokenizer_ExpectToken
    word444 = game::exe::var::rdata::rdata_CE4D38;
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x1B8);  // SceneTokenizer_ExpectToken
    word444 = game::exe::var::text::Entitypath;  // "Entitypath"
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x1C4);  // SceneTokenizer_ExpectToken
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x1CB);  // SceneTokenizer_ReadToken
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x1D2);  // SceneTokenizer_ReadToken
    word444 = eax;
    ecx = entry - 0x40C;
    word448 = 0x400u;
    word44C = ecx;
    enter(c, entry - 0x44C, game::exe::fn::other::fn_BF93A4, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x1E2);
    edi = (entry - 0x448);
    eax = entry - 0x40C;
    word41C = (entry - 0x448);
    memory<u32>(edi) = ebp;
    memory<u32>(edi + 4) = ebp;
    ecx = eax + 1;
at4604B7:
    setLow(edx, memory<u8>(eax));
    eax += 1;
    if (u8(edx) != 0) goto at4604B7;
    eax -= ecx;
    word44C = 1;
    word450 = eax;
    ecx = edi;
    enter(c, entry - 0x450, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x20C);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == ebp) goto at4604E7;
    edi = memory<u32>(edi);
    edi += 1;
    word44C = edi;
    edx = entry - 0x40C;
    word450 = edx;
    word454 = eax;
    enter(c, entry - 0x454, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x224);  // _memcpy
at4604E7:
    ecx = ebx;
    enter(c, entry - 0x448, game::exe::fn::planes::BSP_EngineMovie_CreateTrack, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x22E);  // EngineMovie_CreateTrack
    word444 = game::exe::var::text::PointList;  // "PointList"
    ecx = esi;
    ebp = eax;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x23C);  // SceneTokenizer_ExpectToken
    word444 = game::exe::var::rdata::rdata_CE4D38;
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x248);  // SceneTokenizer_ExpectToken
    edi = (entry - 0x448);
    eax = entry - 0x40C;
    word41C = (entry - 0x448);
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    ecx = eax + 1;
at460525:
    setLow(edx, memory<u8>(eax));
    eax += 1;
    if (u8(edx) != 0) goto at460525;
    eax -= ecx;
    word44C = 1;
    word450 = eax;
    ecx = edi;
    enter(c, entry - 0x450, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x27A);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at460555;
    edi = memory<u32>(edi);
    edi += 1;
    word44C = edi;
    ecx = entry - 0x40C;
    word450 = ecx;
    word454 = eax;
    enter(c, entry - 0x454, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x292);  // _memcpy
at460555:
    ecx = ebp;
    enter(c, entry - 0x448, game::exe::fn::other::BSP_MovieTrack_SetEntityPath, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x29C);  // MovieTrack_SetEntityPath
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x2A3);  // SceneTokenizer_PeekToken
    edx = game::exe::var::text::Point;  // "Point"
    ecx = eax;
    enter(c, entry - 0x440, game::exe::fn::cString::compareInsensitive, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x2AF);  // CString_CompareInsensitive
    if (eax != 0) goto at460593;
at460573:
    word444 = ebp;
    word448 = esi;
    ecx = ebx;
    enter(c, entry - 0x448, game::exe::fn::other::BSP_MovieSpline_ReadPoint, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x2BC);  // MovieSpline_ReadPoint
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x2C3);  // SceneTokenizer_PeekToken
    edx = game::exe::var::text::Point;  // "Point"
    ecx = eax;
    enter(c, entry - 0x440, game::exe::fn::cString::compareInsensitive, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x2CF);  // CString_CompareInsensitive
    if (eax == 0) goto at460573;
at460593:
    word444 = game::exe::var::rdata::rdata_CE4CD4;
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x2DF);  // SceneTokenizer_ExpectToken
    word444 = game::exe::var::text::ActionList;  // "ActionList"
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x2EB);  // SceneTokenizer_ExpectToken
    word444 = game::exe::var::rdata::rdata_CE4D38;
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x2F7);  // SceneTokenizer_ExpectToken
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x2FE);  // SceneTokenizer_PeekToken
    edx = game::exe::var::text::Action;  // "Action"
    ecx = eax;
    enter(c, entry - 0x440, game::exe::fn::cString::compareInsensitive, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x30A);  // CString_CompareInsensitive
    if (eax != 0) goto at4605F0;
    edi = edi;
at4605D0:
    word444 = ebp;
    word448 = esi;
    ecx = ebx;
    enter(c, entry - 0x448, game::exe::fn::models::BSP_MovieAnimation_ReadAction, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x319);  // MovieAnimation_ReadAction
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x320);  // SceneTokenizer_PeekToken
    edx = game::exe::var::text::Action;  // "Action"
    ecx = eax;
    enter(c, entry - 0x440, game::exe::fn::cString::compareInsensitive, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x32C);  // CString_CompareInsensitive
    if (eax == 0) goto at4605D0;
at4605F0:
    word444 = game::exe::var::rdata::rdata_CE4CD4;
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x33C);  // SceneTokenizer_ExpectToken
    word444 = game::exe::var::rdata::rdata_CE4CD4;
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x348);  // SceneTokenizer_ExpectToken
    eax = memory<u32>(ebx + 0x68);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = ebx + 0x64;
    word418 = ebp;
    if (!zero) goto at46061A;
    edx = 0;
    goto at460622;
at46061A:
    edx = memory<u32>(edi + 8);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at460622:
    if (eax == 0) goto at46063F;
    ecx = memory<u32>(edi + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at46063F;
    eax = memory<u32>(edi + 8);
    memory<u32>(eax) = ebp;
    eax += 4;
    memory<u32>(edi + 8) = eax;
    goto at46065E;
at46063F:
    ebp = memory<u32>(edi + 8);
    if (eax <= ebp) goto at46064B;
    enter(c, entry - 0x440, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x38B);  // LIBCRT_unmatched_00bf6713
at46064B:
    edx = entry - 0x418;
    word444 = edx;
    word448 = ebp;
    word44C = edi;
    eax = entry - 0x414;
    word450 = eax;
    ecx = edi;
    enter(c, entry - 0x450, game::exe::fn::other::fn_460120, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x39E);
at46065E:
    ecx = esi;
    enter(c, entry - 0x440, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x3A5);  // SceneTokenizer_PeekToken
    edx = game::exe::var::text::Animation;  // "Animation"
    ecx = eax;
    enter(c, entry - 0x440, game::exe::fn::cString::compareInsensitive, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x3B1);  // CString_CompareInsensitive
    ebp = 0;
    if (eax == 0) goto at460460;
at46067B:
    word444 = game::exe::var::rdata::rdata_CE4CD4;
    ecx = esi;
    enter(c, entry - 0x444, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x3C7);  // SceneTokenizer_ExpectToken
    if (esi == ebp) goto at460695;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    word444 = 1;
    ecx = esi;
    enter(c, entry - 0x444, eax, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x3D5);
at460695:
    esi = 0;
at460697:
    ecx = memory<u32>(ebx + 0x68);
    if (ecx == ebp) goto at4606D1;
    eax = memory<u32>(ebx + 0x6C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at4606D1;
    if (ecx == ebp) goto at4606BA;
    eax = memory<u32>(ebx + 0x6C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at4606BF;
at4606BA:
    enter(c, entry - 0x440, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x3FF);  // LIBCRT_unmatched_00bf6713
at4606BF:
    ecx = memory<u32>(ebx + 0x68);
    ecx = memory<u32>(ecx + esi * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 8);
    enter(c, entry - 0x440, eax, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x40C);
    esi += 1;
    goto at460697;
at4606D1:
    ecx = ebx;
    enter(c, entry - 0x440, game::exe::fn::planes::BSP_EngineMovie_Rewind, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x418);  // EngineMovie_Rewind
    ecx = word420;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at4606FF;
    eax = word424;
    word444 = 1;
    eax += 1;
    word448 = eax;
    word44C = ecx;
    enter(c, entry - 0x44C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x438);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x43F);  // SizedStoragePool_ReturnBlock
at4606FF:
    ecx = word42C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at460729;
    eax = word430;
    word444 = 1;
    eax += 1;
    word448 = eax;
    word44C = ecx;
    enter(c, entry - 0x44C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x462);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_EngineMovie_ParseFile + 0x469);  // SizedStoragePool_ReturnBlock
at460729:
    ecx = wordC;
    edi = word440;
    esi = word43C;
    ebp = word438;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word434;
    c.esp = entry + 8; return;
}

// 460A20
Object_19* function_460A20(Object_18* self, Object_19* object, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value{};
    s32 value2{};
    s32 value_42{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 88;
        if (value3 != 0) {
            checked::checkIteratorRange(value_4, value_8);
            checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value4 = (arg3 - value_4) / 88;
            value2 = value4;
            exe::STL_Vector_InsertN(self, arg2, arg3, 1, arg4);
            value_42 = self->field_4;
            checked::checkIteratorRange(value_42, at<u32>(self, 8));
            value = value2 * 88 + value_42;
            checked::checkIteratorPoint(self, value);
            object->field_0.address = addressOf(self);
            object->field_4 = value;
            return object;
        }
    }
    value2 = 0;
    exe::STL_Vector_InsertN(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    checked::checkIteratorRange(value_42, at<u32>(self, 8));
    value = value2 * 88 + value_42;
    checked::checkIteratorPoint(self, value);
    object->field_0.address = addressOf(self);
    object->field_4 = value;
    return object;
}

// 464350
void MovieAction_UnParent_Run(MovieAction* self, s32 arg1) {
    auto* engineMovie_38 = g_E188A8->engineMovie_38.get();
    auto* trackByEntity = exe::EngineMovie_FindTrackByEntity(engineMovie_38, arg1);
    exe::MovieTrack_Unparent(trackByEntity, self->num, engineMovie_38->field_4);
}

// 464870
void MovieAction_SetParent_Run(MovieAction* self, s32 arg1) {
    auto* engineMovie_38 = g_E188A8->engineMovie_38.get();
    auto* trackByEntity = exe::EngineMovie_FindTrackByEntity(engineMovie_38, arg1);
    auto* trackByEntity2 = exe::EngineMovie_FindTrackByEntity(engineMovie_38, self->entity);
    if (!trackByEntity2) return;
    const s32 value_4 = engineMovie_38->field_4;
    const float num = self->num;
    Vec3 place{};
    place.x = self->offsetX;
    place.y = self->offsetY;
    place.z = self->offsetZ;
    exe::MovieTrack_SetParent(trackByEntity, num, trackByEntity2, &place, value_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovieRecord_CopyConstruct), "auto_menu", "MovieRecord_CopyConstruct", GAME_MEMBER(MovieRecord_CopyConstruct)},
    {EXE_ROW(fn::menu::function_45F3A0), "auto_menu", "function_45F3A0", GAME_CDECL(function_45F3A0)},
    {EXE_ROW(fn::planes::BSP_EngineMovie_Stop), "auto_menu", "EngineMovie_Stop", GAME_MEMBER(EngineMovie_Stop)},
    {EXE_ROW(fn::menu::fn_45FAF0), "auto_menu", "function_45FAF0", GAME_CDECL(function_45FAF0)},
    {EXE_ROW(fn::menu::function_45FC30), "auto_menu", "function_45FC30", GAME_STDCALL(function_45FC30)},
    {EXE_ROW(fn::menu::fn_45FCA0), "auto_menu", "function_45FCA0", GAME_STDCALL(function_45FCA0)},
    {EXE_ROW(fn::menu::fn_4600E0), "auto_menu", "function_4600E0", GAME_MEMBER(function_4600E0)},
    {EXE_ROW(fn::menu::fn_4601B0), "auto_menu", "function_4601B0", GAME_STDCALL(function_4601B0)},
    {s32(game::exe::fn::planes::BSP_EngineMovie_ParseFile), "auto_menu", "EngineMovie_ParseFile", enter_4602C0},
    {EXE_ROW(fn::menu::function_460A20), "auto_menu", "function_460A20", GAME_MEMBER(function_460A20)},
    {EXE_ROW(fn::menu::MovieAction_UnParent_Run), "auto_menu", "MovieAction_UnParent_Run", GAME_MEMBER(MovieAction_UnParent_Run)},
    {EXE_ROW(fn::menu::MovieAction_SetParent_Run), "auto_menu", "MovieAction_SetParent_Run", GAME_MEMBER(MovieAction_SetParent_Run)},
};
extern "C" const x32::Fn k3a_0045F110 = GAME_MEMBER(MovieRecord_CopyConstruct); extern "C" void k3_0045F110(x32::Cpu& c) { k3a_0045F110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045FAF0 = GAME_CDECL(function_45FAF0); extern "C" void k3_0045FAF0(x32::Cpu& c) { k3a_0045FAF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045FCA0 = GAME_STDCALL(function_45FCA0); extern "C" void k3_0045FCA0(x32::Cpu& c) { k3a_0045FCA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004600E0 = GAME_MEMBER(function_4600E0); extern "C" void k3_004600E0(x32::Cpu& c) { k3a_004600E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004601B0 = GAME_STDCALL(function_4601B0); extern "C" void k3_004601B0(x32::Cpu& c) { k3a_004601B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004602C0 = &::game::xmenu45f110e::enter_4602C0; extern "C" void k3_004602C0(x32::Cpu& c) { k3a_004602C0(c); }   // K3 direct target (batch 6: adapter of this module)
