// xmenu4e7950e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu4e7950e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu4e7950e {
namespace {
// 4E7950
Object_4* MovieCamPos_UnregisterFromWorldLists(MovieCamPos* self) {
    exe::game_entity_unlink_from_parent_list(self);
    auto* child_30 = self->field_30.get();
    auto* child_334 = child_30->field_334.get();
    auto* unitList = &child_30->field_330;
    while (child_334) {
        if (child_334->movieCamPos_8.get() == self) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList, child_334);
            return eraseNode;
        }
        child_334 = child_334->field_4.get();
    }
    return child_334;
}

// 4E7990
s32 MovieCamLookat_RegisterInWorldLists(MovieCamLookat* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    return exe::UnitList_PushBack(self->world + 828, self);
}

// 4E9AE0
// to be polished: plain form, because: plain form asked for
void enter_4E9AE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC67C18u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    word24 = 0x1E4u;
    edi = edx;
    enter(c, entry - 0x24, 0xBF55BEu, 0x4E9B07u);  // operator_new
    word28 = 0x1E4u;
    esi = eax;
    word2C = 0;
    word30 = esi;
    enter(c, entry - 0x30, 0xBF79F0u, 0x4E9B16u);  // _memset
    word10 = esi;
    { const u32 result = u32(esi); zero = result == 0; }
    word4 = 0;
    if (zero) goto at4E9B85;
    ecx = (entry - 0x28);
    word14 = (entry - 0x28);
    word2C = edi;
    enter(c, entry - 0x2C, 0x41E870u, 0x4E9B38u);  // NativeString_Assign
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x21D8);
    enter(c, entry - 0x28, 0x6AF3D0u, 0x4E9B48u);  // EntityNetworkId_FromNameStub
    part<u16>(word14, 0) = u16(u16(eax));
    ecx = word14;
    word24 = ecx;
    word28 = 0;
    ecx = esi;
    enter(c, entry - 0x28, 0x928630u, 0x4E9B5Bu);  // GameEntity_Construct
    memory<u32>(esi) = 0xCE86D8u;
    memory<u32>(esi + 0x10) = 0xCE86C0u;
    memory<u32>(esi + 0x24) = 0xCE86B8u;
    memory<u32>(esi + 0x170) = 0xCE86B4u;
    memory<u32>(esi + 0xC4) = 0x42u;
    goto at4E9B87;
at4E9B85:
    esi = 0;
at4E9B87:
    eax = arg2;
    ecx = memory<u32>(0xE188A8u);
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x98);
    word24 = eax;
    eax = memory<u32>(ecx + 0x19CC);
    ecx = arg1;
    word28 = eax;
    word2C = ecx;
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x2C, edx, 0x4E9BB2u);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = esi + 0x154;
    if (zero) goto at4E9BCE;
    eax = edi;
    edx = eax + 1;
at4E9BC1:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4E9BC1;
    eax -= edx;
    goto at4E9BD0;
at4E9BCE:
    eax = 0;
at4E9BD0:
    word24 = 0;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, 0x41DD40u, 0x4E9BDAu);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at4E9BEE;
    ecx = memory<u32>(ebx);
    word24 = ecx;
    word28 = edi;
    word2C = eax;
    enter(c, entry - 0x2C, 0xBF7680u, 0x4E9BEBu);  // _memcpy
at4E9BEE:
    ecx = wordC;
    edi = word20;
    eax = esi;
    esi = word1C;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word18;
    c.esp = entry + 0x14; return;
}

// 4E9C10
// to be polished: plain form, because: plain form asked for
void enter_4E9C10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC67C38u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    word24 = 0x1E4u;
    edi = edx;
    enter(c, entry - 0x24, 0xBF55BEu, 0x4E9C37u);  // operator_new
    word28 = 0x1E4u;
    esi = eax;
    word2C = 0;
    word30 = esi;
    enter(c, entry - 0x30, 0xBF79F0u, 0x4E9C46u);  // _memset
    word10 = esi;
    { const u32 result = u32(esi); zero = result == 0; }
    word4 = 0;
    if (zero) goto at4E9CB5;
    ecx = (entry - 0x28);
    word14 = (entry - 0x28);
    word2C = edi;
    enter(c, entry - 0x2C, 0x41E870u, 0x4E9C68u);  // NativeString_Assign
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x21D8);
    enter(c, entry - 0x28, 0x6AF3D0u, 0x4E9C78u);  // EntityNetworkId_FromNameStub
    part<u16>(word14, 0) = u16(u16(eax));
    ecx = word14;
    word24 = ecx;
    word28 = 0;
    ecx = esi;
    enter(c, entry - 0x28, 0x928630u, 0x4E9C8Bu);  // GameEntity_Construct
    memory<u32>(esi) = 0xCE8860u;  // "@jN"
    memory<u32>(esi + 0x10) = 0xCE8848u;  // "0fN"
    memory<u32>(esi + 0x24) = 0xCE8840u;
    memory<u32>(esi + 0x170) = 0xCE883Cu;
    memory<u32>(esi + 0xC4) = 0x43u;
    goto at4E9CB7;
