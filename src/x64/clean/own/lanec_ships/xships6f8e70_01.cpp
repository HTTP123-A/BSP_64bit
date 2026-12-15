// xships6f8e70_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6f8e70_calls.h"

namespace game::xships6f8e70 {
namespace {
// 6F8E70
bool CommandCloseToShip_RequiresTarget() {
    return true;
}

// 6F8E80
s32 CommandCloseToShip_Property10() {
    return 1;
}

// 6F8F00
s32 CommandMoveOnPath_Category() {
    return 3;
}

// 6F8F10
bool CommandMoveOnPath_RequiresTarget() {
    return false;
}

// 6F8F20
s32 CommandMoveOnPath_Property10() {
    return 0;
}

// 6F8F30
Object_1* CommandMoveOnPath_CopyDefaultParameters(Object_1* object) {
    if (!(g_E19A8C & 1)) {
        global<u32>(0xE19A8C) |= 1;
        g_E19A7C = 0.0f;
        g_E19A80 = 0.0f;
        g_E19A84 = 1.0f;
        g_E19A88 = 1.0f;
    }
    const s32 value = global<s32>(0xE19A80);
    object->field_0 = global<s32>(0xE19A7C);
    const s32 value2 = global<s32>(0xE19A84);
    object->field_4 = value;
    const s32 value3 = global<s32>(0xE19A88);
    object->field_8 = value2;
    object->field_C = value3;
    return object;
}

// 6F9010
s32 CommandLeave_Category() {
    return 0;
}

// 6F9020
bool CommandLeave_RequiresTarget() {
    return false;
}

// 6F9030
s32 CommandLeave_Property10() {
    return 0;
}

// 6F90B0
s32 CommandDisband_Category() {
    return 0;
}

// 6F90C0
bool CommandDisband_RequiresTarget() {
    return false;
}

// 6F90D0
s32 CommandDisband_Property10() {
    return 0;
}

// 6F91A0
CommandClass* function_6F91A0(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F91F0
CommandClass* function_6F91F0(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F9240
CommandClass* function_6F9240(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F9290
CommandClass* function_6F9290(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F92E0
CommandClass* function_6F92E0(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F9330
CommandClass* function_6F9330(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F9380
CommandClass* function_6F9380(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F93D0
CommandClass* function_6F93D0(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F9420
CommandClass* function_6F9420(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F9470
CommandClass* function_6F9470(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F94C0
CommandClass* function_6F94C0(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F9510
CommandClass* function_6F9510(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F9560
CommandClass* function_6F9560(CommandClass* self, u32 arg1) {
    self->field_0 = kTable_CommandClass;
    auto* object_3 = g_E19A70.get();
    if (!object_3) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_3->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_3 = object_3->field_4.get();
        } while (object_3);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(0xE19A6Cu, object_3);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {0x6F8E70, "lanec_ships", "CommandCloseToShip_RequiresTarget", GAME_STDCALL(CommandCloseToShip_RequiresTarget)},
    {0x6F8E80, "lanec_ships", "CommandCloseToShip_Property10", GAME_STDCALL(CommandCloseToShip_Property10)},
    {0x6F8F00, "lanec_ships", "CommandMoveOnPath_Category", GAME_STDCALL(CommandMoveOnPath_Category)},
    {0x6F8F10, "lanec_ships", "CommandMoveOnPath_RequiresTarget", GAME_STDCALL(CommandMoveOnPath_RequiresTarget)},
    {0x6F8F20, "lanec_ships", "CommandMoveOnPath_Property10", GAME_STDCALL(CommandMoveOnPath_Property10)},
    {0x6F8F30, "lanec_ships", "CommandMoveOnPath_CopyDefaultParameters", GAME_STDCALL(CommandMoveOnPath_CopyDefaultParameters)},
    {0x6F9010, "lanec_ships", "CommandLeave_Category", GAME_STDCALL(CommandLeave_Category)},
    {0x6F9020, "lanec_ships", "CommandLeave_RequiresTarget", GAME_STDCALL(CommandLeave_RequiresTarget)},
    {0x6F9030, "lanec_ships", "CommandLeave_Property10", GAME_STDCALL(CommandLeave_Property10)},
    {0x6F90B0, "lanec_ships", "CommandDisband_Category", GAME_STDCALL(CommandDisband_Category)},
    {0x6F90C0, "lanec_ships", "CommandDisband_RequiresTarget", GAME_STDCALL(CommandDisband_RequiresTarget)},
    {0x6F90D0, "lanec_ships", "CommandDisband_Property10", GAME_STDCALL(CommandDisband_Property10)},
    {0x6F91A0, "lanec_ships", "function_6F91A0", GAME_MEMBER(function_6F91A0)},
    {0x6F91F0, "lanec_ships", "function_6F91F0", GAME_MEMBER(function_6F91F0)},
    {0x6F9240, "lanec_ships", "function_6F9240", GAME_MEMBER(function_6F9240)},
    {0x6F9290, "lanec_ships", "function_6F9290", GAME_MEMBER(function_6F9290)},
    {0x6F92E0, "lanec_ships", "function_6F92E0", GAME_MEMBER(function_6F92E0)},
    {0x6F9330, "lanec_ships", "function_6F9330", GAME_MEMBER(function_6F9330)},
    {0x6F9380, "lanec_ships", "function_6F9380", GAME_MEMBER(function_6F9380)},
    {0x6F93D0, "lanec_ships", "function_6F93D0", GAME_MEMBER(function_6F93D0)},
    {0x6F9420, "lanec_ships", "function_6F9420", GAME_MEMBER(function_6F9420)},
    {0x6F9470, "lanec_ships", "function_6F9470", GAME_MEMBER(function_6F9470)},
    {0x6F94C0, "lanec_ships", "function_6F94C0", GAME_MEMBER(function_6F94C0)},
    {0x6F9510, "lanec_ships", "function_6F9510", GAME_MEMBER(function_6F9510)},
    {0x6F9560, "lanec_ships", "function_6F9560", GAME_MEMBER(function_6F9560)},
};
const bool installed = install(rows);
}  // namespace
}
