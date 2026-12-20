// xmenu45c220e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu45c220e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu45c220e {
namespace {
// 45C220
s32 function_45C220(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 88u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 88)));
}

// 45C560
void EngineMovie_UpdateTracks(EngineMovie* self) {
    u32 value = 0u;
    for (;;) {
        auto* child_68 = self->field_68.get();
        if (!child_68 || value >= u32(s32(self->field_6C.address - addressOf(child_68)) >> 2)) return;
        checked::checkIndex<4>(advance(self, 0x64), value);
        callVirtual(self->field_68->movieEntityTrack_0[s32(value)].get(), 3 /* Update */, {self->field_4});
        ++value;
    }
}

// 45C5B0
void EngineMovie_Rewind(EngineMovie* self) {
    u32 value = 0u;
    for (;;) {
        auto* child_68 = self->field_68.get();
        if (!child_68 || value >= u32(s32(self->field_6C.address - addressOf(child_68)) >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x64), value);
        callVirtual(self->field_68->movieEntityTrack_0[s32(value)].get(), 2 /* Rewind */);
        ++value;
    }
    self->field_4 = 0.0f;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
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
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    exe::EngineMovie_UpdateTracks(self);
}

// 45C690
MovieEntityTrack* EngineMovie_FindTrackByEntity(EngineMovie* self, s32 arg1) {
    u32 value = 0u;
    for (;;) {
        auto* child_68 = self->field_68.get();
        if (!child_68 || value >= u32(s32(self->field_6C.address - addressOf(child_68)) >> 2)) return nullptr;
        checked::checkIndex<4>(advance(self, 0x64), value);
        auto* child_682 = self->field_68.get();
        if (child_682->movieEntityTrack_0[s32(value)]->field_11C == arg1) {
            checked::checkIndex<4>(advance(self, 0x64), value);
            return self->field_68->movieEntityTrack_0[s32(value)].get();
        }
        ++value;
    }
}

// 45D840
String* MovieTrack_CopyName(MovieTrack* self, String* string) {
    auto* string2 = &self->entityName;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return string;
}

// 45D8A0
void MovieTrack_SetEntityPath(MovieTrack* self, MovieEntityTrack* movieEntityTrack, char* to) {
    String& string = argumentObject<String>(1);
    auto* characters = string.characters.get();
    MovieEntityTrack* length2 = pointer<MovieEntityTrack>(string.length);
    auto* string2 = &self->entityName;
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2) std::memcpy(string2->characters.get(), characters, u32(string2->length));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
    }
}

// 45D930
// to polish: block left with break
void CutscenePlayer_Destruct(CutscenePlayer* self) {
    u32 value = 0u;
    bool result{};
    MovieEntityTrack* movieEntityTrack_0{};
    for (;;) {
        auto* child_68 = self->field_68.get();
        if (!child_68 || value >= u32(s32(self->field_6C.address - addressOf(child_68)) >> 2)) break;
        do {
            checked::checkIndex<4>(advance(self, 0x64), value);
            result = callVirtual<bool>(self->field_68->movieEntityTrack_0[s32(value)].get(), 0);
            if (!result) {
                checked::checkIndex<4>(advance(self, 0x64), value);
                movieEntityTrack_0 = self->field_68->movieEntityTrack_0[s32(value)].get();
                if (!movieEntityTrack_0) break;
                exe::MovieEntityTrack_Destroy(movieEntityTrack_0);
            }
            else {
                checked::checkIndex<4>(advance(self, 0x64), value);
                movieEntityTrack_0 = self->field_68->movieEntityTrack_0[s32(value)].get();
                if (!movieEntityTrack_0) break;
                exe::MovieCameraTrack_Destroy(movieEntityTrack_0);
            }
            exe::free(movieEntityTrack_0);
        } while (false);
        checked::checkIndex<4>(advance(self, 0x64), value);
        self->field_68->movieEntityTrack_0[s32(value)].address = 0;
        ++value;
    }
    auto* child_6C = self->field_6C.get();
    checked::checkIteratorRange(at<u32>(advance(self, 0x64), 4), addressOf(child_6C));
    auto* child_682 = self->field_68.get();
    checked::checkIteratorRange(addressOf(child_682), at<u32>(advance(self, 0x64), 8));
    if (child_682 != child_6C) {
        const s32 value2 = s32(self->field_6C.address - addressOf(child_6C)) >> 2;
        const s32 value3 = value2 * 4;
        auto* object = advance(child_682, value3);
        if (value2 > 0) exe::memmove_s(child_682, value3, child_6C, value3);
        self->field_6C.address = addressOf(object);
    }
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::VoiceManager_BeginSoundFade(g_E198C4->voiceManager_A4, 1.0f, 1.0f, &string);
    string.destroy();
    auto* child_683 = self->field_68.get();
    if (child_683) exe::free(child_683);
    self->field_68.address = 0;
    self->field_6C.address = 0;
    self->field_70 = 0;
    self->field_58.destroy();
}

