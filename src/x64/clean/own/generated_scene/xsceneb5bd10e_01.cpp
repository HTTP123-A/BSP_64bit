// xsceneb5bd10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb5bd10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsceneb5bd10e {
namespace {
// B5BD10
// to polish: 3 places without a name
void NativeSystemConstants_ReserveRecords_Provisional(Object_1* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 32);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 32;
        void* p = as<void>(&new_->items_0[value]);
        if (p) exe::NativeShaderConstantRecord_CopyConstruct_Provisional(p, &self->field_0->items_0[value]);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(child_0, j * 32 + 24));
        auto* string = as<String>(advance(child_0, j * 32 + 20));
        if (sizedStoragePool) {
            const s32 value3 = string->length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3, 1);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B5BE10
void NativeSystemConstants_ResizeRecords_Provisional(Object_1* self, s32 arg1) {
    if (arg1 > self->field_8) exe::NativeSystemConstants_ReserveRecords_Provisional(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        void* p = as<void>(self->field_0.get() + i);
        if (p) exe::NativeShaderConstantRecord_DefaultConstruct_Provisional(p);
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        auto* string = as<String>(advance(self->field_0.get(), self->field_4 * 32 + 20));
        string->destroy();
    }
    self->field_4 = arg1;
}

// B5BED0
void NativeSystemConstants_AppendRecord_Provisional(Object_1* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::NativeSystemConstants_ReserveRecords_Provisional(self, value);
    }
    void* p = as<void>(self->field_0.get() + self->field_4);
    if (p) exe::NativeShaderConstantRecord_CopyConstruct_Provisional(p, arg1);
    ++self->field_4;
}

// B61D50
Vtable_D62B64* bsp_resource_support_construct(Vtable_D62B64* self) {
    self->actualManagerPublication01090aa0 = kTable_vtable_D62B64;
    return self;
}

// B630F0
Vec3* Matrix_ExtractNodeAnimatorAngles(Matrix* self, Vec3* to) {
    const float length2 = exe::Vector3f_Length(self);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    auto* vector3f = &self->up;
    const float x2 = self->row * x;
    const float x3 = self->field_4 * x;
    const float length3 = exe::Vector3f_Length(vector3f);
    const float x4 = !(length3 > 0.0f) ? 0.0f : 1.0f / length3;
    auto* vector3f2 = &self->forward;
    const float x5 = vector3f->field_0 * x4;
    const float x6 = x4 * vector3f->field_4;
    const float length4 = exe::Vector3f_Length(vector3f2);
    const float x7 = !(length4 > 0.0f) ? 0.0f : 1.0f / length4;
    const float x8 = vector3f2->field_0 * x7;
    const float x9 = x7 * vector3f2->field_8;
    const float x10 = -0.0f - float(std::sin(double(x3)));
    to->y = x10;
    const float x11 = float(std::cos(double(x10)));
    const float x12 = !(x11 > 0.0f) ? -0.0f - x11 : x11;
    if (!(x12 > 0.0001f)) {
        to->z = 0.0f;
        to->x = float(std::atan2(double(x5), double(x2)));
        return to;
    }
    to->z = float(std::atan2(double(x3 / x11), double(x6 / x11)));
    to->x = float(std::atan2(double(x8 / x11), double(x9 / x11)));
    return to;
}

