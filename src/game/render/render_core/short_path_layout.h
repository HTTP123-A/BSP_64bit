// short_path_layout.h (short_path_build_1312 helper B, DX11 13/12) - CHUA THU in game.
// Game addresses / offsets used by the short draw path (short_path.cpp). Sources: HYB modules\render_core\bind_geometry.cpp,
// bind_geometry_runtime.cpp, apply_state.cpp (lifted B44750 / B43410), render_misc\state_cache.h, render_fields.cpp and the
// vanilla exe setters (J\facts\B_exe_setters.md, bytes read with J\test\tools\fdis.py). Proto: OLDJOB\proto\game_layout.h.
// The stream / index / layout / texture natives are NOT fixed offsets here: short_path.cpp decodes the getter the object's
// vtable slot points at (the exe's own bytes), so an unknown class goes the old way instead of reading a wrong field.
#pragma once
#include <cstdint>

namespace sp {
namespace lay {
using W = std::uint32_t;
// ---- globals
constexpr W kRenderer = 0xF8D394;      // renderer (bind_geometry_runtime.cpp renderer())
constexpr W kManager = 0xF8D39C;       // render service / manager (apply_state.cpp stats, shadow holder)
constexpr W kRegStart = 0xE13078;      // first material register (77), apply_state.cpp:423
constexpr W kVsMirror = 0x108EBF4;     // VS constant mirror float4[256] (apply_state.cpp:132)
constexpr W kPsMirror = 0x108DBEC;     // PS constant mirror
constexpr W kLastMaterial = 0x108FBF4; // last effect seen by B44750 (bind_geometry_runtime.cpp lastMaterial)
constexpr W kWorker = 0x108D6DC;       // byte: loading worker uses the renderer (every setter tests it)
constexpr W kAddRef = 0xCE221C;        // IAT KERNEL32!InterlockedIncrement (obj+4)
constexpr W kRelease = 0xCE2220;       // IAT KERNEL32!InterlockedDecrement (obj+4); 0 -> vslot 0
constexpr W kLightGlobal = 0xF8BBF0;   // A8FCF0: [[F8BBF0h]+18h] when bytes +0Ch and +0Dh are set, else [owner+384h]
constexpr W kFnLightTex = 0xA8FCF0, kFnLightTex2 = 0xA8FDB0;   // light shadow-map owner (class D5B5D8h) vslot 8 and its tail
constexpr W lgOn1 = 0xC, lgOn2 = 0xD, lgTex = 0x18, loTex = 0x384;
// ---- classes checked at build (offsets.tsv, helper A)
constexpr W kVtStream = 0xD61D6C;      // the only concrete vertex stream class (B4A9E8, B4BC2C)
constexpr W kVtLayout = 0xD62AF4;      // vertex declaration class (slot 8 = B5FF00 +40h)
// ---- renderer [kRenderer] (setters: facts\B_exe_setters.md)
constexpr W rDevice = 0x1A10;          // IDirect3DDevice9* every setter calls
constexpr W rRSBlock = 0x34, rSSBlock = 0x3C;                 // apply_state.cpp:37 block slots (ref)
constexpr W rRSValid = 0x40, rRSValue = 0x114;                // B24460: valid byte +40h+k, value +114h+4k
constexpr W rSSValid = 0x11CC, rSSValue = 0x11DC, rSSBank = 0x48;   // B24610
constexpr W rStream = 0x1774;          // B24840: +16*slot {obj (ref), stride +4, offset +8, freq +0Ch (B24A40)}
constexpr W rPS = 0x176C, rVS = 0x1770;                       // B21C20 / B21D10 (no ref)
constexpr W rLayout = 0x17B4, rIndex = 0x17B8, rBase = 0x17BC;     // B23F20 / B24B00 (ref, ref, plain)
constexpr W rTex = 0x504, rTexStride = 0xAC;                  // B24710 (ref)
constexpr W rClipCount = 0x19EC, rClipBase = 0x19F0;          // B25080
constexpr W rNoDraw = 0x1D90, rNoDrawByte = 0x1D8A;           // B24010 / B21B40 early outs
constexpr W cRSBlock = 0x1B94, cSSBlock = 0x1B9C, cRS = 0x1BA0, cSS = 0x1BA4, cDecl = 0x1BAC, cStream = 0x1BB4,
            cIndex = 0x1BB8, cPS = 0x1BBC, cVS = 0x1BC0, cTex = 0x1BC4, cVSC = 0x1BD8, cPSC = 0x1BDC, cVSCBytes = 0x1BE0,
            cPSCBytes = 0x1BE4;      // renderer statistics counters, kept exact
constexpr W kRendererBytes = 0x1E00;   // renderer bytes the checking mode copies / compares (all fields above < 1D94h)
// ---- device vtable slots the setters call (for documentation; the recorder issues the ops)
// ---- render entry ("packet" argument of B44750, inputs_bind_notes.md finding 1)
constexpr W eDist = 0, eSection = 4, eMesh = 8, eNode = 0xC, eView = 0x10, eScalar = 0x18;
constexpr W vMode = 0x198;             // view render mode (B45369); 2 = shadow cascade cameras (A8E5FE..A8E61C)
constexpr W mgLabelLen = 0x684, mgLabelText = 0x688;   // manager job label {u32 length, char*} (B1D9BB, B13030; group_threads.md)
constexpr W mIndex = 0x60, mFadeCount = 0x50, mFadeBase = 4;  // mesh: index object, fade table
constexpr W iCount = 0x20;             // index object: base index (bind_geometry.cpp count)
// ---- section
constexpr W sType = 8, sFirst = 0xC, sVertices = 0x10, sStart = 0x14, sCount = 0x18, sInstances = 0x1C, sMaterial = 0x20,
            sStreams = 0x3C, sStreamCount = 0x4C, sLayout = 0x50, sIndexed = 0x58;
// ---- logical vertex stream (class D61D6Ch); natives via the vtable getters below
constexpr W stLayout = 0x68;           // its declaration (getter B48CE0 = mov eax,[ecx+68h])
constexpr W stPairs = 0x50, stFlags = 0x54, stBaseVertex = 0x70;
constexpr W vtStreamCount = 0x20, vtStreamDecl = 0x24, vtStreamOffset = 0x28, vtStreamNative = 0x2C;
constexpr W vtIndexNative = 0x28;      // logical index stream D61DE0h (B48DC0 -> physical +8, its vslot 1Ch)
constexpr W vtLayoutNative = 8;        // layout D62AF4h (B5FF00 -> +40h)
constexpr W vtTexNative = 0x1C;        // textures D61870h / D618B0h / D61948h (-> +10h)
constexpr W vtLightTex = 8;            // light shadow map owner (apply_state.cpp:312): A8FCF0, replicated (not a getter)
constexpr W layStride = 0xCC, layCount = 0x10;   // B24840 stride [decl+CCh]; pairs element count
constexpr W kStreamDynFlags = 0x40000001;   // B24010: [stream0+54h] value that enables the vertex count check
// ---- pass (ECX of B44750)
constexpr W pOwner = 0x14, pRS = 0x18, pSS = 0x20, pTexEntries = 0x24, pTexCount = 0x28, pVS = 0x54, pPS = 0x58,
            pParams = 0x6C, pDescVS = 0x70, pDescPS = 0x74, pLightStage = 0x78, pShadowStage = 0x7C, pLightDefault = 0x84;
// ---- shader constant descriptor (pass +70h / +74h), bytes unless said
constexpr W dWorld = 8, dInverse = 9, dPairA = 0x20, dPairB = 0x21, dBonesA = 0x30, dBonesB = 0x32, dScalar = 0x33,
            dFade = 0x34, dLightCount = 0x35, dLights = 0x36, dColor = 0x37, dWorldRows = 0x3E, dInvRows = 0x3F,
            dEnd = 0x74, dTable = 0x78 /*dword*/, dTableCount = 0x7C /*dword*/, dMask = 0x84 /*dword*/;
// ---- material (section +20h)
constexpr W maCallback = 8, maTex = 0x10, maTexCount = 0x34 /*int16*/, maColor = 0x38, maVarList = 0x80,
            maVarCount = 0x100, maEffect = 0x7C, maWord104 = 0x104;
// ---- owner / effect (pass +14h; also [material+7Ch] for B45360)
constexpr W oTex = 0xC, oTexCount = 0x38 /*int16*/, oDefaultTex = 0x98, oBudget = 0xC4, oSpecialPass = 0x138,
            oClipFlag = 0x13C /*byte*/, oClipDist = 0x140 /*float[mode]*/;
constexpr W bgA = 0x20, bgB = 0x24;    // pairs budget ([owner+C4h] + (mode == 2 ? 24h : 20h))
// ---- material variable
constexpr W vaSrc = 8, vaCount = 0xC, vaMatrix = 0x10, vaRegVS = 0x14, vaRegPS = 0x4C;
// ---- scene node
constexpr W nParent = 0x30, nFlags = 0x5C, nInv = 0x60, nLocal = 0xB0, nWorld = 0xF0, nSkin = 0x130, nLights = 0x164,
            nLightRoot = 0x170, nBones = 0x184, nBoneCount = 0x188;
constexpr W kNodeCacheFrom = 0x5C, kNodeCacheTo = 0x130;   // flags .. end of world: what Constants writes in a node
constexpr W lrHead = 0x1C, itLight = 8, lShadowOwner = 0x174, lA = 0x1EC, lB = 0x184;
// ---- manager
constexpr W mgStats = 0x681 /*byte*/, mgShadowHolder = 0x3C, holderTex = 8;
// ---- RS / SS block
constexpr W bkEntries = 8, bkCount = 0xC;
constexpr W rsStencil = 0x39, rsClip = 0x98;
}  // namespace lay
}  // namespace sp