// 45DB40
// to be polished: plain form, because: plain form asked for
void enter_45DB40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_EngineMovie_Start;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word20 = esi;
    word24 = 1;
    esi = 0;
    word28 = esi;
    memory<u32>(ecx + 0x60) = 1;
    ecx = memory<u32>(game::exe::var::theGame);
    word2C = esi;
    enter(c, entry - 0x2C, game::exe::fn::session::setCinematic, game::exe::fn::planes::BSP_EngineMovie_Start + 0x31);  // Game_SetCinematicMode
    word24 = 1;
    word28 = esi;
    ecx = entry - 0x1C;
    word1C = esi;
    word18 = esi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_EngineMovie_Start + 0x45);  // NativeString_Resize
    eax = word18;
    if (eax == esi) goto at45DBA3;
    ecx = word1C;
    ecx += 1;
    word24 = ecx;
    word28 = game::exe::var::strings::empty;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_EngineMovie_Start + 0x60);  // _memcpy
at45DBA3:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A300));
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xA4);
    edx = entry - 0x1C;
    word24 = edx;
    part<float>(word28, 0) = float(fpu.pop());
    word4 = esi;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE4E0C));
    part<float>(word2C, 0) = float(fpu.pop());
    enter(c, entry - 0x2C, game::exe::fn::hudNarrativeScreen::armBlackoutFade, game::exe::fn::planes::BSP_EngineMovie_Start + 0x92);  // HudNarrativeScreen_ArmBlackoutFade
    ecx = word18;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at45DBF9;
    eax = word1C;
    word24 = 1;
    eax += 1;
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_EngineMovie_Start + 0xB2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_EngineMovie_Start + 0xB9);  // SizedStoragePool_ReturnBlock
at45DBF9:
    word24 = 1;
    word28 = esi;
    ecx = entry - 0x14;
    word14 = esi;
    word10 = esi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_EngineMovie_Start + 0xCD);  // NativeString_Resize
    eax = word10;
    if (eax == esi) goto at45DC2B;
    ecx = word14;
    ecx += 1;
    word24 = ecx;
    word28 = game::exe::var::strings::empty;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_EngineMovie_Start + 0xE8);  // _memcpy
at45DC2B:
    fpu.push(1.0);
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xA4);
    edx = entry - 0x14;
    word24 = edx;
    part<float>(word28, 0) = float(fpu[0]);
    word4 = 1;
    part<float>(word2C, 0) = float(fpu.pop());
    enter(c, entry - 0x2C, game::exe::fn::sound::BSP_VoiceManager_BeginSoundFade, game::exe::fn::planes::BSP_EngineMovie_Start + 0x114);  // VoiceManager_BeginSoundFade
    ecx = word10;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    esi = word20;
    if (zero) goto at45DC7C;
    eax = word14;
    word20 = 1;
    eax += 1;
    word24 = eax;
    word28 = ecx;
    enter(c, entry - 0x28, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_EngineMovie_Start + 0x135);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_EngineMovie_Start + 0x13C);  // SizedStoragePool_ReturnBlock
