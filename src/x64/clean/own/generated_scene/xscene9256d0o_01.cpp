// xscene9256d0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene9256d0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene9256d0o {
namespace {
// 9256D0
// to be polished: plain form, because: plain form asked for
void enter_9256D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    ecx = esi + 4;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D190C4;
    enter(c, entry - 4, game::exe::fn::effects::endLock, game::exe::fn::other::CG_scalar_deleting_dtor_009256d0 + 0x11);  // CriticalSection_DestroyOwned
    { const u8 result = u8(part<u8>(arg1, 0) & 1); zero = result == 0; }
    memory<u32>(game::exe::var::pendingEntityLock::at) = 0;
    memory<u32>(esi) = game::exe::vtable::NoTable;  // "@$A"
    if (zero) goto at925701;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::other::CG_scalar_deleting_dtor_009256d0 + 0x2E);  // _free
at925701:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 925F20
// to be polished: plain form, because: plain form asked for
void enter_925F20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word110 = memory<u32>(entry - 0x110);
    u32 &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118), &word11C = memory<u32>(entry - 0x11C), &word120 = memory<u32>(entry - 0x120);
    u32 &word124 = memory<u32>(entry - 0x124), &word128 = memory<u32>(entry - 0x128), &word12C = memory<u32>(entry - 0x12C), &word130 = memory<u32>(entry - 0x130);
    u32 &word134 = memory<u32>(entry - 0x134), &word138 = memory<u32>(entry - 0x138), &word13C = memory<u32>(entry - 0x13C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_SEntity_InitAll;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(game::exe::var::data::data_F899D4);
    word124 = edi;
    edi = 0;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word11C, 0) = u8(u8(ecx));
    if (zero) goto at926375;
    if ((memory<u8>(game::exe::var::data::data_F899F8) & 1) != 0) goto at925FA9;
    memory<u32>(game::exe::var::data::data_F899F8) |= 1;
    word128 = game::exe::var::text::SEntity_InitAll;  // "SEntity::InitAll"
    ecx = entry - 0x114;
    word4 = edi;
    enter(c, entry - 0x128, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::sEntity::initAll + 0x54);  // NativeString_Assign
    ecx = word110;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F899F4) = edi;
    if (zero) goto at925F99;
    eax = word114;
    word128 = 1;
    eax += 1;
    word12C = eax;
    word130 = ecx;
    enter(c, entry - 0x130, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::sEntity::initAll + 0x72);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x130, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::sEntity::initAll + 0x79);  // SizedStoragePool_ReturnBlock
at925F99:
    eax = memory<u32>(game::exe::var::data::data_F899D4);
    word4 = 0xFFFFFFFFu;
at925FA9:
    ecx = memory<u32>(game::exe::var::data::data_F899D0);
    word128 = ebp;
    word12C = esi;
    esi = memory<u32>(ecx);
    eax = eax + eax * 2;
    word120 = edi;
    word118 = eax;
    ebp = game::exe::var::entityRegistry::object;
    word130 = ebx;
at925FC4:
    { const u32 result = u32(ebp); zero = result == 0; }
    ebx = memory<u32>(game::exe::var::data::data_F899D0);
    if (zero) goto at925FD6;
    if (ebp == game::exe::var::entityRegistry::object) goto at925FDB;
at925FD6:
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0xBB);  // LIBCRT_unmatched_00bf6713
at925FDB:
    if (esi == ebx) goto at926067;
    if (ebp != 0) goto at925FEC;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0xCC);  // LIBCRT_unmatched_00bf6713
at925FEC:
    if (esi != memory<u32>(ebp + 4)) goto at925FF6;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0xD6);  // LIBCRT_unmatched_00bf6713
