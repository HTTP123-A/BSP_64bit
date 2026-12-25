// xsceneadd1b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneadd1b0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneadd1b0e {
namespace {
// ADD1B0
void TerrainHeightField_Destroy(TerrainHeightField* self) {
    self->table = kTable_TerrainHeightField;
    exe::TerrainLandscape_ReleaseTiles(self);
    exe::TerrainQuadtree_Destroy(&self->field_88);
    self->field_54.destroy();
    auto* object = &self->field_44;
    exe::TMPL_PointerArray_Resize(object, 0);
    exe::free(object->field_0);
    auto* heightScale = self->field_38.heightScale.get();
    if (heightScale) {
        exe::free(heightScale);
        self->field_38.heightScale.address = 0;
    }
    self->field_38.origin = 0;
    self->field_38.cell = 0;
    self->field_20.destroy();
    exe::TerrainWeakLink_Destruct(self);
}

// ADD290
TerrainHeightField* TerrainHeightField_Construct(TerrainHeightField* self, s32 arg1, Object_8* object, char* to) {
    String& string = argumentObject<String>(2);
    exe::TerrainWeakLink_Construct(self, arg1);
    auto* string2 = &self->field_20;
    self->table = kTable_TerrainHeightField;
    string2->length = 0;
    string2->characters.address = 0;
    if (string2 != &string) {
        Object_8* length2 = pointer<Object_8>(string.length);
        exe::NativeString_Resize(string2, length2, 1);
        if (length2) std::memcpy(string2->characters.get(), string.characters.get(), u32(string2->length));
    }
    self->field_28 = 0;
    self->transform_2C.address = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38.origin = 0;
    self->field_38.cell = 0;
    self->field_38.heightScale.address = 0;
    auto* object2 = &self->field_44;
    object2->field_0 = 0;
    object2->field_4 = 0;
    object2->field_8 = 0;
    auto* string3 = &self->field_54;
    string3->length = 0;
    string3->characters.address = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_64.address = 0;
    exe::TerrainQuadtree_Construct(&self->field_88);
    self->field_80 = 0.0f;
    self->field_84 = 0.0f;
    self->field_50 = 0;
    exe::TMPL_PointerArray_Resize(object2, 0);
    self->field_51 = 0;
    exe::NativeString_Resize(string3, 0, 0);
    auto* characters = string3->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string3->length));
    string.destroy();
    return self;
}

// ADDA60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_ADDA60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    u32 &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8);
    u32 &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8);
    u32 &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_TerrainHeightField_LoadTdt;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordAC = ebx;
    wordB0 = ebp;
    wordB4 = esi;
    ebp = ecx;
    wordB8 = edi;
    edi = arg3;
    esi = ebp + 0x54;
    if (esi == edi) goto atADDAB3;
    eax = memory<u32>(edi);
    wordBC = 1;
    wordC0 = eax;
    ecx = esi;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x3B);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atADDAB3;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    wordBC = eax;
    eax = memory<u32>(edi + 4);
    wordC0 = eax;
    wordC4 = ecx;
    enter(c, entry - 0xC4, game::exe::fn::other::memcpy, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x50);  // _memcpy
atADDAB3:
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    edx = memory<u32>(ecx);
    eax = arg1;
    edx = memory<u32>(edx + 4);
    wordBC = 2;
    wordC0 = eax;
    enter(c, entry - 0xC0, edx, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x6A);
    esi = eax;
    if (esi == 0) { x32::glog("terrain: the file of the heights is missing, the island has no ground"); goto atADDE25; }   // memreview: opened without asking whether it is there; eax = 0 is the answer
    ecx = esi;
    enter(c, entry - 0xB8, game::exe::fn::scene::toMemory, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x73);  // Stream_ConvertToMemory
    ebx = memory<u32>(game::exe::var::imports::interlockedDecrement);
    edi = eax;
    eax = esi + 4;
    wordBC = eax;
    enter(c, entry - 0xBC, ebx, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x81);
    if (eax != 0) goto atADDAED;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, entry - 0xB8, eax, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x8D);
atADDAED:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x18);
    ecx = edi;
    enter(c, entry - 0xB8, eax, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x96);
    if (u8(eax) == 0) goto atADDE25;
    ecx = entry - 0x7C;
    enter(c, entry - 0xB8, game::exe::fn::other::BSP_StructuredReader_Construct, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0xA7);  // StructuredReader_Construct
    wordBC = edi;
    ecx = entry - 0x7C;
    word4 = 0;
    enter(c, entry - 0xBC, game::exe::fn::files::BSP_StreamReader_AssignStream, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0xBC);  // StreamReader_AssignStream
    ecx = edi + 4;
    wordBC = ecx;
    enter(c, entry - 0xBC, ebx, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0xC2);
    if (eax != 0) goto atADDB2E;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0xB8, eax, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0xCE);
