// by hand: fix_scene, 15.12.2026; the judge: weak
#include "had7b90_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::had7b90 {
namespace {
bool hasName(const LandscapeModel* model, const String& name) {
    const String& own = model->name;
    return own.length == name.length && (own.length == 0 || exe::stricmp(own.characters, name.characters) == 0);
}
template <class T> void eraseAt(PointerVector<T>& list, u32 i) {
    Ref<T>* place = list.first.get() + i;
    const s32 behind = s32(list.last.get() - (place + 1));
    if (behind > 0) exe::memmove_s(place, behind * 4, place + 1, behind * 4);
    list.last.address -= 4;
}

// AD7B90
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_AD7B90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    ebx = 0;
    { const u32 left = arg1, right = ebx, result = u32(left - right); zero = result == 0; }
    word10 = edi;
    esi = ecx;
    if (zero) goto atAD7EBA;
    ebp = arg1;
    edi = 0;
    goto atAD7BB0;
atAD7BB0:
    ecx = memory<u32>(esi + 0x58);
    if (ecx == ebx) goto atAD7CFC;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto atAD7CFC;
    if (ecx == ebx) goto atAD7BDB;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atAD7BE0;
atAD7BDB:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x50);  // LIBCRT_unmatched_00bf6713
atAD7BE0:
    eax = memory<u32>(esi + 0x58);
    ecx = memory<u32>(eax + edi * 4);
    eax = memory<u32>(ecx);
    ecx = memory<u32>(ebp + 0x20);
    edx = memory<u32>(eax + 0x20);
    eax += 0x20u;
    if (edx != ecx) goto atAD7CF4;
    if (edx != ebx) goto atAD7C05;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    eax = ecx;
    goto atAD7C20;
atAD7C05:
    if (ecx != ebx) goto atAD7C10;
    eax = 1;
    goto atAD7C20;
atAD7C10:
    edx = memory<u32>(ebp + 0x24);
    eax = memory<u32>(eax + 4);
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::stricmp, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x8D);  // __stricmp
atAD7C20:
    setLow(eax, (eax == ebx) ? 1 : 0);
    if (u8(eax) == 0) goto atAD7CF4;
    ecx = memory<u32>(esi + 0x58);
    if (ecx == ebx) goto atAD7C40;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atAD7C45;
atAD7C40:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0xB5);  // LIBCRT_unmatched_00bf6713
atAD7C45:
    ecx = memory<u32>(esi + 0x58);
    edx = memory<u32>(ecx + edi * 4);
    if (memory<u32>(edx + 0x14) <= ebx) goto atAD7CF4;
    if (ecx == ebx) goto atAD7C64;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atAD7C69;
atAD7C64:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0xD9);  // LIBCRT_unmatched_00bf6713
atAD7C69:
    ecx = memory<u32>(esi + 0x58);
    ecx = memory<u32>(ecx + edi * 4);
    eax = esi + 0x30;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::scene::fn_AE1E00, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0xE8);
    ecx = memory<u32>(esi + 0x58);
    if (ecx == ebx) goto atAD7C8B;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atAD7C90;
atAD7C8B:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x100);  // LIBCRT_unmatched_00bf6713
atAD7C90:
    edx = memory<u32>(esi + 0x58);
    ebp = memory<u32>(edx + edi * 4);
    if (ebp == ebx) goto atAD7CAA;
    ecx = ebp;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_BushGroup_Destruct, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x111);  // BushGroup_Destruct
    word14 = ebp;
    enter(c, entry - 0x14, game::exe::fn::ship::deleteSlot, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x117);  // _free
atAD7CAA:
    ebp = memory<u32>(esi + 0x58);
    if (ebp <= memory<u32>(esi + 0x5C)) goto atAD7CB7;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x127);  // LIBCRT_unmatched_00bf6713
atAD7CB7:
    ebp = ebp + edi * 4;
    if (ebp > memory<u32>(esi + 0x5C)) goto atAD7CC5;
    if (ebp >= memory<u32>(esi + 0x58)) goto atAD7CCA;
atAD7CC5:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x13A);  // LIBCRT_unmatched_00bf6713
atAD7CCA:
    eax = memory<u32>(esi + 0x5C);
    ecx = ebp + 4;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (s32(eax) <= s32(ebx)) goto atAD7CE9;
    eax += eax;
    eax += eax;
    word14 = eax;
    word18 = ecx;
    word1C = eax;
    word20 = ebp;
    enter(c, entry - 0x20, game::exe::fn::other::memmove_s, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x156);  // _memmove_s
atAD7CE9:
    memory<u32>(esi + 0x5C) += 0xFFFFFFFCu;
    ebp = arg1;
    edi -= 1;