at45DC7C:
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0xA0);
    enter(c, entry - 0x1C, game::exe::fn::planes::BSP_HudEngineMovieScreen_ShowBlackBarsImmediate, game::exe::fn::planes::BSP_EngineMovie_Start + 0x14D);  // HudEngineMovieScreen_ShowBlackBarsImmediate
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 45DDA0
void EngineMovie_Reset(EngineMovie* self) {
    u32 value = 0u;
    for (;;) {
        auto* child_68 = self->field_68.get();
        if (!child_68 || value >= u32(s32(self->field_6C.address - addressOf(child_68)) >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x64), value);
        auto* movieEntityTrack_0 = self->field_68->movieEntityTrack_0[s32(value)].get();
        if (movieEntityTrack_0) {
            exe::MovieEntityTrack_Destroy(movieEntityTrack_0);
            exe::free(movieEntityTrack_0);
        }
        ++value;
    }
    auto* child_6C = self->field_6C.get();
    checked::checkIteratorRange(at<u32>(advance(self, 0x64), 4), addressOf(child_6C));
    auto* child_682 = self->field_68.get();
    checked::checkIteratorRange(addressOf(child_682), at<u32>(advance(self, 0x64), 8));
    if (child_682 != child_6C) {
        const s32 value2 = s32(self->field_6C.address - addressOf(child_6C)) >> 2;
        const s32 value3 = value2 * 4;
        auto* object = advance(child_682, value3);
        if (value2 > 0) exe::memmove_s(child_682, value3, child_6C, value3);
        self->field_6C.address = addressOf(object);
    }
    self->field_0 = 1.0f;
    self->field_4 = 0.5f;
}