atADDB2E:
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = entry - 0x7C;
    enter(c, entry - 0xBC, game::exe::fn::other::BSP_StructuredReader_CreateRoot, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0xDC);  // StructuredReader_CreateRoot
    ecx = word9C;
    ecx += 0x10u;
    wordBC = game::exe::var::text::TRNV2;  // "TRNV2"
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0xBC, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0xF5);  // NativeString_EqualsCStringInsensitive
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    x0 = {};
    if (zero) goto atADDC03;
    { const u32 bits = memory<u32>(ebp + 0x18); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(ebp + 0x68));
    wordA4 = x0.u[0];
    fpu[0] = fpu.div(fpu[0], part<float>(wordA4, 0));
    wordA0 = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    memory<double>(entry - 0xC0) = fpu.pop();
    enter(c, entry - 0xC0, game::exe::fn::other::LIBCRT_unmatched_00bf85b0, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x131);  // LIBCRT_unmatched_00bf85b0
    { const u32 bits = wordA0; x0 = {}; x0.u[0] = bits; }
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    wordA4 = x0.u[0];
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA8, 0));
    memory<float>(ebp + 0x80) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x70));
    fpu[0] = fpu.div(fpu[0], part<float>(wordA8, 0));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    memory<double>(entry - 0xC0) = fpu.pop();
    enter(c, entry - 0xC0, game::exe::fn::other::LIBCRT_unmatched_00bf85b0, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x17C);  // LIBCRT_unmatched_00bf85b0
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA4, 0));
    memory<float>(ebp + 0x84) = float(fpu.pop());
    goto atADDC13;
atADDC03:
    memory<u32>(ebp + 0x80) = x0.u[0];
    memory<u32>(ebp + 0x84) = x0.u[0];
atADDC13:
    ecx = entry - 0x9C;
    enter(c, entry - 0xB8, game::exe::fn::scene::fileReadCount, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x1BC);  // StructuredNode_ReadDwordSlot38
    esi = eax;
    ecx = entry - 0x9C;
    word98 = esi;
    enter(c, entry - 0xB8, game::exe::fn::scene::fileReadCount, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x1CB);  // StructuredNode_ReadDwordSlot38
    edx = entry - 0xA8;
    edi = eax;
    if (esi > 1024u || edi > 1024u || esi == 0 || edi == 0) { x32::glog("terrain: %u x %u tiles in the file of the heights, 1 to 1024 are possible: 1 x 1 is used", esi, edi); esi = 1; edi = 1; word98 = 1; }   // memreview
    wordBC = edx;
    wordC0 = edi;
    ebx = ebp + 0x38;
    wordC4 = esi;
    ecx = ebx;
    wordA4 = edi;
    wordA8 = 0;
    enter(c, entry - 0xC4, game::exe::fn::ocean::BSP_TerrainGrid_Resize, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x1EA);  // TerrainGrid_Resize
    ebx = ebx;
atADDC50:
    eax = word9C;
    if (eax == 0) goto atADDD58;
    if (memory<u32>(eax + 0x20) == 0) goto atADDD58;
    eax = entry - 0xA0;
    wordBC = eax;
    ecx = entry - 0x9C;
    enter(c, entry - 0xBC, game::exe::fn::scene::fileOpenPart, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x214);  // StructuredNode_CreateChild
    ecx = wordA0;
    eax = memory<u32>(ecx + 0x14);
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atADDD1B;
    wordBC = game::exe::var::text::NODE;  // "NODE"
    wordC0 = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::stricmp, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x236);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto atADDD1B;
    ecx = entry - 0xA0;
    enter(c, entry - 0xB8, game::exe::fn::scene::fileReadCount, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x24B);  // StructuredNode_ReadDwordSlot38
    ecx = entry - 0xA0;
    esi = eax;
    enter(c, entry - 0xB8, game::exe::fn::scene::fileReadCount, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x256);  // StructuredNode_ReadDwordSlot38
    ecx = memory<u32>(ebp + 0x2C);
    { const u8 result = u8(memory<u8>(ecx + 0x5C) & 2); zero = result == 0; }
    edi = eax;
    if (esi >= memory<u32>(ebx) || edi >= memory<u32>(ebx + 4)) { x32::glog("terrain: a tile %u, %u outside of %u x %u, it is left out", esi, edi, memory<u32>(ebx), memory<u32>(ebx + 4)); edi = wordA4; esi = word98; goto atADDD1B; }   // memreview: its place in the table comes from the file
    if (!zero) goto atADDCC6;
    enter(c, entry - 0xB8, game::exe::fn::node::refreshWorld, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x266);  // Transform_RefreshWorldMatrix
