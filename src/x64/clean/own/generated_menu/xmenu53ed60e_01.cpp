#include "own/shared/geometry.h"
#include "own/camera_input/view_bridge.h"
// xmenu53ed60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu53ed60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu53ed60e {
namespace {
// 53ED60
FreeCameraEffectRecord* function_53ED60(Object_1* self, FreeCameraEffectRecord* freeCameraEffectRecord, u32 arg2, FreeCameraEffectRecord* freeCameraEffectRecord2) {
    exe::function_53EA00(freeCameraEffectRecord, arg2, freeCameraEffectRecord2, self, freeCameraEffectRecord2, addressOf(self) & 0xFFFFFF00u);
    return advance(freeCameraEffectRecord, s32(arg2) * 48);
}

// 53EDA0
void function_53EDA0(FreeCameraEffectRecord* freeCameraEffectRecord, FreeCameraEffectRecord* freeCameraEffectRecord2) {
    for (; freeCameraEffectRecord != freeCameraEffectRecord2; freeCameraEffectRecord = advance(freeCameraEffectRecord, 48)) {
        exe::FreeCameraEffectRecord_Destroy(freeCameraEffectRecord);
    }
}

// 53FF10
void TMPL_Rec30Vector_InsertN(Object_1* self, u32, FreeCameraEffectRecord* freeCameraEffectRecord, u32 arg3, s32 arg4) {
    FreeCameraEffectRecord freeCameraEffectRecord2{};
    part<s32>(freeCameraEffectRecord2.items_0, 52) = addressOf(self);
    exe::TMPL_Rec30_CopyConstruct(&freeCameraEffectRecord2, arg4);
    auto* freeCameraEffectRecord_4 = self->freeCameraEffectRecord_4.get();
    u32 value{};
    if (!freeCameraEffectRecord_4) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(addressOf(freeCameraEffectRecord_4))) / 48;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!freeCameraEffectRecord_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->freeCameraEffectRecord_8.address - addressOf(freeCameraEffectRecord_4)) / 48;
            value3 = value4;
        }
        if (u32(s32(maxItems(48)) - value3) < arg3) exe::function_53E7E0();
        s32 value5{};
        if (!freeCameraEffectRecord_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->freeCameraEffectRecord_8.address - addressOf(freeCameraEffectRecord_4)) / 48;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* freeCameraEffectRecord_8 = self->freeCameraEffectRecord_8.get();
            const u32 value7 = s32(addressOf(freeCameraEffectRecord_8) - addressOf(freeCameraEffectRecord)) / 48;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 48;
                FreeCameraEffectRecord* freeCameraEffectRecord3 = pointer<FreeCameraEffectRecord>(s32(addressOf(freeCameraEffectRecord_8)) - value8);
                self->freeCameraEffectRecord_8.address = addressOf(exe::function_53F2A0(self, freeCameraEffectRecord3, freeCameraEffectRecord_8, freeCameraEffectRecord_8));
                exe::function_53EC90(freeCameraEffectRecord, freeCameraEffectRecord3, freeCameraEffectRecord_8);
                exe::function_53E9D0(freeCameraEffectRecord, &freeCameraEffectRecord->items_0[value8], &freeCameraEffectRecord2);
            }
            else {
                const s32 value9 = arg3 * 48;
                exe::function_53F2A0(self, freeCameraEffectRecord, freeCameraEffectRecord_8, &freeCameraEffectRecord->items_0[value9]);
                auto* freeCameraEffectRecord_82 = self->freeCameraEffectRecord_8.get();
                const s32 value10 = s32(addressOf(freeCameraEffectRecord_82) - addressOf(freeCameraEffectRecord)) / 48;
                exe::function_53ED60(self, freeCameraEffectRecord_82, s32(arg3) - value10, &freeCameraEffectRecord2);
                self->freeCameraEffectRecord_8.address = addressOf(&self->freeCameraEffectRecord_8->items_0[value9]);
                exe::function_53E9D0(freeCameraEffectRecord, s32(self->freeCameraEffectRecord_8.address) - value9, &freeCameraEffectRecord2);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(48)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!freeCameraEffectRecord_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->freeCameraEffectRecord_8.address - addressOf(freeCameraEffectRecord_4)) / 48;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_53D2E0(self) + s32(arg3));
            }
            auto* result = exe::function_53D5B0(bad_alloc_std);
            auto* freeCameraEffectRecord_42 = self->freeCameraEffectRecord_4.get();
            freeCameraEffectRecord2.items_0[48] = 0;
            auto* result2 = exe::function_53ED60(self, exe::function_53E740(freeCameraEffectRecord_42, freeCameraEffectRecord, result, self, result, part<s32>(freeCameraEffectRecord2.items_0, 48)), arg3, &freeCameraEffectRecord2);
            auto* freeCameraEffectRecord_83 = self->freeCameraEffectRecord_8.get();
            freeCameraEffectRecord2.items_0[48] = 0;
            exe::function_53E740(freeCameraEffectRecord, freeCameraEffectRecord_83, result2, self, result2, part<s32>(freeCameraEffectRecord2.items_0, 48));
            auto* freeCameraEffectRecord_43 = self->freeCameraEffectRecord_4.get();
            s32 value14{};
            if (!freeCameraEffectRecord_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->freeCameraEffectRecord_8.address - addressOf(freeCameraEffectRecord_43)) / 48;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (freeCameraEffectRecord_43) {
                exe::function_53EDA0(freeCameraEffectRecord_43, self->freeCameraEffectRecord_8);
                exe::free(self->freeCameraEffectRecord_4);
            }
            self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 48));
            self->freeCameraEffectRecord_8.address = addressOf(advance(result, value16 * 48));
            self->freeCameraEffectRecord_4.address = addressOf(result);
        }
    }
    exe::FreeCameraEffectRecord_Destroy(&freeCameraEffectRecord2);
}

