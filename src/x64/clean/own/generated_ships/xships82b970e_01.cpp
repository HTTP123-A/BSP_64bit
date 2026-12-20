// xships82b970e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships82b970e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships82b970e {
namespace {
// 82B970
void function_82B970() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 82C560
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_82C560(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word10 = edi;
    if (!zero) goto at82C571;
    eax = 0;
    goto at82C579;
at82C571:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 6);
at82C579:
    edi = arg1;
    if (eax >= edi) goto at82C5B5;
    if (ecx != 0) goto at82C589;
    ebx = 0;
    goto at82C591;
at82C589:
    ebx = memory<u32>(esi + 8);
    ebx -= ecx;
    ebx = u32(s32(ebx) >> 6);
at82C591:
    ebp = memory<u32>(esi + 8);
    if (ecx <= ebp) goto at82C59D;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::fn_82C560 + 0x3D);  // LIBCRT_unmatched_00bf6713
at82C59D:
    eax = entry + 8;
    word14 = eax;
    edi -= ebx;
    word18 = edi;
    word1C = ebp;
    word20 = esi;
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::other::STL_Vector_InsertN_0082BFF0, game::exe::fn::ships::fn_82C560 + 0x4E);  // STL_Vector_InsertN_0082BFF0
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x48; return;
at82C5B5:
    if (ecx == 0) goto at82C605;
    ebp = memory<u32>(esi + 8);
    eax = ebp;
    eax -= ecx;
    eax = u32(s32(eax) >> 6);
    if (edi >= eax) goto at82C605;
    if (ecx <= ebp) goto at82C5D0;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::fn_82C560 + 0x70);  // LIBCRT_unmatched_00bf6713
at82C5D0:
    ebx = memory<u32>(esi + 4);
    if (ebx <= memory<u32>(esi + 8)) goto at82C5DD;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::fn_82C560 + 0x7D);  // LIBCRT_unmatched_00bf6713
at82C5DD:
    edi = edi << 6;
    edi += ebx;
    { const u32 left = edi, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    arg3 = ebx;
    if (!carry && !zero) goto at82C5F0;
    if (edi >= memory<u32>(esi + 4)) goto at82C5F5;
at82C5F0:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::fn_82C560 + 0x95);  // LIBCRT_unmatched_00bf6713
at82C5F5:
    word14 = ebp;
    word18 = esi;
    word1C = edi;
    word20 = esi;
    ecx = entry + 8;
    word24 = ecx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::ships::fn_82B220, game::exe::fn::ships::fn_82C560 + 0xA5);
at82C605:
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x48; return;
}

// 82C790
void function_82C790(Vec3Vector* vec3Vector, Vec3Vector* vec3Vector2, s32 arg3) {
    for (; vec3Vector != vec3Vector2; vec3Vector = advance(vec3Vector, 16)) exe::Vec3Vector_Assign(vec3Vector, arg3);
}

// 82CDE0
s32 function_82CDE0(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i >> 4) * 16 + arg3;
    const s32 value2 = arg3 - i;
    for (; i != arg2; i += 16) exe::Vec3Vector_Assign(i + value2, i);
    return value;
}