atAD7CF4:
    edi += 1;
    goto atAD7BB0;
atAD7CFC:
    edi = 0;
    edi = edi;
atAD7D00:
    ecx = memory<u32>(esi + 0x68);
    if (ecx == ebx) goto atAD7E4C;
    eax = memory<u32>(esi + 0x6C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto atAD7E4C;
    if (ecx == ebx) goto atAD7D2B;
    eax = memory<u32>(esi + 0x6C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atAD7D30;
atAD7D2B:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x1A0);  // LIBCRT_unmatched_00bf6713
atAD7D30:
    eax = memory<u32>(esi + 0x68);
    ecx = memory<u32>(eax + edi * 4);
    eax = memory<u32>(ecx);
    ecx = memory<u32>(ebp + 0x20);
    edx = memory<u32>(eax + 0x20);
    eax += 0x20u;
    if (edx != ecx) goto atAD7E44;
    if (edx != ebx) goto atAD7D55;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    eax = ecx;
    goto atAD7D70;
atAD7D55:
    if (ecx != ebx) goto atAD7D60;
    eax = 1;
    goto atAD7D70;
atAD7D60:
    edx = memory<u32>(ebp + 0x24);
    eax = memory<u32>(eax + 4);
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::stricmp, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x1DD);  // __stricmp
atAD7D70:
    setLow(eax, (eax == ebx) ? 1 : 0);
    if (u8(eax) == 0) goto atAD7E44;
    ecx = memory<u32>(esi + 0x68);
    if (ecx == ebx) goto atAD7D90;
    eax = memory<u32>(esi + 0x6C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atAD7D95;
atAD7D90:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x205);  // LIBCRT_unmatched_00bf6713
atAD7D95:
    ecx = memory<u32>(esi + 0x68);
    edx = memory<u32>(ecx + edi * 4);
    if (memory<u32>(edx + 8) <= ebx) goto atAD7E44;
    if (ecx == ebx) goto atAD7DB4;
    eax = memory<u32>(esi + 0x6C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atAD7DB9;
atAD7DB4:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x229);  // LIBCRT_unmatched_00bf6713
atAD7DB9:
    ecx = memory<u32>(esi + 0x68);
    ecx = memory<u32>(ecx + edi * 4);
    eax = esi + 0x24;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::scene::fn_AE4F30, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x238);
    ecx = memory<u32>(esi + 0x68);
    if (ecx == ebx) goto atAD7DDB;
    eax = memory<u32>(esi + 0x6C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atAD7DE0;
atAD7DDB:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x250);  // LIBCRT_unmatched_00bf6713
atAD7DE0:
    edx = memory<u32>(esi + 0x68);
    ebp = memory<u32>(edx + edi * 4);
    if (ebp == ebx) goto atAD7DFA;
    ecx = ebp;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_TreeGroup_Destruct, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x261);  // TreeGroup_Destruct
    word14 = ebp;
    enter(c, entry - 0x14, game::exe::fn::ship::deleteSlot, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x267);  // _free
atAD7DFA:
    ebp = memory<u32>(esi + 0x68);
    if (ebp <= memory<u32>(esi + 0x6C)) goto atAD7E07;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x277);  // LIBCRT_unmatched_00bf6713
atAD7E07:
    ebp = ebp + edi * 4;
    if (ebp > memory<u32>(esi + 0x6C)) goto atAD7E15;
    if (ebp >= memory<u32>(esi + 0x68)) goto atAD7E1A;
atAD7E15:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x28A);  // LIBCRT_unmatched_00bf6713
atAD7E1A:
    eax = memory<u32>(esi + 0x6C);
    ecx = ebp + 4;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (s32(eax) <= s32(ebx)) goto atAD7E39;
    eax += eax;
    eax += eax;
    word14 = eax;
    word18 = ecx;
    word1C = eax;
    word20 = ebp;
    enter(c, entry - 0x20, game::exe::fn::other::memmove_s, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x2A6);  // _memmove_s
atAD7E39:
    memory<u32>(esi + 0x6C) += 0xFFFFFFFCu;
    ebp = arg1;
    edi -= 1;
atAD7E44:
    edi += 1;
    goto atAD7D00;
atAD7E4C:
    edi = 0;
    if (s32(memory<u32>(esi + 0x4C)) <= s32(ebx)) goto atAD7EBA;