at925FF6:
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    enter(c, entry - 0x130, eax, game::exe::fn::sEntity::initAll + 0xE0);
    fpu.push(part<s32>(word120, 0));
    word134 = ecx;
    ecx = 3;
    fpu[0] = fpu.div(fpu[0], part<s32>(word118, 0));
    part<float>(word120, 0) = float(fpu.pop());
    fpu.push(part<float>(word120, 0));
    part<float>(word134, 0) = float(fpu.pop());
    enter(c, entry - 0x134, game::exe::fn::other::BSP_LoadingProgress_ReportPhase, game::exe::fn::sEntity::initAll + 0xFE);  // LoadingProgress_ReportPhase
    eax = 0x55555556u;
    { const int64_t product = int64_t(s32(eax)) * s32(word118); eax = u32(product); edx = u32(product >> 32); }
    eax = edx;
    eax = eax >> 31;
    edi += 1;
    eax += edx;
    { const u32 left = edi, right = eax, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word120 = edi;
    if (less) goto at92603F;
    edi = eax;
    word120 = eax;
at92603F:
    if (esi != memory<u32>(ebp + 4)) goto at926049;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x129);  // LIBCRT_unmatched_00bf6713
at926049:
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x9C);
    enter(c, entry - 0x130, eax, game::exe::fn::sEntity::initAll + 0x136);
    if (esi != memory<u32>(ebp + 4)) goto at926060;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x140);  // LIBCRT_unmatched_00bf6713
at926060:
    esi = memory<u32>(esi);
    goto at925FC4;
at926067:
    eax = memory<u32>(game::exe::var::data::data_F899D4);
    word134 = eax;
    edx = entry - 0x10C;
    ecx = eax + eax * 2;
    word138 = game::exe::var::text::INIT_ENUM_d;  // "INIT,ENUM:%d"
    word13C = edx;
    word120 = eax;
    word118 = ecx;
    memory<u8>(game::exe::var::data::data_F899A5) = u8(1);
    enter(c, entry - 0x13C, game::exe::fn::other::BSP_FormatString256, game::exe::fn::sEntity::initAll + 0x16E);  // FormatString256
    eax = memory<u32>(game::exe::var::data::data_F899D0);
    esi = memory<u32>(eax);
    edi = game::exe::var::entityRegistry::object;
    ecx = ecx;
at9260A0:
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(game::exe::var::data::data_F899D0);
    if (zero) goto at9260B2;
    if (edi == game::exe::var::entityRegistry::object) goto at9260B7;
at9260B2:
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x197);  // LIBCRT_unmatched_00bf6713
at9260B7:
    if (esi == ebx) goto at926120;
    if (edi != 0) goto at9260C4;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x1A4);  // LIBCRT_unmatched_00bf6713
at9260C4:
    if (esi != memory<u32>(edi + 4)) goto at9260CE;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x1AE);  // LIBCRT_unmatched_00bf6713
at9260CE:
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    enter(c, entry - 0x130, eax, game::exe::fn::sEntity::initAll + 0x1B8);
    fpu.push(part<s32>(word120, 0));
    word134 = ecx;
    ecx = 3;
    fpu[0] = fpu.div(fpu[0], part<s32>(word118, 0));
    part<float>(word114, 0) = float(fpu.pop());
    fpu.push(part<float>(word114, 0));
    part<float>(word134, 0) = float(fpu.pop());
    enter(c, entry - 0x134, game::exe::fn::other::BSP_LoadingProgress_ReportPhase, game::exe::fn::sEntity::initAll + 0x1D6);  // LoadingProgress_ReportPhase
    word120 += 1;
    if (esi != memory<u32>(edi + 4)) goto at926105;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x1E5);  // LIBCRT_unmatched_00bf6713
at926105:
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0xA0);
    enter(c, entry - 0x130, eax, game::exe::fn::sEntity::initAll + 0x1F2);
    if (esi != memory<u32>(edi + 4)) goto at92611C;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x1FC);  // LIBCRT_unmatched_00bf6713
at92611C:
    esi = memory<u32>(esi);
    goto at9260A0;
at926120:
    ecx = memory<u32>(game::exe::var::data::data_F899D0);
    eax = memory<u32>(ecx);
    ecx = game::exe::var::entityRegistry::object;
    ebx = ecx;
    edi = eax;
    ebp = 2;
at926136:
    { const u32 result = u32(ebx); zero = result == 0; }
    esi = memory<u32>(game::exe::var::data::data_F899D0);
    if (zero) goto at926148;
    if (ebx == game::exe::var::entityRegistry::object) goto at92614D;