atADDCC6:
    ecx = memory<u32>(ebp + 0x2C);
    if ((memory<u8>(ecx + 0x5C) & 2) != 0) goto atADDCD4;
    enter(c, entry - 0xB8, game::exe::fn::node::refreshWorld, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x274);  // Transform_RefreshWorldMatrix
atADDCD4:
    ecx = memory<u32>(game::exe::var::data::data_F8C218);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    wordBC = edi;
    wordC0 = esi;
    wordC4 = ebp;
    enter(c, entry - 0xC4, eax, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x284);
    ecx = memory<u32>(ebx);
    edx = memory<u32>(ebx + 8);
    ecx *= edi;
    ecx += esi;
    memory<u32>(edx + ecx * 4) = eax;
    ecx = entry - 0xA0;
    wordBC = ecx;
    ecx = eax;
    enter(c, entry - 0xBC, game::exe::fn::models::BSP_TerrainTile_ReadChunks, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x29D);  // TerrainTile_ReadChunks
    edi = wordA4;
    esi = word98;
    ecx = entry - 0xA0;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0xB8, game::exe::fn::scene::fileClosePart, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x2B6);  // StructuredNodeHandle_Release
    goto atADDC50;
atADDD1B:
    edx = wordA0;
    eax = memory<u32>(edx + 0x14);
    if (eax != 0) goto atADDD2B;
    eax = game::exe::var::data::data_F8C21C;
atADDD2B:
    wordBC = eax;
    wordC0 = game::exe::var::text::Skip_chunk_s;  // "Skip chunk %s"
    enter(c, entry - 0xC0, game::exe::fn::planes::complain, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x2D6);
    ecx = entry - 0xA0;
    enter(c, entry - 0xB8, game::exe::fn::scene::fileSkip, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x2E2);  // StructuredNode_SkipAndDetach
    ecx = entry - 0xA0;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0xB8, game::exe::fn::scene::fileClosePart, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x2F3);  // StructuredNodeHandle_Release
    goto atADDC50;
atADDD58:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 8);
    ecx = ebp;
    enter(c, entry - 0xB8, edx, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x302);
    { const u32 left = esi, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    edx = esi;
    if (!carry && !zero) goto atADDD6A;
    edx = edi;
atADDD6A:
    ecx = 0;
    { const u32 left = edx, right = 1, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = edx;
    if (less || zero) goto atADDD7D;
atADDD73:
    eax = u32(s32(eax) >> 1);
    ecx += 1;
    if (s32(eax) > 1) goto atADDD73;
atADDD7D:
    eax = 1;
    eax = eax << (ecx & 31);
    if (s32(eax) >= s32(edx)) goto atADDD8B;
    ecx += 1;
atADDD8B:
    { const u32 bits = memory<u32>(ebp + 0x14); x2 = {}; x2.u[0] = bits; }
    edx = 1;
    edx = edx << (ecx & 31);
    wordBC = ecx;
    eax = entry - 0x88;
    wordC0 = eax;
    word98 = edx;
    fpu.push(part<s32>(word98, 0));
    ecx = entry - 0x94;
    wordC4 = ecx;
    esi = ebp + 0x88;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x18));
    wordC8 = ebp;
    ecx = esi;
    word84 = x2.u[0];
    part<float>(word98, 0) = float(fpu.pop());
    { const u32 bits = word98; x0 = {}; x0.u[0] = bits; }
    x1 = x0;
    word88 = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A240); x1 = {}; x1.u[0] = bits; }
    word80 = x0.u[0];
    x0 = {};
    word94 = x0.u[0];
    word90 = x1.u[0];
    word8C = x0.u[0];
    enter(c, entry - 0xC8, game::exe::fn::ocean::BSP_TerrainQuadtree_SetBounds, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x397);  // TerrainQuadtree_SetBounds
    ecx = esi;
    enter(c, entry - 0xB8, game::exe::fn::ocean::BSP_TerrainQuadtree_BuildRoot, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x39E);  // TerrainQuadtree_BuildRoot
    ecx = entry - 0x9C;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0xB8, game::exe::fn::scene::fileClosePart, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x3AF);  // StructuredNodeHandle_Release
    ecx = entry - 0x7C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB8, game::exe::fn::other::BSP_StructuredReader_Destroy, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt + 0x3C3);  // StructuredReader_Destroy
    setLow(eax, 1);
atADDE25:
    ecx = wordC;
    edi = wordB8;
    esi = wordB4;
    ebp = wordB0;
    ebx = wordAC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x20; return;
}

