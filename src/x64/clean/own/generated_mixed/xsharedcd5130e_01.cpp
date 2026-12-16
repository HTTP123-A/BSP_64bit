// xsharedcd5130e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd5130e_calls.h"

namespace game::xsharedcd5130e {
namespace {
// CD5130
s32 function_CD5130() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A584, kText_moveto);
    g_F8A584 = kTable_BotTaskMoveToFactory;
    return exe::function_BF6FF5(kFunction_CE0020);
}

// CD5660
s32 function_CD5660() {
    auto* result = exe::function_A01650();
    g_F8A738.address = addressOf(result);
    result->field_21 = 1;
    auto* object_1 = g_F8A738.get();
    object_1->field_4.address = addressOf(object_1);
    auto* object_12 = g_F8A738.get();
    object_12->field_0.address = addressOf(object_12);
    auto* object_13 = g_F8A738.get();
    object_13->field_8.address = addressOf(object_13);
    g_F8A73C = 0;
    return exe::function_BF6FF5(kFunction_CE02F0);
}

// CD56A0
s32 function_CD56A0() {
    auto* allocateBlankNode = exe::STL_WarningTree24_AllocateBlankNode();
    g_F8A744.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_15 = 1;
    auto* object_2 = g_F8A744.get();
    object_2->field_4.address = addressOf(object_2);
    auto* object_22 = g_F8A744.get();
    object_22->field_0.address = addressOf(object_22);
    auto* object_23 = g_F8A744.get();
    object_23->field_8.address = addressOf(object_23);
    g_F8A748 = 0;
    return exe::function_BF6FF5(kFunction_CE0350);
}

// CD56E0
s32 function_CD56E0() {
    exe::function_BF7CD1(game::exe::var::ai::hintsOfPartyValue, 12, 8, kFunction_978D00, kFunction_976360);
    return exe::function_BF6FF5(kFunction_CE0330);
}

// CD5810
bool function_CD5810() {
    g_F8A8D4 = 0;
    g_F8A8C8 = 0;
    g_F8A8CC = 0.5f;
    g_F8A8D0 = 0.5f;
    g_F8A8F0 = 0;
    g_F8A8E4 = 0;
    g_F8A8E8 = 0.5f;
    g_F8A8EC = 0.5f;
    g_F8A90C = 0;
    g_F8A900 = 0;
    g_F8A904 = 0.5f;
    g_F8A908 = 0.5f;
    g_F8A928 = 0;
    g_F8A91C = 0;
    g_F8A920 = 0.5f;
    g_F8A924 = 0.5f;
    g_F8A944 = 0;
    g_F8A938 = 0;
    g_F8A93C = 0.5f;
    g_F8A940 = 0.5f;
    g_F8A960 = 0;
    g_F8A954 = 0;
    g_F8A958 = 0.5f;
    g_F8A95C = 0.5f;
    g_F8A97C = 0;
    g_F8A970 = 0;
    g_F8A974 = 0.5f;
    g_F8A978 = 0.5f;
    g_F8A998 = 0;
    g_F8A98C = 0;
    g_F8A990 = 0.5f;
    g_F8A994 = 0.5f;
    return false;
}

// CD59F0
s32 function_CD59F0() {
    exe::function_BF7CD1(game::exe::var::ai::groupsOfPartyValue, 12, 8, kFunction_A1E990, s32(game::exe::fn::shared::fn_A16E00));
    return exe::function_BF6FF5(kFunction_CE0490);
}

// CD5A20
s32 function_CD5A20() {
    exe::function_BF7CD1(game::exe::var::ai::groupsOfSideValue, 12, 3, kFunction_A1E990, s32(game::exe::fn::shared::fn_A16E00));
    return exe::function_BF6FF5(kFunction_CE04B0);
}

// CD5A50
s32 function_CD5A50() {
    g_F8AA70 = exe::function_A168A0();
    g_F8AA74 = 0;
    return exe::function_BF6FF5(kFunction_CE04D0);
}