// 5402D0
void HudFreeCameraScreen_Destruct(HudFreeCameraScreen* self) {
    auto* callbackOwner = &self->field_8;
    self->field_0 = kTable_HudFreeCameraScreen;
    callbackOwner->field_0 = kTable_HudFreeCameraScreen_;
    exe::free(self->field_60);
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->guiWidget_1C);
    exe::HudFreeCameraScreen_ReleaseEffects(advance(self, 100));
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

// 540390
// to be polished: plain form, because: plain form asked for
void enter_540390(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70);
    camera_input::FreeMotion* motion{};
    word54 = ebx;
    word58 = ebp;
    word5C = esi;
    esi = ecx;
    { const u8 left = memory<u8>(esi + 4), right = 0, result = u8(left - right); zero = result == 0; }
    word60 = edi;
    if (zero) goto at540AE0;
    if (memory<u32>(esi + 0x24) == 0) goto at540AE0;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1970) != 0) goto at5403DF;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    word64 = game::exe::var::text::NO_MORE_PLAYER_UNITS;  // "NO MORE PLAYER UNITS"
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEDCE0));
    part<float>(word6C, 0) = float(fpu.pop());
    word70 = eax;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_DiagnosticPrintf, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x4C);  // DiagnosticPrintf
at5403DF:
    enter(c, entry - 0x60, game::exe::fn::input::get, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x54);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    fpu.push(memory<float>(eax + 0x1164));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE4D70));
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::input::get, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x6C);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    fpu.push(memory<float>(ecx + 0x1194));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    part<float>(word4C, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::input::get, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x84);  // InputManager_GetSingleton
    edx = memory<u32>(eax + 4);
    fpu.push(memory<float>(edx + 0x11C4));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    part<float>(word50, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::input::get, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x9C);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    fpu.push(memory<float>(eax + 0x11F4));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDCD8));
    part<float>(word40, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::input::get, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0xB4);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    fpu.push(memory<float>(ecx + 0x1224));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDCD8));
    part<float>(word3C, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::input::get, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0xCC);  // InputManager_GetSingleton
    edx = memory<u32>(eax + 4);
    fpu.push(memory<float>(edx + 0x1344));
    motion = &camera_input::mover(x32::gp(memory<u32>(esi + 0x24))).state<camera_input::FreeMotion>();
    if (!motion->ready) {
        std::memcpy(motion->speed.data(), x32::gp(esi + 0x38), sizeof motion->speed);
        motion->ready = true;
    }
    ecx = esi + 0x38;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDCD0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(motion->speed[0]);
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (carry) goto at5404F7;
    { const u32 bits = word44; x0 = {}; x0.u[0] = bits; }
    word44 = x0.u[0];
    eax = word44;
    { const u32 bits = word48; x0 = {}; x0.u[0] = bits; }
    word44 = x0.u[0];
    edx = word44;
    eax &= 0x7FFFFFFFu;
    edx &= 0x7FFFFFFFu;
    word38 = eax;
    fpu.push(part<float>(word38, 0));
    word44 = edx;
    fpu.push(part<float>(word44, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5404FA;
    fpu.push(memory<float>(esi + 0x34));
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE4D70));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    part<float>(word64, 0) = float(fpu.pop());
    part<float>(word68, 0) = float(fpu.pop());
    motion->speed[0] = game::stepTowards(motion->speed[0], part<float>(word64, 0), part<float>(word68, 0));
    memory<float>(ecx) = motion->speed[0];
    goto at540500;