at4E9CB5:
    esi = 0;
at4E9CB7:
    eax = arg2;
    ecx = memory<u32>(0xE188A8u);
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x98);
    word24 = eax;
    eax = memory<u32>(ecx + 0x19CC);
    ecx = arg1;
    word28 = eax;
    word2C = ecx;
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x2C, edx, 0x4E9CE2u);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = esi + 0x154;
    if (zero) goto at4E9CFE;
    eax = edi;
    edx = eax + 1;
at4E9CF1:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4E9CF1;
    eax -= edx;
    goto at4E9D00;
at4E9CFE:
    eax = 0;
at4E9D00:
    word24 = 0;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, 0x41DD40u, 0x4E9D0Au);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at4E9D1E;
    ecx = memory<u32>(ebx);
    word24 = ecx;
    word28 = edi;
    word2C = eax;
    enter(c, entry - 0x2C, 0xBF7680u, 0x4E9D1Bu);  // _memcpy
at4E9D1E:
    ecx = wordC;
    edi = word20;
    eax = esi;
    esi = word1C;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word18;
    c.esp = entry + 0x14; return;
}

// 4F7230
bool PointerVector_IsEmpty(PointerVector* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2 == 0;
    return true;
}

// 4F7EC0
void function_4F7EC0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, 0xd83f98);
    return;
}