// ADDA60 typed name kept for callers in this unit
u8 TerrainHeightField_LoadTdt(TerrainHeightField* self, s32 arg1, u32 p2, String* string, u32 p4, u32 p5, u32 p6, u32 p7) { return callVia<u8>(enter_ADDA60, ::game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt, self, {arg1, p2, string, p4, p5, p6, p7}); }   // lane F 17.12: forwards to the plain form at ADDA60 (direct), one path; typed text in tools/_retired/laneF_gen

// ADE500
void TerrainHeightField_LoadForModel(TerrainHeightField* self, s32 arg1, float x2, s32 arg3, u32) {
    self->field_80 = 0.0f;
    self->field_84 = 0.0f;
    auto* result = callVirtual<Transform*>(self, 16);
    if (!(result->flags & 2)) exe::Transform_RefreshWorldMatrix(result);
    auto* result2 = callVirtual<Transform*>(self, 16);
    if (!(result2->flags & 2)) exe::Transform_RefreshWorldMatrix(result2);
    auto* object = &self->field_68;
    object->field_0 = 1e+10f;
    object->field_4 = 1e+10f;
    object->field_8 = 1e+10f;
    object->field_C = -1e+10f;
    object->field_10 = -1e+10f;
    object->field_14 = -1e+10f;
    exe::Node_AccumulateModelBox(self, self->transform_2C, object);
    if (callVirtual<bool>(g_109CEEC.get(), 2, {arg1})) {
        String string2{};
        exe::NativeString_Assign(&string2, kText_white_tga);
        String string{};
        exe::NativeString_Assign(&string, kText_dummy);
        exe::TerrainHeightField_LoadTdt(self, arg1, &string, &string2, x2, arg3, 0, 255.0f);
        string.destroy();
        string2.destroy();
    }
}

// ADE670
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_ADE670(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::TerrainBlockU16_WriteChunk;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word24 = ebx;
    word28 = esi;
    word2C = edi;
    edi = 0;
    eax = game::exe::var::rdata::rdata_D5D6A8;  // "U16"
    esi = ecx;
    word1C = edi;
    word18 = edi;
    edx = eax + 1;
atADE6A0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atADE6A0;
    eax -= edx;
    word30 = 1;
    word34 = eax;
    ecx = entry - 0x1C;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0x47);  // NativeString_Resize
    eax = word18;
    if (eax == edi) goto atADE6D5;
    ecx = word1C;
    ecx += 1;
    word30 = ecx;
    word34 = game::exe::var::rdata::rdata_D5D6A8;  // "U16"
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::other::memcpy, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0x62);  // _memcpy
atADE6D5:
    ebx = arg1;
    edx = entry - 0x1C;
    word30 = edx;
    ecx = ebx;
    word4 = edi;
    enter(c, entry - 0x30, game::exe::fn::models::BSP_StreamWriter_BeginChunk, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0x79);  // StreamWriter_BeginChunk
    ecx = word18;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atADE710;
    eax = word1C;
    word30 = 1;
    eax += 1;
    word34 = eax;
    word38 = ecx;
    enter(c, entry - 0x38, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0x99);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0xA0);  // SizedStoragePool_ReturnBlock
atADE710:
    fpu.push(memory<float>(esi + 0x2C));
    word30 = ebp;
    eax = entry - 0x20;
    word34 = eax;
    word38 = ecx;
    ecx = ebx;
    part<float>(word38, 0) = float(fpu.pop());
    enter(c, entry - 0x38, game::exe::fn::files::BSP_StreamWriter_WriteFloatAndDebit, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0xB4);  // StreamWriter_WriteFloatAndDebit
    fpu.push(memory<float>(esi + 0x30));
    ecx = entry - 0x20;
    word34 = ecx;
    word38 = ecx;
    ecx = ebx;
    part<float>(word38, 0) = float(fpu.pop());
    enter(c, entry - 0x38, game::exe::fn::files::BSP_StreamWriter_WriteFloatAndDebit, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0xC7);  // StreamWriter_WriteFloatAndDebit
    ebp = 0;
    if (s32(memory<u32>(esi + 0x3C)) <= s32(edi)) goto atADE77F;
    eax = memory<u32>(esi + 0x38);
atADE741:
    if (s32(eax) <= 0) goto atADE775;