at926148:
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x22D);  // LIBCRT_unmatched_00bf6713
at92614D:
    if (edi == esi) goto at926235;
    if (ebx != 0) goto at92615E;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x23E);  // LIBCRT_unmatched_00bf6713
at92615E:
    if (edi != memory<u32>(ebx + 4)) goto at926168;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x248);  // LIBCRT_unmatched_00bf6713
at926168:
    esi = memory<u32>(edi + 8);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, entry - 0x130, eax, game::exe::fn::sEntity::initAll + 0x254);
    fpu.push(part<s32>(word120, 0));
    word134 = ecx;
    ecx = 3;
    fpu[0] = fpu.div(fpu[0], part<s32>(word118, 0));
    part<float>(word114, 0) = float(fpu.pop());
    fpu.push(part<float>(word114, 0));
    part<float>(word134, 0) = float(fpu.pop());
    enter(c, entry - 0x134, game::exe::fn::other::BSP_LoadingProgress_ReportPhase, game::exe::fn::sEntity::initAll + 0x272);  // LoadingProgress_ReportPhase
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xA4);
    word120 += 1;
    ecx = esi;
    enter(c, entry - 0x130, eax, game::exe::fn::sEntity::initAll + 0x283);
    eax = memory<u32>(esi + 0xC0);
    if (eax == 0) goto at926224;
    if (memory<u32>(eax + 4) != ebp) goto at926224;
    ecx = memory<u32>(eax + 8);
    if (memory<u8>(ecx + 0x3C) == 0) goto at9261F2;
    if (memory<u8>(esi + 0x5E) != 0) goto at926224;
    if (memory<u8>(esi + 0x5C) != 0) goto at926224;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x68);
    word134 = 0;
    ecx = esi;
    memory<u8>(esi + 0x5C) = u8(1);
    enter(c, entry - 0x134, eax, game::exe::fn::sEntity::initAll + 0x2B6);
    esi = memory<u32>(esi + 0x48);
    if (esi == 0) goto at926224;
    ecx = ecx;
at9261E0:
    word134 = 1;
    ecx = esi;
    enter(c, entry - 0x134, game::exe::fn::planes::enableNode, game::exe::fn::sEntity::initAll + 0x2C9);  // SceneNode_Enable
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at9261E0;
    goto at926224;
at9261F2:
    if (memory<u8>(esi + 0x5E) != 0) goto at926224;
    if (memory<u8>(esi + 0x5C) == 0) goto at926224;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x6C);
    word134 = 0;
    ecx = esi;
    memory<u8>(esi + 0x5C) = u8(0);
    enter(c, entry - 0x134, eax, game::exe::fn::sEntity::initAll + 0x2ED);
    esi = memory<u32>(esi + 0x48);
    if (esi == 0) goto at926224;
at926214:
    word134 = 1;
    ecx = esi;
    enter(c, entry - 0x134, game::exe::fn::planes::disableNode, game::exe::fn::sEntity::initAll + 0x2FD);  // SceneNode_Disable
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at926214;
at926224:
    if (edi != memory<u32>(ebx + 4)) goto at92622E;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x30E);  // LIBCRT_unmatched_00bf6713
at92622E:
    edi = memory<u32>(edi);
    goto at926136;
at926235:
    ecx = memory<u32>(game::exe::var::data::data_F899D0);
    memory<u8>(game::exe::var::data::data_F899A5) = u8(0);
    esi = memory<u32>(ecx);
    edi = game::exe::var::entityRegistry::object;
at926250:
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(game::exe::var::data::data_F899D0);
    if (zero) goto at926262;
    if (edi == game::exe::var::entityRegistry::object) goto at926267;
at926262:
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x347);  // LIBCRT_unmatched_00bf6713
at926267:
    if (esi == ebx) goto at9262C1;
    if (edi != 0) goto at926274;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x354);  // LIBCRT_unmatched_00bf6713
at926274:
    if (esi != memory<u32>(edi + 4)) goto at92627E;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x35E);  // LIBCRT_unmatched_00bf6713
