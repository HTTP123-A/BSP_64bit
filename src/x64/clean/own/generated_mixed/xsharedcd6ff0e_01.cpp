// xsharedcd6ff0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd6ff0e_calls.h"

namespace game::xsharedcd6ff0e {
namespace {
// CD6FF0
s32 function_CD6FF0() {
    exe::GuiWidgetD5BBF8Pool_Construct(0xF8BC10u);
    return exe::function_BF6FF5(kFunction_CE0A00);
}

// CD7030
void function_CD7030() {
    if (g_F8BC80 != 0) return;
    g_F8BC80 = 1;
    g_F8BC90 = kText_cGuiElement;
    exe::TypeInfo_InitializeRoot(0x109DB84u);
    g_F8BC8C.address = g_109DB84.address;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8BC88 = value_4;
}

// CD7080
s32 function_CD7080() {
    exe::GuiWidgetPool_Construct(0xF8BC94u);
    return exe::function_BF6FF5(kFunction_CE0A20);
}

// CD70A0
s32 function_CD70A0() {
    exe::GuiButtonPool_Construct(0xF8BD00u);
    return exe::function_BF6FF5(kFunction_CE0A30);
}

// CD70F0
s32 function_CD70F0() {
    exe::GuiMoviePool_Construct(0xF8BD4Cu);
    return exe::function_BF6FF5(kFunction_CE0A50);
}

// CD7110
void function_CD7110() {
    if (g_F8BD48 != 0) return;
    g_F8BD48 = 1;
    g_F8BD90 = kText_cGuiMovie;
    exe::GuiElement_TypeIdInit(0xF8BC88u);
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
    exe::GuiIconPool_Construct(0xF8BDA0u);
    return exe::function_BF6FF5(kFunction_CE0A70);
}

// CD9260
s32 PropertyRecordPool_AtExit() {
    return exe::EnumNodePool_Destroy14h(0xE175B0u);
}

// CDC6A0
Object_3* CG_command_type_dtor() {
    auto* object_3 = g_E19A70.get();
    g_E08EF8 = kTable_CommandClass;
    while (object_3) {
        if (object_3->field_8 == 0xe08ef8) {
            auto* eraseNode = exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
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
    {0xCD6FF0, "auto_mixed", "function_CD6FF0", GAME_STDCALL(function_CD6FF0)},
    {0xCD7030, "auto_mixed", "function_CD7030", GAME_STDCALL(function_CD7030)},
    {0xCD7080, "auto_mixed", "function_CD7080", GAME_STDCALL(function_CD7080)},
    {0xCD70A0, "auto_mixed", "function_CD70A0", GAME_STDCALL(function_CD70A0)},
    {0xCD70F0, "auto_mixed", "function_CD70F0", GAME_STDCALL(function_CD70F0)},
    {0xCD7110, "auto_mixed", "function_CD7110", GAME_STDCALL(function_CD7110)},
    {0xCD7180, "auto_mixed", "function_CD7180", GAME_STDCALL(function_CD7180)},
    {0xCD9260, "auto_mixed", "PropertyRecordPool_AtExit", GAME_STDCALL(PropertyRecordPool_AtExit)},
    {0xCDC6A0, "auto_mixed", "CG_command_type_dtor", GAME_STDCALL(CG_command_type_dtor)},
    {0xCDDE70, "auto_mixed", "function_CDDE70", GAME_STDCALL(function_CDDE70)},
    {0xCDE2B0, "auto_mixed", "function_CDE2B0", GAME_STDCALL(function_CDE2B0)},
    {0xCDEA50, "auto_mixed", "function_CDEA50", GAME_STDCALL(function_CDEA50)},
};
const bool installed = install(rows);
}  // namespace
}