// 45E5E0
// to polish: 9 places without a name, block left with break, long
void MovieAnimation_ReadAction(SceneTokenizer* sceneTokenizer, MovieTrack* movieTrack) {
    Object_13& local = argumentObject<Object_13>(1);
    String string5{};
    string5.length = 0;
    string5.characters.address = 0;
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    auto* sceneTokenizer_0 = local.sceneTokenizer_0.get();
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Action);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, s32(game::exe::var::rdata::rdata_CE4D38));
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Type);
    exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    const s32 token = exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    MovieEntityTrack* movieEntityTrack{};
    if (token == 0) {
        movieEntityTrack = nullptr;
    }
    else {
        movieEntityTrack = pointer<MovieEntityTrack>(s32(std::strlen(as<char>(pointer<void>(token)))));
    }
    exe::NativeString_Resize(&string5, movieEntityTrack, 0);
    auto* characters = string5.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(token), u32(string5.length));
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_ActivateTime);
    exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    const float float_ = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Comment);
    exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    const s32 token2 = exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    MovieEntityTrack* movieEntityTrack2{};
    if (token2 == 0) {
        movieEntityTrack2 = nullptr;
    }
    else {
        movieEntityTrack2 = pointer<MovieEntityTrack>(s32(std::strlen(as<char>(pointer<void>(token2)))));
    }
    exe::NativeString_Resize(&string2, movieEntityTrack2, 0);
    auto* characters2 = string2.characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(token2), u32(string2.length));
    String string4{};
    string4.length = 0;
    string4.characters.address = 0;
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    auto* object_14 = g_E18554.get();
    u32 value = 0u;
    s32 value2 = 0;
    Object_15* create = nullptr;
    String string{};
    char* characters3{};
    u32 value3{};
    u8* p{};
    u8* p2{};
    do {
        do {
            if (object_14) {
                value3 = (g_E18558 - s32(addressOf(object_14))) / 88;
                if (value < value3) break;
            }
            checked::checkIterator(false);
        } while (false);
        u8* p3 = pointer<u8>(at<s32>(object_14, value2 + 4));
        if (!p3) p3 = pointer<u8>(game::exe::var::data::data_E18511);
        do {
            characters3 = string5.characters.get();
            if (!characters3) {
                if (p3) {
                    p = p3 + 1;
                    for (;;) {
                        p2 = p3 + 1;
                        if (*p3 == 0) break;
                        p3 = p2;
                    }
                    if (p2 != p) break;
                }
            }
            else if (!p3) {
                if (string5.length != 0) break;
            }
            else if (exe::stricmp(characters3, p3) != 0) {
                object_14 = g_E18554.get();
                break;
            }
            string.length = 0;
            string.characters.address = 0;
            string.assign(string2);
            create = exe::MovieAction_Create(value, float_, string.length, string.characters);
            object_14 = g_E18554.get();
        } while (false);
        value2 += 88;
        ++value;
    } while (value2 < 2816);
    u32 value_10{};
    do {
        value_10 = create->field_10;
        if (object_14) {
            const u32 value4 = (g_E18558 - s32(addressOf(object_14))) / 88;
            if (value_10 < value4) break;
        }
        checked::checkIterator(false);
    } while (false);
    if (at<u8>(object_14, s32(value_10) * 88 + 16) != 0) {
        exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_ReferPath);
        exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
        auto* nonemptyString = exe::SceneTokenizer_ReadNonemptyString(sceneTokenizer_0, &local);
        if (nonemptyString) {
            auto* sizedStoragePool = &nonemptyString->field_1;
            MovieEntityTrack* movieEntityTrack3 = pointer<MovieEntityTrack>(s32(std::strlen(as<char>(nonemptyString))));
            if (movieEntityTrack3) {
                auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), &movieEntityTrack3->field_1, 1);
                string4.characters.address = addressOf(allocateBlock);
                string4.length = addressOf(movieEntityTrack3);
                at<u8>(movieEntityTrack3, s32(addressOf(allocateBlock))) = 0;
                if (allocateBlock) std::memcpy(allocateBlock, nonemptyString, addressOf(movieEntityTrack3));
            }
        }
        auto* string6 = &create->field_18;
        if (string6 != &string4) {
            MovieEntityTrack* length2 = pointer<MovieEntityTrack>(string4.length);
            exe::NativeString_Resize(string6, length2, 1);
            if (length2) std::memcpy(string6->characters.get(), string4.characters.get(), u32(string6->length));
        }
        object_14 = g_E18554.get();
    }
    u32 value_102{};
    do {
        value_102 = create->field_10;
        if (object_14) {
            const u32 value5 = (g_E18558 - s32(addressOf(object_14))) / 88;
            if (value_102 < value5) break;
        }
        checked::checkIterator(false);
    } while (false);
    if (at<u8>(object_14, s32(value_102) * 88 + 72) != 0) {
        exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Enum);
        exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
        auto* nonemptyString2 = exe::SceneTokenizer_ReadNonemptyString(sceneTokenizer_0, &local);
        if (nonemptyString2) {
            auto* sizedStoragePool2 = &nonemptyString2->field_1;
            MovieEntityTrack* movieEntityTrack4 = pointer<MovieEntityTrack>(s32(std::strlen(as<char>(nonemptyString2))));
            if (movieEntityTrack4) {
                auto* allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool2), &movieEntityTrack4->field_1, 1);
                string3.characters.address = addressOf(allocateBlock2);
                string3.length = addressOf(movieEntityTrack4);
                allocateBlock2[s32(addressOf(movieEntityTrack4))] = 0;
                if (allocateBlock2) std::memcpy(allocateBlock2, nonemptyString2, addressOf(movieEntityTrack4));
            }
        }
        auto* string7 = &create->field_2C;
        if (string7 != &string3) {
            MovieEntityTrack* length3 = pointer<MovieEntityTrack>(string3.length);
            exe::NativeString_Resize(string7, length3, 1);
            if (length3) std::memcpy(string7->characters.get(), string3.characters.get(), u32(string7->length));
        }
        object_14 = g_E18554.get();
    }
    u32 value_103{};
    do {
        value_103 = create->field_10;
        if (object_14) {
            const u32 value6 = (g_E18558 - s32(addressOf(object_14))) / 88;
            if (value_103 < value6) break;
        }
        checked::checkIterator(false);
    } while (false);
    if (at<u8>(object_14, s32(value_103) * 88 + 28) != 0) {
        exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Num1);
        exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
        create->field_20 = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
        object_14 = g_E18554.get();
    }
    u32 value_104{};
    do {
        value_104 = create->field_10;
        if (object_14) {
            const u32 value7 = (g_E18558 - s32(addressOf(object_14))) / 88;
            if (value_104 < value7) break;
        }
        checked::checkIterator(false);
    } while (false);
    if (at<u8>(object_14, s32(value_104) * 88 + 40) != 0) {
        exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Num2);
        exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
        create->field_24 = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
        object_14 = g_E18554.get();
    }
    u32 value_105{};
    do {
        value_105 = create->field_10;
        if (object_14) {
            const u32 value8 = (g_E18558 - s32(addressOf(object_14))) / 88;
            if (value_105 < value8) break;
        }
        checked::checkIterator(false);
    } while (false);
    if (at<u8>(object_14, s32(value_105) * 88 + 52) != 0) {
        exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Num3);
        exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
        create->field_28 = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
        object_14 = g_E18554.get();
    }
    u32 value_106{};
    do {
        value_106 = create->field_10;
        if (object_14) {
            const u32 value9 = (g_E18558 - s32(addressOf(object_14))) / 88;
            if (value_106 < value9) break;
        }
        checked::checkIterator(false);
    } while (false);
    if (at<u8>(object_14, s32(value_106) * 88 + 84) != 0) {
        exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_OffsetX);
        exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
        const float float_2 = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
        exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_OffsetY);
        exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
        const float float_3 = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
        exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_OffsetZ);
        exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
        const float float_4 = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
        create->field_34 = float_2;
        create->field_3C = float_3;
        create->field_38 = float_4;
    }
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, s32(game::exe::var::rdata::rdata_CE4CD4));
    exe::MovieTrack_InsertActionSorted(local.movieTrack_4, create);
    string3.destroy();
    string4.destroy();
    string2.destroy();
    string5.destroy();
}