atADE745:
    edx = memory<u32>(esi + 0x38);
    eax = memory<u32>(esi + 0x40);
    edx *= ebp;
    edx += edi;
    ecx = memory<u16>(eax + edx * 2);
    edx = entry - 0x20;
    word34 = edx;
    word38 = 2;
    eax = entry + 4;
    arg1 = ecx;
    word3C = eax;
    ecx = ebx;
    enter(c, entry - 0x3C, game::exe::fn::files::BSP_StreamWriter_WriteBytesAndDebit, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0xFB);  // StreamWriter_WriteBytesAndDebit
    eax = memory<u32>(esi + 0x38);
    edi += 1;
    if (s32(edi) < s32(eax)) goto atADE745;
atADE775:
    ebp += 1;
    edi = 0;
    if (s32(ebp) < s32(memory<u32>(esi + 0x3C))) goto atADE741;
atADE77F:
    eax = game::exe::var::rdata::rdata_D5D6A8;  // "U16"
    word14 = edi;
    word10 = edi;
    edx = eax + 1;
    ebp = word30;
atADE790:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atADE790;
    eax -= edx;
    word30 = 1;
    word34 = eax;
    ecx = entry - 0x14;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0x137);  // NativeString_Resize
    eax = word10;
    if (eax == edi) goto atADE7C5;
    ecx = word14;
    ecx += 1;
    word30 = ecx;
    word34 = game::exe::var::rdata::rdata_D5D6A8;  // "U16"
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::other::memcpy, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0x152);  // _memcpy
atADE7C5:
    edx = entry - 0x14;
    word30 = edx;
    ecx = ebx;
    word4 = 1;
    enter(c, entry - 0x30, game::exe::fn::models::BSP_StreamWriter_EndChunk, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0x169);  // StreamWriter_EndChunk
    eax = word10;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    edi = word2C;
    esi = word28;
    word4 = 0xFFFFFFFFu;
    ebx = word24;
    if (zero) goto atADE803;
    ecx = word14;
    word24 = 1;
    ecx += 1;
    word28 = ecx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0x18C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::scene::TerrainBlockU16_WriteChunk + 0x193);  // SizedStoragePool_ReturnBlock
atADE803:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}


// ADE820
void TerrainHeightField_AttachModel(TerrainHeightField* self, s32 arg1, Object_21* object, s32 arg3, s32 arg4, s32 arg5) {
    String string{};
    string.length = 0;
    self->field_28 = 1;
    auto* child_64 = self->field_64.get();
    if (child_64 != object) {
        self->field_64.address = addressOf(object);
        hold(object);
        if (child_64 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_64->field_4}) == 0) callVirtual(child_64, 0);
    }
    auto* allocateRawSlot = exe::NativeNode_AllocateRawSlot();
    String string2{};
    Transform* construct{};
    u32 value{};
    if (!allocateRawSlot) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(&string2, kText_Terrain_Visibility_Group);
        string.length = 1;
        construct = exe::Node_Construct(allocateRawSlot, &string2);
        value = 1u;
    }
    self->transform_2C.address = addressOf(construct);
    if (value & 1) string2.destroy();
    callVirtual(self->transform_2C.get(), 14, {arg5});
    const s32 value_C = self->field_C;
    exe::Node_PropagateRootRegistration(self->transform_2C, value_C, value_C);
    exe::Node_SetParent(self->field_64->node_C, self->transform_2C);
    string.construct(pointer<char>(kText_heightmap_tdt));
    auto* characters = string.characters.get();
    String string3{};
    String string4{};
    exe::TerrainHeightField_LoadForModel(self, 4, exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string4, kText_terrain, value, arg1), &string3, &string), arg3, arg4, 0);
    string3.destroy();
    string4.destroy();
    if (characters) {
        void* p = pointer<void>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
}

