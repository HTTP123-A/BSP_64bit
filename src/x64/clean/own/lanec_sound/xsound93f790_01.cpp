// xsound93f790_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound93f790_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound93f790 {
namespace {
// 93F790
// to polish: 2 places without a name
Object_2* array12_find_pair(Object_1* self, Object_2* object, s32 arg2) {
    const s32 value_8 = self->field_8;
    if (value_8 <= 0) {
        object->field_0 = 1e+02f;
        object->field_4 = 1e+02f;
        return object;
    }
    auto* child_4 = self->field_4.get();
    auto* object2 = as<Object_4>(advance(child_4, 8));
    s32 value = 0;
    while (object2->field_0 != arg2) {
        ++value;
        object2 = advance(object2, 12);
        if (value >= value_8) {
            object->field_0 = 1e+02f;
            object->field_4 = 1e+02f;
            return object;
        }
    }
    const s32 value2 = value * 3;
    object->field_0 = at<float>(child_4, value2 * 4);
    object->field_4 = child_4->items_4[value2];
    return object;
}

// 93FA70
Object_7* sound_overlay_place_label(Object_5* self, Object_7* object, float x2, float x3, s32 arg4) {
    const s32 value_4 = self->field_4.field_4;
    s32 value{};
    s32 value2{};
    for (;;) {
        s32 value3{};
        s32 value4{};
        if (value_4 < 4) {
            value3 = 0;
            value4 = 1;
        }
        else {
            const s32 value_0 = self->field_4.field_0;
            s32 value5 = (u32(value_4 - 4) >> 2) + 1;
            Object_8* object2 = pointer<Object_8>(value_0 + 12);
            Object_9* object3 = pointer<Object_9>(value_0 + 28);
            value3 = value5 * 4;
            value4 = 1;
            for (;;) {
                if (at<float>(object2, -12) == x2 && at<float>(object2, -8) == x3) value4 = 0;
                if (object2->field_0 == x2 && at<float>(object3, -12) == x3) value4 = 0;
                if (object2->field_C == x2 && object3->field_0 == x3) value4 = 0;
                if (object2->field_18 == x2 && object3->field_C == x3) value4 = 0;
                object2 = advance(object2, 48);
                object3 = advance(object3, 48);
                value2 = value5 - 1;
                if (value5 == 1) break;
                value5 = value2;
            }
        }
        if (value3 < value_4) {
            Object_10* object4 = pointer<Object_10>(self->field_4.field_0 + value3 * 12);
            s32 value6 = value_4 - value3;
            for (;;) {
                if (object4->field_0 == x2 && object4->field_4 == x3) value4 = 0;
                object4 = advance(object4, 12);
                value = value6 - 1;
                if (value6 == 1) break;
                value6 = value;
            }
        }
        if (u8(value4) != 0) break;
        x3 += 12.0f;
    }
    const s32 value_C = self->field_C;
    auto* object5 = &self->field_4;
    if (self->field_4.field_4 == value_C) {
        s32 value7 = value_C * 2;
        if (value7 <= 1) value7 = 1;
        exe::array12_reserve(object5, value7);
    }
    Object_11* object6 = pointer<Object_11>(object5->field_0 + object5->field_4 * 12);
    if (object6) {
        object6->field_0 = x2;
        object6->field_4 = x3;
        object6->field_8 = arg4;
    }
    ++object5->field_4;
    object->field_0 = x2;
    object->field_4 = x3;
    return object;
}

// 9413B0
s32 function_9413B0(Object_12* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 94D030
TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* function_94D030(TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self, u32 arg1) {
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
    if (arg1 & 1) exe::function_A51E70(self);
    return self;
}

// 951AC0
s32 function_951AC0() {
    return 20;
}

// 951AD0
s32 function_951AD0() {
    return 11;
}

// 951B10
s32 function_951B10() {
    return 19;
}

// 951B20
s32 function_951B20() {
    return 10;
}

// 951BD0
s32 function_951BD0() {
    return 8;
}

// 951BF0
s32 function_951BF0() {
    return 18;
}

// 951C00
s32 function_951C00() {
    return 8;
}

// 951CB0
s32 function_951CB0() {
    return 9;
}

// 951CD0
s32 function_951CD0() {
    return 17;
}

// 951CE0
s32 function_951CE0() {
    return 9;
}

// 951D90
s32 function_951D90() {
    return 12;
}

// 951DC0
s32 function_951DC0() {
    return 12;
}

// 951E00
s32 function_951E00() {
    return 16;
}

// 951E10
s32 function_951E10() {
    return 7;
}

// 951E50
s32 function_951E50() {
    return 28;
}

// 951E60
s32 function_951E60() {
    return 15;
}

// 952050
void Unit_ObserverNoop(u32) {

}

// 952060
bool function_952060(u32) {
    return true;
}

// 952070
void function_952070(u32) {

}

// 952640
UnitGunneryCategoryHeader* UnitGunneryCategoryHeader_Construct(UnitGunneryCategoryHeader* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    return self;
}

// 952930
s32 function_952930(UnitGameObject* self, s32 arg1) {
    self->field_4 = arg1;
    return arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::array12_find_pair_0093f790), "lanec_sound", "array12_find_pair", GAME_MEMBER(array12_find_pair)},
    {EXE_ROW(fn::sound::sound_overlay_place_label_0093fa70), "lanec_sound", "sound_overlay_place_label", GAME_MEMBER(sound_overlay_place_label)},
    {EXE_ROW(fn::AI::fn_9413B0), "lanec_sound", "function_9413B0", GAME_MEMBER(function_9413B0)},
    {EXE_ROW(fn::sound::function_94D030), "lanec_sound", "function_94D030", GAME_MEMBER(function_94D030)},
    {EXE_ROW(fn::sound::function_951AC0), "lanec_sound", "function_951AC0", GAME_STDCALL(function_951AC0)},
    {EXE_ROW(fn::sound::function_951AD0), "lanec_sound", "function_951AD0", GAME_STDCALL(function_951AD0)},
    {EXE_ROW(fn::sound::function_951B10), "lanec_sound", "function_951B10", GAME_STDCALL(function_951B10)},
    {EXE_ROW(fn::sound::function_951B20), "lanec_sound", "function_951B20", GAME_STDCALL(function_951B20)},
    {EXE_ROW(fn::sound::function_951BD0), "lanec_sound", "function_951BD0", GAME_STDCALL(function_951BD0)},
    {EXE_ROW(fn::sound::function_951BF0), "lanec_sound", "function_951BF0", GAME_STDCALL(function_951BF0)},
    {EXE_ROW(fn::sound::function_951C00), "lanec_sound", "function_951C00", GAME_STDCALL(function_951C00)},
    {EXE_ROW(fn::sound::function_951CB0), "lanec_sound", "function_951CB0", GAME_STDCALL(function_951CB0)},
    {EXE_ROW(fn::sound::function_951CD0), "lanec_sound", "function_951CD0", GAME_STDCALL(function_951CD0)},
    {EXE_ROW(fn::sound::function_951CE0), "lanec_sound", "function_951CE0", GAME_STDCALL(function_951CE0)},
    {EXE_ROW(fn::sound::function_951D90), "lanec_sound", "function_951D90", GAME_STDCALL(function_951D90)},
    {EXE_ROW(fn::sound::function_951DC0), "lanec_sound", "function_951DC0", GAME_STDCALL(function_951DC0)},
    {EXE_ROW(fn::sound::function_951E00), "lanec_sound", "function_951E00", GAME_STDCALL(function_951E00)},
    {EXE_ROW(fn::sound::function_951E10), "lanec_sound", "function_951E10", GAME_STDCALL(function_951E10)},
    {EXE_ROW(fn::sound::function_951E50), "lanec_sound", "function_951E50", GAME_STDCALL(function_951E50)},
    {EXE_ROW(fn::sound::function_951E60), "lanec_sound", "function_951E60", GAME_STDCALL(function_951E60)},
    {EXE_ROW(fn::sound::Unit_ObserverNoop), "lanec_sound", "Unit_ObserverNoop", GAME_STDCALL(Unit_ObserverNoop)},
    {EXE_ROW(fn::sound::function_952060), "lanec_sound", "function_952060", GAME_STDCALL(function_952060)},
    {EXE_ROW(fn::sound::function_952070), "lanec_sound", "function_952070", GAME_STDCALL(function_952070)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryCategoryHeader_Construct), "lanec_sound", "UnitGunneryCategoryHeader_Construct", GAME_MEMBER(UnitGunneryCategoryHeader_Construct)},
    {EXE_ROW(fn::sound::function_952930), "lanec_sound", "function_952930", GAME_MEMBER(function_952930)},
};
extern "C" const x32::Fn k3a_0093F790 = GAME_MEMBER(array12_find_pair); extern "C" void k3_0093F790(x32::Cpu& c) { k3a_0093F790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093FA70 = GAME_MEMBER(sound_overlay_place_label); extern "C" void k3_0093FA70(x32::Cpu& c) { k3a_0093FA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009413B0 = GAME_MEMBER(function_9413B0); extern "C" void k3_009413B0(x32::Cpu& c) { k3a_009413B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
