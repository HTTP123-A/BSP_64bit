// xsharedcdff60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdff60e_calls.h"

namespace game::xsharedcdff60e {
namespace {
// CDFF60
void function_CDFF60() {
    exe::BotTaskFactory_Unregister(0xF8A4D8u);
}

// CDFF70
void function_CDFF70() {
    exe::BotTaskFactory_Unregister(0xF8A4E8u);
}

// CDFF80
void function_CDFF80() {
    exe::BotTaskFactory_Unregister(0xF8A4F8u);
}

// CDFFD0
void function_CDFFD0() {
    exe::BotTaskFactory_Unregister(0xF8A534u);
}

// CE0020
void function_CE0020() {
    exe::BotTaskFactory_Unregister(0xF8A584u);
}

// CE02F0
s32 function_CE02F0() {
    auto* global_F8A738 = g_F8A738.get();
    u32 local[2]{};
    exe::function_A04FD0(0xF8A734u, local, 0xF8A734u, *global_F8A738, 0xF8A734u, global_F8A738);
    exe::free(g_F8A738);
    g_F8A738.address = 0;
    g_F8A73C = 0;
    return 0;
}

// CE0330
void function_CE0330() {
    exe::destroyArray(0xF8A750u, 12, 8, kFunction_976360);
}

// CE0350
s32 function_CE0350() {
    auto* global_F8A744 = g_F8A744.get();
    u32 local[2]{};
    exe::function_971B70(0xF8A740u, local, 0xF8A740u, *global_F8A744, 0xF8A740u, global_F8A744);
    exe::free(g_F8A744);
    g_F8A744.address = 0;
    g_F8A748 = 0;
    return 0;
}

// CE0490
void function_CE0490() {
    exe::destroyArray(0xF8A9E8u, 12, 8, 0xa16e00);
}

// CE04B0
void function_CE04B0() {
    exe::destroyArray(0xF8AA48u, 12, 3, 0xa16e00);
}

// CE04D0
void function_CE04D0() {
    auto* object_1 = g_F8AA70.get();
    auto* child_0 = object_1->field_0.get();
    object_1->field_0.address = addressOf(object_1);
    auto* object_12 = g_F8AA70.get();
    object_12->field_4.address = addressOf(object_12);
    g_F8AA74 = 0;
    if (child_0 != g_F8AA70.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == g_F8AA70.get()) break;
            child_0 = child_02;
        }
    }
    exe::free(g_F8AA70);
    g_F8AA70.address = 0;
}

// CE04E0
void function_CE04E0() {
    auto* object_2 = g_F8AA7C.get();
    auto* child_0 = object_2->field_0.get();
    object_2->field_0.address = addressOf(object_2);
    auto* object_22 = g_F8AA7C.get();
    object_22->field_4.address = addressOf(object_22);
    g_F8AA80 = 0;
    if (child_0 != g_F8AA7C.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == g_F8AA7C.get()) break;
            child_0 = child_02;
        }
    }
    exe::free(g_F8AA7C);
    g_F8AA7C.address = 0;
}

x32::Rep rows[] = {
    {0xCDFF60, "auto_mixed", "function_CDFF60", GAME_STDCALL(function_CDFF60)},
    {0xCDFF70, "auto_mixed", "function_CDFF70", GAME_STDCALL(function_CDFF70)},
    {0xCDFF80, "auto_mixed", "function_CDFF80", GAME_STDCALL(function_CDFF80)},
    {0xCDFFD0, "auto_mixed", "function_CDFFD0", GAME_STDCALL(function_CDFFD0)},
    {0xCE0020, "auto_mixed", "function_CE0020", GAME_STDCALL(function_CE0020)},
    {0xCE02F0, "auto_mixed", "function_CE02F0", GAME_STDCALL(function_CE02F0)},
    {0xCE0330, "auto_mixed", "function_CE0330", GAME_STDCALL(function_CE0330)},
    {0xCE0350, "auto_mixed", "function_CE0350", GAME_STDCALL(function_CE0350)},
    {0xCE0490, "auto_mixed", "function_CE0490", GAME_STDCALL(function_CE0490)},
    {0xCE04B0, "auto_mixed", "function_CE04B0", GAME_STDCALL(function_CE04B0)},
    {0xCE04D0, "auto_mixed", "function_CE04D0", GAME_STDCALL(function_CE04D0)},
    {0xCE04E0, "auto_mixed", "function_CE04E0", GAME_STDCALL(function_CE04E0)},
};
const bool installed = install(rows);
}  // namespace
}