// ADF7E0
void TerrainBlockU8_Destroy(TerrainBlockU8* self) {
    self->field_0 = kTable_TerrainRenderBlock;
    auto* node_24 = self->node_24.get();
    if (node_24) exe::Node_UnlinkAndRelease(node_24);
    auto* object = &self->field_38;
    for (auto* object2 = &self->field_28; object2 != object; object2 = advance(object2, 4)) {
        auto* child_0 = object2->field_0.get();
        if (child_0) {
            letGo(child_0);
            object2->field_0.address = 0;
        }
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        letGo(child_1C);
        self->field_1C.address = 0;
    }
    auto* child_20 = self->field_20.get();
    if (child_20) {
        letGo(child_20);
        self->field_20.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// ADF8B0
void TerrainTile_SetBlock(float self, float x1) {
    float local2{};
    local2 = x1;
    float local{};
    local = self;
    const float local22 = local2;
    if (bitsOf(pointer<TerrainTile>(bitsOf(self))->field_1C) == bitsOf(local22)) return;
    const float x_1C = pointer<TerrainTile>(bitsOf(self))->field_1C;
    if (bitsOf(x_1C) != bitsOf(local22)) {
        pointer<TerrainTile>(bitsOf(self))->field_1C = local22;
        hold(pointer<void>(bitsOf(local22)));
        if (bitsOf(x_1C) != 0u && call<s32>(imported(kImport_InterlockedDecrement), 0, {s32(bitsOf(x_1C)) + 4}) == 0) {
            callVirtual(pointer<void>(bitsOf(x_1C)), 0);
        }
    }
    callVirtual(pointer<void>(bitsOf(pointer<TerrainTile>(bitsOf(self))->field_1C)), 3, {&local2, &local});
    pointer<TerrainTile>(bitsOf(self))->field_14 = local2;
    pointer<TerrainTile>(bitsOf(self))->field_18 = local;
}

// ADFEB0
void TerrainTile_ReadChunks(TerrainTile* self, StructuredNode* node) {
    struct { StructuredNode part; u8 rest[8]; } structuredNode_{};
    StructuredNode& structuredNode = structuredNode_.part;
    Object_29 local{};
    struct { Aabb part; u8 rest[12]; } aabb_{};
    Aabb& aabb = aabb_.part;
    Object_31 local2{};
    while (exe::StructuredNode_HasRemaining(node)) {
        exe::StructuredNode_CreateChild(node, &structuredNode);
        const s32 value = at<s32>(pointer<u8>(structuredNode.streams), 20);
        if (value != 0 && exe::stricmp(value, kText_F32) == 0) {
            exe::TerrainTile_CreateFloatBlock(self, &structuredNode);
            const float x_18 = self->field_8->field_18;
            const float x_1C = self->field_1C;
            structuredNode.field_14 = x_18;
            structuredNode.field_30 = x_18;
            local2.field_0 = 0.0f;
            local2.field_8 = 0.0f;
            local2.field_C = x_18;
            local2.field_14 = x_18;
            callVirtual(pointer<void>(bitsOf(x_1C)), 3, {&structuredNode.strings, &structuredNode.field_8});
            const float strings = structuredNode.strings;
            const float x_8 = structuredNode.field_8;
            auto* child_8 = self->field_8.get();
            self->field_14 = strings;
            self->field_18 = x_8;
            local2.field_4 = strings;
            local2.field_10 = x_8;
            if (exe::function_ADA490(child_8) == 0) {
                callVirtual(self, 2 /* Sample */);
                auto* transform_24 = self->transform_24.get();
                if (transform_24) {
                    if (!(transform_24->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_24);
                    const s32 value2 = transform_24->flags & 2;
                    structuredNode.field_24 = transform_24->world;
                    if (value2 == 0) exe::Transform_RefreshWorldMatrix(transform_24);
                    const s32 value3 = transform_24->flags & 2;
                    structuredNode.field_28 = transform_24->field_104;
                    if (value3 == 0) exe::Transform_RefreshWorldMatrix(transform_24);
                    structuredNode.field_2C = transform_24->field_118;
                    const float x_24 = structuredNode.field_24;
                    local2.field_0 = 0.0f / x_24;
                    const float x_28 = structuredNode.field_28;
                    local2.field_4 = structuredNode.strings / x_28;
                    const float x_2C = structuredNode.field_2C;
                    local2.field_8 = 0.0f / x_2C;
                    local2.field_C = structuredNode.field_30 / x_24;
                    local2.field_10 = structuredNode.field_8 / x_28;
                    local2.field_14 = structuredNode.field_14 / x_2C;
                    auto* boundingSphere = exe::Aabb_BoundingSphere(&aabb, &local2);
                    local.field_0 = boundingSphere->field_0;
                    local.field_4 = boundingSphere->field_4;
                    local.field_8 = boundingSphere->field_8;
                    local.field_C = boundingSphere->field_C;
                    float x_2C2 = !(structuredNode.field_24 > structuredNode.field_28) ? structuredNode.field_28 : structuredNode.field_24;
                    const float x_182 = self->field_8->field_18;
                    structuredNode.field_C = x_2C2;
                    structuredNode.field_18 = x_182;
                    if (!(structuredNode.field_C > structuredNode.field_2C)) x_2C2 = structuredNode.field_2C;
                    structuredNode.field_10 = x_2C2;
                    local.field_C = structuredNode.field_18 / structuredNode.field_10;
                    exe::GeneratedModel_SetLocalBounds(transform_24, &local);
                    auto* result = callVirtual<Object_34*>(transform_24, 18);
                    local.field_0 = result->field_0;
                    local.field_4 = result->field_4;
                    local.field_8 = result->field_8;
                    local.field_C = result->field_C;
                }
            }
        }
        else {
            const s32 value4 = at<s32>(pointer<u8>(structuredNode.streams), 20);
            if (value4 != 0 && exe::stricmp(value4, kText_U16_) == 0) {
                exe::TerrainTile_ReadU16Block(self, &structuredNode);
            }
            else {
                const s32 value5 = at<s32>(pointer<u8>(structuredNode.streams), 20);
                if (value5 != 0 && exe::stricmp(value5, kText_U8) == 0) {
                    exe::TerrainTile_ReadU16Block(self, &structuredNode);
                    callVirtual(pointer<void>(bitsOf(self->field_1C)), 3, {&structuredNode.field_1C, &structuredNode.field_20});
                    self->field_14 = structuredNode.field_1C;
                    self->field_18 = structuredNode.field_20;
                }
                else {
                    exe::StructuredNode_SkipAndDetach(&structuredNode);
                }
            }
        }
        exe::StructuredNodeHandle_Release(&structuredNode);
    }
}

// AE0250
void TerrainHeightField_WriteNodeChunk(TerrainHeightField* self, StreamWriter* streamWriter) {
    Object_35 local{};
    local.field_4.construct(pointer<char>(kText_NODE));
    exe::StreamWriter_BeginChunk(streamWriter, &local.field_4);
    local.field_4.destroy();
    exe::StreamWriter_WriteDwordAndDebit(streamWriter, self->field_C, &local);
    exe::StreamWriter_WriteDwordAndDebit(streamWriter, self->field_10, &local);
    callVirtual(self->field_1C.get(), 5, {streamWriter});
    local.field_C.construct(pointer<char>(kText_NODE));
    exe::StreamWriter_EndChunk(streamWriter, &local.field_C);
    local.field_C.destroy();
}

// AE0A50
void FoliageEntryNode_DrawBox(FoliageEntryNode* self, s32 arg1, float x2) {
    const float x_0 = self->field_0;
    const float x_C = self->field_C;
    Object_37 local{};
    local.field_18 = x_0 - x_C;
    const float x_18 = local.field_18;
    const float x_8 = self->field_8;
    local.field_0 = x_18;
    const float x_14 = self->field_14;
    local.field_C = x_18;
    local.field_1C = x_8 - x_14;
    const float x_1C = local.field_1C;
    local.field_8 = x_1C;
    local.field_14 = x_1C;
    local.field_20 = x_0 + x_C;
    local.field_24 = x_8 + x_14;
    const float x_4 = self->field_4;
    const float x_10 = self->field_10;
    const float x = x_4 + x_10 + x2;
    local.field_4 = x;
    const float x3 = x2 + x_4 - x_10;
    local.field_10 = x3;
    callVirtual(g_F8D394.get(), 45, {&local.field_C, &local, arg1, arg1});
    const float x_182 = local.field_18;
    local.field_10 = x;
    const float x_24 = local.field_24;
    local.field_4 = x3;
    local.field_C = x_182;
    local.field_14 = x_24;
    local.field_0 = x_182;
    local.field_8 = x_24;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_20 = local.field_20;
    local.field_C = x_20;
    local.field_10 = x;
    const float x_1C2 = local.field_1C;
    local.field_0 = x_20;
    local.field_14 = x_1C2;
    local.field_4 = x3;
    local.field_8 = x_1C2;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_202 = local.field_20;
    local.field_C = x_202;
    local.field_10 = x;
    const float x_242 = local.field_24;
    local.field_0 = x_202;
    local.field_14 = x_242;
    local.field_4 = x3;
    local.field_8 = x_242;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    local.field_C = local.field_20;
    const float x_1C3 = local.field_1C;
    local.field_10 = x;
    local.field_14 = x_1C3;
    local.field_0 = local.field_18;
    local.field_4 = x;
    local.field_8 = x_1C3;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_203 = local.field_20;
    local.field_C = x_203;
    local.field_0 = x_203;
    local.field_10 = x;
    local.field_14 = local.field_24;
    local.field_4 = x;
    local.field_8 = local.field_1C;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    local.field_C = local.field_18;
    const float x_243 = local.field_24;
    local.field_10 = x;
    local.field_14 = x_243;
    local.field_0 = local.field_20;
    local.field_4 = x;
    local.field_8 = x_243;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_183 = local.field_18;
    local.field_C = x_183;
    local.field_0 = x_183;
    local.field_10 = x;
    local.field_14 = local.field_1C;
    local.field_4 = x;
    local.field_8 = local.field_24;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    local.field_C = local.field_20;
    const float x_1C4 = local.field_1C;
    local.field_10 = x3;
    local.field_14 = x_1C4;
    local.field_0 = local.field_18;
    local.field_4 = x3;
    local.field_8 = x_1C4;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_204 = local.field_20;
    local.field_C = x_204;
    local.field_0 = x_204;
    local.field_10 = x3;
    local.field_14 = local.field_24;
    local.field_4 = x3;
    local.field_8 = local.field_1C;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    local.field_C = local.field_18;
    const float x_244 = local.field_24;
    local.field_10 = x3;
    local.field_14 = x_244;
    local.field_0 = local.field_20;
    local.field_4 = x3;
    local.field_8 = x_244;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_184 = local.field_18;
    local.field_C = x_184;
    local.field_0 = x_184;
    local.field_10 = x3;
    local.field_14 = local.field_1C;
    local.field_4 = x3;
    local.field_8 = local.field_24;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
}

// AE1680
BushGroupModel* BushGroupModel_ScalarDeletingDtor(BushGroupModel* self, u32 arg1) {
    self->field_0 = kTable_BushGroupModel;
    exe::Model_Destroy(self);
    if (arg1 & 1) exe::BushGroupModelPool_Free(game::exe::var::bushGroupModelPool::pool, self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_ADF8B0(Cpu& c) { enterPrivate(c, 1, [&] { return TerrainTile_SetBlock(incoming<float>(c.ecx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::TerrainHeightField_Destroy), "auto_scene", "TerrainHeightField_Destroy", GAME_MEMBER(TerrainHeightField_Destroy)},
    {EXE_ROW(fn::ocean::BSP_TerrainHeightField_Construct), "auto_scene", "TerrainHeightField_Construct", GAME_MEMBER(TerrainHeightField_Construct)},
    {EXE_ROW(fn::ocean::BSP_TerrainHeightField_LoadTdt), "auto_scene", "TerrainHeightField_LoadTdt", enter_ADDA60},
    {EXE_ROW(fn::models::BSP_TerrainHeightField_LoadForModel), "auto_scene", "TerrainHeightField_LoadForModel", GAME_MEMBER(TerrainHeightField_LoadForModel)},
    {EXE_ROW(fn::scene::TerrainBlockU16_WriteChunk), "auto_scene", "TerrainBlockU16_WriteChunk", enter_ADE670},
    {EXE_ROW(fn::models::BSP_TerrainHeightField_AttachModel), "auto_scene", "TerrainHeightField_AttachModel", GAME_MEMBER(TerrainHeightField_AttachModel)},
    {EXE_ROW(fn::scene::TerrainBlockU8_Destroy), "auto_scene", "TerrainBlockU8_Destroy", GAME_MEMBER(TerrainBlockU8_Destroy)},
    {s32(game::exe::fn::ocean::BSP_TerrainTile_SetBlock), "auto_scene", "TerrainTile_SetBlock", enter_ADF8B0},
    {EXE_ROW(fn::models::BSP_TerrainTile_ReadChunks), "auto_scene", "TerrainTile_ReadChunks", GAME_MEMBER(TerrainTile_ReadChunks)},
    {EXE_ROW(fn::scene::TerrainHeightField_WriteNodeChunk), "auto_scene", "TerrainHeightField_WriteNodeChunk", GAME_MEMBER(TerrainHeightField_WriteNodeChunk)},
    {EXE_ROW(fn::scene::showBushCell), "auto_scene", "FoliageEntryNode_DrawBox", GAME_MEMBER(FoliageEntryNode_DrawBox)},
    {EXE_ROW(fn::scene::BushGroupModel_ScalarDeletingDtor), "auto_scene", "BushGroupModel_ScalarDeletingDtor", GAME_MEMBER(BushGroupModel_ScalarDeletingDtor)},
};
extern "C" const x32::Fn k3a_00ADDA60 = enter_ADDA60; extern "C" void k3_00ADDA60(x32::Cpu& c) { k3a_00ADDA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADE820 = GAME_MEMBER(TerrainHeightField_AttachModel); extern "C" void k3_00ADE820(x32::Cpu& c) { k3a_00ADE820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADFEB0 = GAME_MEMBER(TerrainTile_ReadChunks); extern "C" void k3_00ADFEB0(x32::Cpu& c) { k3a_00ADFEB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADD290 = GAME_MEMBER(TerrainHeightField_Construct); extern "C" void k3_00ADD290(x32::Cpu& c) { k3a_00ADD290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE0A50 = GAME_MEMBER(FoliageEntryNode_DrawBox); extern "C" void k3_00AE0A50(x32::Cpu& c) { k3a_00AE0A50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00ADF8B0 = &::game::xsceneadd1b0e::enter_ADF8B0; extern "C" void k3_00ADF8B0(x32::Cpu& c) { k3a_00ADF8B0(c); }   // K3 direct target (batch 6: adapter of this module)
