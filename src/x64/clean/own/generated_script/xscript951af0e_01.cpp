// xscript951af0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript951af0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript951af0e {
namespace {
// 951AF0
VehicleClass* VehicleClass_ConstructFighter(VehicleClass* self) {
    exe::plane_class_construct_base(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    return self;
}

// 951F30
void thunk_BSP_MissionEntity_SetPartyRaceLuaMirror(Battleship* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::MissionEntity_SetPartyRaceLuaMirror(self, arg1, arg2, arg3);
}

// 9588A0
// to polish: 5 places without a name
Object_3* copy_14(float* to, float* to2, Object_3* object) {
    auto* string = as<String>(advance(object, 8));
    auto* string2 = as<String>(to + 2);
    for (; to != to2; to += 5) {
        object->field_0 = *to;
        at<float>(string, -4) = at<float>(string2, -4);
        string->assign(*string2);
        at<s32>(string, 8) = at<s32>(string2, 8);
        object = advance(object, 20);
        string = advance(string, 20);
        string2 = advance(string2, 20);
    }
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_VehicleClass_ConstructFighter), "auto_script", "VehicleClass_ConstructFighter", GAME_MEMBER(VehicleClass_ConstructFighter)},
    {EXE_ROW(fn::planes::setPartyOfUnit), "auto_script", "thunk_BSP_MissionEntity_SetPartyRaceLuaMirror", GAME_MEMBER(thunk_BSP_MissionEntity_SetPartyRaceLuaMirror)},
    {EXE_ROW(fn::other::copy_14_009588a0), "auto_script", "copy_14", GAME_CDECL(copy_14)},
};
extern "C" const x32::Fn k3a_00951AF0 = GAME_MEMBER(VehicleClass_ConstructFighter); extern "C" void k3_00951AF0(x32::Cpu& c) { k3a_00951AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009588A0 = GAME_CDECL(copy_14); extern "C" void k3_009588A0(x32::Cpu& c) { k3a_009588A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