at5404F7:
    x0 = {};
at5404FA:
    motion->speed[0] = x0.f[0];
    memory<float>(ecx) = motion->speed[0];
     fpu.drop();
at540500:
    fpu.push(motion->speed[1]);
    ecx = esi + 0x3C;
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu.push(part<float>(word4C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (carry) goto at540589;
    { const u32 bits = word44; x0 = {}; x0.u[0] = bits; }
    word38 = x0.u[0];
    eax = word38;
    { const u32 bits = word4C; x0 = {}; x0.u[0] = bits; }
    word38 = x0.u[0];
    edx = word38;
    eax &= 0x7FFFFFFFu;
    edx &= 0x7FFFFFFFu;
    word44 = eax;
    fpu.push(part<float>(word44, 0));
    word38 = edx;
    fpu.push(part<float>(word38, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at54058C;
    fpu.push(memory<float>(esi + 0x34));
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    part<float>(word64, 0) = float(fpu.pop());
    part<float>(word68, 0) = float(fpu.pop());
    motion->speed[1] = game::stepTowards(motion->speed[1], part<float>(word64, 0), part<float>(word68, 0));
    memory<float>(ecx) = motion->speed[1];
    goto at540592;
at540589:
    x0 = {};
at54058C:
    motion->speed[1] = x0.f[0];
    memory<float>(ecx) = motion->speed[1];
     fpu.drop();
at540592:
    fpu.push(motion->speed[2]);
    ecx = esi + 0x40;
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu.push(part<float>(word50, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (carry) goto at54061B;
    { const u32 bits = word44; x0 = {}; x0.u[0] = bits; }
    word38 = x0.u[0];
    eax = word38;
    { const u32 bits = word50; x0 = {}; x0.u[0] = bits; }
    word38 = x0.u[0];
    edx = word38;
    eax &= 0x7FFFFFFFu;
    edx &= 0x7FFFFFFFu;
    word44 = eax;
    fpu.push(part<float>(word44, 0));
    word38 = edx;
    fpu.push(part<float>(word38, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at54061E;
    fpu.push(memory<float>(esi + 0x34));
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    part<float>(word64, 0) = float(fpu.pop());
    part<float>(word68, 0) = float(fpu.pop());
    motion->speed[2] = game::stepTowards(motion->speed[2], part<float>(word64, 0), part<float>(word68, 0));
    memory<float>(ecx) = motion->speed[2];
    goto at540624;
at54061B:
    x0 = {};
at54061E:
    motion->speed[2] = x0.f[0];
    memory<float>(ecx) = motion->speed[2];
     fpu.drop();
at540624:
    fpu.push(motion->speed[3]);
    ecx = esi + 0x44;
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu.push(part<float>(word40, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (carry) goto at5406AD;
    { const u32 bits = word44; x0 = {}; x0.u[0] = bits; }
    word38 = x0.u[0];
    eax = word38;
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    word38 = x0.u[0];
    edx = word38;
    eax &= 0x7FFFFFFFu;
    edx &= 0x7FFFFFFFu;
    word44 = eax;
    fpu.push(part<float>(word44, 0));
    word38 = edx;
    fpu.push(part<float>(word38, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5406B0;
    fpu.push(memory<float>(esi + 0x34));
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDCD8));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    part<float>(word64, 0) = float(fpu.pop());
    part<float>(word68, 0) = float(fpu.pop());
    motion->speed[3] = game::stepTowards(motion->speed[3], part<float>(word64, 0), part<float>(word68, 0));
    memory<float>(ecx) = motion->speed[3];
    goto at5406B6;
at5406AD:
    x0 = {};
at5406B0:
    motion->speed[3] = x0.f[0];
    memory<float>(ecx) = motion->speed[3];
     fpu.drop();
at5406B6:
    fpu.push(motion->speed[4]);
    ecx = esi + 0x48;
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu.push(part<float>(word3C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (carry) goto at54073F;
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    word38 = x0.u[0];
    eax = word38;
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    word38 = x0.u[0];
    edx = word38;
    eax &= 0x7FFFFFFFu;
    edx &= 0x7FFFFFFFu;
    word40 = eax;
    fpu.push(part<float>(word40, 0));
    word38 = edx;
    fpu.push(part<float>(word38, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at540742;
    fpu.push(memory<float>(esi + 0x34));
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDCD8));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    part<float>(word64, 0) = float(fpu.pop());
    part<float>(word68, 0) = float(fpu.pop());
    motion->speed[4] = game::stepTowards(motion->speed[4], part<float>(word64, 0), part<float>(word68, 0));
    memory<float>(ecx) = motion->speed[4];
    goto at540748;
at54073F:
    x0 = {};
at540742:
    motion->speed[4] = x0.f[0];
    memory<float>(ecx) = motion->speed[4];
     fpu.drop();
at540748:
    edi = memory<u32>(esi + 0x24);
    if (memory<u8>(edi + 0xC8) != 0) goto at54075B;
    ecx = edi;
    enter(c, entry - 0x60, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x3CB);  // EntityPose_RefreshWorld
at54075B:
    edi += 0xCCu;
    word3C = edi;
    edi = memory<u32>(esi + 0x24);
    if (memory<u8>(edi + 0xC8) != 0) goto at540778;
    ecx = edi;
    enter(c, entry - 0x60, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x3E8);  // EntityPose_RefreshWorld
at540778:
    ebx = edi + 0xCC;
    edi = memory<u32>(esi + 0x24);
    if (memory<u8>(edi + 0xC8) != 0) goto at540791;
    ecx = edi;
    enter(c, entry - 0x60, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x401);  // EntityPose_RefreshWorld
at540791:
    ebp = memory<u32>(esi + 0x24);
    edi += 0xCCu;
    if (memory<u8>(ebp + 0xC8) != 0) goto at5407AA;
    ecx = ebp;
    enter(c, entry - 0x60, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x41A);  // EntityPose_RefreshWorld
at5407AA:
    fpu.push(motion->speed[2]);
    eax = ebp + 0xCC;
    part<float>(word38, 0) = float(fpu.pop());
    ecx = entry - 0x48;
    fpu.push(memory<float>(edi + 0x10));
    fpu.push(part<float>(word38, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x14));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x18));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(motion->speed[1]);
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 8));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(motion->speed[0]);
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    fpu.push(part<float>(word38, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x28));
    eax = memory<u32>(esi + 0x24);
    eax += 0xA4u;
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word24, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word20, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word1C, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word8, 0));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word4, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word1C, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], part<float>(word8, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], part<float>(word4, 0));
    memory<float>(eax + 8) = float(fpu.pop());
    eax = entry - 0x4C;
    word64 = eax;
    word68 = ecx;
    ecx = memory<u32>(esi + 0x24);
    ecx += 0x74u;
    edx = entry - 0x50;
    enter(c, entry - 0x68, game::exe::fn::matrix::extractNormalizedBasisAngles, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x53C);  // Matrix_ExtractNormalizedBasisAngles
    setLow(ebx, 0);
    enter(c, entry - 0x60, game::exe::fn::input::get, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x543);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x1260u;
    if (memory<u8>(eax + 0x28) == u8(ebx)) goto at540917;
    { const u32 bits = memory<u32>(eax + 0x24); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at540917;
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3830));
    ecx = entry - 0x50;
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::math::stepTowards, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x585);  // Math_StepTowards
    setLow(ebx, 1);
at540917:
    enter(c, entry - 0x60, game::exe::fn::input::get, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x58C);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x1290u;
    if (memory<u8>(eax + 0x28) == 0) goto at540996;
    { const u32 bits = memory<u32>(eax + 0x24); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at540996;
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3830));
    ecx = entry - 0x50;
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::math::stepTowards, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x5CF);  // Math_StepTowards
    fpu.push(part<float>(word44, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(0.0);
    ecx = entry - 0x48;
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::math::stepTowards, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x5E8);  // Math_StepTowards
    fpu.push(part<float>(word44, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(0.0);
    ecx = entry - 0x4C;
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::math::stepTowards, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x601);  // Math_StepTowards
    goto at540A40;
at540996:
    if (u8(ebx) != 0) goto at540A40;
    fpu.push(motion->speed[4]);
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::math::addWrappedAngle, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x630);  // Math_AddWrappedAngle
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEC400));
    fpu.push(part<float>(word50, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5409DE;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEC400); x0 = {}; x0.u[0] = bits; }
    goto at5409ED;