// B64DB0
SkinBinding* SkinBinding_BuildInversePoseMatrix(SkinBinding* self, Vec3* to, Vec3* to2, u32) {
    const float x = float(std::sin(double(to2->x)));
    const float x2 = float(std::cos(double(to2->x)));
    struct { Matrix part; u8 rest[64]; } matrix_{};
    Matrix& matrix = matrix_.part;
    matrix.field_88 = -0.0f - x;
    matrix.field_A0 = x;
    const float y = to2->y;
    matrix.field_80 = x2;
    matrix.field_84 = 0.0f;
    matrix.field_8C = 0.0f;
    matrix.field_90 = 0.0f;
    matrix.field_94 = 1.0f;
    matrix.field_98 = 0.0f;
    matrix.field_9C = 0.0f;
    matrix.field_A4 = 0.0f;
    matrix.field_A8 = x2;
    matrix.field_AC = 0.0f;
    matrix.field_B0 = 0.0f;
    matrix.field_B4 = 0.0f;
    matrix.field_B8 = 0.0f;
    matrix.field_BC = 1.0f;
    const float x3 = float(std::sin(double(y)));
    const float x4 = float(std::cos(double(to2->y)));
    matrix.field_58 = x3;
    const float z = to2->z;
    matrix.field_40 = 1.0f;
    matrix.field_44 = 0.0f;
    matrix.field_48 = 0.0f;
    matrix.field_4C = 0.0f;
    matrix.field_50 = 0.0f;
    matrix.field_54 = x4;
    matrix.field_5C = 0.0f;
    matrix.field_60 = 0.0f;
    matrix.field_64 = -0.0f - x3;
    matrix.field_68 = x4;
    matrix.field_6C = 0.0f;
    matrix.field_70 = 0.0f;
    matrix.field_74 = 0.0f;
    matrix.field_78 = 0.0f;
    matrix.field_7C = 1.0f;
    const float x5 = float(std::sin(double(z)));
    const float x6 = float(std::cos(double(to2->z)));
    matrix.row = x6;
    matrix.field_4 = x5;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up.field_0 = -0.0f - x5;
    matrix.up.field_4 = x6;
    matrix.up.field_8 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward.field_0 = 0.0f;
    matrix.forward.field_4 = 0.0f;
    matrix.forward.field_8 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&matrix, advance(&matrix, 192), &matrix.field_40), &matrix, &matrix.field_80);
    matrix.place = to->x;
    matrix.field_34 = to->y;
    matrix.field_38 = to->z;
    exe::Matrix4f_InvertGeneral(self, &matrix);
    return self;
}

// B72B30
s32 NativeTaggedB78_ReadDword50(Object_9* self) {
    return self->field_50;
}

// B74B60
ModelBase* ModelBase_ScalarDelete(ModelBase* self, u32 arg1) {
    exe::Node_Destroy(self);
    if (arg1 & 1) exe::NativeNodePool_ReturnRawSlot(game::exe::var::scene::nodePool2, self);
    return self;
}

// B75520
void AnimTrack_HermiteBasis(AnimTrack* self, float* to, float* to2, float x1, float* to3) {
    const float x = x1 * x1;
    const float x2 = x * x1;
    const float x3 = 3.0f * x - x2 - x2;
    *to2 = x3;
    self->before = 1.0f - x3;
    const float x4 = x2 - x;
    *to = x4;
    *to3 = x1 + x4 - x;
}