// 82D040
// to polish: 32 places without a name, long
void ShipClass_BuildBuoyancyElements(ShipClass* self, s32 arg1, s32 arg2, float x3) {
    auto* damageToDeath = self->damageToDeath.get();
    const s32 value_14 = damageToDeath->field_14;
    Object_9 local{};
    local.field_0 = bitsOf(float(3.4028234663852886e+38));
    local.field_4 = float(3.4028234663852886e+38);
    local.field_8 = float(3.4028234663852886e+38);
    struct { Vec3Vector part; u8 rest[4]; } vec3Vector_{};
    Vec3Vector& vec3Vector = vec3Vector_.part;
    vec3Vector.shipClass_14.address = addressOf(self);
    vec3Vector.field_38 = float(-3.4028234663852886e+38);
    vec3Vector.field_3C = float(-3.4028234663852886e+38);
    vec3Vector.field_40 = float(-3.4028234663852886e+38);
    if (value_14 > 0) {
        s32 value = 0;
        do {
            auto* partShape = damageToDeath->field_10.get()[value].get();
            if (partShape) {
                s32* p = pointer<s32>(partShape->field_0 + 12);
                const s32 type44Token = exe::GameResource_Type44Token();
                if (call<bool>(u32(*p), partShape, {type44Token})) {
                    exe::PartShape_CopyLocalBounds(partShape, &vec3Vector.field_48, &vec3Vector.field_54);
                    if (floatOf(local.field_0) > vec3Vector.field_48) local.field_0 = bitsOf(vec3Vector.field_48);
                    if (local.field_4 > vec3Vector.field_4C) local.field_4 = vec3Vector.field_4C;
                    if (local.field_8 > vec3Vector.field_50) local.field_8 = vec3Vector.field_50;
                    if (vec3Vector.field_54 > vec3Vector.field_38) vec3Vector.field_38 = vec3Vector.field_54;
                    if (vec3Vector.field_58 > vec3Vector.field_3C) vec3Vector.field_3C = vec3Vector.field_58;
                    if (vec3Vector.field_5C > vec3Vector.field_40) vec3Vector.field_40 = vec3Vector.field_5C;
                }
            }
            damageToDeath = self->damageToDeath.get();
            ++value;
        } while (value < damageToDeath->field_14);
    }
    const double length2 = self->length;
    vec3Vector.field_88 = float(length2);
    vec3Vector.field_4.address = 0;
    vec3Vector.field_8.address = 0;
    vec3Vector.field_C = 0;
    vec3Vector.field_84 = float(-length2 * 0.5);
    vec3Vector.field_1C = 0u;
    vec3Vector.field_20 = 0u;
    vec3Vector.field_24 = 0;
    vec3Vector.field_2C = 0u;
    vec3Vector.field_30 = 0u;
    vec3Vector.field_34 = 0;
    exe::Vec3Vector_Assign(&vec3Vector, arg1);
    vec3Vector.field_10 = float(-1000.0);
    Object_13* child_8{};
    Object_13* object{};
    for (;;) {
        auto* child_4 = vec3Vector.field_4.get();
        auto* child_82 = vec3Vector.field_8.get();
        if (!child_4) break;
        const s32 value2 = s32(addressOf(child_82) - addressOf(child_4)) / 12;
        if (value2 == 0) break;
        vec3Vector.field_44 = float(3.4028234663852886e+38);
        local.field_0 = 0;
        checked::checkIteratorRange(addressOf(child_4), vec3Vector.field_8.address);
        Object_13* object2 = nullptr;
        for (;;) {
            child_8 = vec3Vector.field_8.get();
            checked::checkIteratorRange(vec3Vector.field_4.address, addressOf(child_8));
            checked::checkIteratorOwner(addressOf(&vec3Vector), addressOf(&vec3Vector));
            if (child_4 == child_8) break;
            checked::checkIterator(addressOf(&vec3Vector) != 0);
            checked::checkIterator(addressOf(child_4) < vec3Vector.field_8.address);
            if (vec3Vector.field_44 > at<float>(child_4, 8)) {
                checked::checkIterator(addressOf(child_4) < vec3Vector.field_8.address);
                vec3Vector.field_44 = at<float>(child_4, 8);
                local.field_0 = addressOf(&vec3Vector);
                object2 = child_4;
            }
            checked::checkIterator(addressOf(child_4) < vec3Vector.field_8.address);
            child_4 = advance(child_4, 12);
        }
        checked::checkIterator(local.field_0 != 0);
        checked::checkIterator(addressOf(object2) < at<u32>(u32(local.field_0), 8));
        if (at<float>(object2, 4) > vec3Vector.field_10) {
            checked::checkIterator(addressOf(object2) < at<u32>(u32(local.field_0), 8));
            vec3Vector.field_10 = at<float>(object2, 4);
        }
        checked::checkIterator(addressOf(object2) < at<u32>(u32(local.field_0), 8));
        exe::MSVC_Vector12_PushBack(&vec3Vector.field_18, object2);
        auto* child_83 = vec3Vector.field_8.get();
        auto* object3 = advance(object2, 12);
        if (object3 != child_83) {
            auto* object4 = as<Object_14>(advance(object3, -4));
            for (;;) {
                object = advance(object3, 12);
                at<float>(object4, -8) = at<float>(object3, 0);
                object4 = advance(object4, 12);
                at<float>(object4, -16) = at<float>(object4, -4);
                at<float>(object4, -12) = object4->field_0;
                if (object == child_83) break;
                object3 = object;
            }
        }
        vec3Vector.field_8.address = addressOf(advance(vec3Vector.field_8.get(), -12));
    }
    exe::Vec3Vector_Assign(&vec3Vector, arg2);
    double value3 = 1000.0;
    Object_13* child_84{};
    Object_13* object6{};
    for (;;) {
        auto* child_42 = vec3Vector.field_4.get();
        if (!child_42) break;
        const s32 value4 = s32(vec3Vector.field_8.address - addressOf(child_42)) / 12;
        if (value4 == 0) break;
        auto* child_43 = vec3Vector.field_4.get();
        vec3Vector.field_10 = float(3.4028234663852886e+38);
        local.field_0 = 0;
        checked::checkIteratorRange(addressOf(child_43), vec3Vector.field_8.address);
        Object_13* object5 = nullptr;
        for (;;) {
            child_84 = vec3Vector.field_8.get();
            checked::checkIteratorRange(vec3Vector.field_4.address, addressOf(child_84));
            checked::checkIteratorOwner(addressOf(&vec3Vector), addressOf(&vec3Vector));
            if (child_43 == child_84) break;
            checked::checkIterator(addressOf(&vec3Vector) != 0);
            checked::checkIterator(addressOf(child_43) < vec3Vector.field_8.address);
            if (vec3Vector.field_10 > at<float>(child_43, 8)) {
                checked::checkIterator(addressOf(child_43) < vec3Vector.field_8.address);
                vec3Vector.field_10 = at<float>(child_43, 8);
                local.field_0 = addressOf(&vec3Vector);
                object5 = child_43;
            }
            checked::checkIterator(addressOf(child_43) < vec3Vector.field_8.address);
            child_43 = advance(child_43, 12);
        }
        checked::checkIterator(local.field_0 != 0);
        checked::checkIterator(addressOf(object5) < at<u32>(u32(local.field_0), 8));
        if (value3 > at<float>(object5, 4)) {
            checked::checkIterator(addressOf(object5) < at<u32>(u32(local.field_0), 8));
            value3 = at<float>(object5, 4);
        }
        checked::checkIterator(addressOf(object5) < at<u32>(u32(local.field_0), 8));
        exe::MSVC_Vector12_PushBack(&vec3Vector.field_28, object5);
        auto* child_85 = vec3Vector.field_8.get();
        auto* object7 = advance(object5, 12);
        if (object7 != child_85) {
            auto* object8 = as<Object_14>(advance(object7, -4));
            for (;;) {
                object6 = advance(object7, 12);
                at<float>(object8, -8) = at<float>(object7, 0);
                object8 = advance(object8, 12);
                at<float>(object8, -16) = at<float>(object8, -4);
                at<float>(object8, -12) = object8->field_0;
                if (object6 == child_85) break;
                object7 = object6;
            }
        }
        vec3Vector.field_8.address = addressOf(advance(vec3Vector.field_8.get(), -12));
    }
    auto* shipClass_14 = vec3Vector.shipClass_14.get();
    s32 value_720 = shipClass_14->field_720;
    if (value_720 > 0) {
        auto* msvc = &shipClass_14->field_528;
        at<double>(&local, 0) = 1.0 - x3;
        s32 value5 = 0;
        do {
            vec3Vector.field_78 = float(vec3Vector.shipClass_14->field_A4 * 0.5);
            if (value_720 <= 1) {
                vec3Vector.field_80 = float(0.0);
            }
            else {
                const double value6 = double(value5) * vec3Vector.field_88 / double(value_720 - 1) + vec3Vector.field_84;
                vec3Vector.field_80 = float(value6);
            }
            const u32 value_30 = vec3Vector.field_30;
            u32 value_2C = vec3Vector.field_2C;
            if (value_2C > value_30) {
                checked::checkIterator(false);
                value_2C = vec3Vector.field_2C;
            }
            checked::checkIteratorRange(value_2C, vec3Vector.field_30);
            vec3Vector.field_7C = exe::ShipClass_SampleHullProfileY(&vec3Vector.field_28, value_2C, &vec3Vector.field_28, value_30, vec3Vector.field_80);
            const u32 value_20 = vec3Vector.field_20;
            u32 value_1C = vec3Vector.field_1C;
            vec3Vector.field_68 = vec3Vector.field_7C;
            if (value_1C > value_20) {
                checked::checkIterator(false);
                value_1C = vec3Vector.field_1C;
            }
            checked::checkIteratorRange(value_1C, vec3Vector.field_20);
            vec3Vector.field_6C = exe::ShipClass_SampleHullProfileY(&vec3Vector.field_18, value_1C, &vec3Vector.field_18, value_20, vec3Vector.field_80);
            const double value_7C = vec3Vector.field_7C;
            auto* shipClass_142 = vec3Vector.shipClass_14.get();
            const double value_6C = vec3Vector.field_6C;
            vec3Vector.field_70 = float(value_7C - value_6C);
            vec3Vector.field_64 = float(value_6C * x3 + value_7C * at<double>(&local, 0));
            const double value7 = vec3Vector.field_64 - value_6C;
            vec3Vector.field_74 = float(value7);
            const double value8 = shipClass_142->field_B0 * 10.0 * 0.5 / value7 / double(shipClass_142->field_720);
            vec3Vector.field_60 = float(value8);
            exe::MSVC_VectorBuoyancyElement_PushBack(msvc, &vec3Vector.field_60);
            vec3Vector.field_78 = float(-shipClass_142->field_A4 * 0.5);
            exe::MSVC_VectorBuoyancyElement_PushBack(msvc, &vec3Vector.field_60);
            value_720 = shipClass_142->field_720;
            ++value5;
        } while (value5 < value_720);
    }
    const u32 value_2C2 = vec3Vector.field_2C;
    if (value_2C2 != 0u) exe::free(value_2C2);
    const u32 value_1C2 = vec3Vector.field_1C;
    vec3Vector.field_2C = 0u;
    vec3Vector.field_30 = 0u;
    vec3Vector.field_34 = 0;
    if (value_1C2 != 0u) exe::free(value_1C2);
    auto* child_44 = vec3Vector.field_4.get();
    vec3Vector.field_1C = 0u;
    vec3Vector.field_20 = 0u;
    vec3Vector.field_24 = 0;
    if (child_44) exe::free(child_44);
}