at5409DE:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEC574); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > part<float>(word50, 0))) goto at5409F3;
at5409ED:
    word50 = x0.u[0];
at5409F3:
    fpu.push(motion->speed[3]);
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::math::addWrappedAngle, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x685);  // Math_AddWrappedAngle
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::math::addWrappedAngle, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x6AC);  // Math_AddWrappedAngle
    part<float>(word4C, 0) = float(fpu.pop());
at540A40:
    fpu.push(part<float>(word4C, 0));
    ecx = memory<u32>(esi + 0x24);
    part<float>(word64, 0) = float(fpu.pop());
    ecx += 0x74u;
    fpu.push(part<float>(word48, 0));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::matrix::setRotationFromEuler, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x6D5);  // Matrix_SetRotationFromEuler
    ecx = memory<u32>(game::exe::var::theGame);
    word64 = 0x61u;
    enter(c, entry - 0x64, game::exe::fn::input::actionPressed, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x6E2);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at540A97;
    ecx = word3C;
    fpu.push(memory<float>(ecx + 0x30));
    eax = (entry - 0x6C);
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x34));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x38));
    ecx = esi;
    memory<float>(eax + 8) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::camera::BSP_HudFreeCameraScreen_ForwardToUnit, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x707);  // HudFreeCameraScreen_ForwardToUnit