// 4F7F30
bool function_4F7F30(Object_9* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_4F7EC0();
    const s32 result = exe::function_4F7430(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    return true;
}

// 4F7F80
void function_4F7F80(Object_11* self, u32, s32 arg2, u32 arg3, Object_12* object) {
    Object_13 local{};
    local.field_0.address = addressOf(object);
    local.field_0.address = local.field_0->field_0.address;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (u32(0x3fffffff - value2) < arg3) exe::function_4F7EC0();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::function_4F7E20(self, value5, value_8, value_8);
            exe::function_4F7CC0(arg2, value5, value_8);
            exe::function_4F7AF0(arg2, value4 + arg2, &local);
            return;
        }
        const s32 value6 = arg3 * 4;
        exe::function_4F7E20(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::function_4F7D70(self, value_82, s32(arg3) - (value_82 - arg2 >> 2), &local);
        self->field_8 += value6;
        exe::function_4F7AF0(arg2, self->field_8 - value6, &local);
        return;
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(0x3fffffff - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result = exe::function_4F7430(bad_alloc_std);
    const s32 result2 = exe::function_4F7D70(self, exe::function_4F7990(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
    const s32 value_83 = self->field_8;
    part<u8>(local.field_0, 0) = 0;
    exe::function_4F7990(arg2, value_83, result2, self, arg3, local.field_0);
    const s32 value_42 = self->field_4;
    const s32 value10 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    self->field_8 = result + value11 * 4;
    self->field_4 = result;
}

// 4F81D0
Object_9* function_4F81D0(Object_9* self, Object_9* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    exe::function_4F7AC0(value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (object->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
                    const s32 value6 = value_4 + value5 * 4;
                    exe::function_4F7AC0(value_4, value6, value_42);
                    self->field_8 = exe::function_4F7C50(self, value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                auto* bad_alloc_std = value_44 != 0 ? pointer<Bad_alloc_std>(object->field_8 - value_44 >> 2) : nullptr;
                if (exe::function_4F7F30(self, bad_alloc_std)) {
                    self->field_8 = exe::function_4F7C50(self, object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_4F7E80(self);
    }
    return self;
}

// 4F8A20
void MoviePlayer_Play(MoviePlayer* self, float x1, s32 arg2, float x3, s32 arg4) {
    self->allowSkip = 0;
    callVirtual(self->shrinkWideMovie.get(), 13 /* SetVisible */, {0});
    callVirtual(self->normalMovie.get(), 13 /* SetVisible */, {0});
    GuiMovie* shrinkWideMovie{};
    if (u8(arg2) != 0 && g_109CF04->field_D == 0) {
        shrinkWideMovie = self->shrinkWideMovie.get();
    }
    else {
        shrinkWideMovie = self->normalMovie.get();
    }
    self->selectedMovie.address = addressOf(shrinkWideMovie);
    exe::GuiMovie_SetSource(shrinkWideMovie, x1, arg4);
    exe::GuiWidget_SetLocalZ(self->selectedMovie, x3);
    callVirtual(self->selectedMovie.get(), 13 /* SetVisible */, {1});
    callVirtual(self->blackBackdrop.get(), 13 /* SetVisible */, {1});
    exe::GuiWidget_SetLocalZ(self->blackBackdrop, x3 + 1.0f);
    self->visibility = 1;
}

// 4F8BE0
void MoviePlayer_Destruct(MoviePlayer* self) {
    auto* callbackOwner = &self->secondVtable;
    self->vtable = kTable_MoviePlayer;
    callbackOwner->field_0 = kTable_MoviePlayer_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->page);
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

// 4F8C60
void MoviePlayer_Update(MoviePlayer* self, u32) {
    if (self->selectedMovie) {
        if ((g_E198C4 != 0 || self->allowSkip != 0) && (exe::InputAction_WasPressedThisFrame(3) != 0 || exe::InputAction_WasPressedThisFrame(1) != 0)) {
            exe::InputAction_WasPressedThisFrame(1);
            exe::InputAction_WasPressedThisFrame(3);
            exe::GuiMovie_Skip(self->selectedMovie);
        }
        exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 13);
    }
}

x32::Rep rows[] = {
    {0x4E7950, "auto_menu", "MovieCamPos_UnregisterFromWorldLists", GAME_MEMBER(MovieCamPos_UnregisterFromWorldLists)},
    {0x4E7990, "auto_menu", "MovieCamLookat_RegisterInWorldLists", GAME_MEMBER(MovieCamLookat_RegisterInWorldLists)},
    {0x4E9AE0, "auto_menu", "MovieCamPos_CreateNamed", enter_4E9AE0},
    {0x4E9C10, "auto_menu", "MovieCamLookat_CreateNamed", enter_4E9C10},
    {0x4F7230, "auto_menu", "PointerVector_IsEmpty", GAME_MEMBER(PointerVector_IsEmpty)},
    {0x4F7EC0, "auto_menu", "function_4F7EC0", GAME_STDCALL(function_4F7EC0)},
    {0x4F7F30, "auto_menu", "function_4F7F30", GAME_MEMBER(function_4F7F30)},
    {0x4F7F80, "auto_menu", "function_4F7F80", GAME_MEMBER(function_4F7F80)},
    {0x4F81D0, "auto_menu", "function_4F81D0", GAME_MEMBER(function_4F81D0)},
    {0x4F8A20, "auto_menu", "MoviePlayer_Play", GAME_MEMBER(MoviePlayer_Play)},
    {0x4F8BE0, "auto_menu", "MoviePlayer_Destruct", GAME_MEMBER(MoviePlayer_Destruct)},
    {0x4F8C60, "auto_menu", "MoviePlayer_Update", GAME_MEMBER(MoviePlayer_Update)},
};
extern "C" const x32::Fn k3a_004F7EC0 = GAME_STDCALL(function_4F7EC0); extern "C" void k3_004F7EC0(x32::Cpu& c) { k3a_004F7EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F7F30 = GAME_MEMBER(function_4F7F30); extern "C" void k3_004F7F30(x32::Cpu& c) { k3a_004F7F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F81D0 = GAME_MEMBER(function_4F81D0); extern "C" void k3_004F81D0(x32::Cpu& c) { k3a_004F81D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F8A20 = GAME_MEMBER(MoviePlayer_Play); extern "C" void k3_004F8A20(x32::Cpu& c) { k3a_004F8A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F7230 = GAME_MEMBER(PointerVector_IsEmpty); extern "C" void k3_004F7230(x32::Cpu& c) { k3a_004F7230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