// CD5A80
s32 function_CD5A80() {
    g_F8AA7C = exe::function_A168A0();
    g_F8AA80 = 0;
    return exe::function_BF6FF5(kFunction_CE04E0);
}

// CD5B30
s32 function_CD5B30() {
    exe::function_BF7CD1(game::exe::var::data::data_F8AB08, 12, 7, kFunction_A31910, kFunction_A31920);
    return exe::function_BF6FF5(kFunction_CE04F0);
}

// CD5B60
s32 function_CD5B60() {
    return exe::function_BF6FF5(kFunction_CE0510);
}

// CD6290
s32 function_CD6290() {
    exe::NativeString_Resize(&g_F8ACF8, 5, 1);
    auto* characters = g_F8ACF8.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_CDESI), u32(g_F8ACF8.length + 1));
    g_F8AD00 = 0;
    g_F8AD04 = 0;
    as<String>(&g_F8AD08)->construct(pointer<char>(game::exe::var::rdata::rdata_D08204));
    g_F8AD10 = 3;
    g_F8AD14 = 0;
    as<String>(&g_F8AD18)->construct(pointer<char>(game::exe::var::rdata::rdata_D16604));
    g_F8AD20 = 1;
    g_F8AD24 = 0;
    as<String>(&g_F8AD28)->construct(pointer<char>(game::exe::var::rdata::rdata_D162D4));
    g_F8AD30 = 2;
    g_F8AD34 = 0;
    as<String>(&g_F8AD38)->construct(pointer<char>(game::exe::var::rdata::rdata_D16524));
    g_F8AD40 = 4;
    g_F8AD44 = 0;
    as<String>(&g_F8AD48)->construct(pointer<char>(game::exe::var::rdata::rdata_D16528));
    g_F8AD50 = 5;
    g_F8AD54 = 0;
    as<String>(&g_F8AD58)->construct(pointer<char>(kText_DE));
    g_F8AD60 = 6;
    g_F8AD64 = 0;
    as<String>(&g_F8AD68)->construct(pointer<char>(kText_ES));
    g_F8AD70 = 7;
    g_F8AD74 = 0;
    as<String>(&g_F8AD78)->construct(pointer<char>(kText_SI));
    g_F8AD80 = 8;
    g_F8AD84 = 0;
    as<String>(&g_F8AD88)->construct(pointer<char>(kText_EI));
    g_F8AD90 = 9;
    g_F8AD94 = 0;
    as<String>(&g_F8AD98)->construct(pointer<char>(kText_DI));
    g_F8ADA0 = 10;
    g_F8ADA4 = 0;
    as<String>(&g_F8ADA8)->construct(pointer<char>(kText_DS));
    g_F8ADB0 = 11;
    g_F8ADB4 = 0;
    as<String>(&g_F8ADB8)->construct(pointer<char>(kText_CE));
    g_F8ADC0 = 12;
    g_F8ADC4 = 0;
    as<String>(&g_F8ADC8)->construct(pointer<char>(kText_CS));
    g_F8ADD0 = 13;
    g_F8ADD4 = 0;
    as<String>(&g_F8ADD8)->construct(pointer<char>(kText_CI));
    g_F8ADE0 = 14;
    g_F8ADE4 = 0;
    as<String>(&g_F8ADE8)->construct(pointer<char>(kText_CD));
    g_F8ADF0 = 15;
    g_F8ADF4 = 0;
    as<String>(&g_F8ADF8)->construct(pointer<char>(kText_ESI));
    g_F8AE00 = 16;
    g_F8AE04 = 0;
    as<String>(&g_F8AE08)->construct(pointer<char>(kText_DSI));
    g_F8AE10 = 17;
    g_F8AE14 = 0;
    as<String>(&g_F8AE18)->construct(pointer<char>(kText_DEI));
    g_F8AE20 = 18;
    g_F8AE24 = 0;
    as<String>(&g_F8AE28)->construct(pointer<char>(kText_DES));
    g_F8AE30 = 19;
    g_F8AE34 = 0;
    as<String>(&g_F8AE38)->construct(pointer<char>(kText_CSI));
    g_F8AE40 = 20;
    g_F8AE44 = 0;
    as<String>(&g_F8AE48)->construct(pointer<char>(kText_CEI));
    g_F8AE50 = 21;
    g_F8AE54 = 0;
    as<String>(&g_F8AE58)->construct(pointer<char>(kText_CES));
    g_F8AE60 = 22;
    g_F8AE64 = 0;
    as<String>(&g_F8AE68)->construct(pointer<char>(kText_CDI));
    g_F8AE70 = 23;
    g_F8AE74 = 0;
    as<String>(&g_F8AE78)->construct(pointer<char>(kText_CDS));
    g_F8AE80 = 24;
    g_F8AE84 = 0;
    as<String>(&g_F8AE88)->construct(pointer<char>(kText_CDE));
    g_F8AE90 = 25;
    g_F8AE94 = 0;
    as<String>(&g_F8AE98)->construct(pointer<char>(kText_DESI));
    g_F8AEA0 = 26;
    g_F8AEA4 = 0;
    as<String>(&g_F8AEA8)->construct(pointer<char>(kText_CESI));
    g_F8AEB0 = 27;
    g_F8AEB4 = 0;
    as<String>(&g_F8AEB8)->construct(pointer<char>(kText_CDSI));
    g_F8AEC0 = 28;
    g_F8AEC4 = 0;
    as<String>(&g_F8AEC8)->construct(pointer<char>(kText_CDEI));
    g_F8AED0 = 29;
    g_F8AED4 = 0;
    as<String>(&g_F8AED8)->construct(pointer<char>(kText_CDES));
    g_F8AEE0 = 30;
    g_F8AEE4 = 0;
    as<String>(&g_F8AEE8)->construct(pointer<char>(kText_SessID));
    g_F8AEF0 = 32;
    g_F8AEF4 = 0;
    return exe::function_BF6FF5(kFunction_CE0900);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_CD5130), "auto_mixed", "function_CD5130", GAME_STDCALL(function_CD5130)},
    {EXE_ROW(fn::mixed::function_CD5660), "auto_mixed", "function_CD5660", GAME_STDCALL(function_CD5660)},
    {EXE_ROW(fn::mixed::function_CD56A0), "auto_mixed", "function_CD56A0", GAME_STDCALL(function_CD56A0)},
    {EXE_ROW(fn::mixed::function_CD56E0), "auto_mixed", "function_CD56E0", GAME_STDCALL(function_CD56E0)},
    {EXE_ROW(fn::mixed::function_CD5810), "auto_mixed", "function_CD5810", GAME_STDCALL(function_CD5810)},
    {EXE_ROW(fn::mixed::function_CD59F0), "auto_mixed", "function_CD59F0", GAME_STDCALL(function_CD59F0)},
    {EXE_ROW(fn::mixed::function_CD5A20), "auto_mixed", "function_CD5A20", GAME_STDCALL(function_CD5A20)},
    {EXE_ROW(fn::mixed::function_CD5A50), "auto_mixed", "function_CD5A50", GAME_STDCALL(function_CD5A50)},
    {EXE_ROW(fn::mixed::function_CD5A80), "auto_mixed", "function_CD5A80", GAME_STDCALL(function_CD5A80)},
    {EXE_ROW(fn::mixed::function_CD5B30), "auto_mixed", "function_CD5B30", GAME_STDCALL(function_CD5B30)},
    {EXE_ROW(fn::mixed::function_CD5B60), "auto_mixed", "function_CD5B60", GAME_STDCALL(function_CD5B60)},
    {EXE_ROW(fn::mixed::function_CD6290), "auto_mixed", "function_CD6290", GAME_STDCALL(function_CD6290)},
};
const bool installed = install(rows);
}  // namespace
}