at540A97:
    ecx = memory<u32>(esi + 0x24);
    enter(c, entry - 0x60, game::exe::fn::entity::forgetWorld, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x70F);  // SceneNode_InvalidateSubtreePose
    fpu.push(part<float>(arg1, 0));
    word64 = ecx;
    ecx = memory<u32>(esi + 0x24);
    part<float>(word64, 0) = float(fpu.pop());
    enter(c, entry - 0x64, game::exe::fn::camera::BSP_CameraMover_ApplyShakeAndPublishPose, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x71F);  // CameraMover_ApplyShakeAndPublishPose
    edx = memory<u32>(esi + 0x20);
    edi = esi + 0x64;
    esi = memory<u32>(esi + 0x24);
    memory<u32>(edi) = edx;
    if (memory<u8>(esi + 0xC8) != 0) goto at540ACA;
    ecx = esi;
    enter(c, entry - 0x60, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x73A);  // EntityPose_RefreshWorld
at540ACA:
    fpu.push(part<float>(arg1, 0));
    eax = esi + 0xCC;
    word64 = eax;
    word68 = ecx;
    ecx = edi;
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::camera::BSP_HudFreeCameraScreen_UpdateEffects, game::exe::fn::camera::BSP_HudFreeCameraScreen_Update + 0x750);  // HudFreeCameraScreen_UpdateEffects
at540AE0:
    edi = word60;
    esi = word5C;
    ebp = word58;
    ebx = word54;
    c.esp = entry + 8; return;
}

