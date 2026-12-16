// xsound4ed530e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound4ed530e_calls.h"

namespace game::xsound4ed530e {
namespace {
// 4ED530
void SceneEnvironmentSound_Read(SceneEnvironmentSound* self, s32 extra, s32 arg1, s32 arg2) {
    auto* find = exe::ScenePropertyBag_Find(self->field_C, extra);
    if (find && find->type == 6) {
        auto* find2 = exe::ScenePropertyBag_Find(find->field_C, kText_FileName);
        if (find2 && find2->type == 2) {
            auto* stringValue = exe::SceneProperty_GetStringValue(find2);
            auto* p = stringValue + 1;
            u8* p2{};
            for (;;) {
                p2 = stringValue + 1;
                if (*stringValue == 0) break;
                stringValue = p2;
            }
            if (p2 != p) {
                String string{};
                exe::NativeString_Assign(&string, exe::SceneProperty_GetStringValue(find2));
                String string2{};
                String string3{};
                const s32 concat = exe::NativeString_Concat(exe::NativeString_Assign(&string3, kText_sound_environment), &string2, &string);
                Object_4* object = pointer<Object_4>(arg2 + arg1 * 20);
                exe::NativeString_AssignHeader(advance(object, 3424), concat);
                exe::NativeString_DestroyStorage(&string2);
                exe::NativeString_DestroyStorage(&string3);
                exe::NativeString_DestroyStorage(&string);
                auto* find3 = exe::ScenePropertyBag_Find(find->field_C, kText_Distance);
                if (find3 && find3->type == 1) object->field_D68 = find3->field_C;
                auto* find4 = exe::ScenePropertyBag_Find(find->field_C, kText_Distance2);
                if (find4 && find4->type == 1) object->field_D6C = find4->field_C;
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SceneEnvironmentSound_Read), "auto_sound", "SceneEnvironmentSound_Read", GAME_REGISTERS(SceneEnvironmentSound_Read)},
};
const bool installed = install(rows);
}  // namespace
}