// 82D700
void ShipClass_AppendModelType54Pointers_Provisional(ShipClass* self) {
    auto* object = &self->damageToDeath->field_54;
    auto* child_4 = object->field_4.get();
    struct { Object_15 part; u8 rest[4]; } local_{};
    Object_15& local = local_.part;
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    for (;;) {
        auto* damageToDeath = self->damageToDeath.get();
        auto* child_5C = damageToDeath->field_5C.get();
        checked::checkIteratorRange(at<u32>(&damageToDeath->field_54, 4), addressOf(child_5C));
        checked::checkIterator(addressOf(object) == addressOf(&damageToDeath->field_54));
        if (child_4 == child_5C) return;
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        const s32 context = self->field_6BC.context;
        const s32 value_0 = child_4->field_0;
        auto* gameResource = &self->field_6BC;
        local.field_0 = value_0;
        const u32 value = context != 0 ? u32(s32(gameResource->field_8.address) - context >> 2) : 0u;
        if (context != 0 && value < u32(gameResource->field_C - context >> 2)) {
            auto* child_8 = gameResource->field_8.get();
            child_8->field_0 = value_0;
            gameResource->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = gameResource->field_8.get();
            checked::checkIteratorRange(context, addressOf(child_82));
            exe::GameResource_Type54List_InsertOne(gameResource, &local.field_4, gameResource, child_82, &local);
        }
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        child_4 = advance(child_4, 4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_82B970), "auto_ships", "function_82B970", GAME_STDCALL(function_82B970)},
    {EXE_ROW(fn::ships::fn_82C560), "auto_ships", "function_82C560", enter_82C560},
    {EXE_ROW(fn::ships::fn_82C790), "auto_ships", "function_82C790", GAME_CDECL(function_82C790)},
    {EXE_ROW(fn::ships::fn_82CDE0), "auto_ships", "function_82CDE0", GAME_CDECL(function_82CDE0)},
    {EXE_ROW(fn::ships::BSP_ShipClass_BuildBuoyancyElements), "auto_ships", "ShipClass_BuildBuoyancyElements", GAME_MEMBER(ShipClass_BuildBuoyancyElements)},
    {EXE_ROW(fn::models::BSP_ShipClass_AppendModelType54Pointers_Provisio), "auto_ships", "ShipClass_AppendModelType54Pointers_Provisional", GAME_MEMBER(ShipClass_AppendModelType54Pointers_Provisional)},
};
extern "C" const x32::Fn k3a_0082B970 = GAME_STDCALL(function_82B970); extern "C" void k3_0082B970(x32::Cpu& c) { k3a_0082B970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082C790 = GAME_CDECL(function_82C790); extern "C" void k3_0082C790(x32::Cpu& c) { k3a_0082C790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082CDE0 = GAME_CDECL(function_82CDE0); extern "C" void k3_0082CDE0(x32::Cpu& c) { k3a_0082CDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082D040 = GAME_MEMBER(ShipClass_BuildBuoyancyElements); extern "C" void k3_0082D040(x32::Cpu& c) { k3a_0082D040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082D700 = GAME_MEMBER(ShipClass_AppendModelType54Pointers_Provisional); extern "C" void k3_0082D700(x32::Cpu& c) { k3a_0082D700(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