// 540AF0
// to polish: 2 places without a name
Object_7* function_540AF0(Object_1* self, Object_7* object, s32 arg2, FreeCameraEffectRecord* freeCameraEffectRecord, s32 arg4) {
    auto* freeCameraEffectRecord_4 = self->freeCameraEffectRecord_4.get();
    FreeCameraEffectRecord* freeCameraEffectRecord_42{};
    void* p{};
    s32 value{};
    if (freeCameraEffectRecord_4) {
        auto* freeCameraEffectRecord_8 = self->freeCameraEffectRecord_8.get();
        const s32 value2 = s32(addressOf(freeCameraEffectRecord_8) - addressOf(freeCameraEffectRecord_4)) / 48;
        if (value2 != 0) {
            checked::checkIteratorRange(addressOf(freeCameraEffectRecord_4), addressOf(freeCameraEffectRecord_8));
            checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value3 = s32(addressOf(freeCameraEffectRecord) - addressOf(freeCameraEffectRecord_4)) / 48;
            value = value3;
            exe::TMPL_Rec30Vector_InsertN(self, arg2, freeCameraEffectRecord, 1, arg4);
            freeCameraEffectRecord_42 = self->freeCameraEffectRecord_4.get();
            checked::checkIteratorRange(addressOf(freeCameraEffectRecord_42), at<u32>(self, 8));
            p = as<void>(advance(freeCameraEffectRecord_42, value * 48));
            checked::checkIteratorPoint(self, addressOf(p));
            object->field_4.address = addressOf(p);
            object->field_0.address = addressOf(self);
            return object;
        }
    }
    value = 0;
    exe::TMPL_Rec30Vector_InsertN(self, arg2, freeCameraEffectRecord, 1, arg4);
    freeCameraEffectRecord_42 = self->freeCameraEffectRecord_4.get();
    checked::checkIteratorRange(addressOf(freeCameraEffectRecord_42), at<u32>(self, 8));
    p = as<void>(advance(freeCameraEffectRecord_42, value * 48));
    checked::checkIteratorPoint(self, addressOf(p));
    object->field_4.address = addressOf(p);
    object->field_0.address = addressOf(self);
    return object;
}

// 540BA0
HudFreeCameraScreen* HudFreeCameraScreen_Construct(HudFreeCameraScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8.field_0 = kTable_EntityWarning;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_0 = kTable_HudFreeCameraScreen;
    self->field_8.field_0 = kTable_HudFreeCameraScreen_;
    self->field_24 = 0.0f;
    auto* allocate2 = as<Object_8>(allocate(68u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = 0;
        allocate2->field_1C = 0;
    }
    self->field_60.address = addressOf(allocate2);
    exe::HudFreeCameraScreen_ConstructEffectLists(advance(self, 100));
    self->field_2C = 5e+02f;
    self->field_30 = 1.7453293f;
    self->field_34 = 111.5f;
    self->field_54 = 0.0f;
    self->field_58 = 0.0f;
    self->field_5C = 0.0f;
    self->field_38 = 0.0f;
    self->field_3C = 0.0f;
    self->field_40 = 0.0f;
    self->field_44 = 0.0f;
    self->field_48 = 0.0f;
    return self;
}

// 540FE0
s32 HudFreeCameraScreen_Register(HudFreeCameraScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    auto* hudFreeCameraScreen = advance(self, 100);
    hudFreeCameraScreen->field_24 = 0.0f;
    hudFreeCameraScreen->field_20.address = 0;
    hudFreeCameraScreen->field_28 = 0.0f;
    exe::HudFreeCameraScreen_BindSettings(hudFreeCameraScreen);
    String string{};
    string.construct(pointer<char>(kText_GUI_freecam));
    self->guiWidget_1C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_weapon_Text));
    self->field_20.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1));
    string2.destroy();
    return callVirtual<s32>(self->field_20.get(), 13, {0});
}

