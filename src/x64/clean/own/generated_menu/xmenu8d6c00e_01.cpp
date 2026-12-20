// xmenu8d6c00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu8d6c00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu8d6c00e {
namespace {
// 8D6C00
void Settings_SaveToProfile(s32 extra, s32 arg1) {
    auto* storageManager = g_109CECC.get();
    if (storageManager->field_21 != 0) {
        auto* xenonSystemManager = g_F8ABE8.get();
        if (exe::XenonSystemManager_HasSelectedUser(xenonSystemManager)) {
            String string{};
            string.length = 0;
            string.characters.address = 0;
            String string2{};
            if (!exe::PlayerProfile_HasNonemptySaveName(g_E188A8 + 1616)) {
                exe::NativeString_AssignHeader(&string, exe::StorageManager_GetNewestSlotName(storageManager, &string2));
                string2.destroy();
            }
            else {
                exe::NativeString_AssignHeader(&string, g_E188A8 + 1668);
            }
            const bool notEqualCaseInsensitive = exe::NativeString_NotEqualCaseInsensitive(&string, exe::ProfileManager_ConstructEmptySaveName(&string2, extra));
            auto* characters = string2.characters.get();
            const s32 value = notEqualCaseInsensitive;
            if (characters) {
                const s32 value2 = string2.length + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
            }
            if (u8(value) != 0) {
                g_F88958 = arg1;
                exe::StorageOperation_RequestSingleWrite(storageManager, &string, 0);
                exe::StorageOperation_RunContinuation(kFunction_Settings_CompleteProfileSave);
                string.destroy();
                return;
            }
            string.destroy();
        }
    }
    if (arg1 != 0) call(u32(arg1), 0);
}

// 8D7710
GameSettings* GameSettings_Construct(GameSettings* self) {
    self->language = kTable_GameSettings;
    self->width = 0;
    self->fullscreen = 1;
    self->field_38 = 0;
    self->field_3C = 1;
    self->field_49 = 0;
    self->field_4A = 1;
    self->field_4B = 0;
    self->field_4C = 0;
    self->field_50 = 2;
    self->field_94 = 0;
    self->field_95 = 0;
    self->field_98 = 0;
    self->field_9C = 0;
    self->field_A0 = 0;
    self->field_A4 = 0;
    self->field_A8 = 0;
    self->field_AC = 0;
    self->field_B0 = 0;
    self->field_B1 = 0;
    self->field_B2 = 1;
    exe::NativeString_Assign(&self->field_B4, s32(game::exe::var::strings::empty));
    self->objectDetail = 0.5f;
    self->field_28 = 0.5f;
    self->field_2C = 0.5f;
    self->field_30 = 0.5f;
    self->height = 1;
    self->hiresShadow1d = 0;
    self->resolutionIndex = 2;
    self->shaderModel = 1;
    self->field_4A = 1;
    self->field_B2 = 1;
    self->field_80 = 0.0f;
    self->field_78 = 0;
    self->antialias = 640;
    self->antialiasIndex = 480;
    self->field_5C = 0;
    self->field_58 = 0;
    self->field_60 = 1;
    self->field_64 = 0.0f;
    self->field_68 = 2;
    self->field_1D = 0;
    self->textureDetail = 0;
    self->field_54 = 2;
    self->field_84 = 1;
    self->field_85 = 0;
    self->field_6C = 1;
    self->field_70 = 0;
    self->field_74 = 1;
    self->field_7C = 1;
    self->field_8C = 1;
    self->field_8D = 1;
    self->field_90 = 1;
    self->field_1E = 1;
    self->field_34 = 0.69813174f;
    self->field_86 = 1;
    self->field_88 = 1;
    self->field_42 = 0;
    self->field_43 = 0;
    self->field_41 = 1;
    self->field_40 = 0;
    self->field_44 = 1;
    auto* xenonSystemManager = g_F8ABE8.get();
    if (xenonSystemManager && exe::TRIV_body(xenonSystemManager) == 2 && exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
        exe::Settings_RestoreSelectedUserControls(self);
    }
    return self;
}

// 8DA180
s32 function_8DA180(s32 value) {
    return value + 36;
}

// 8DD240
s32 function_8DD240(Object_5* self, Object_7* child_3D02) {
    if (!callVirtual<bool>(child_3D02, 23, {5})) {
        if (!callVirtual<bool>(child_3D02, 23, {24})) {
            child_3D02 = nullptr;
        }
        else {
            child_3D02 = child_3D02->field_3D0.get();
        }
    }
    auto* child_0 = self->field_24.field_4->field_0.get();
    auto* object = &self->field_24;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return 0;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        const s32 value_8 = child_0->field_8;
        if (exe::function_8DC4A0(value_8, child_3D02)) return value_8;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
}

// 8F0E20
s32 SceneProperty_GetValueText(SceneProperty* self) {
    const s32 type = self->type;
    if (type == 2) return self->field_C;
    if (type == 4) return exe::SceneEnumDecl_FindNameByValue(self->sceneEnumDecl_28, self->field_C);
    if (type == 5) {
        const s32 enumDeclaration = self->enumDeclaration;
        if (enumDeclaration != 0 && *pointer<u8>(enumDeclaration) != 0) return enumDeclaration;
        return kText_none;
    }
    s32 value{};
    s32 value_C{};
    switch (type) {
    case 0: {
        value_C = self->field_C;
        value = kText_i;
        break;
    }
    case 1: {
        const float x_C = floatOf(self->field_C);
        exe::FormatString512(game::exe::var::data::buffer, kText__2f, lowWord(x_C), highWord(x_C));
        return s32(game::exe::var::data::buffer);
    }
    case 3: {
        const s32 global_E0C980 = g_E0C980;
        if (part<u8>(self->field_C, 0) != 0) return global_E0C980;
        return g_E0C97C;
    }
    case 6: {
        g_F89458 = 0;
        return s32(game::exe::var::data::buffer);
    }
    case 7: {
        const float x_14 = self->field_14;
        const float text2 = self->text;
        const float x_C2 = floatOf(self->field_C);
        exe::FormatString512(game::exe::var::data::buffer, kText__2f_2f_2f, lowWord(x_C2), highWord(x_C2), lowWord(text2), highWord(text2), lowWord(x_14), highWord(x_14));
        return s32(game::exe::var::data::buffer);
    }
    case 8: {
        value_C = self->field_24;
        value = kText_bin_u_bytes;
        break;
    }
    case 9: {
        value_C = exe::SceneProperty_ArrayElementCount(self);
        value = kText_floatarray_count_u;
        break;
    }
    case 10: {
        value_C = exe::SceneProperty_ArrayElementCount(self);
        value = kText_intarray_count_u;
        break;
    }
    case 11: {
        value_C = exe::SceneProperty_ArrayElementCount(self);
        value = kText_vec3array_count_u;
        break;
    }
    default: {
        return s32(game::exe::var::data::buffer);
    }
    }
    exe::FormatString512(game::exe::var::data::buffer, value, value_C);
    return s32(game::exe::var::data::buffer);
}

// 8F4820
// to polish: block left with break, long
Object_11* function_8F4820(Out_of_range_std* self, Object_11* object, s32 arg2, Object_12* object2) {
    Object_15& local = argumentObject<Object_15>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_2D != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_12* child_8{};
    Object_12* child_43{};
    do {
        exe::function_8EFF30(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_2D == 0) {
            if (child_4->field_8->field_2D == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_2D == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_2C = child_42->field_2C;
                    child_42->field_2C = child_4->field_2C;
                    child_4->field_2C = u8(value_2C);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_2D == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_12* result{};
            if (child_8->field_2D == 0) {
                result = exe::function_8EE9B0(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_2D == 0) {
                child_48->field_8.address = addressOf(exe::function_8EE990(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_2C == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_2C = 1;
        }
        else {
            bool leave = false;
            Object_12* child_02{};
            while (child_8->field_2C == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_2C == 0) {
                            child_02->field_2C = 1;
                            child_43->field_2C = 0;
                            exe::function_8EFD40(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_2D != 0) break;
                        if (child_02->field_0->field_2C != 1 || child_02->field_8->field_2C != 1) {
                            if (child_02->field_8->field_2C == 1) {
                                child_02->field_0->field_2C = 1;
                                child_02->field_2C = 0;
                                exe::function_8EFD90(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_2C = child_43->field_2C;
                            child_43->field_2C = 1;
                            child_02->field_8->field_2C = 1;
                            exe::function_8EFD40(self, child_43);
                            child_8->field_2C = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_2C == 0) {
                            child_02->field_2C = 1;
                            child_43->field_2C = 0;
                            exe::function_8EFD90(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_2D != 0) break;
                        if (child_02->field_8->field_2C != 1 || child_02->field_0->field_2C != 1) {
                            if (child_02->field_0->field_2C == 1) {
                                child_02->field_8->field_2C = 1;
                                child_02->field_2C = 0;
                                exe::function_8EFD40(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_2C = child_43->field_2C;
                            child_43->field_2C = 1;
                            child_02->field_0->field_2C = 1;
                            exe::function_8EFD90(self, child_43);
                            child_8->field_2C = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_2C = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_2C = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_2C = 1;
        }
    }
    if (child_4->field_24 >= 16u) exe::free(child_4->field_10);
    child_4->field_24 = 15u;
    child_4->field_20 = 0;
    part<u8>(child_4->field_10, 0) = 0;
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    const s32 value_0 = local.field_0;
    object->field_4.address = local.field_4.address;
    object->field_0 = value_0;
    return object;
}

// 8F4B00
void function_8F4B00(s32 value, Object_17* object) {
    if (object->field_2D == 0) {
        for (;;) {
            exe::function_8F4B00(value, object->field_8);
            auto* child_0 = object->field_0.get();
            if (object->field_24 >= 16u) exe::free(object->field_10);
            object->field_24 = 15u;
            object->field_20 = 0;
            part<u8>(object->field_10, 0) = 0;
            exe::free(object);
            if (child_0->field_2D != 0) break;
            object = child_0;
        }
    }
}

// 9052E0
// to polish: 2 places without a name
void ScoreRecord_AddField18(ScoreRecord* self, s32 arg1, float x2) {
    const s32 value = arg1 * 644;
    at<float>(self, value + 24) += x2;
}

// 90C000
u8 ScoreTable_IsBadgeEarned(s32 arg1, char* to) {
    String& string = argumentObject<String>(1);
    s32 value{};
    if (!exe::NativeString_HasPrefixAt(&string, kText_BU, 0) && !exe::NativeString_HasPrefixAt(&string, kText_BW, 0) && !exe::NativeString_HasPrefixAt(&string, kText_BM, 0) && !exe::NativeString_HasPrefixAt(&string, kText_BO, 0)) {
        value = 0;
    }
    else {
        value = 1;
    }
    string.destroy();
    return u8(value);
}

// 90EDE0
// to be polished: plain form, because: plain form asked for
void enter_90EDE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word14 = memory<u32>(entry - 0x14);
    u32 &word180 = memory<u32>(entry - 0x180), &word184 = memory<u32>(entry - 0x184), &word1A8 = memory<u32>(entry - 0x1A8), &word1AC = memory<u32>(entry - 0x1AC);
    u32 &word1B0 = memory<u32>(entry - 0x1B0), &word1B4 = memory<u32>(entry - 0x1B4), &word1B8 = memory<u32>(entry - 0x1B8), &word1BC = memory<u32>(entry - 0x1BC);
    u32 &word1C0 = memory<u32>(entry - 0x1C0), &word1C4 = memory<u32>(entry - 0x1C4), &word1C8 = memory<u32>(entry - 0x1C8), &word1CC = memory<u32>(entry - 0x1CC);
    u32 &word1D0 = memory<u32>(entry - 0x1D0), &word1D4 = memory<u32>(entry - 0x1D4);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionScoring_GrantAward;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + 0x1FE4);
    { const u32 result = u32(eax); zero = result == 0; }
    word1B4 = ebx;
    word1B8 = ebp;
    word1BC = esi;
    esi = arg2;
    word1C0 = edi;
    ebx = ecx;
    part<u8>(word1B0, 3) = u8(1);
    if (zero) goto at90EE25;
    if (eax != 1) goto at90EF20;
at90EE25:
    edi = (entry - 0x1C8);
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    word1AC = (entry - 0x1C8);
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    if (zero) goto at90EE63;
    eax = memory<u32>(esi);
    word1CC = 1;
    word1D0 = eax;
    ecx = edi;
    enter(c, entry - 0x1D0, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::mission::grantAward + 0x6B);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at90EE63;
    eax = memory<u32>(edi);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(edi + 4);
    word1CC = eax;
    word1D0 = ecx;
    word1D4 = edx;
    enter(c, entry - 0x1D4, game::exe::fn::other::memcpy, game::exe::fn::mission::grantAward + 0x80);  // _memcpy
at90EE63:
    ecx = ebx;
    enter(c, entry - 0x1C8, game::exe::fn::other::BSP_ScoreTable_IsBadgeEarned, game::exe::fn::mission::grantAward + 0x8A);  // ScoreTable_IsBadgeEarned
    eax = memory<u32>(game::exe::var::theGame);
    ebp = arg1;
    if (ebp == memory<u32>(eax + 0x18EC)) goto at90EF27;
    if (memory<u32>(eax + 0x5D4) != 0xDu) goto at90EF27;
    if (memory<u32>(eax + 0x1FE4) != 1) goto at90EF27;
    ecx = entry - 0x19C;
    enter(c, entry - 0x1C0, game::exe::fn::network::BSP_SessionMessage21_Construct, game::exe::fn::mission::grantAward + 0xC5);  // SessionMessage21_Construct
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    eax = arg3;
    word4 = 0;
    word180 = ebp;
    word184 = 0x14u;
    word14 = eax;
    if (!zero) goto at90EED6;
    ecx = game::exe::var::data::data_F899A0;
at90EED6:
    edx = entry - 0x120;
    ecx = ecx;
at90EEE0:
    setLow(eax, memory<u8>(ecx));
    memory<u8>(edx) = u8(u8(eax));
    ecx += 1;
    edx += 1;
    if (u8(eax) != 0) goto at90EEE0;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + ebp * 4 + 0x18CC);
    word1C4 = ecx;
    ecx = entry - 0x19C;
    word1C8 = ecx;
    ecx = eax + 0x1EF0;
    enter(c, entry - 0x1C8, game::exe::fn::network::BSP_Session_SendToRemotePlayer, game::exe::fn::mission::grantAward + 0x12B);  // Session_SendToRemotePlayer
    word4 = 0xFFFFFFFFu;
    part<u8>(word1B0, 3) = u8(0);
    goto at90EFA4;
at90EF20:
    ebp = arg1;
at90EF27:
    ebp = ebp * 0x284u;
    edx = memory<u32>(ebx + ebp + 0x74);
    edi = ebx + ebp + 0x70;
    word1C4 = esi;
    eax = entry - 0x1A4;
    word1C8 = eax;
    ecx = edi;
    word1A8 = edx;
    enter(c, entry - 0x1C8, game::exe::fn::shared::fn_4C8B80, game::exe::fn::mission::grantAward + 0x166);
    ebp = eax;
    eax = memory<u32>(ebp);
    if (eax == 0) goto at90EF53;
    if (eax == edi) goto at90EF58;
at90EF53:
    enter(c, entry - 0x1C0, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::grantAward + 0x178);  // LIBCRT_unmatched_00bf6713
at90EF58:
    ecx = word1A8;
    if (memory<u32>(ebp + 4) != ecx) goto at90EFB7;
    ecx = (entry - 0x1C8);
    word1AC = (entry - 0x1C8);
    word1CC = esi;
    enter(c, entry - 0x1CC, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::mission::grantAward + 0x190);  // NativeString_CopyConstruct
    ecx = ebx;
    enter(c, entry - 0x1C8, game::exe::fn::other::BSP_ScoreTable_IsBadgeEarned, game::exe::fn::mission::grantAward + 0x197);  // ScoreTable_IsBadgeEarned
    if (u8(eax) == 0) goto at90EF9D;
    ecx = (entry - 0x1C8);
    word1AC = (entry - 0x1C8);
    word1CC = esi;
    enter(c, entry - 0x1CC, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::mission::grantAward + 0x1AA);  // NativeString_CopyConstruct
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0x40);
    enter(c, entry - 0x1C8, game::exe::fn::hud::BSP_InGameHudRootScreen_QueueAwardTicker, game::exe::fn::mission::grantAward + 0x1B8);  // InGameHudRootScreen_QueueAwardTicker
    part<u8>(word1B0, 3) = u8(0);
at90EF9D:
    ebp = arg1;
at90EFA4:
    if (part<u8>(arg4, 0) != 0) goto at90EFC5;
    edi = arg3;
    goto at90EFE0;
at90EFB7:
    ebp = arg1;
    part<u8>(word1B0, 3) = u8(0);
    goto at90EFA4;
at90EFC5:
    eax = ebp;
    eax = eax * 0x284u;
    word1C4 = esi;
    ecx = eax + ebx + 0x70;
    enter(c, entry - 0x1C4, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::mission::grantAward + 0x1F7);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    edi += arg3;
at90EFE0:
    ebp = ebp * 0x284u;
    ebp = ebx + ebp + 0x70;
    word1C4 = esi;
    ecx = ebp;
    enter(c, entry - 0x1C4, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::mission::grantAward + 0x212);  // STL_CaseInsensitiveStringIntMap_Index
    { const u8 left = part<u8>(word1B0, 3), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(eax) = edi;
    if (zero) goto at90F0C5;
    edi = (entry - 0x1C8);
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    word1AC = (entry - 0x1C8);
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    if (zero) goto at90F03D;
    ecx = memory<u32>(esi);
    word1CC = 1;
    word1D0 = ecx;
    ecx = edi;
    enter(c, entry - 0x1D0, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::mission::grantAward + 0x245);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at90F03D;
    edx = memory<u32>(edi);
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(edi + 4);
    word1CC = edx;
    word1D0 = eax;
    word1D4 = ecx;
    enter(c, entry - 0x1D4, game::exe::fn::other::memcpy, game::exe::fn::mission::grantAward + 0x25A);  // _memcpy
at90F03D:
    ecx = ebx;
    enter(c, entry - 0x1C8, game::exe::fn::other::BSP_ScoreTable_IsBadgeEarned, game::exe::fn::mission::grantAward + 0x264);  // ScoreTable_IsBadgeEarned
    if (u8(eax) != 0) goto at90F0C5;
    edx = memory<u32>(game::exe::var::theGame);
    eax = arg1;
    if (eax != memory<u32>(edx + 0x18EC)) goto at90F0C5;
    word1C4 = 0;
    word1C8 = game::exe::var::text::RANK;  // "RANK"
    ecx = esi;
    enter(c, entry - 0x1C8, game::exe::fn::other::BSP_NativeString_HasPrefixAt, game::exe::fn::mission::grantAward + 0x28B);  // NativeString_HasPrefixAt
    if (u8(eax) == 0) goto at90F074;
    if (memory<u32>(esi) < 6) goto at90F0C5;
at90F074:
    word1C4 = 0;
    word1C8 = game::exe::var::text::Counter;  // "Counter"
    ecx = esi;
    enter(c, entry - 0x1C8, game::exe::fn::other::BSP_NativeString_HasPrefixAt, game::exe::fn::mission::grantAward + 0x2A2);  // NativeString_HasPrefixAt
    if (u8(eax) != 0) goto at90F0C5;
    ecx = memory<u32>(game::exe::var::mission::awards);
    word1C4 = esi;
    enter(c, entry - 0x1C4, game::exe::fn::other::BSP_AwardRegistry_GetAchievementId, game::exe::fn::mission::grantAward + 0x2B2);  // AwardRegistry_GetAchievementId
    ecx = eax - 1;
    if (ecx > 0x62u) goto at90F0C5;
    ecx = memory<u32>(game::exe::var::users);
    word1C4 = eax;
    enter(c, entry - 0x1C4, game::exe::fn::network::BSP_OnlineAwards_GrantIfSessionActive, game::exe::fn::mission::grantAward + 0x2C6);  // OnlineAwards_GrantIfSessionActive
    edi = memory<u32>(game::exe::var::theGame);
    word1C4 = esi;
    ecx = ebp;
    edi += 0x650u;
    enter(c, entry - 0x1C4, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::mission::grantAward + 0x2DA);  // STL_CaseInsensitiveStringIntMap_Index
    edx = memory<u32>(eax);
    word1C4 = edx;
    word1C8 = esi;
    ecx = edi;
    enter(c, entry - 0x1C8, game::exe::fn::other::BSP_AwardTracker_RecordAtLeast, game::exe::fn::mission::grantAward + 0x2E5);  // AwardTracker_RecordAtLeast
at90F0C5:
    ecx = wordC;
    edi = word1C0;
    esi = word1BC;
    ebp = word1B8;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word1B4;
    c.esp = entry + 0x14; return;
}

// 90F860
// to polish: 3 places without a name
void MissionScoring_CaptureAwards(MissionScoring* self, u32 arg1, s32 arg2, s32 arg3) {
    String string{};
    string.length = 0;
    if (arg1 <= 7u) {
        const s32 value = arg1 * 644;
        ++at<s32>(self, value + 376);
        auto* object = as<Object_20>(advance(&self->vtable[0], value));
        exe::NativeString_Assign(&string, kText_GA_DN);
        const s32 value_4 = object->field_70.field_4;
        auto* object2 = &object->field_70;
        u32 local[2]{};
        auto* result = exe::function_4C8B80(object2, local, &string);
        checked::checkIteratorOwner(at<u32>(result, 0), addressOf(object2));
        const bool yes = result->field_4 == value_4 && arg2 == 12;
        string.destroy();
        if (yes) {
            exe::NativeString_Assign(&string, kText_GA_DN);
            exe::MissionScoring_GrantAward(self, arg1, &string, 1, 0);
            string.destroy();
        }
        exe::NativeString_Assign(&string, kText_GA_AI);
        const s32 value_42 = object2->field_4;
        auto* result2 = as<Object_23>(exe::function_4C8B80(object2, local, &string));
        checked::checkIteratorOwner(at<u32>(result2, 0), addressOf(object2));
        const bool yes2 = result2->field_4 == value_42 && arg3 == 49;
        string.destroy();
        if (yes2) {
            String string2{};
            exe::NativeString_Assign(&string2, kText_GA_AI);
            exe::MissionScoring_GrantAward(self, arg1, &string2, 1, 0);
            string2.destroy();
        }
    }
}

// 9102D0
Object_25* function_9102D0(s32 arg1, s32 arg2, s32 arg3, Object_24* object, s32 arg5) {
    auto* allocate2 = as<Object_25>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_58D540(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// ---- functions whose arguments come in registers
void enter_8D6C00(Cpu& c) { enterPrivate(c, 1, [&] { return Settings_SaveToProfile(incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::settings::save), "auto_menu", "Settings_SaveToProfile", enter_8D6C00},
    {EXE_ROW(fn::other::BSP_GameSettings_Construct), "auto_menu", "GameSettings_Construct", GAME_MEMBER(GameSettings_Construct)},
    {EXE_ROW(fn::menu::fn_8DA180), "auto_menu", "function_8DA180", GAME_MEMBER(function_8DA180)},
    {EXE_ROW(fn::hud::targetOrder), "auto_menu", "function_8DD240", GAME_MEMBER(function_8DD240)},
    {EXE_ROW(fn::hud::BSP_SceneProperty_GetValueText), "auto_menu", "SceneProperty_GetValueText", GAME_MEMBER(SceneProperty_GetValueText)},
    {EXE_ROW(fn::menu::function_8F4820), "auto_menu", "function_8F4820", GAME_MEMBER(function_8F4820)},
    {EXE_ROW(fn::menu::fn_8F4B00), "auto_menu", "function_8F4B00", GAME_MEMBER(function_8F4B00)},
    {EXE_ROW(fn::other::BSP_ScoreRecord_AddField18), "auto_menu", "ScoreRecord_AddField18", GAME_MEMBER(ScoreRecord_AddField18)},
    {EXE_ROW(fn::other::BSP_ScoreTable_IsBadgeEarned), "auto_menu", "ScoreTable_IsBadgeEarned", GAME_STDCALL(ScoreTable_IsBadgeEarned)},
    {s32(game::exe::fn::mission::grantAward), "auto_menu", "MissionScoring_GrantAward", enter_90EDE0},
    {EXE_ROW(fn::script::BSP_MissionScoring_CaptureAwards), "auto_menu", "MissionScoring_CaptureAwards", GAME_MEMBER(MissionScoring_CaptureAwards)},
    {EXE_ROW(fn::menu::function_9102D0), "auto_menu", "function_9102D0", GAME_STDCALL(function_9102D0)},
};
extern "C" const x32::Fn k3a_008F0E20 = GAME_MEMBER(SceneProperty_GetValueText); extern "C" void k3_008F0E20(x32::Cpu& c) { k3a_008F0E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0090C000 = GAME_STDCALL(ScoreTable_IsBadgeEarned); extern "C" void k3_0090C000(x32::Cpu& c) { k3a_0090C000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D7710 = GAME_MEMBER(GameSettings_Construct); extern "C" void k3_008D7710(x32::Cpu& c) { k3a_008D7710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F4B00 = GAME_MEMBER(function_8F4B00); extern "C" void k3_008F4B00(x32::Cpu& c) { k3a_008F4B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0090F860 = GAME_MEMBER(MissionScoring_CaptureAwards); extern "C" void k3_0090F860(x32::Cpu& c) { k3a_0090F860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DA180 = GAME_MEMBER(function_8DA180); extern "C" void k3_008DA180(x32::Cpu& c) { k3a_008DA180(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008D6C00 = &::game::xmenu8d6c00e::enter_8D6C00; extern "C" void k3_008D6C00(x32::Cpu& c) { k3a_008D6C00(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0090EDE0 = &::game::xmenu8d6c00e::enter_90EDE0; extern "C" void k3_0090EDE0(x32::Cpu& c) { k3a_0090EDE0(c); }   // K3 direct target (batch 6: adapter of this module)
