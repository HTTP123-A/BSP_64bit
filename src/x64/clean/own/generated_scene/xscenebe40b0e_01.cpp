// xscenebe40b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe40b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebe40b0e {
namespace {
// BE4430
s32 NativeStream_WriteString(MemoryStream* self, Object_7* object, s32 arg2) {
    const s32 value_0 = object->field_0;
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_109DB64;
    return callVirtual<s32>(self, 10, {value_4, value_0, arg2});
}

// BE5630
// to polish: block left with break
Object_13* UpperBoundNativeFileStorePendingName(BSP* self, Object_12* key) {
    auto* order = self->order.get();
    auto* child_4 = order->field_4.get();
    s32 stricmp{};
    Object_13* child_0{};
    while (child_4->field_19 == 0) {
        do {
            if (key->field_0 == 0) {
                stricmp = child_4->field_C != 0 ? -1 : 0;
            }
            else {
                if (child_4->field_C == 0) {
                    child_4 = child_4->field_8.get();
                    break;
                }
                stricmp = exe::stricmp(key->field_4, child_4->field_10);
            }
            if (stricmp >= 0) {
                child_4 = child_4->field_8.get();
            }
            else {
                child_0 = child_4->field_0.get();
                order = child_4;
                child_4 = child_0;
            }
        } while (false);
    }
    return order;
}

// BE5750
void DistanceNativeFileStorePendingIterators(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32* to) {
    FileStorePendingIterator& fileStorePendingIterator = argumentObject<FileStorePendingIterator>(1);
    const s32 value_C = fileStorePendingIterator.field_C;
    auto* child_10 = fileStorePendingIterator.field_10.get();
    for (;;) {
        if (u32(fileStorePendingIterator.field_0) == 0 || u32(fileStorePendingIterator.field_0) != u32(arg3)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (fileStorePendingIterator.field_4 == value_C) return;
        ++*child_10;
        exe::FileStorePendingIterator_Advance(&fileStorePendingIterator);
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::scene::NativeStream_WriteString), "auto_scene", "NativeStream_WriteString", GAME_MEMBER(NativeStream_WriteString)},
    {EXE_ROW(fn::files::BSP_UpperBoundNativeFileStorePendingName), "auto_scene", "UpperBoundNativeFileStorePendingName", GAME_MEMBER(UpperBoundNativeFileStorePendingName)},
    {EXE_ROW(fn::files::BSP_DistanceNativeFileStorePendingIterators), "auto_scene", "DistanceNativeFileStorePendingIterators", GAME_CDECL(DistanceNativeFileStorePendingIterators)},
};
extern "C" const x32::Fn k3a_00BE5630 = GAME_MEMBER(UpperBoundNativeFileStorePendingName); extern "C" void k3_00BE5630(x32::Cpu& c) { k3a_00BE5630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5750 = GAME_CDECL(DistanceNativeFileStorePendingIterators); extern "C" void k3_00BE5750(x32::Cpu& c) { k3a_00BE5750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
