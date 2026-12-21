// xmission992f60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission992f60e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout992f60e {
namespace {
// 993140
XLiveStatsField* MissionStatField_Construct(XLiveStatsField* self, s32 arg1, s32 arg2, s32 arg3, char* to, s32 arg5) {
    String& string = argumentObject<String>(3);
    auto* string2 = &self->field_8;
    string2->length = 0;
    string2->characters.address = 0;
    const s32 length2 = string.length;
    self->field_0 = arg1;
    self->field_4 = arg2;
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), string.characters.get(), u32(string2->length));
    }
    auto* characters = string.characters.get();
    self->field_10 = at<s32>(&string, 8);
    self->field_18 = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveStatsField_Construct), "auto_shared_mission", "MissionStatField_Construct", GAME_MEMBER(MissionStatField_Construct)},
};
extern "C" const x32::Fn k3a_00993140 = GAME_MEMBER(MissionStatField_Construct); extern "C" void k3_00993140(x32::Cpu& c) { k3a_00993140(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
