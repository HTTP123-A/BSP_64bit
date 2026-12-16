// xmenua4c660e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua4c660e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenua4c660e {
namespace {
// A4C660
// to polish: 3 places without a name
MovieDecoder* MovieDecoder_Construct(MovieDecoder* self, s32 arg1) {
    if (arg1 != 0) {
        self->vtable.address = addressOf(pointer<Object_3>(game::exe::var::rdata::rdata_D24DE8));
        self->movie.field_0 = game::exe::var::rdata::rdata_D24DE0;
        exe::MovieDecoder_ConstructState(advance(self, 16));
    }
    exe::MovieFileBase_Construct(self, 0);
    exe::MovieTextureBase_Construct(&self->movie, 0);
    at<s32>(self, self->vtable->field_4) = kTable_MovieDecoder;
    const s32 value_4 = self->vtable->field_4;
    at<s32>(self, value_4 + -4) = value_4 - 16;
    return self;
}

// A4C720
u8 MovieDecoder_SetLoop(MovieDecoder* self, s32 arg1) {
    const s32 value = u8(arg1);
    self->loops = u8(value);
    return u8(value);
}

// A4C750
Object_5* MovieDecoder_GetFieldMinus8(MovieDecoder* self, u32) {
    return pointer<Object_5>(at<s32>(self, -8));
}

// A4C770
// to polish: 10 places without a name
void MovieDecoder_DestructBases(MovieDecoder* self) {
    at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -16)), 4) + -16) = kTable_MovieDecoder;
    const s32 value = at<s32>(pointer<u8>(at<s32>(self, -16)), 4);
    at<s32>(self, value + -20) = value - 16;
    auto* object = self == pointer<MovieDecoder>(0x10) ? nullptr : as<Object_6>(advance(self, -12));
    exe::MovieTextureBase_Destruct(&object->field_C);
    exe::MovieFileBase_Destruct(advance(self, -8));
}

// A4C7E0
bool MovieDecoder_ReturnFalse_VtordispThunk() {
    return exe::MovieDecoder_ReturnFalse();
}

// A4C7F0
// to polish: 2 places without a name
s32 MovieDecoder_DecodeFrame_VtordispThunk(MovieDecoder* self) {
    return exe::MovieDecoder_DecodeFrame(s32(addressOf(self)) - at<s32>(self, -4));
}

// A4C810
// to polish: 2 places without a name
Object_5* MovieDecoder_GetFieldMinus8_VtordispThunk(MovieDecoder* self, s32 arg1) {
    return exe::MovieDecoder_GetFieldMinus8(s32(addressOf(self)) - at<s32>(self, -4), arg1);
}

// A4C820
// to polish: 2 places without a name
s32 MovieDecoder_ScalarDelete_VtordispThunk(MovieDecoder* self, s32 arg1) {
    return exe::MovieDecoder_ScalarDelete(s32(addressOf(self)) - at<s32>(self, -4), arg1);
}

// A4C840
// to polish: 2 places without a name
s32 MovieDecoder_SetFieldMinus8_VtordispThunk(MovieDecoder* self, s32 arg1) {
    return exe::MovieDecoder_SetFieldMinus8(s32(addressOf(self)) - at<s32>(self, -4), arg1);
}

// A4C850
// to polish: 6 places without a name
s32 MovieDecoder_ApplyVolume_VtordispThunk(MovieDecoder* self, s32 arg1) {
    return exe::MovieDecoder_ApplyVolume(s32(addressOf(self)) - at<s32>(self, -4) - 8, arg1);
}

// A4C8B0
// to polish: 3 places without a name
MovieFileBase* MovieFileBase_Construct(MovieFileBase* self, s32 constructVbase) {
    if (constructVbase != 0) {
        self->field_0.address = addressOf(pointer<Object_5>(game::exe::var::rdata::rdata_D24E38));
        exe::MovieDecoder_ConstructState(advance(self, 8));
    }
    at<s32>(self, self->field_0->field_4) = kTable_MovieFileBase;
    const s32 value_4 = self->field_0->field_4;
    at<s32>(self, value_4 + -4) = value_4 - 8;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovieDecoder_Construct), "auto_menu", "MovieDecoder_Construct", GAME_MEMBER(MovieDecoder_Construct)},
    {EXE_ROW(fn::menu::MovieDecoder_SetLoop), "auto_menu", "MovieDecoder_SetLoop", GAME_MEMBER(MovieDecoder_SetLoop)},
    {EXE_ROW(fn::other::BSP_MovieDecoder_GetFieldMinus8), "auto_menu", "MovieDecoder_GetFieldMinus8", GAME_MEMBER(MovieDecoder_GetFieldMinus8)},
    {EXE_ROW(fn::menu::MovieDecoder_DestructBases), "auto_menu", "MovieDecoder_DestructBases", GAME_MEMBER(MovieDecoder_DestructBases)},
    {EXE_ROW(fn::menu::MovieDecoder_ReturnFalse_VtordispThunk), "auto_menu", "MovieDecoder_ReturnFalse_VtordispThunk", GAME_STDCALL(MovieDecoder_ReturnFalse_VtordispThunk)},
    {EXE_ROW(fn::menu::MovieDecoder_DecodeFrame_VtordispThunk), "auto_menu", "MovieDecoder_DecodeFrame_VtordispThunk", GAME_MEMBER(MovieDecoder_DecodeFrame_VtordispThunk)},
    {EXE_ROW(fn::menu::MovieDecoder_GetFieldMinus8_VtordispThunk), "auto_menu", "MovieDecoder_GetFieldMinus8_VtordispThunk", GAME_MEMBER(MovieDecoder_GetFieldMinus8_VtordispThunk)},
    {EXE_ROW(fn::menu::MovieDecoder_ScalarDelete_VtordispThunk), "auto_menu", "MovieDecoder_ScalarDelete_VtordispThunk", GAME_MEMBER(MovieDecoder_ScalarDelete_VtordispThunk)},
    {EXE_ROW(fn::menu::MovieDecoder_SetFieldMinus8_VtordispThunk), "auto_menu", "MovieDecoder_SetFieldMinus8_VtordispThunk", GAME_MEMBER(MovieDecoder_SetFieldMinus8_VtordispThunk)},
    {EXE_ROW(fn::menu::MovieDecoder_ApplyVolume_VtordispThunk), "auto_menu", "MovieDecoder_ApplyVolume_VtordispThunk", GAME_MEMBER(MovieDecoder_ApplyVolume_VtordispThunk)},
    {EXE_ROW(fn::other::BSP_MovieFileBase_Construct), "auto_menu", "MovieFileBase_Construct", GAME_MEMBER(MovieFileBase_Construct)},
};
extern "C" const x32::Fn k3a_00A4C660 = GAME_MEMBER(MovieDecoder_Construct); extern "C" void k3_00A4C660(x32::Cpu& c) { k3a_00A4C660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C8B0 = GAME_MEMBER(MovieFileBase_Construct); extern "C" void k3_00A4C8B0(x32::Cpu& c) { k3a_00A4C8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C750 = GAME_MEMBER(MovieDecoder_GetFieldMinus8); extern "C" void k3_00A4C750(x32::Cpu& c) { k3a_00A4C750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