atAD7E53:
    eax = memory<u32>(esi + 0x48);
    ecx = memory<u32>(eax + edi * 4);
    { const u32 left = memory<u32>(ecx + 0x44), right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = eax + edi * 4;
    if (!zero) goto atAD7EB2;
    ebx = ecx;
    if (ebx == 0) goto atAD7E7C;
    enter(c, entry - 0x10, game::exe::fn::ocean::BSP_FoliageRefObject_Destroy_Provisional, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x2DC);  // FoliageRefObject_Destroy_Provisional
    word14 = ebx;
    enter(c, entry - 0x14, game::exe::fn::ship::deleteSlot, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x2E2);  // _free
    memory<u32>(ebp) = 0;
atAD7E7C:
    edx = memory<u32>(esi + 0x4C);
    edx -= 1;
    { const u32 left = edi, right = edx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    eax = edi;
    if (!less) goto atAD7EA9;
    goto atAD7E90;
atAD7E90:
    ecx = memory<u32>(esi + 0x48);
    edx = memory<u32>(ecx + eax * 4 + 4);
    ecx = ecx + eax * 4;
    memory<u32>(ecx) = edx;
    ecx = memory<u32>(esi + 0x4C);
    eax += 1;
    ecx -= 1;
    if (s32(eax) < s32(ecx)) goto atAD7E90;
atAD7EA9:
    memory<u32>(esi + 0x4C) += 0xFFFFFFFFu;
    edi -= 1;
    ebx = 0;
atAD7EB2:
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x4C))) goto atAD7E53;
atAD7EBA:
    if (memory<u32>(esi + 0x9C) == ebx) goto atAD7F47;
    memory<u32>(esi + 0x9C) = ebx;
    ecx = memory<u32>(game::exe::var::effects::atlas);
    ebp = esi + 0x8C;
    word14 = ebp;
    enter(c, entry - 0x14, game::exe::fn::scene::unloadAtlas, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x34E);  // TextureAtlas_Unload
    eax = memory<u32>(esi + 0x7C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = esi + 0x7C;
    if (zero) goto atAD7F07;
    ecx = memory<u32>(edi + 4);
    if (ecx == ebx) goto atAD7F02;
    word14 = 1;
    eax += 1;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x36B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x372);  // SizedStoragePool_ReturnBlock
atAD7F02:
    memory<u32>(edi + 4) = ebx;
    memory<u32>(edi) = ebx;
atAD7F07:
    eax = memory<u32>(edi + 4);
    if (eax == ebx) goto atAD7F1F;
    edx = memory<u32>(edi);
    word14 = edx;
    word18 = game::exe::var::strings::empty;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x38C);  // _memcpy
atAD7F1F:
    if (ebp == edi) goto atAD7F47;
    eax = memory<u32>(edi);
    word14 = 1;
    word18 = eax;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x39F);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto atAD7F47;
    ecx = memory<u32>(ebp);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(ebp + 4);
    word14 = ecx;
    word18 = edx;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x3B4);  // _memcpy
atAD7F47:
    if (memory<u32>(esi + 0xA0) == ebx) goto atAD7FD9;
    memory<u32>(esi + 0xA0) = ebx;
    ecx = memory<u32>(game::exe::var::effects::atlas);
    edi = esi + 0x94;
    word14 = edi;
    enter(c, entry - 0x14, game::exe::fn::scene::unloadAtlas, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x3DB);  // TextureAtlas_Unload
    eax = memory<u32>(esi + 0x84);
    esi += 0x84u;
    if (eax == ebx) goto atAD7F9A;
    ecx = memory<u32>(esi + 4);
    if (ecx == ebx) goto atAD7F95;
    word14 = 1;
    eax += 1;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x3FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x405);  // SizedStoragePool_ReturnBlock
atAD7F95:
    memory<u32>(esi + 4) = ebx;
    memory<u32>(esi) = ebx;
atAD7F9A:
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto atAD7FB2;
    ecx = memory<u32>(esi);
    word14 = ecx;
    word18 = game::exe::var::strings::empty;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x41F);  // _memcpy
atAD7FB2:
    if (edi == esi) goto atAD7FD9;
    edx = memory<u32>(esi);
    word14 = 1;
    word18 = edx;
    ecx = edi;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x432);  // NativeString_Resize
    if (memory<u32>(esi) == ebx) goto atAD7FD9;
    eax = memory<u32>(edi);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(edi + 4);
    word14 = eax;
    word18 = ecx;
    word1C = edx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape + 0x446);  // _memcpy
atAD7FD9:
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_RemoveLandscape), "auto_scene", "FoliageSystem_RemoveLandscape", enter_AD7B90},
};
extern "C" const x32::Fn k3a_00AD7B90 = enter_AD7B90; extern "C" void k3_00AD7B90(x32::Cpu& c) { k3a_00AD7B90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