at92627E:
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    word134 = ebp;
    enter(c, entry - 0x134, eax, game::exe::fn::sEntity::initAll + 0x369);
    if (u8(eax) == 0) goto at9262B3;
    if (esi != memory<u32>(edi + 4)) goto at926297;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x377);  // LIBCRT_unmatched_00bf6713
at926297:
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    enter(c, entry - 0x130, eax, game::exe::fn::sEntity::initAll + 0x381);
    if (esi != memory<u32>(edi + 4)) goto at9262AB;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x38B);  // LIBCRT_unmatched_00bf6713
at9262AB:
    ecx = memory<u32>(esi + 8);
    enter(c, entry - 0x130, game::exe::fn::other::BSP_Replication_FlagRemotePlayers, game::exe::fn::sEntity::initAll + 0x393);  // Replication_FlagRemotePlayers
at9262B3:
    if (esi != memory<u32>(edi + 4)) goto at9262BD;
    enter(c, entry - 0x130, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x39D);  // LIBCRT_unmatched_00bf6713
at9262BD:
    esi = memory<u32>(esi);
    goto at926250;
at9262C1:
    ecx = memory<u32>(game::exe::var::data::data_F899D0);
    edi = memory<u32>(ecx);
    ebp = game::exe::var::entityRegistry::object;
    ebx = word130;
at9262D0:
    { const u32 result = u32(ebp); zero = result == 0; }
    esi = memory<u32>(game::exe::var::data::data_F899D0);
    if (zero) goto at9262E2;
    if (ebp == game::exe::var::entityRegistry::object) goto at9262E7;
at9262E2:
    enter(c, entry - 0x12C, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x3C7);  // LIBCRT_unmatched_00bf6713
at9262E7:
    if (edi == esi) goto at92632D;
    if (ebp != 0) goto at9262F4;
    enter(c, entry - 0x12C, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x3D4);  // LIBCRT_unmatched_00bf6713
at9262F4:
    if (edi != memory<u32>(ebp + 4)) goto at9262FE;
    enter(c, entry - 0x12C, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x3DE);  // LIBCRT_unmatched_00bf6713
at9262FE:
    esi = memory<u32>(edi + 8);
    ecx = memory<u32>(esi + 0xC0);
    esi += 0xC0u;
    if (ecx == 0) goto at92631F;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    word130 = 1;
    enter(c, entry - 0x130, eax, game::exe::fn::sEntity::initAll + 0x3F9);
    memory<u32>(esi) = 0;
at92631F:
    if (edi != memory<u32>(ebp + 4)) goto at926329;
    enter(c, entry - 0x12C, game::exe::fn::crt::invalidParameter, game::exe::fn::sEntity::initAll + 0x409);  // LIBCRT_unmatched_00bf6713
at926329:
    edi = memory<u32>(edi);
    goto at9262D0;
at92632D:
    ecx = memory<u32>(game::exe::var::data::data_F899D0);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(game::exe::var::data::data_F899D0);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(game::exe::var::data::data_F899D0), result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F899D4) = 0;
    if (zero) goto at926367;
at926352:
    esi = memory<u32>(eax);
    word130 = eax;
    enter(c, entry - 0x130, game::exe::fn::ship::deleteSlot, game::exe::fn::sEntity::initAll + 0x43A);  // _free
    { const u32 left = esi, right = memory<u32>(game::exe::var::data::data_F899D0), result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto at926352;
at926367:
    { const u8 left = part<u8>(word11C, 0), right = 0, result = u8(left - right); zero = result == 0; }
    esi = word12C;
    ebp = word128;
    if (zero) goto at926375;
    enter(c, entry - 0x124, game::exe::fn::recon::forceRefreshNow, game::exe::fn::sEntity::initAll + 0x455);  // Recon_ForceRefreshNow
at926375:
    ecx = wordC;
    edi = word124;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::CG_scalar_deleting_dtor_009256d0), "auto_scene", "CG_scalar_deleting_dtor", enter_9256D0},
    {s32(game::exe::fn::sEntity::initAll), "auto_scene", "SEntity_InitAll", enter_925F20},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00925F20 = &::game::xscene9256d0o::enter_925F20; extern "C" void k3_00925F20(x32::Cpu& c) { k3a_00925F20(c); }   // K3 direct target (batch 6: adapter of this module)