// 45ECA0
// to polish: 27 places without a name
void MovieSpline_ReadPoint(SceneTokenizer* sceneTokenizer, MovieTrack* movieTrack) {
    Object_13& local = argumentObject<Object_13>(1);
    struct { String part; u8 rest[36]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    auto* sceneTokenizer_0 = local.sceneTokenizer_0.get();
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Point);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, s32(game::exe::var::rdata::rdata_CE4D38));
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_PointType);
    exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    const s32 int_ = exe::SceneTokenizer_ReadInt(sceneTokenizer_0, &local);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_ActivateTime);
    exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    const float float_ = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Comment);
    exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    const s32 token = exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    MovieEntityTrack* movieEntityTrack{};
    if (token == 0) {
        movieEntityTrack = nullptr;
    }
    else {
        movieEntityTrack = pointer<MovieEntityTrack>(s32(std::strlen(as<char>(pointer<void>(token)))));
    }
    exe::NativeString_Resize(&string2, movieEntityTrack, 0);
    auto* characters = string2.characters.get();
    MovieEntityTrack* length2 = pointer<MovieEntityTrack>(string2.length);
    if (characters) std::memcpy(characters, pointer<void>(token), addressOf(length2));
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_PointPos);
    exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    at<float>(&string2, 32) = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    at<float>(&string2, 36) = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    at<float>(&string2, 40) = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    float float_2{};
    if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(sceneTokenizer_0), kText_Alpha) == 0) {
        exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_Alpha);
        exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
        float_2 = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    }
    else {
        float_2 = 0.0f;
    }
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_InTangent);
    exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    at<float>(&string2, 20) = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    at<float>(&string2, 24) = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    at<float>(&string2, 28) = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, kText_OutTangent);
    exe::SceneTokenizer_ReadToken(sceneTokenizer_0);
    at<float>(&string2, 8) = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    at<float>(&string2, 12) = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    at<float>(&string2, 16) = exe::SceneTokenizer_ReadFloat(sceneTokenizer_0, &local);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer_0, s32(game::exe::var::rdata::rdata_CE4CD4));
    String string{};
    string.length = 0;
    string.characters.address = 0;
    if (&string != &string2) {
        exe::NativeString_Resize(&string, length2, 1);
        if (length2) std::memcpy(string.characters.get(), characters, u32(string.length));
    }
    const s32 value = at<s32>(&string2, 8);
    const s32 value2 = at<s32>(&string2, 12);
    const s32 value3 = at<s32>(&string2, 16);
    const s32 value4 = at<s32>(&string2, 20);
    const s32 value5 = at<s32>(&string2, 24);
    const s32 value6 = at<s32>(&string2, 28);
    const s32 value7 = at<s32>(&string2, 32);
    const s32 value8 = at<s32>(&string2, 36);
    const s32 value9 = at<s32>(&string2, 40);
    MovieEntityTrack* length3 = pointer<MovieEntityTrack>(string.length);
    auto* characters2 = string.characters.get();
    exe::MovieSpline_AddPoint(local.movieTrack_4, value7, value8, value9, float_, value4, value5, value6, value, value2, value3, int_, float_2, length3, characters2);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
    }
}