// 542380
// to polish: 17 places without a name
void DebugTextList_Render(DebugTextList* self, s32 extra) {
    GuiText* guiText_0{};
    s32 value{};
    if (self->firstShown <= 0) {
        guiText_0 = self->selected->guiText_0[0].get();
        value = kText_x;
    }
    else {
        guiText_0 = self->selected->guiText_0[0].get();
        value = kText_x_;
    }
    exe::GuiText_SetLocalisedCString(guiText_0, extra, value, 0);
    if (self->field_2C == 0) {
        callVirtual(self->selected->guiText_0[0].get(), 13 /* SetVisible */, {0});
    }
    else {
        callVirtual(self->selected->guiText_0[0].get(), 13 /* SetVisible */, {1});
    }
    s32 value2{};
    if (self->shownRows - 1 <= 1) {
        value2 = 1;
    }
    else {
        value2 = 1;
        do {
            const s32 value3 = value2 + self->firstShown;
            if (value3 - 1 >= self->lineCount) break;
            s32 value4 = at<s32>(self->lines, value3 * 8 + -4);
            if (value4 == 0) value4 = game::exe::var::data::data_E192F0;
            exe::GuiText_SetLocalisedCString(at<s32>(self->selected, value2 * 4), extra, value4, 0);
            callVirtual(pointer<void>(at<s32>(self->selected, value2 * 4)), 20, {&self->field_30});
            ++value2;
        } while (value2 < self->shownRows - 1);
    }
    s32 value5{};
    GuiText* guiText{};
    if (value2 + self->firstShown - 1 >= self->lineCount) {
        guiText = pointer<GuiText>(at<s32>(self->selected, value2 * 4));
        value5 = kText_x;
    }
    else {
        guiText = pointer<GuiText>(at<s32>(self->selected, value2 * 4));
        value5 = kText_v;
    }
    exe::GuiText_SetLocalisedCString(guiText, extra, value5, 0);
    if (self->field_2C == 0) {
        callVirtual(pointer<void>(at<s32>(self->selected, value2 * 4)), 13, {0});
    }
    else {
        callVirtual(pointer<void>(at<s32>(self->selected, value2 * 4)), 13, {1});
    }
    for (s32 i = value2 + 1; i < self->shownRows; ++i) {
        exe::GuiText_SetLocalisedCString(at<s32>(self->selected, i * 4), extra, s32(game::exe::var::strings::empty), 0);
    }
    if (self->lineCount > 0 && self->field_28 >= 0) {
        auto* selected = self->selected.get();
        auto* child_4 = selected->items_4[self->field_28 - self->firstShown].get();
        callVirtual(child_4, 20, {&self->field_40});
    }
    callVirtual(self->field_18.get(), 13, {1});
}

// 542CB0
void TMPL_IntBoolPair_UninitFillN(Object_17* self, s32 i, Object_18* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 543710
void MainMenuTextLayout_Initialize(MainMenuTextLayout* self, GuiWidget* guiWidget, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15) {
    self->text0c.address = addressOf(guiWidget);
    self->group08 = arg3;
    String string{};
    exe::NativeString_Assign(&string, arg2);
    auto* childByName = exe::GuiWidget_FindChildByName(self->text0c, &string, 1);
    auto* characters = string.characters.get();
    self->field_C.address = addressOf(childByName);
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    self->field_28 = arg4;
    self->field_2C = arg5;
    self->field_30 = arg6;
    self->field_38 = arg8;
    self->color48 = arg7;
    self->field_3C = arg9;
    self->field_40 = arg10;
    self->field_48 = arg12;
    self->field_44 = arg11;
    self->field_4C = arg13;
    self->field_50 = arg14;
    self->color38 = 1;
    self->field_20 = 0;
    self->field_54 = arg15;
}

// 543A60
void TMPL_ByteSboPair_PlacementCopy(Object_20* self, Object_22* object) {
    if (!self) return;
    self->field_0 = object->field_0;
    auto* legacySboString = &self->field_4;
    legacySboString->field_18 = 15;
    legacySboString->field_14 = 0;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, &object->field_4, 0, -1);
    self->field_20 = object->field_20;
}

