// xshipsc32860_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc32860_lc2_calls.h"

namespace game::xshipsc32860_lc2 {
namespace {
// C32860
// to polish: 10 places without a name
Object_1* DYN_ConvexHull_SelectExtrudable(float x1) {
    auto* global_109EA00 = g_109EA00.get();
    const s32 global_109EA04 = g_109EA04;
    s32 i{};
    Object_1* child_0{};
    if (global_109EA04 < 4) {
        i = 0;
        child_0 = nullptr;
    }
    else {
        s32 value = (u32(global_109EA04 - 4) >> 2) + 1;
        auto* object = as<Object_2>(global_109EA00 + 2);
        i = value * 4;
        child_0 = nullptr;
        for (;;) {
            if (!child_0 || (at<s32>(object, -8) != 0 && at<float>(pointer<u8>(at<s32>(object, -8)), 32) > child_0->field_20)) {
                child_0 = pointer<Object_1>(at<s32>(object, -8));
            }
            if (!child_0 || (at<s32>(object, -4) != 0 && at<float>(pointer<u8>(at<s32>(object, -4)), 32) > child_0->field_20)) {
                child_0 = pointer<Object_1>(at<s32>(object, -4));
            }
            if (!child_0 || (object->field_0 && object->field_0->field_20 > child_0->field_20)) child_0 = object->field_0.get();
            if (!child_0 || (object->field_4 && object->field_4->field_20 > child_0->field_20)) child_0 = object->field_4.get();
            object = advance(object, 16);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
    for (; i < global_109EA04; ++i) {
        if (!child_0 || (global_109EA00[i] && global_109EA00[i]->field_20 > child_0->field_20)) child_0 = global_109EA00[i].get();
    }
    if (!(child_0->field_20 > x1)) return nullptr;
    return child_0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::DYN_ConvexHull_SelectExtrudable_00C32860), "lanec_ships", "DYN_ConvexHull_SelectExtrudable", GAME_STDCALL(DYN_ConvexHull_SelectExtrudable)},
};
const bool installed = install(rows);
}  // namespace
}
