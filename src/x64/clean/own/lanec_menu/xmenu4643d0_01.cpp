// xmenu4643d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu4643d0_calls.h"

namespace game::xmenu4643d0 {
namespace {
// 4643D0
void MovieAction_FOV_Run(u32) {

}

// 4643E0
void MovieAction_FOVNow_Run(u32) {

}

// 464510
SessionMessageRoot* function_464510(SessionMessageRoot* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4645F0
SessionMessageRoot* function_4645F0(SessionMessageRoot* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 464FE0
MovieAction* CG_scalar_deleting_dtor(MovieAction* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 465290
void MovieAction_SetGunFireEnabled_Run(MovieAction* self, Object_4* object) {
    if (object && callVirtual<bool>(object, 23, {5})) {
        auto* string = &self->enumText;
        if (!exe::NativeString_EqualsCStringInsensitive(string, kText_All)) {
            if (!exe::NativeString_EqualsCStringInsensitive(string, kText_AA_Flak)) {
                if (!exe::NativeString_EqualsCStringInsensitive(string, kText_Artillery)) {
                    if (!exe::NativeString_EqualsCStringInsensitive(string, kText_Torpedo)) {
                        if (exe::NativeString_EqualsCStringInsensitive(string, kText_DC)) object->field_634 &= 0xFFFFFFF7u;
                    }
                    else {
                        object->field_634 &= 0xFFFFFFFBu;
                    }
                }
                else {
                    object->field_634 &= 0xFFFFFFFDu;
                }
            }
            else {
                object->field_634 &= 0xFFFFFFFEu;
            }
        }
        else {
            part<u8>(object->field_634, 0) = 0;
        }
    }
}

// 465570
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
void MovieAction_ForceAAFlak_Run(MovieAction* self, Object_5* object) {
    auto* child_48 = object->field_48.get();
    while (child_48) {
        if (callVirtual<bool>(child_48, 23, {30}) && callVirtual<bool>(child_48, 23, {32})) {
            const s32 value_80 = child_48->field_3F4->field_80;
            if (value_80 == 5 || value_80 == 1) {
                const float num = self->num;
                if (float(child_48->field_38C) == num || num == 0.0f) callVirtual(child_48, 118, {0, 0, 0});
            }
        }
        child_48 = child_48->field_44.get();
    }
}

// 4656C0
void function_4656C0() {

}

// 468AF0
void STL_CheckedDwordVector_Clear(Object_8* self) {
    const s32 value_8 = self->field_8;
    const s32 value_4 = self->field_4;
    u32 local[2]{};
    exe::STL_CheckedDwordVector_EraseRange(self, local, self, value_4, self, value_8);
}

// 46FDD0
Vector3* Vector3_ProjectOntoAxis(Vector3* self, Vec3* axis, Vector3f* length2) {
    const float length3 = exe::Vector3f_Length(length2);
    const float x = !(length3 > 0.0f) ? 0.0f : 1.0f / length3;
    const float x2 = length2->field_4 * x;
    const float x3 = length2->field_0 * x;
    const float x4 = x * length2->field_8;
    const float x5 = axis->z * x4 + axis->x * x3 + axis->y * x2;
    self->field_0 = x3 * x5;
    self->field_4 = x2 * x5;
    self->field_8 = x5 * x4;
    return self;
}

// 470890
bool function_470890() {
    return true;
}

// 470BD0
s32 function_470BD0() {
    return 0;
}

// 471490
// to polish: 3 places without a name
Object_11* STL_Tree_ConstructNode_471490(Object_11* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 471550
s32 STL_Tree_BuyNode_471550(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_Tree_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 4724D0
BulletVisualEntity* BulletVisualEntity_Construct(BulletVisualEntity* self) {
    exe::ClassEntity37_ConstructBase(self);
    self->field_0 = kTable_BulletVisualEntity;
    self->field_10 = kText_P_G;
    self->field_24 = kTable_BulletVisualEntity_;
    self->field_C4 = 57;
    return self;
}

// 472850
ClassEntity37* function_472850(BulletVisualEntity* self, s32 extra, u32 arg1) {
    auto* classEntity37 = as<ClassEntity37>(advance(self, -16));
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free_BF6989(classEntity37);
    return classEntity37;
}

// 472860
ClassEntity37* function_472860(BulletVisualEntity* self, s32 extra, u32 arg1) {
    auto* classEntity37 = as<ClassEntity37>(advance(self, -36));
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free_BF6989(classEntity37);
    return classEntity37;
}

// 473E20
bool function_473E20() {
    return true;
}

// 473E30
void function_473E30(ClassEntity37* self) {
    exe::ClassEntity37_SEntityInitBase(self);
}

// 4740C0
ClassEntity37* function_4740C0(BuoyEntity* self, s32 extra, u32 arg1) {
    auto* classEntity37 = as<ClassEntity37>(advance(self, -16));
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free_BF6989(classEntity37);
    return classEntity37;
}

// 4740D0
ClassEntity37* function_4740D0(BuoyEntity* self, s32 extra, u32 arg1) {
    auto* classEntity37 = as<ClassEntity37>(advance(self, -36));
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free_BF6989(classEntity37);
    return classEntity37;
}

// 4748D0
// to polish: 2 places without a name
Object_15* STL_Tree_ConstructNode_4748D0(Object_15* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 474990
s32 STL_Tree_BuyNode_474990(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_Tree_ConstructNode_4748D0(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 475970
bool function_475970() {
    return true;
}

// 476EE0
void CloudParticleArray_Clear(CloudParticleArray* self) {
    if (self->capacity < 0) exe::CloudParticleArray_Reserve(self, 0);
    while (self->size > 0) --self->size;
    self->size = 0;
}

// ---- functions whose arguments come in registers
void enter_472850(Cpu& c) { enterPrivate(c, 1, [&] { return function_472850(incoming<BulletVisualEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_472860(Cpu& c) { enterPrivate(c, 1, [&] { return function_472860(incoming<BulletVisualEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_4740C0(Cpu& c) { enterPrivate(c, 1, [&] { return function_4740C0(incoming<BuoyEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_4740D0(Cpu& c) { enterPrivate(c, 1, [&] { return function_4740D0(incoming<BuoyEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {0x4643D0, "lanec_menu", "MovieAction_FOV_Run", GAME_STDCALL(MovieAction_FOV_Run)},
    {0x4643E0, "lanec_menu", "MovieAction_FOVNow_Run", GAME_STDCALL(MovieAction_FOVNow_Run)},
    {0x464510, "lanec_menu", "function_464510", GAME_MEMBER(function_464510)},
    {0x4645F0, "lanec_menu", "function_4645F0", GAME_MEMBER(function_4645F0)},
    {0x464FE0, "lanec_menu", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {0x465290, "lanec_menu", "MovieAction_SetGunFireEnabled_Run", GAME_MEMBER(MovieAction_SetGunFireEnabled_Run)},
    {0x465570, "lanec_menu", "MovieAction_ForceAAFlak_Run", GAME_MEMBER(MovieAction_ForceAAFlak_Run)},
    {0x4656C0, "lanec_menu", "function_4656C0", GAME_STDCALL(function_4656C0)},
    {0x468AF0, "lanec_menu", "STL_CheckedDwordVector_Clear", GAME_MEMBER(STL_CheckedDwordVector_Clear)},
    {0x46FDD0, "lanec_menu", "Vector3_ProjectOntoAxis", GAME_REGISTERS(Vector3_ProjectOntoAxis)},
    {0x470890, "lanec_menu", "function_470890", GAME_STDCALL(function_470890)},
    {0x470BD0, "lanec_menu", "function_470BD0", GAME_STDCALL(function_470BD0)},
    {0x471490, "lanec_menu", "STL_Tree_ConstructNode_471490", GAME_MEMBER(STL_Tree_ConstructNode_471490)},
    {0x471550, "lanec_menu", "STL_Tree_BuyNode_471550", GAME_STDCALL(STL_Tree_BuyNode_471550)},
    {0x4724D0, "lanec_menu", "BulletVisualEntity_Construct", GAME_MEMBER(BulletVisualEntity_Construct)},
    {0x472850, "lanec_menu", "function_472850", enter_472850},
    {0x472860, "lanec_menu", "function_472860", enter_472860},
    {0x473E20, "lanec_menu", "function_473E20", GAME_STDCALL(function_473E20)},
    {0x473E30, "lanec_menu", "function_473E30", GAME_MEMBER(function_473E30)},
    {0x4740C0, "lanec_menu", "function_4740C0", enter_4740C0},
    {0x4740D0, "lanec_menu", "function_4740D0", enter_4740D0},
    {0x4748D0, "lanec_menu", "STL_Tree_ConstructNode_4748D0", GAME_MEMBER(STL_Tree_ConstructNode_4748D0)},
    {0x474990, "lanec_menu", "STL_Tree_BuyNode_474990", GAME_STDCALL(STL_Tree_BuyNode_474990)},
    {0x475970, "lanec_menu", "function_475970", GAME_STDCALL(function_475970)},
    {0x476EE0, "lanec_menu", "CloudParticleArray_Clear", GAME_MEMBER(CloudParticleArray_Clear)},
};
const bool installed = install(rows);
}  // namespace
}