// ---- functions whose arguments come in registers
void enter_540FE0(Cpu& c) { enterPrivate(c, 0, [&] { return HudFreeCameraScreen_Register(incoming<HudFreeCameraScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_542380(Cpu& c) { enterPrivate(c, 0, [&] { return DebugTextList_Render(incoming<DebugTextList*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_53ED60), "auto_menu", "function_53ED60", GAME_MEMBER(function_53ED60)},
    {EXE_ROW(fn::menu::fn_53EDA0), "auto_menu", "function_53EDA0", GAME_STDCALL(function_53EDA0)},
    {EXE_ROW(fn::other::TMPL_Rec30Vector_InsertN_0053ff10), "auto_menu", "TMPL_Rec30Vector_InsertN", GAME_MEMBER(TMPL_Rec30Vector_InsertN)},
    {EXE_ROW(fn::camera::BSP_HudFreeCameraScreen_Destruct), "auto_menu", "HudFreeCameraScreen_Destruct", GAME_MEMBER(HudFreeCameraScreen_Destruct)},
    {s32(game::exe::fn::camera::BSP_HudFreeCameraScreen_Update), "auto_menu", "HudFreeCameraScreen_Update", enter_540390},
    {EXE_ROW(fn::menu::function_540AF0), "auto_menu", "function_540AF0", GAME_MEMBER(function_540AF0)},
    {EXE_ROW(fn::camera::BSP_HudFreeCameraScreen_Construct), "auto_menu", "HudFreeCameraScreen_Construct", GAME_MEMBER(HudFreeCameraScreen_Construct)},
    {s32(game::exe::fn::camera::BSP_HudFreeCameraScreen_Register), "auto_menu", "HudFreeCameraScreen_Register", enter_540FE0},
    {s32(game::exe::fn::render::BSP_DebugTextList_Render), "auto_menu", "DebugTextList_Render", enter_542380},
    {EXE_ROW(fn::menu::TMPL_IntBoolPair_UninitFillN), "auto_menu", "TMPL_IntBoolPair_UninitFillN", GAME_REGISTERS(TMPL_IntBoolPair_UninitFillN)},
    {EXE_ROW(fn::hud::BSP_MainMenuTextLayout_Initialize), "auto_menu", "MainMenuTextLayout_Initialize", GAME_MEMBER(MainMenuTextLayout_Initialize)},
    {EXE_ROW(fn::menu::TMPL_ByteSboPair_PlacementCopy), "auto_menu", "TMPL_ByteSboPair_PlacementCopy", GAME_REGISTERS(TMPL_ByteSboPair_PlacementCopy)},
};
extern "C" const x32::Fn k3a_0053ED60 = GAME_MEMBER(function_53ED60); extern "C" void k3_0053ED60(x32::Cpu& c) { k3a_0053ED60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053EDA0 = GAME_STDCALL(function_53EDA0); extern "C" void k3_0053EDA0(x32::Cpu& c) { k3a_0053EDA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053FF10 = GAME_MEMBER(TMPL_Rec30Vector_InsertN); extern "C" void k3_0053FF10(x32::Cpu& c) { k3a_0053FF10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00540BA0 = GAME_MEMBER(HudFreeCameraScreen_Construct); extern "C" void k3_00540BA0(x32::Cpu& c) { k3a_00540BA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