// 45EFB0
// to polish: block left with break
s32 EngineMovie_CreateTrack(MovieEntityTrack* movieEntityTrack, char* to) {
    String& string2 = argumentObject<String>(1);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 17, 1);
    auto* characters = string.characters.get();
    MovieEntityTrack* length2 = pointer<MovieEntityTrack>(string.length);
    if (characters) std::memcpy(characters, pointer<void>(kText_CameraPosition_01), addressOf(&length2->field_1));
    const s32 value = exe::NativeString_EqualsInsensitive(&string, &string2);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
    }
    s32 construct{};
    do {
        if (u8(value) == 0) {
            auto* allocate2 = as<MovieEntityTrack>(allocate(468u));
            string.length = addressOf(allocate2);
            if (allocate2) {
                construct = exe::MovieEntityTrack_Construct(allocate2);
                break;
            }
        }
        else {
            auto* allocate3 = as<MovieEntityTrack>(allocate(500u));
            string.length = addressOf(allocate3);
            if (allocate3) {
                construct = exe::MovieCameraTrack_Construct(allocate3);
                break;
            }
        }
        construct = 0;
    } while (false);
    string2.destroy();
    return construct;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_45C220), "auto_menu", "function_45C220", GAME_MEMBER(function_45C220)},
    {EXE_ROW(fn::planes::BSP_EngineMovie_UpdateTracks), "auto_menu", "EngineMovie_UpdateTracks", GAME_MEMBER(EngineMovie_UpdateTracks)},
    {EXE_ROW(fn::planes::BSP_EngineMovie_Rewind), "auto_menu", "EngineMovie_Rewind", GAME_MEMBER(EngineMovie_Rewind)},
    {EXE_ROW(fn::planes::BSP_EngineMovie_FindTrackByEntity), "auto_menu", "EngineMovie_FindTrackByEntity", GAME_MEMBER(EngineMovie_FindTrackByEntity)},
    {EXE_ROW(fn::other::BSP_MovieTrack_CopyName), "auto_menu", "MovieTrack_CopyName", GAME_MEMBER(MovieTrack_CopyName)},
    {EXE_ROW(fn::other::BSP_MovieTrack_SetEntityPath), "auto_menu", "MovieTrack_SetEntityPath", GAME_MEMBER(MovieTrack_SetEntityPath)},
    {EXE_ROW(fn::other::BSP_CutscenePlayer_Destruct), "auto_menu", "CutscenePlayer_Destruct", GAME_MEMBER(CutscenePlayer_Destruct)},
    {s32(game::exe::fn::planes::BSP_EngineMovie_Start), "auto_menu", "EngineMovie_Start", enter_45DB40},
    {EXE_ROW(fn::planes::BSP_EngineMovie_Reset), "auto_menu", "EngineMovie_Reset", GAME_MEMBER(EngineMovie_Reset)},
    {EXE_ROW(fn::models::BSP_MovieAnimation_ReadAction), "auto_menu", "MovieAnimation_ReadAction", GAME_STDCALL(MovieAnimation_ReadAction)},
    {EXE_ROW(fn::other::BSP_MovieSpline_ReadPoint), "auto_menu", "MovieSpline_ReadPoint", GAME_STDCALL(MovieSpline_ReadPoint)},
    {EXE_ROW(fn::planes::BSP_EngineMovie_CreateTrack), "auto_menu", "EngineMovie_CreateTrack", GAME_STDCALL(EngineMovie_CreateTrack)},
};
extern "C" const x32::Fn k3a_0045C220 = GAME_MEMBER(function_45C220); extern "C" void k3_0045C220(x32::Cpu& c) { k3a_0045C220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045C560 = GAME_MEMBER(EngineMovie_UpdateTracks); extern "C" void k3_0045C560(x32::Cpu& c) { k3a_0045C560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045C690 = GAME_MEMBER(EngineMovie_FindTrackByEntity); extern "C" void k3_0045C690(x32::Cpu& c) { k3a_0045C690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045D840 = GAME_MEMBER(MovieTrack_CopyName); extern "C" void k3_0045D840(x32::Cpu& c) { k3a_0045D840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045D930 = GAME_MEMBER(CutscenePlayer_Destruct); extern "C" void k3_0045D930(x32::Cpu& c) { k3a_0045D930(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0045DB40 = &::game::xmenu45c220e::enter_45DB40; extern "C" void k3_0045DB40(x32::Cpu& c) { k3a_0045DB40(c); }   // K3 direct target (batch 6: adapter of this module)