// B75580
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_B75580(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    word4 = ecx;
    fpu.push(part<float>(arg5, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]);
    std::swap(fpu[0], fpu[2]);
    part<float>(arg5, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    fpu[3] = fpu.sub(fpu[0], fpu[3]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg5, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg5, 0) = float(fpu.pop());
    fpu.push(part<float>(arg4, 0));
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    fpu.push(part<float>(arg5, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg5, 0) = float(fpu.pop());
    fpu.push(part<float>(arg5, 0));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[6]);
    part<float>(arg5, 0) = float(fpu.pop());
    fpu.push(part<float>(arg5, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg5, 0) = float(fpu.pop());
    fpu.push(part<float>(arg5, 0));
    ecx = word4;
    c.esp = entry + 0x18; return;
}


// B75610
// to be polished: plain form, because: its answer is in xmm0
void enter_B75610(Cpu& c) {
    using namespace plain;
    u32 &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    fpu.push(memory<float>(esi));
    fpu[0] = fpu.add(fpu[0], memory<float>(edx));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(arg4, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    enter(c, entry - 0x1C, game::exe::fn::models::BSP_AnimTrack_BezierValue, game::exe::fn::models::BSP_AnimTrack_BezierSolve + 0x40);  // AnimTrack_BezierValue
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(arg5, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = std::fabs(fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A268));
    fpu.push(part<float>(word4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atB7570E;
atB75686:
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atB75697;
    memory<u32>(edx) = x0.u[0];
    goto atB7569B;
atB75697:
    memory<u32>(esi) = x0.u[0];
atB7569B:
    fpu.push(memory<float>(esi));
    fpu[0] = fpu.add(fpu[0], memory<float>(edx));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(arg4, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    enter(c, entry - 0x1C, game::exe::fn::models::BSP_AnimTrack_BezierValue, game::exe::fn::models::BSP_AnimTrack_BezierSolve + 0xC8);  // AnimTrack_BezierValue
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(arg5, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = std::fabs(fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A268));
    fpu.push(part<float>(word4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atB75686;
atB7570E:
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
     fpu.drop();
     fpu.drop();
    c.esp = entry + 0x18; return;
}

// ---- functions whose arguments come in registers
void enter_B75520(Cpu& c) { enterPrivate(c, 2, [&] { return AnimTrack_HermiteBasis(incoming<AnimTrack*>(c.ecx), incoming<float*>(c.edx), incoming<float*>(c.eax), incomingArgument<float>(c, 0), incomingArgument<float*>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NativeSystemConstants_ReserveRecords_Provisi), "auto_scene", "NativeSystemConstants_ReserveRecords_Provisional", GAME_MEMBER(NativeSystemConstants_ReserveRecords_Provisional)},
    {EXE_ROW(fn::nativeSystemConstants::resizeRecordsProvisional), "auto_scene", "NativeSystemConstants_ResizeRecords_Provisional", GAME_MEMBER(NativeSystemConstants_ResizeRecords_Provisional)},
    {EXE_ROW(fn::scene::NativeSystemConstants_AppendRecord_Provisional), "auto_scene", "NativeSystemConstants_AppendRecord_Provisional", GAME_MEMBER(NativeSystemConstants_AppendRecord_Provisional)},
    {EXE_ROW(fn::bsp::resourceSupportConstruct), "auto_scene", "bsp_resource_support_construct", GAME_MEMBER(bsp_resource_support_construct)},
    {EXE_ROW(fn::models::BSP_Matrix_ExtractNodeAnimatorAngles), "auto_scene", "Matrix_ExtractNodeAnimatorAngles", GAME_MEMBER(Matrix_ExtractNodeAnimatorAngles)},
    {EXE_ROW(fn::scene::backFromPose), "auto_scene", "SkinBinding_BuildInversePoseMatrix", GAME_REGISTERS(SkinBinding_BuildInversePoseMatrix)},
    {EXE_ROW(fn::scene::NativeTaggedB78_ReadDword50), "auto_scene", "NativeTaggedB78_ReadDword50", GAME_MEMBER(NativeTaggedB78_ReadDword50)},
    {EXE_ROW(fn::scene::ModelBase_ScalarDelete), "auto_scene", "ModelBase_ScalarDelete", GAME_MEMBER(ModelBase_ScalarDelete)},
    {s32(game::exe::fn::models::BSP_AnimTrack_HermiteBasis), "auto_scene", "AnimTrack_HermiteBasis", enter_B75520},
    {EXE_ROW(fn::models::BSP_AnimTrack_BezierValue), "auto_scene", "AnimTrack_BezierValue", enter_B75580},
    {s32(game::exe::fn::models::BSP_AnimTrack_BezierSolve), "auto_scene", "AnimTrack_BezierSolve", enter_B75610},
};
extern "C" const x32::Fn k3a_00B5BD10 = GAME_MEMBER(NativeSystemConstants_ReserveRecords_Provisional); extern "C" void k3_00B5BD10(x32::Cpu& c) { k3a_00B5BD10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5BE10 = GAME_MEMBER(NativeSystemConstants_ResizeRecords_Provisional); extern "C" void k3_00B5BE10(x32::Cpu& c) { k3a_00B5BE10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B630F0 = GAME_MEMBER(Matrix_ExtractNodeAnimatorAngles); extern "C" void k3_00B630F0(x32::Cpu& c) { k3a_00B630F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B75580 = enter_B75580; extern "C" void k3_00B75580(x32::Cpu& c) { k3a_00B75580(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B75610 = &::game::xsceneb5bd10e::enter_B75610; extern "C" void k3_00B75610(x32::Cpu& c) { k3a_00B75610(c); }   // K3 direct target (batch 6: adapter of this module)
