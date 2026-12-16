// xsharedcd6ff0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd6ff0e_calls.h"

namespace game::xsharedcd6ff0e {
namespace {
// CD6FF0
s32 function_CD6FF0() {
    exe::GuiWidgetD5BBF8Pool_Construct(game::exe::var::data::data_F8BC10);
    return exe::function_BF6FF5(kFunction_CE0A00);
}

// CD7030
void function_CD7030() {
    if (g_F8BC80 != 0) return;
    g_F8BC80 = 1;
    g_F8BC90 = kText_cGuiElement;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    g_F8BC8C.address = g_109DB84.address;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8BC88 = value_4;
}

// CD7080
s32 function_CD7080() {
    exe::GuiWidgetPool_Construct(game::exe::var::data::guiWidgetPool);
    return exe::function_BF6FF5(kFunction_CE0A20);
}

// CD70A0
s32 function_CD70A0() {
    exe::GuiButtonPool_Construct(game::exe::var::data::allocateButton);
    return exe::function_BF6FF5(kFunction_CE0A30);
}

// CD70F0
s32 function_CD70F0() {
    exe::GuiMoviePool_Construct(game::exe::var::data::data_F8BD4C);
    return exe::function_BF6FF5(kFunction_CE0A50);
}

// CD7110
void function_CD7110() {
    if (g_F8BD48 != 0) return;
    g_F8BD48 = 1;
    g_F8BD90 = kText_cGuiMovie;
    exe::GuiElement_TypeIdInit(game::exe::var::menu::nameBaseClassValue);
    auto* typeId = g_F8BC8C.get();
    g_F8BD88 = g_F8BC88;
    g_F8BD8C.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8BD84 = value_4;
}

// CD7180
s32 function_CD7180() {
    exe::GuiIconPool_Construct(game::exe::var::data::guiIconPool);
    return exe::function_BF6FF5(kFunction_CE0A70);
}

// CD9260
s32 PropertyRecordPool_AtExit() {
    return exe::EnumNodePool_Destroy14h(game::exe::var::data::data_E175B0);
}

// CDC6A0
Object_3* CG_command_type_dtor() {
    auto* object_3 = g_E19A70.get();
    g_E08EF8 = kTable_CommandClass;
    while (object_3) {
        if (object_3->field_8 == game::exe::var::orders) {
            auto* eraseNode = exe::TMPL_DList_EraseNode(game::exe::var::data::data_E19A6C, object_3);
            return eraseNode;
        }
        object_3 = object_3->field_4.get();
    }
    return object_3;
}

// CDDE70
void function_CDDE70() {
    as<String>(&g_F87448)->destroy();
}

// CDE2B0
void function_CDE2B0() {
    as<String>(&g_F8752C)->destroy();
}

// CDEA50
void function_CDEA50() {
    auto* sizedStoragePool = g_F875C8.get();
    g_F875C0 = kTable_RainDescriptor;
    if (sizedStoragePool) {
        const s32 value = g_F875C4 + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_CD6FF0), "auto_mixed", "function_CD6FF0", GAME_STDCALL(function_CD6FF0)},
    {EXE_ROW(fn::mixed::function_CD7030), "auto_mixed", "function_CD7030", GAME_STDCALL(function_CD7030)},
    {EXE_ROW(fn::mixed::function_CD7080), "auto_mixed", "function_CD7080", GAME_STDCALL(function_CD7080)},
    {EXE_ROW(fn::mixed::function_CD70A0), "auto_mixed", "function_CD70A0", GAME_STDCALL(function_CD70A0)},
    {EXE_ROW(fn::mixed::function_CD70F0), "auto_mixed", "function_CD70F0", GAME_STDCALL(function_CD70F0)},
    {EXE_ROW(fn::mixed::function_CD7110), "auto_mixed", "function_CD7110", GAME_STDCALL(function_CD7110)},
    {EXE_ROW(fn::mixed::function_CD7180), "auto_mixed", "function_CD7180", GAME_STDCALL(function_CD7180)},
    {EXE_ROW(fn::other::BSP_PropertyRecordPool_AtExit), "auto_mixed", "PropertyRecordPool_AtExit", GAME_STDCALL(PropertyRecordPool_AtExit)},
    {EXE_ROW(fn::other::CG_command_type_dtor_00cdc6a0), "auto_mixed", "CG_command_type_dtor", GAME_STDCALL(CG_command_type_dtor)},
    {EXE_ROW(fn::shared::fn_CDDE70), "auto_mixed", "function_CDDE70", GAME_STDCALL(function_CDDE70)},
    {EXE_ROW(fn::mixed::function_CDE2B0), "auto_mixed", "function_CDE2B0", GAME_STDCALL(function_CDE2B0)},
    {EXE_ROW(fn::mixed::function_CDEA50), "auto_mixed", "function_CDEA50", GAME_STDCALL(function_CDEA50)},
};
const bool installed = install(rows);
}  // namespace
}
